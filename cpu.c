#include "alu.h"
#include "memory.h"

bit halt;
word32 pc;

void initCPU() {
	initALU();
	initMemory();
	load_file(test.out);
	halt = false;
	pc = create32();
}
