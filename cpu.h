#ifndef CPU_H
#define CPU_H

int cpu_get_ip();
int cpu_get_offset();
void cpu_empty();
void load_PCB_TO_CPU(int PC);
void cpu_set_offset(int offset);
void cpu_set_ip(int pIP);
#include "pcb.h"

int cpu_run(PCB* pcb, int quanta);

#endif