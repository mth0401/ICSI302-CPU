#include <stdlib.h>
#include <stdio.h>
#include "word32.h"
#include "alu.h"

int opcode;
word32 op1;
word32 op2;
word32 result;

void initALU() {
	op1 = create32();
	op2 = create32();
	result = create32();
}

//start at index 31 because adding goes right to left, and carry must go right to left as well
//adding is a three-way XOR between 2 operands and a carry, which is the same as (op1 XOR op2) XOR carry
void addOperands(word32 op1, word32 op2, word32 result) {
	bit carryIn = 0;
	for(int i = 31; i >= 0; i--) {
		bit op1Value = getNbit32(i, op1);
		bit op2Value = getNbit32(i, op2);
		bit opXOR = xor(op1Value, op2Value);
		setNbit32(i, xor(carryIn, opXOR), result);
		bit carryOut = or(and(op1Value, op2Value), and(opXOR, carryIn));
		carryIn = carryOut;
	}

}

void andOperands(word32 op1, word32 op2, word32 result) {
	and32(op1, op2, result);
}

//found strtol through the description of "man atoi". It is used to convert the word32 (binary) to an integer, to know how many positions to shift
void leftShiftOperands(word32 op1, word32 op2, word32 result) {
	int shiftAmount = strtol(toString32(op1), NULL, 2);
	if(shiftAmount < 0) {
		printf("leftShift amount cannot be negative\n");
		return;
	}
	if(shiftAmount >= 32) {
		for(int i = 0; i > 32; i++) {
			setNbit32(i, 0, result);
		}
	}
	for(int i = 0; i < (32 - shiftAmount); i++) {
		setNbit32(i, getNbit32(i + shiftAmount, op2), result);
	}
	//new bits from the shift must be set to zero
	for(int i = (32 - shiftAmount); i < 32; i++) {
		setNbit32(i, 0, result);
	}
}

//multiplication is implemented with repeated shifting and adding, the product of each operation is stored in word32 product
//first then transfered to result, so result doesn't have values from a previous operation
void multiplyOperands(word32 op1, word32 op2, word32 result) {
	for(int i = 31; i >= 0; i--) {
		switch (getNbit32(i, op1)) {
			case 0:
				break;
			case 1:
				word32 incrementToBits = create32();
				//bit 31 is LSB so, as bit index decreases, shift amount increases
				int number = 31 - i;
				for(int j = 31; j >= 0; j--) {
                        		bit bitValue = number % 2;
                        		number = number / 2;
                        		setNbit32(j, bitValue, incrementToBits);
                		}

				//multiplicand shifted according to position in multiplier
				word32 shiftedMultiplicand = create32();
				leftShiftOperands(incrementToBits, op2, shiftedMultiplicand);
				addOperands(result, shiftedMultiplicand, result);
				free(incrementToBits);
				free(shiftedMultiplicand);
				break;
		}
	}
}

//Subtraction in implemented using Two's Compliment and addition, a - b = a + not(b) + 1
void subtractOperands(word32 op1, word32 op2, word32 result) {
	for(int i = 0; i < 32; i++) {
		setNbit32(i, not(getNbit32(i, op1)), op1);
	}

	//use the carry to add 1
	int carry = 1;
	for(int i = 31; i >= 0; i--) {
		bit currentValue = getNbit32(i, op1);
                if(carry == 1) {
                	if(currentValue == 1) {
                        	setNbit32(i, 0, op1);
                        }
                        else {
                        	setNbit32(i, 1, op1);
                                carry = 0;
                        }
		}
	}
	addOperands(op1, op2, result);
}

void orOperands(word32 op1, word32 op2, word32 result) {
	or32(op1, op2, result);
}

//found strtol through the description of "man atoi". It is used in this implementation to convert the word32 (binary) to an integer
//to know how many positions to shift
void rightShiftOperands(word32 op1, word32 op2, word32 result) {
	int shiftAmount = strtol(toString32(op1), NULL, 2);
        if(shiftAmount < 0) {
                printf("rightShift amount cannot be negative\n");
		return;
        }
	if(shiftAmount >= 32) {
		for(int i = 0; i > 32; i++) {
			setNbit32(i, 0, result);
		}
	}
        for(int i = 31; i >= (0 + shiftAmount); i--) {
                setNbit32(i, getNbit32(i - shiftAmount, op2), result);
        }
	//new bits on the left must be set to zero
	for(int i = (0 + shiftAmount - 1); i >= 0; i--) {
		setNbit32(i, getNbit32(0, op2), result);
	}
}

