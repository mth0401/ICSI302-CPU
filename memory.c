#include "bit.h"
#include "word16.h"
#include "word32.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bit *newMemory;
word32 address;
word32 data;

//1024 word32 = 32768 bits. Used array of bitsd instead of word32 for easier access to indices.
void initMemory() {
	newMemory = malloc(32768 * sizeof(bit));
	for(int i = 0; i < 32768; i++) {
		newMemory[i] = 0;
	}
	data = create32();
	address = create32();
}

//address must be >=0 and <1023. If a bit before the 22nd bit is a 1, then that means the number is negative, or greater than 1023.
static bit addressIsValid() {
	for(int i = 0; i < 22; i++) {
		if(getNbit32(i, address)) {
			return false;
		}
	}
	return true;
}

//used for testing in main()
static void dataToBits(int number, word32 *data) {
	int mask = 1;
        for(int i = 0; i < 32; i++) {
                setNbit32(31 - i, number & mask, *data);
                mask = mask << 1;
        }
}

//used for testing in main(), used for indexing in loadFile()
static void addressToBits(int number, word32 *address) {
        int mask = 1;
        for(int i = 0; i < 32; i++) {
                setNbit32(31 - i, number & mask, *address);
                mask = mask << 1;
        }
}

//used for testing in main()
static int dataToInt(word32 *data) {
	return strtol(toString32(*data), NULL, 2);
}

void load() {
	if(!addressIsValid()) {
		printf("Address must be in the range [0, 1023]\n");
		return;
	}
	//address is the index in memory. want to put indices of memory into data
	int memoryIndex = strtol(toString32(address), NULL, 2) * 32;
	for(int i = 0; i < 32; i++) {
		setNbit32(i, newMemory[memoryIndex], data);
		memoryIndex++;
	}
}

void store() {
	if(!addressIsValid()) {
                printf("Address must be in the range [0, 1023]\n");
		return;
        }

	//address is the index in memory. Want to put values of data into memory
	int bitIndex = 0;
	int addressAsInt = strtol(toString32(address), NULL, 2);
	for(int i = addressAsInt * 32; i < (addressAsInt * 32) + 32; i++) {
		newMemory[i] = getNbit32(bitIndex, data);
		bitIndex++;
	}

}

void loadFile(char *path) {
	FILE *inFile = fopen(path, "r");
        if(inFile == NULL) {
                perror("Cannot open input file");
                return;
        }

	char line[1000];
	int count = 0;
	int memoryAddress = 0;
	while(fgets(line, 1000, inFile) != NULL) {
		//each line has a \n at the end, so ignore it with strtok()
		char *eachLine = strtok(line, "\n");
		if(eachLine != NULL) {
			//set first half of data if on a even numbered line
			if(count % 2 == 0) {
				for(int i = 0; i < 16; i++) {
					setNbit32(i, eachLine[i] - '0', data);
				}
			}
			//set second half of data if on odd numbered line
			else {
				for(int i = 16; i < 32; i++) {
					setNbit32(i, eachLine[i - 16] - '0', data);
				}
				addressToBits(memoryAddress, &address);
				store();
				memoryAddress++;
			}
			count++;
		}
	}
	if(count == 0) {
		printf("Empty File!\n");
		fclose(inFile);
		return;
	}
	//once file is fully read and there were an odd number of lines, set the second half of last 16 bits as 0
	else if(count % 2 == 1) {
		for(int i = 16; i < 32; i++) {
			setNbit32(i, 0, data);
		}
		addressToBits(memoryAddress, &address);
		store();
	}
	fclose(inFile);

	//reset values of address
	for(int i = 0; i < 32; i++) {
		setNbit32(i, 0, address);
	}
}
static void testLoadFile(char *fileName) {
	loadFile(fileName);
	FILE *inFile = fopen(fileName, "r");
        if(inFile == NULL) {
                perror("Cannot open input file");
                return;
        }

        char line[1000];
	int count = 0;
        int memoryIndex = 0;
        while(fgets(line, 1000, inFile) != NULL) {
		char *eachLine = strtok(line, "\n");
		for(int i = 0; i < 16; i++) {
			//check if each bit is correctly placed in memory
			if(eachLine[i] - '0' != newMemory[memoryIndex]) {
				printf("error in loadFile()\n");
				fclose(inFile);
				return;
			}
			memoryIndex++;
		}
		count++;
	}
	//make sure last bits are 0 if number of instructions is odd number
	if(count % 2 == 1) {
		for(int i = memoryIndex; i < (memoryIndex + 16) ; i++) {
			if(newMemory[i] != 0) {
				printf("error in loadFile()\n");
				return;
			}
		}
	}
	fclose(inFile);
}

/*
int main(int argc, char **argv) {
	printf("Testing...\n");
	initMemory();
	//testing: store integers, then load them to make sure they are the same values
	for(int x = 0; x < 1024; x++) {
		dataToBits(x, &data);
		addressToBits(x, &address);
		store();
	}
	for(int y = 0; y < 1024; y++) {
		addressToBits(y, &address);
		load();
		int dataNumber = dataToInt(&data);
		if(dataNumber != y) {
			printf("%d != %d\n", dataNumber, y);
		}
	}

	for(int x = 0; x < 1024; x++) {
                dataToBits(x*x, &data);
                addressToBits(x, &address);
                store();
        }
        for(int y = 0; y < 1024; y++) {
                addressToBits(y, &address);
                load();
                int dataNumber = dataToInt(&data);
                if(dataNumber != y*y) {
                        printf("%d != %d\n", dataNumber, y*y);
			return 1;
                }
        }

	//testing: make sure every bit corresponds to correct bit in .out file
	free(newMemory);
	initMemory();
	testLoadFile("test.out");
	free(newMemory);
	initMemory();
	testLoadFile("test2.out");
	free(newMemory);
	initMemory();
	testLoadFile("test3.out");
	free(newMemory);

	printf("Testing complete!\n");
	return 0;
}
*/
