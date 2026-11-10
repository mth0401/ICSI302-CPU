#include "bit.h"
#include "word16.h"
#include "word32.h"
#include "alu.h"
#include "memory.h"
#include <stdio.h>

//alu
extern int opcode;
extern word32 op1;
extern word32 op2;
extern word32 result;

//memory
extern word32 data;
extern word32 address;

//cpu
bit halt;
word32 pc;
word16 currentInstruction;
word16 nextInstruction;
int fetchPhase = 0;

void initCPU(char * path) {
	initALU();
	initMemory();
	loadFile(path);
	halt = false;
	pc = create32();
	currentInstruction = create16();
	nextInstruction = create16();
}

//used to print opcode in main
char getOpcode(word16 instruction) {
	char currentOpcode = 0;
	for(int i = 0; i < 5; i++) {
		currentOpcode = currentOpcode * 2 + getNbit16(i, instruction);
	}
	return currentOpcode;
}

void fetch() {
	//use fetchPhase to check if we are on a new load() call or if we just need to copy nextInstruction into currentInstruction
	if(fetchPhase == 0) {
		//rightShift by 1 bit because PC counts every word16 instruction but address just needs every 2 instruction (word32)
		opcode = 7;
		for(int i = 0; i < 32; i++) {
    			setNbit32(i, getNbit32(i, pc), op2);
		}
		for(int i = 0; i < 32; i++) {
			if(i==31) {
				setNbit32(i, 1, op1);
			}
			else {
				setNbit32(i, 0, op1);
			}
		}
		aluCalculate();
		for(int i = 0; i < 32; i++) {
			setNbit32(i, getNbit32(i, result), address);
		}

		load();
		getBottomHalf(data, currentInstruction);
		getTopHalf(data, nextInstruction);

		fetchPhase++;
	}
	else {
		for(int i = 0; i < 16; i++) {
			setNbit16(i, getNbit16(i, nextInstruction), currentInstruction);
		}
		fetchPhase = 0;
	}

	//use ALU to increment PC for every instruction
	opcode = 1;
	for(int i = 0; i < 32; i++) {
		setNbit32(i, getNbit32(i, pc), op1);
	}
	for(int i = 0; i < 32; i++) {
		setNbit32(i, 0, op2);
	}
	setNbit32(31, 1, op2);
	aluCalculate();
	for(int i = 0; i < 32; i++) {
		setNbit32(i, getNbit32(i, result), pc);

	}

	//test
	printf("PC: ");
	for(int i = 0; i < 32; i++) {
		printf("%d", getNbit32(i, pc));
	}
	printf("\n");

	printf("current instruction: ");
	for(int i = 0; i < 16; i++) {
		printf("%d", currentInstruction[i]);
	}
	printf("\n");
}

void decode() {
	return;
}

void execute() {
	char currentOpcode = getOpcode(currentInstruction);
	//test
	printf("opcode: %d\n", currentOpcode);
	switch (currentOpcode) {
		case 0:
			halt = true;
			break;
	}
}

void storeCPU() {
	return;
}

void loop() {
	while(!halt) {
		fetch();
		decode();
		execute();
		storeCPU();
	}
}