void aluCalculate() {
	//clear result indices
	for(int i = 0; i < 32; i++) {
		setNbit32(i, 0, result);
	}

	switch (opcode) {
		case 1:
			//add
			addOperands(op1, op2, result);
			break;
		case 2:
			//and
			andOperands(op1, op2, result);
			break;
		case 3:
			//multipy
			multiplyOperands(op1, op2, result);
			break;
		case 4:
			//leftShift
			leftShiftOperands(op1, op2, result);
			break;
		case 5:
			//subtract
			subtractOperands(op1, op2, result);
			break;
		case 6:
			//or
			orOperands(op1, op2, result);
			break;
		case 7:
			//rightShift
			rightShiftOperands(op1, op2, result);
			break;
		case 9:
			//call
			addOperands(op1, op2, result);
			break;
		case 11:
			//compare
			subtractOperands(op1, op2, result);
			break;
		case 12:
			//ble
			addOperands(op1, op2, result);
			break;
		case 13:
			//blt
			addOperands(op1, op2, result);
			break;
		case 14:
			//bge
			addOperands(op1, op2, result);
			break;
		case 15:
			//bgt
			addOperands(op1, op2, result);
			break;
		case 16:
			//beq
			addOperands(op1, op2, result);
			break;
		case 17:
			//bne
			addOperands(op1, op2, result);
			break;
		case 18:
			//load
			addOperands(op1, op2, result);
			break;
		default:
			break;
	}
}

static void convertToBits(int number, word32 *operand) {
	int mask = 1;
	for(int i = 0; i < 32; i++) {
		setNbit32(31 - i, number & mask, *operand);
		mask = mask << 1;
	}
}

static int convertResultToInt() {
	int number = strtol(toString32(result), NULL, 2);
	return number;
}

/*
int main(int argc, char **argv) {
	printf("Testing in progress...\n");
	initALU();
        opcode = 1; // for add
        for (int x = -1000; x<1000; x++) {
                for (int y = -1000; y<1000; y++) {
                        convertToBits(x,&op1); // this is just one way to do this
                        convertToBits(y,&op2);
                        aluCalculate();
                        int res = convertResultToInt();
                        if (res != x + y) {
                                printf("error\n");// something is broken! Print, exit
                                return 1;
                        }
                }
        }

        opcode = 2; // for and
        for (int x = -1000; x<1000; x++) {
                for (int y = -1000; y<1000; y++) {
                        convertToBits(x,&op1); // this is just one way to do this
                        convertToBits(y,&op2);
                        aluCalculate();
                        int res = convertResultToInt();
                        if (res != (x & y)) {
                                printf("error\n");// something is broken! Print, exit
                                return 1;
                        }
                }
        }

        opcode = 3; // for multiply
        for (int x = -1000; x<1000; x++) {
                for (int y = -1000; y<1000; y++) {
                        convertToBits(x,&op1); // this is just one way to do this
                        convertToBits(y,&op2);
                        aluCalculate();
                        int res = convertResultToInt();
                        if (res != x * y) {
                                printf("error\n");// something is broken! Print, exit
                                return 1;
                        }
                }
        }

	opcode = 4; // for leftShift
	for (int x = 0; x<32; x++) {
		for (int y = 0; y<1000; y++) {
			convertToBits(x,&op1); // this is just one way to do this
			convertToBits(y,&op2);
			aluCalculate();
			int res = convertResultToInt();
			if (res != (y << x)) {
				printf("error\n");// something is broken! Print, exit
				return 1;
			}
		}
	}

        opcode = 5; // for subtract
        for (int x = -1000; x<1000; x++) {
                for (int y = -1000; y<1000; y++) {
                        convertToBits(x,&op1); // this is just one way to do this
                        convertToBits(y,&op2);
                        aluCalculate();
                        int res = convertResultToInt();
                        if (res != y - x) {
                                printf("error\n");// something is broken! Print, exit
                                return 1;
                        }
                }
        }

        opcode = 6; // for or
        for (int x = -1000; x<1000; x++) {
                for (int y = -1000; y<1000; y++) {
                        convertToBits(x,&op1); // this is just one way to do this
                        convertToBits(y,&op2);
                        aluCalculate();
                        int res = convertResultToInt();
                        if (res != (x | y)) {
                                printf("error\n");// something is broken! Print, exit
                                return 1;
                        }
                }
        }

        opcode = 7; // for rightShift
        for (int x = 0; x<32; x++) {
                for (int y = 0; y<1000; y++) {
                        convertToBits(x,&op1); // this is just one way to do this
                        convertToBits(y,&op2);
                        aluCalculate();
                        int res = convertResultToInt();
                        if (res != (y >> x)) {
                                printf("error: %d\n", (y >> x));// something is broken! Print, exit
                                return 1;
                        }
                }
        }
	printf("Testing completed :)\n");
	return 0;
}
*/
