#include "cpu.h"
#include "pcb.h"
#include "interpreter.h"
#include "shell.h"
#include "shellmemory.h"

#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

//simulates instruction execution


/*
 * IP: current frame number
 * offset: current line offset within the frame (0,1,2)
 * IR: current instruction
 * quanta: max number of lines to run this turn
 */

struct CPU {
    int IP;
    int offset;
    char IR[1000];
    int quanta;
};

static struct CPU aCPU = { .IP = -1, .offset = 0, .quanta = 0 };

int cpu_get_ip() {
    return aCPU.IP;
}

int cpu_get_offset() {
    return aCPU.offset;
}

void cpu_set_ip(int pIP) {
    aCPU.IP = pIP;
}

void cpu_set_offset(int offset) {
    aCPU.offset = offset;
}

void cpu_empty() {
    aCPU.IP = -1;
    aCPU.offset = 0;
    aCPU.quanta = 0;
    aCPU.IR[0] = '\0';
}

void load_PCB_TO_CPU(int PC) {
    cpu_set_ip(PC);
}

/*
 * Runs up to quanta lines of the process.
 * Returns:
 *   0 = time slice finished normally
 *   1 = the program has no more lines
 *   2 = page fault: the next page isn't in memory yet
 */
int cpu_run(PCB* pcb, int quanta) {
    aCPU.quanta = quanta;
    aCPU.IP = pcb->PC;
    aCPU.offset = pcb->pc_offset;

    for (int i = 0; i < quanta; i++) {
        // finished the page, so the next line is on the next page
        if (aCPU.offset == 3) {
            // that was the last page, so the program is done
            if (pcb->pc_page == pcb->num_pages - 1) {
                return 1;
            }

            // next page isn't loaded: page fault, the scheduler loads it
            if (pcb->pageTable[pcb->pc_page + 1] == -1) {
                return 2;
            }

            // next page is already in memory, so keep going on it
            pcb->pc_page++;
            pcb->PC = pcb->pageTable[pcb->pc_page];
            pcb->pc_offset = 0;
            aCPU.IP = pcb->PC;
            aCPU.offset = 0;
        }

        //check if instruction is there; if not, the program is done
        if (checkFrame(aCPU.IP, aCPU.offset) == 0) {
            return 1;
        }

        char *line = getFrameLine(aCPU.IP, aCPU.offset);
        strcpy(aCPU.IR, line);
        free(line);
        touch_frame(aCPU.IP);
        parseInput(aCPU.IR);

        aCPU.offset++;
        pcb->pc_offset = aCPU.offset;
    }

    // the slice ended right as the program ran out of lines
    if (aCPU.offset == 3 && pcb->pc_page == pcb->num_pages - 1) {
        return 1;
    }
    if (aCPU.offset < 3 && checkFrame(aCPU.IP, aCPU.offset) == 0) {
        return 1;
    }
    return 0;
}