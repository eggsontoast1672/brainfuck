#include "debug.h"

#include <stdio.h>

static const char *format_opcode(opcode_e opcode) {
    switch (opcode) {
    case OP_RIGHT: return "OP_RIGHT";
    case OP_LEFT: return "OP_LEFT";
    case OP_INCREMENT: return "OP_INCREMENT";
    case OP_DECREMENT: return "OP_DECREMENT";
    case OP_OUTPUT: return "OP_OUTPUT";
    case OP_INPUT: return "OP_INPUT";
    case OP_JUMP_ZERO: return "OP_JUMP_ZERO";
    case OP_JUMP_NONZERO: return "OP_JUMP_NONZERO";
    }
}

static void debug_simple(opcode_e opcode) {
    const char *const format = format_opcode(opcode);
    fprintf(stderr, "%s\n", format);
}

static void debug_jump(opcode_e jump) {
    const char *const format = format_opcode(jump);

}

void debug_chunk(const chunk_t *chunk) {
    for (size_t i = 0; i < chunk->count; i++) {
        fprintf(stderr, "%04zu\t", i);

        switch (chunk->bytes[i]) {
        case OP_JUMP_ZERO:
        case OP_JUMP_NONZERO: debug_jump(chunk->bytes[i]); break;
        default: debug_simple(chunk->bytes[i]); break;
        }
    }
}
