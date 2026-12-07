# frame store and variable store sizes, in lines
# e.g. make mysh framesize=18 varmemsize=10
framesize ?= 18
varmemsize ?= 10

# always rebuild, so new sizes passed to make are picked up
.PHONY: mysh clean

mysh: shell.c interpreter.c shellmemory.c pcb.c kernel.c cpu.c
	gcc -D FRAME_STORE_SIZE=$(framesize) -D VAR_STORE_SIZE=$(varmemsize) -c shell.c interpreter.c shellmemory.c pcb.c kernel.c cpu.c
	gcc -o mysh shell.o interpreter.o shellmemory.o pcb.o cpu.o kernel.o

clean:
	rm -f mysh *.o
