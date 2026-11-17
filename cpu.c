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
word32 sourceData;

void initCPU(char * path) {
	initALU();
	initMemory();
	loadFile(path);
	halt = false;
	pc = create32();
	currentInstruction = create16();
	nextInstruction = create16();
	sourceData = create32();
}

//used to print opcode in main
char getOpcode(word16 instruction) {
	char currentOpcode = 0;
	for(int i = 0; i < 5; i++) {
		currentOpcode = currentOpcode * 2 + getNbit16(i, instruction);
	}
	return currentOpcode;
}

word32 extend5BitImmediate() {
	word32 signExtend = create32();
	if(getNbit16(0, currentInstruction) { //negative
		for(int i = 0; i < 27; i++) {
			setNbit32(i, 1, signExtend);
		}
		for(int i = 27; i < 32; i++) {
			setNbit32(i, getNbit32(i, currentInstruction), signExtend);
		}
	}
	else { //positive
		for(int i = 31; i > 26; i--) {
			setNbit32(i, getNbit32(i, currentInstruction), signExtend);
		}
	}
	return signExtend;
}

int getSourceRegisterNumber() {
	char registerNumber[6];
	for(int i = 6; i < 11; i++) {
		registerNumber[i - 6] = getNbit32(i, currentInstruction) + '0';
	}
	registerNumber[5] = '\0';
	return strtol(registerNumber, NULL, 2);
}

int getDestinationRegisterNumber() {
        char registerNumber[6];
        for(int i = 11; i < 16; i++) {
                registerNumber[i - 11] = getNbit32(i, currentInstruction) + '0';
        }
        registerNumber[5] = '\0';
        return strtol(registerNumber, NULL, 2);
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
	switch(opcode) {
		case 0: /* halt */
	            	break;
	        case 1: /* add */
	            	break;
	        case 2: /* and */
	            	break;
	        case 3: /* multiply */
	            	break;
	        case 4: /* leftShift */
	            	break;
	        case 5: /* subtract */
	            	break;
	        case 6: /* or */
	            	break;
	        case 7: /* rightShift */
	            	break;
	        case 8: /* syscall */
	            	break;
	        case 9: /* call */
	            	break;
	        case 10: /* return */
	            	break;
	        case 11: /* compare */
	            	break;
	        case 12: /* branch if less or equal */
	            	break;
	        case 13: /* branch if less than */
			break;
	        case 14: /* branch if greater or equal */
	            	break;
	        case 15: /* branch if greater than */
	            	break;
	        case 16: /* branch if equal */
	            	break;
	        case 17: /* branch if NOT equal */
	            	break;
	        case 18: /* load */
	            	break;
	        case 19: /* store */
	        	break;
	        case 20: /* copy */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R

			}
	        	break;
	}
}


void execute() {
	switch(opcode) {
	        case 0: /* halt */
	            	break;
	        case 1: /* add */
	            	break;
	        case 2: /* and */
	            	break;
	        case 3: /* multiply */
	            	break;
	        case 4: /* leftShift */
	            	break;
	        case 5: /* subtract */
	            	break;
	        case 6: /* or */
	            	break;
	        case 7: /* rightShift */
	            	break;
	        case 8: /* syscall */
	            	break;
	        case 9: /* call */
	            	break;
	        case 10: /* return */
	            	break;
	        case 11: /* compare */
	            	break;
	        case 12: /* branch if less or equal */
	            	break;
	        case 13: /* branch if less than */
	            	break;
	        case 14: /* branch if greater or equal */
	            	break;
	        case 15: /* branch if greater than */
	            	break;
	        case 16: /* branch if equal */
	            	break;
	        case 17: /* branch if NOT equal */
	            	break;
	        case 18: /* load */
	            	break;
	        case 19: /* store */
	            	break;
	        case 20: /* copy */
	            	break;
	}

/*
	char currentOpcode = getOpcode(currentInstruction);
	//test
	printf("opcode: %d\n", currentOpcode);
	switch (currentOpcode) {
		case 0:
			halt = true;
			break;
	}
*/
}

void storeCPU() {
	switch(opcode) {
		case 0: /* halt */
	            break;
	        case 1: /* add */
	            break;
	        case 2: /* and */
	            break;
	        case 3: /* multiply */
	            break;
	        case 4: /* leftShift */
	            break;
	        case 5: /* subtract */
	            break;
	        case 6: /* or */
	            break;
	        case 7: /* rightShift */
	            break;
	        case 8: /* syscall */
	            break;
	        case 9: /* call */
	            break;
	        case 10: /* return */
	            break;
	        case 11: /* compare */
	            break;
	        case 12: /* branch if less or equal */
	            break;
	        case 13: /* branch if less than */
	            break;
	        case 14: /* branch if greater or equal */
	            break;
	        case 15: /* branch if greater than */
	            break;
	        case 16: /* branch if equal */
	            break;
	        case 17: /* branch if NOT equal */
	            break;
	        case 18: /* load */
	            break;
	        case 19: /* store */
	            break;
	        case 20: /* copy */
	            break;
	}
}

void loop() {
	while(!halt) {
		fetch();
		decode();
		execute();
		storeCPU();
	}
}
