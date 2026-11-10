#include "bit.h"
#include <stdlib.h>

//Returns an AND operation on two bits
bit and(bit x, bit y) {
	if(x == true) {
		if(y == true) {
			return true;
		}
		else {
			return false;
		}
	}
	else {
		return false;
	}
}

//Returns an OR operation on two bits
bit or(bit x, bit y) {
	if(x == true) {
		return true;
	}
	else {
		switch(y) {
			case true:
				return true;
			case false:
				return false;
		}
	}
}

//Returns an XOR operation on two bits
bit xor(bit x, bit y) {
	if(x == true) {
		switch(y) {
			case true:
				return false;
			case false:
				return true;
		}
	}
	else {
		switch(y) {
			case true:
				return true;
			case false:
				return false;
		}
	}
}

//Returns the NEGATION of a bit
bit not(bit x) {
	switch(x) {
		case true:
			return false;
		case false:
			return true;
	}
}

//Returns true if two bits are equal
bit equals(bit x, bit y) {
	if(x == true) {
		switch(y) {
			case true:
				return true;
			case false:
				return false;
		}
	}
	else {
		switch(y) {
			case true:
				return false;
			case false:
				return true;
		}
	}
}

//converts bit from true or false to '1' or '0' respectively
char *toString(bit x) {
	char *bitString = malloc(2 * sizeof(char));
	bitString[1] = '\0';

	if(x == true) {
		bitString[0] = '1';
	}
	else {
		bitString[0] = '0';
	}
	return bitString;
}

