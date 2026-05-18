#include "interpret.h"

#include <stdio.h>
#include <string.h>

/// Initialize the execution state.
///
/// The tape starts with all cells set to zero, and the instruction pointer and
/// tape pointers initially point to zero.
static struct exec_state init_state() {
    return (struct exec_state){
        .tape = {0},
        .ip = 0,
        .tp = 0,
    };
}

static void exec_left(struct exec_state *state) {
    if (state->tp == 0) state->tp = TAPE_LENGTH - 1;
    else state->tp -= 1;
}

static void exec_right(struct exec_state *state) {
    if (state->tp == TAPE_LENGTH - 1) state->tp = 0;
    else state->tp += 1;
}

static void exec_jump(struct exec_state *state, uint8_t *bytes) {
    memcpy(&state->ip, bytes + state->ip + 1, sizeof state->ip);
    state->ip -= 1;
}

void interpret_chunk(const struct chunk *chunk) {
    struct exec_state state = init_state();

    while (state.ip < chunk->count) {
        switch (chunk->bytes[state.ip]) {
        case OP_LEFT: exec_left(&state); break;
        case OP_RIGHT: exec_right(&state); break;
        case OP_INCREMENT: state.tape[state.tp] += 1; break;
        case OP_DECREMENT: state.tape[state.tp] -= 1; break;
        case OP_OUTPUT: putchar(state.tape[state.tp]); break;
        case OP_INPUT: state.tape[state.tp] = getchar(); break;
        case OP_JUMP: exec_jump(&state, chunk->bytes); break;
        }

        state.ip += 1;
    }
}
