#include "interpret.h"

#include <stdbool.h>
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

/// Perform a conditional jump.
///
/// If the value of the current cell is zero and the `zero` flag is set, or the current cell is
/// nonzero and the `zero` flag is not set, then the jump should be performed. Otherwise, do
/// nothing. The jump address is gotten by looking at the next 8 bytes of the code and interpreting
/// them as a `size_t`.
static void exec_jump(struct exec_state *state, uint8_t *bytes, bool zero) {
    const uint8_t cell_value = state->tape[state->tp];
    if ((zero && cell_value == 0) || cell_value != 0) {
        memcpy(&state->ip, bytes + state->ip + 1, sizeof state->ip);
        state->ip -= 1;
    }
}

void interpret_chunk(const struct chunk *chunk) {
    struct exec_state state = init_state();

    while (state.ip < chunk->count) {
        switch (chunk->bytes[state.ip]) {
        case OP_RIGHT: state.tp = (state.tp + 1) % TAPE_LENGTH; break;
        case OP_LEFT: state.tp = (state.tp + TAPE_LENGTH - 1) % TAPE_LENGTH; break;
        case OP_INCREMENT: state.tape[state.tp] += 1; break;
        case OP_DECREMENT: state.tape[state.tp] -= 1; break;
        case OP_OUTPUT: putchar(state.tape[state.tp]); break;
        case OP_INPUT: state.tape[state.tp] = getchar(); break;
        case OP_JUMP_ZERO: exec_jump(&state, chunk->bytes, true); break;
        case OP_JUMP_NONZERO: exec_jump(&state, chunk->bytes, false); break;
        }

        state.ip += 1;
    }
}
