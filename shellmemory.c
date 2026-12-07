#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#define SHELL_MEM_LENGTH 1000

// sizes are set at compile time: make mysh framesize=X varmemsize=Y
// these defaults are only used if gcc is run without them
#ifndef FRAME_STORE_SIZE
#define FRAME_STORE_SIZE 18
#endif
#ifndef VAR_STORE_SIZE
#define VAR_STORE_SIZE 10
#endif

// a frame holds 3 lines, so the frame count is the line count / 3
#define NUM_FRAMES (FRAME_STORE_SIZE / 3)

// stores shell variables and program instructions in frames

int frameSize = FRAME_STORE_SIZE;
int varMemSize = VAR_STORE_SIZE;

struct memory_struct {
    char *var;
    char *value;
};

struct frame_struct {
    struct memory_struct frame[3];
};

struct frame_struct frameStore[NUM_FRAMES];
struct memory_struct varStore[VAR_STORE_SIZE];

size_t sizeVarStore = VAR_STORE_SIZE;
size_t sizeFrameStore = NUM_FRAMES;

// for LRU: when each frame was last used, counted in lines run
int frameLastUsed[NUM_FRAMES];
int clockTime = 0;

// mark a frame as just used
void touch_frame(int frameNum) {
    clockTime++;
    frameLastUsed[frameNum] = clockTime;
}

// the least recently used frame is the one with the oldest time
int find_lru_frame() {
    int lru = 0;
    for (int i = 1; i < sizeFrameStore; i++) {
        if (frameLastUsed[i] < frameLastUsed[lru]) {
            lru = i;
        }
    }
    return lru;
}

// print the page we're about to throw out
void print_victim_page(int frameNum) {
    printf("Page fault! Victim page contents:\n");
    for (int i = 0; i < 3; i++) {
        if (strcmp(frameStore[frameNum].frame[i].var, "none") == 0) {
            break;
        }
        char *line = frameStore[frameNum].frame[i].value;
        printf("%s", line);
        // the last line of a file may not end in a newline
        if (line[strlen(line) - 1] != '\n') {
            printf("\n");
        }
    }
    printf("End of victim page contents.\n");
}

// check frame slot at frameNum, offset; 1 if occupied, 0 if not
int checkFrame(int frameNum, int offset) {
    if (strcmp(frameStore[frameNum].frame[offset].var, "none") == 0) {
        return 0;
    }
    return 1;
}

char* getFrameLine(int frameNum, int offset) {
    return strdup(frameStore[frameNum].frame[offset].value);
}

void resetmem() {
    for (int i = 0; i < sizeVarStore; i++) {
        varStore[i].var = "none";
        varStore[i].value = "none";
    }
}

void mem_init() {
    for (int i = 0; i < sizeFrameStore; i++) {
        for (int j = 0; j < 3; j++) {
            frameStore[i].frame[j].var = "none";
            frameStore[i].frame[j].value = "none";
        }
        frameLastUsed[i] = 0;
    }
    resetmem();
}

void mem_set_value(char *var_in, char *value_in) {
    for (int i = 0; i < sizeVarStore; i++) {
        if (strcmp(varStore[i].var, var_in) == 0) {
            varStore[i].value = strdup(value_in);
            return;
        }
    }

    for (int i = 0; i < sizeVarStore; i++) {
        if (strcmp(varStore[i].var, "none") == 0) {
            varStore[i].var = strdup(var_in);
            varStore[i].value = strdup(value_in);
            return;
        }
    }
}

char *mem_get_value(char *var_in) {
    for (int i = 0; i < sizeVarStore; i++) {
        if (strcmp(varStore[i].var, var_in) == 0) {
            return strdup(varStore[i].value);
        }
    }
    return "Variable does not exist";
}

void clean_mem(int frameNum) {
    for (int i = 0; i < 3; i++) {
        frameStore[frameNum].frame[i].var = "none";
        frameStore[frameNum].frame[i].value = "none";
    }
}

//copy one page from a backing store file into a physical frame
int load_page_to_mem(FILE* fp, int pageNum, int frameNum, char* fileID) {
    rewind(fp);

    char line[1000];
    char buffer[1000];
    int i = 0;

    // skip previous pages
    while (i < pageNum * 3 && fgets(buffer, sizeof(buffer), fp) != NULL) {
        i++;
    }

    // load up to 3 lines into the SAME frame
    i = 0;
    while (i < 3 && fgets(line, sizeof(line), fp) != NULL) {
        frameStore[frameNum].frame[i].value = strdup(line);
        frameStore[frameNum].frame[i].var = strdup(fileID);
        i++;
    }

    while (i < 3) {
        frameStore[frameNum].frame[i].value = "none";
        frameStore[frameNum].frame[i].var = "none";
        i++;
    }

    // a freshly loaded page counts as used
    touch_frame(frameNum);
    return 0;
}

//find first fully free frame
int findFrame() {
    for (int i = 0; i < sizeFrameStore; i++) {
        int freeFrame = 1;
        for (int j = 0; j < 3; j++) {
            if (strcmp(frameStore[i].frame[j].var, "none") != 0) {
                freeFrame = 0;
                break;
            }
        }
        if (freeFrame) {
            return i;
        }
    }
    return -1;
}