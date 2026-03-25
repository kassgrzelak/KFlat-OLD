#include <stdio.h>

#include "debug.h"
#include "value.h"

static void printDebugHeader() {
    printf("byte |line |instruction\n-----------------------\n");
}

void disassembleChunk(Chunk* chunk, const char* name) {
    printf("\n== %s ==\n", name);
    printDebugHeader();

    for (int offset = 0; offset < chunk->count;) {
        offset = disassembleInstruction(chunk, offset);
    }

    printf("\n");
}

static int simpleInstruction(const char* name, int offset) {
    printf("%s\n", name);
    return offset + 1;
}

static int constantInstruction(const char* name, Chunk* chunk,  int offset) {
    uint8_t constant = chunk->code[offset + 1];
    printf("%-16s %4d '", name, constant);
    printValue(chunk->constants.values[constant]);
    printf("'\n");
    return offset + 2;
}

static int constantInstruction24(const char* name, Chunk* chunk, int offset) {
    uint8_t byte1 = chunk->code[offset + 1];
    uint8_t byte2 = chunk->code[offset + 2];
    uint8_t byte3 = chunk->code[offset + 3];

    int constant = ((int)byte1 << 16) | ((int)byte2 << 8) | ((int)byte3);

    printf("%-16s %4d '", name, constant);
    printValue(chunk->constants.values[constant]);
    printf("'\n");
    return offset + 4;
}

int disassembleInstruction(Chunk* chunk, int offset) {
    printf("%04d | ", offset);
    if (offset > 0 && getLine(chunk, offset) == getLine(chunk, offset - 1)) {
        printf("   | ");
    }
    else {
        int line = getLine(chunk, offset);
        if (line == 0) printf("???? ");
        else printf("%4d ", getLine(chunk, offset));
    }

    uint8_t instruction = chunk->code[offset];
    switch (instruction) {
    case OP_CONSTANT:
        return constantInstruction("OP_CONSTANT", chunk, offset);
    case OP_CONSTANT_24:
        return constantInstruction24("OP_CONSTANT_24", chunk, offset);
    case OP_TRUE:
        return simpleInstruction("OP_TRUE", offset);
    case OP_FALSE:
        return simpleInstruction("OP_FALSE", offset);
    case OP_INF:
        return simpleInstruction("OP_INF", offset);
    case OP_ZILCH:
        return simpleInstruction("OP_ZILCH", offset);
    case OP_POP:
        return simpleInstruction("OP_POP", offset);
    case OP_SET_GLOBAL:
        return constantInstruction("OP_SET_GLOBAL", chunk, offset);
    case OP_SET_GLOBAL_24:
        return constantInstruction24("OP_SET_GLOBAL_24", chunk, offset);
    case OP_GET_GLOBAL:
        return constantInstruction("OP_GET_GLOBAL", chunk, offset);
    case OP_GET_GLOBAL_24:
        return constantInstruction24("OP_GET_GLOBAL_24", chunk, offset);
    case OP_DEFINE_GLOBAL:
        return constantInstruction("OP_DEFINE_GLOBAL", chunk, offset);
    case OP_DEFINE_GLOBAL_24:
        return constantInstruction24("OP_DEFINE_GLOBAL_24", chunk, offset);
    case OP_EQUAL:
        return simpleInstruction("OP_EQUAL", offset);
    case OP_NOT_EQUAL:
        return simpleInstruction("OP_NOT_EQUAL", offset);
    case OP_GREATER:
        return simpleInstruction("OP_GREATER", offset);
    case OP_GREATER_EQUAL:
        return simpleInstruction("OP_GREATER_EQUAL", offset);
    case OP_LESSER:
        return simpleInstruction("OP_LESSER", offset);
    case OP_LESSER_EQUAL:
        return simpleInstruction("OP_LESSER_EQUAL", offset);
    case OP_ADD:
        return simpleInstruction("OP_ADD", offset);
    case OP_SUBTRACT:
        return simpleInstruction("OP_SUBTRACT", offset);
    case OP_MULTIPLY:
        return simpleInstruction("OP_MULTIPLY", offset);
    case OP_DIVIDE:
        return simpleInstruction("OP_DIVIDE", offset);
    case OP_EXP:
        return simpleInstruction("OP_POWER", offset);
    case OP_NOT:
        return simpleInstruction("OP_NOT", offset);
    case OP_NEGATE:
        return simpleInstruction("OP_NEGATE", offset);
    case OP_PRINT:
        return simpleInstruction("OP_PRINT", offset);
    case OP_RETURN:
        return simpleInstruction("OP_RETURN", offset);
    default:
        printf("UNK %d\n", instruction);
        return offset + 1;
    }
}