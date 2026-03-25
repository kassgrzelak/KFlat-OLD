#pragma once

#include "common.h"
#include "value.h"

typedef enum {
	OP_CONSTANT,
	OP_CONSTANT_24,
	OP_TRUE,
	OP_FALSE,
	OP_INF,
	OP_ZILCH,
	OP_POP,
	OP_SET_GLOBAL,
	OP_SET_GLOBAL_24,
	OP_GET_GLOBAL,
	OP_GET_GLOBAL_24,
	OP_DEFINE_GLOBAL,
	OP_DEFINE_GLOBAL_24,
	OP_EQUAL,
	OP_NOT_EQUAL,
	OP_GREATER,
	OP_GREATER_EQUAL,
	OP_LESSER,
	OP_LESSER_EQUAL,
	OP_ADD,
	OP_SUBTRACT,
	OP_MULTIPLY,
	OP_DIVIDE,
	OP_EXP,
	OP_NOT,
	OP_NEGATE,
	OP_PRINT,
	OP_RETURN,
} OpCode;

typedef struct {
	int count;
	int capacity;
	uint8_t* code;
	int lineCount;
	int lineCapacity;
	int* lines;
	ValueArray constants;
} Chunk;

void initChunk(Chunk* chunk);
void freeChunk(Chunk* chunk);
void writeChunk(Chunk* chunk, uint8_t byte, int line);
int getLine(Chunk* chunk, int index);
int addConstant(Chunk* chunk, Value value);