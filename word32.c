#include "bit.h"
#include "word32.h"
#include <stdlib.h>
#include <stdio.h>

//Allocate 32 bits because a word32 contains 32 bits
word32 create32() {
        word32 newWord = malloc(32 * sizeof(bit));
	for(int i = 0; i < 32; i++) {
		setNbit32(i, 0, newWord);
	}
        return newWord;
}

//Checks the index to stop from accessing memory outside of a word32
void setNbit32(int index, bit value, word32 array) {
        if(index >= 0 && index < 32) {
                array[index] = value;
        }
        else {
                printf("index out of bounds");
        }
}

//Uses getN/setN so direct access is not used outside of those functions
bit getNbit32(int index, word32 array) {
	if(index >= 0 && index < 32) {
        	bit indexValue = array[index];
        	return indexValue;
	}
	else {
		printf("index out of bounds");
		return false;
	}
}

//Uses getN/setN so direct access is not used outside of those functions
bit equals32(word32 x, word32 y) {
        for(int i = 0; i < 32; i++) {
                if(!equals(getNbit32(i, x), getNbit32(i, y))) {
                        return false;
                }
        }
        return true;
}

//Uses getN/setN so direct access is not used outside of those functions
void and32(word32 x, word32 y, word32 result) {
        for(int i = 0; i < 32; i++) {
                bit xValue = getNbit32(i, x);
                bit yValue = getNbit32(i, y);
		bit combinedValue = and(xValue, yValue);

                setNbit32(i, combinedValue, result);
	}
}

//Uses getN/setN so direct access is not used outside of those functions
void or32(word32 x, word32 y, word32 result) {
         for(int i = 0; i < 32; i++) {
                bit xValue = getNbit32(i, x);
                bit yValue = getNbit32(i, y);
                bit combinedValue = or(xValue, yValue);

                setNbit32(i, combinedValue, result);
        }
}

//Uses getN/setN so direct access is not used outside of those functions
void xor32(word32 x, word32 y, word32 result) {
	 for(int i = 0; i < 32; i++) {
                bit xValue = getNbit32(i, x);
                bit yValue = getNbit32(i, y);
                bit combinedValue = xor(xValue, yValue);

                setNbit32(i, combinedValue, result);
        }
}

//Uses getN/setN so direct access is not used outside of those functions
void not32(word32 x, word32 result) {
        for(int i = 0; i < 32; i++) {
		bit negatedValue = not(getNbit32(i, x));
                setNbit32(i, negatedValue, result);
        }
}

//Allocates 33 chars because 32 are needed for word16 and 33rd is for the null terminator
//of a C string
char *toString32(word32 x) {
        char *bitString = malloc(33 * sizeof(char));
	bitString[32] = '\0';

	//temporary pointer needed so memory allocated in toString() can be freed
        for(int i = 0; i < 32; i++) {
		char *tempBitHolder = toString(getNbit32(i, x));
                bitString[i] = tempBitHolder[0];
		free(tempBitHolder);
        }
	return bitString;
}

//Uses getN/setN so direct access is not used outside of those functions
//indices 0-15 of word32 are mapped to a word16, instead of allocating word32 to only use half
void getBottomHalf(word32 x, word16 y) {
	for(int i = 0; i < 16; i++) {
		bit xValue = getNbit32(i, x);

		setNbit16(i, xValue, y);
	}
}

//Uses getN/setN so direct access is not used outside of those functions
//indices 0-15 of word32 are mapped to a word16, instead of allocating word32 to only use half
void getTopHalf(word32 x, word16 y) {
	for(int i = 16; i < 32; i++) {
		bit xValue = getNbit32(i, x);

		//use i - 16 for index because we are mapping to a word16 containing indices 0-15
		setNbit16(i - 16, xValue, y);
	}
}
