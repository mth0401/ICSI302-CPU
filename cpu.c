#include "bit.h"
#include "word16.h"
#include "word32.h"
#include "alu.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>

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
word32 registers[32];
word32 stack[50];
int stackTop;
word32 sourceData;
bit lessThanBit;
bit equalsBit;

void initCPU(char * path) {
	initALU();
	initMemory();
	loadFile(path);
	halt = false;
	pc = create32();
	currentInstruction = create16();
	nextInstruction = create16();
	for(int i = 0; i < 32; i++) {
		registers[i] = create32();
	}
	for(int i = 0; i < 50; i++) {
		stack[i] = create32();
	}
	sourceData = create32();
	stackTop = -1;
	lessThanBit = 0;
	equalsBit = 0;
}

//used to print opcode in main
char getOpcode(word16 instruction) {
	char currentOpcode = 0;
	for(int i = 0; i < 5; i++) {
		currentOpcode = currentOpcode * 2 + getNbit16(i, instruction);
	}
	return currentOpcode;
}

//used to make immediate value compatible with ALU, Registers
word32 extend5BitImmediate() {
	word32 signExtend = create32();
	if(getNbit16(6, currentInstruction)) { //negative
		for(int i = 0; i < 27; i++) {
			setNbit32(i, 1, signExtend);
		}
		for(int i = 27; i < 32; i++) {
			setNbit32(i, getNbit16(i - 21, currentInstruction), signExtend);
		}
	}
	else { //positive
		for(int i = 31; i > 26; i--) {
			setNbit32(i, getNbit16(i - 21, currentInstruction), signExtend);
		}
	}
	return signExtend;
}

//used to make immediate value compatible with ALU, Registers
word32 extend11BitImmediate() {
	word32 signExtend = create32();
	if(getNbit16(5, currentInstruction)) { //negative
		for(int i = 0; i < 21; i++) {
			setNbit32(i, 1, signExtend);
		}
		for(int i = 21; i < 32; i++) {
			setNbit32(i, getNbit16(i - 16, currentInstruction), signExtend);
		}
	}
	else { //positive
		for(int i = 31; i > 20; i--) {
			setNbit32(i, getNbit16(i - 16, currentInstruction), signExtend);
		}
	}
	return signExtend;
}

//used to check if branch should be taken
bool shouldBranch() {
	switch(opcode) {
		case 12: // ble //
			return or(lessThanBit, equalsBit);
		case 13:// blt //
			return lessThanBit;
		case 14: // bge //
			return or(not(lessThanBit), equalsBit);
		case 15: // bgt //
			return and(not(lessThanBit), not(equalsBit));
		case 16: // beq //
			return equalsBit;
		case 17: // bne //
			return not(equalsBit);
		default:
			return false;
	}
}

//used to access registers
int getSourceRegisterNumber() {
	char registerNumber[6];
	for(int i = 6; i < 11; i++) {
		registerNumber[i - 6] = getNbit16(i, currentInstruction) + '0';
	}
	registerNumber[5] = '\0';
	return strtol(registerNumber, NULL, 2);
}

//used to access registers
int getDestinationRegisterNumber() {
        char registerNumber[6];
        for(int i = 11; i < 16; i++) {
                registerNumber[i - 11] = getNbit16(i, currentInstruction) + '0';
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
		/* a branch/call/return can land on the second instruction in a word so run the top half
		* leave fetchPhase = 0 so the next fetch loads a new word */
		if(getNbit32(31, pc)) {
			for(int i = 0; i < 16; i++) {
				setNbit16(i, getNbit16(i, nextInstruction), currentInstruction);
			}
			fetchPhase = 0;
		}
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
}

void decode() {
	opcode = getOpcode(currentInstruction);
	switch(opcode) {
		case 0: /* halt */
	            	break;
	        case 1: /* add */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	            	break;
	        case 2: /* and */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	            	break;
	        case 3: /* multiply */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	            	break;
	        case 4: /* leftShift */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	            	break;
	        case 5: /* subtract */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	            	break;
	        case 6: /* or */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	            	break;
	        case 7: /* rightShift */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	            	break;
	        case 8: /* syscall */
			sourceData = extend11BitImmediate();
	            	break;
	        case 9: /* call */
			sourceData = extend11BitImmediate();
	            	break;
	        case 10: /* return */
	            	break;
	        case 11: /* compare */
			lessThanBit = 0;
			equalsBit = 0;

			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	            	break;
	        case 12: /* branch if less or equal */
			sourceData = extend11BitImmediate();
	            	break;
	        case 13: /* branch if less than */
			sourceData = extend11BitImmediate();
			break;
	        case 14: /* branch if greater or equal */
			sourceData = extend11BitImmediate();
	            	break;
	        case 15: /* branch if greater than */
			sourceData = extend11BitImmediate();
	            	break;
	        case 16: /* branch if equal */
			sourceData = extend11BitImmediate();
	            	break;
	        case 17: /* branch if NOT equal */
			sourceData = extend11BitImmediate();
	            	break;
	        case 18: /* load */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	            	break;
	        case 19: /* store */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
			}
	        	break;
	        case 20: /* copy */
			if(getNbit16(5, currentInstruction)) { //immediate
				sourceData = extend5BitImmediate();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, registers[getSourceRegisterNumber()]), sourceData);
				}
			}
	        	break;
	}
}


