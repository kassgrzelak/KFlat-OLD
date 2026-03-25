#include <stdlib.h>
#include "chunk.h"
#include "memory.h"

void initChunk(Chunk* chunk) {
	chunk->count = 0;
	chunk->capacity = 0;
	chunk->code = NULL;
	chunk->lineCount = 0;
	chunk->lineCapacity = 0;
	chunk->lines = NULL;
	initValueArray(&chunk->constants);
}

void freeChunk(Chunk* chunk) {
	FREE_ARRAY(uint8_t, chunk->code, chunk->capacity);
	FREE_ARRAY(int, chunk->lines, chunk->lineCapacity);
	freeValueArray(&chunk->constants);
	initChunk(chunk);
}

void writeChunk(Chunk* chunk, uint8_t byte, int line) {
	if (chunk->capacity < chunk->count + 1) {
		int oldCapacity = chunk->capacity;
		chunk->capacity = GROW_CAPACITY(oldCapacity);
		chunk->code = GROW_ARRAY(uint8_t, chunk->code, oldCapacity, chunk->capacity);
	}

	chunk->code[chunk->count] = byte;
	chunk->count++;

	// Lines RLE'd as [lineNum, occurrences, lineNum, occurrences, ...]
	if (chunk->lineCount == 0) {
		int oldLineCapacity = chunk->lineCapacity;
		chunk->lineCapacity = GROW_CAPACITY(oldLineCapacity);
		chunk->lines = GROW_ARRAY(int, chunk->lines, oldLineCapacity, chunk->lineCapacity);

		chunk->lines[0] = line;
		chunk->lines[1] = 1;
		chunk->lineCount += 2;
	}
	else if (line == chunk->lines[chunk->lineCount - 2]) {
		chunk->lines[chunk->lineCount - 1] += 1;
	}
	else {
		if (chunk->lineCapacity < chunk->lineCount + 2) {
			int oldLineCapacity = chunk->lineCapacity;
			chunk->lineCapacity = GROW_CAPACITY(oldLineCapacity);
			chunk->lines = GROW_ARRAY(int, chunk->lines, oldLineCapacity, chunk->lineCapacity);
		}

		chunk->lines[chunk->lineCount] = line;
		chunk->lines[chunk->lineCount + 1] = 1;
		chunk->lineCount += 2;
	}
}

int getLine(Chunk* chunk, int index) {
	for (int lineIndex = 1; lineIndex < chunk->lineCount; lineIndex += 2) {
		index -= chunk->lines[lineIndex];
		if (index < 0) return chunk->lines[lineIndex - 1];
	}

	return 0;
}

int addConstant(Chunk* chunk, Value value) {
	writeValueArray(&chunk->constants, value);
	return chunk->constants.count - 1;
}