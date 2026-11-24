#include "word16.h"
#include "bit.h"
#include <stdlib.h>
#include <stdio.h>

//Allocate 16 bits b/c a word16 contains 16 bits
word16 create16() {
	word16 newWord = malloc(16 * sizeof(bit));
	for(int i = 0; i < 16; i++) {
		setNbit16(i, 0, newWord);
	}
	return newWord;
}

//Checks the index to stop from accessing memory outside of a word16
void setNbit16(int index, bit value, word16 array) {
	if(index >= 0 && index < 16) {
		array[index] = value;
	}
	else {
		printf("index out of bounds");
	}
}

//Checks index to stop from accessing memory outside a word16
bit getNbit16(int index, word16 array) {
	if(index >= 0 && index < 16) {
		bit indexValue = array[index];
		return indexValue;
	}
	else {
		printf("Index out of bounds");
		return false;
	}
}

//Uses getN/setN so direct access is not used outside of those functions
bit equals16(word16 x, word16 y) {
	for(int i = 0; i < 16; i++) {
		if(!equals(getNbit16(i, x), getNbit16(i, y))) {
			return false;
		}
	}
	return true;
}

//Uses getN/setN so direct access is not used outside of those functions
void and16(word16 x, word16 y, word16 result) {
	for(int i = 0; i < 16; i++) {
		bit xValue = getNbit16(i, x);
		bit yValue= getNbit16(i, y);
		bit combinedValue = and(xValue, yValue);

		setNbit16(i, combinedValue, result);
	}
}

//Uses getN/setN so direct access is not used outside of those functions
void or16(word16 x, word16 y, word16 result) {
	for(int i = 0; i < 16; i++) {
                bit xValue = getNbit16(i, x);
                bit yValue = getNbit16(i, y);
		bit combinedValue = or(xValue, yValue);

		setNbit16(i, combinedValue, result);
	}
}

//Uses getN/setN so direct access is not used outside of those functions
void xor16(word16 x, word16 y, word16 result) {
        for(int i = 0; i < 16; i++) {
                bit xValue = getNbit16(i, x);
                bit yValue = getNbit16(i, y);
		bit combinedValue = xor(xValue, yValue);

                setNbit16(i, combinedValue, result);
	}
}

//Uses getN/setN so direct access is not used outside of those functions
void not16(word16 x, word16 result) {
	for(int i = 0; i < 16; i++) {
		bit negatedValue = not(getNbit16(i, x));

		setNbit16(i, negatedValue, result);
	}
}


//Allocates 17 chars because 16 are needed for word16 and 17th is for the null terminator
//of a C string
char *toString16(word16 x) {
	char *bitString = malloc(17 * sizeof(char));
	bitString[16] = '\0';

	//temporary pointer needed so memory allocated from toString() can be freed
	for(int i = 0; i < 16; i++) {
		char *tempBitHolder = toString(getNbit16(i, x));
		bitString[i] = tempBitHolder[0];
		free(tempBitHolder);
	}
	return bitString;
}