void execute() {
	switch(opcode) {
	        case 0: /* halt */
			halt = true;
	            	break;
	        case 1: /* add */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), op1);
				setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]) , op2);
			}
			aluCalculate();
	            	break;
	        case 2: /* and */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), op1);
				setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]) , op2);
			}
			aluCalculate();
	            	break;
	        case 3: /* multiply */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), op1);
				setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]) , op2);
			}
			aluCalculate();
	            	break;
	        case 4: /* leftShift */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), op1);
				setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]) , op2);
			}
			aluCalculate();
	            	break;
	        case 5: /* subtract */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), op1);
				setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]) , op2);
			}
			aluCalculate();
	            	break;
	        case 6: /* or */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), op1);
				setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]) , op2);
			}
			aluCalculate();
	            	break;
	        case 7: /* rightShift */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), op1);
				setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]) , op2);
			}
			aluCalculate();
	            	break;
	        case 8: /* syscall */
			int registerNumber = strtol(toString32(sourceData), NULL, 2);
                        if(registerNumber < 32) {
				int registerValue = strtol(toString32(registers[registerNumber]), NULL, 2);
                                printf("Value in register %d: %d\n", registerNumber, registerValue);
                        }
			else { // syscall 32
				for(int i = 0; i < 32; i++) {
					setNbit32(i, 0, address);
					setNbit32(i, 0, op1);
				}
				setNbit32(31, 1, op1);

				//memory is 1024 word32's, we need to visit all of them
				for(int i = 0; i < 1024; i++) {
					load();
					for(int j = 0; j < 32; j++) {
						printf("%d", getNbit32(j, data));
					}
					printf("\n");
					for(int j = 0; j < 32; j++) {
						setNbit32(j, getNbit32(j, address), op2);
					}
					opcode = 1;
					aluCalculate();
					opcode = getOpcode(currentInstruction);
					for(int j = 0; j < 32; j++) {
						setNbit32(j, getNbit32(j, result), address);
					}
				}
			}
	            	break;
	        case 9: /* call */
			if(stackTop == 49) {
				printf("Stack is full!\n");
				halt = 1;
				break;
			}
			//pc gets +1 in fetch, so call's own address is pc -1
			for(int i = 0; i < 32; i++) {
				setNbit32(i, 0, op1);
				setNbit32(i, getNbit32(i, pc), op2);
			}
			setNbit32(31, 1, op1);
			opcode = 5;
			aluCalculate();
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), address);
			}
			for(int i = 0; i < 32; i++) {
				setNbit32(i, 0, op1);
				setNbit32(i, getNbit32(i, address), op2);
			}
			setNbit32(31, 1, op1);
			opcode = 1;
			aluCalculate();
			stackTop++;
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), stack[stackTop]);
			}
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), op1);
				setNbit32(i, getNbit32(i, pc), op2);
			}
			aluCalculate();
			opcode = getOpcode(currentInstruction); //restore instruction opcode
	            	break;
	        case 10: /* return */
	            	break;
	        case 11: /* compare */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), op1);
				setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]), op2);
			}
			opcode = 5;
			aluCalculate();
			opcode = getOpcode(currentInstruction);
	            	break;
		/* BRANCHING
		* set fetchPhase to 0 so we dont have to move nextInstruction to currentInstruction
		* then add the immediate to pc and set opcode back to currentInstruction opcode to continue loop correctly
		*/
	        case 12: /* branch if less or equal */
			if(shouldBranch()) {
				fetchPhase = 0;
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, sourceData), op1);
					setNbit32(i, getNbit32(i, pc), op2);
				}
				opcode = 1;
				aluCalculate();
				opcode = getOpcode(currentInstruction);
			}
	            	break;
	        case 13: /* branch if less than */
			if(shouldBranch()) {
				fetchPhase = 0;
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, sourceData), op1);
					setNbit32(i, getNbit32(i, pc), op2);
				}
				opcode = 1;
				aluCalculate();
				opcode = getOpcode(currentInstruction);
			}
	            	break;
	        case 14: /* branch if greater or equal */
			if(shouldBranch()) {
				fetchPhase = 0;
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, sourceData), op1);
					setNbit32(i, getNbit32(i, pc), op2);
				}
				opcode = 1;
				aluCalculate();
				opcode = getOpcode(currentInstruction);
			}
	            	break;
	        case 15: /* branch if greater than */
			if(shouldBranch()) {
				fetchPhase = 0;
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, sourceData), op1);
					setNbit32(i, getNbit32(i, pc), op2);
				}
				opcode = 1;
				aluCalculate();
				opcode = getOpcode(currentInstruction);
			}
	            	break;
	        case 16: /* branch if equal */
			if(shouldBranch()) {
				fetchPhase = 0;
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, sourceData), op1);
					setNbit32(i, getNbit32(i, pc), op2);
				}
				opcode = 1;
				aluCalculate();
				opcode = getOpcode(currentInstruction);
			}
	            	break;
	        case 17: /* branch if NOT equal */
			if(shouldBranch()) {
				fetchPhase = 0;
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, sourceData), op1);
					setNbit32(i, getNbit32(i, pc), op2);
				}
				opcode = 1;
				aluCalculate();
				opcode = getOpcode(currentInstruction);
			}
	            	break;
	        case 18: /* load */
			if(getNbit16(5, currentInstruction)) { //immediate
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, sourceData), op1);
					setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]), op2);
				}
				aluCalculate();
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, result), address);
				}
				load();
			}
			else { //2R
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, sourceData), address);
				}
				load();
			}
	            	break;
	        case 19: /* store */
			for(int i = 0; i < 32; i ++) {
				setNbit32(i, getNbit32(i, sourceData), data);
				setNbit32(i, getNbit32(i, registers[getDestinationRegisterNumber()]), address);
			}
			store();
	            	break;
	        case 20: /* copy */
	            	break;
	}
}

void storeCPU() {
	switch(opcode) {
		case 0: /* halt */
			break;
	        case 1: /* add */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), registers[getDestinationRegisterNumber()]);
			}
	            	break;
	        case 2: /* and */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), registers[getDestinationRegisterNumber()]);
			}
	            	break;
	        case 3: /* multiply */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), registers[getDestinationRegisterNumber()]);
			}
	            	break;
	        case 4: /* leftShift */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), registers[getDestinationRegisterNumber()]);
			}
	            	break;
	        case 5: /* subtract */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), registers[getDestinationRegisterNumber()]);
			}
	            	break;
	        case 6: /* or */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), registers[getDestinationRegisterNumber()]);
			}
	            	break;
	        case 7: /* rightShift */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), registers[getDestinationRegisterNumber()]);
			}
	            	break;
	        case 8: /* syscall */
	            	break;
	        case 9: /* call */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, result), pc);
			}
			fetchPhase = 0; //the next fetch has to load the targets word, not the old top half
	            	break;
	        case 10: /* return */
			if(stackTop == -1) {
				printf("Stack is empty!\n");
				halt = 1;
				break;
			}
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, stack[stackTop]), pc);
				setNbit32(i, 0, stack[stackTop]);
			}
			stackTop--;
			fetchPhase = 0;
	            	break;
	        case 11: /* compare */
			//initialize a word32 which sets all entries to 0 in that array, so we can compare the result of A-B = 0
			word32 zeroWord = create32();
			if(getNbit32(0, result)) {
				lessThanBit = 1;
			}
			else if(equals32(result, zeroWord)) {
				equalsBit = 1;
			}
			free(zeroWord);
	            	break;
	        case 12: /* branch if less or equal */
			if(shouldBranch()) {
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, result), pc);
				}
			}
	           	 break;
	        case 13: /* branch if less than */
			if(shouldBranch()) {
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, result), pc);
				}
			}
	            	break;
	        case 14: /* branch if greater or equal */
			if(shouldBranch()) {
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, result), pc);
				}
			}
	            	break;
	        case 15: /* branch if greater than */
			if(shouldBranch()) {
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, result), pc);
				}
			}
	            	break;
	        case 16: /* branch if equal */
			if(shouldBranch()) {
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, result), pc);
				}
			}
	            	break;
	        case 17: /* branch if NOT equal */
			if(shouldBranch()) {
				for(int i = 0; i < 32; i++) {
					setNbit32(i, getNbit32(i, result), pc);
				}
			}
	            	break;
	        case 18: /* load */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, data), registers[getDestinationRegisterNumber()]);
			}
	            	break;
	        case 19: /* store */
	            	break;
	        case 20: /* copy */
			for(int i = 0; i < 32; i++) {
				setNbit32(i, getNbit32(i, sourceData), registers[getDestinationRegisterNumber()]);
			}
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
