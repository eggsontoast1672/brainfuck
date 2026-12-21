#include "interpret.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/// Initialize the execution state.
///
/// The tape starts with all cells set to zero, and the instruction pointer and
/// tape pointers initially point to zero.
static exec_state_t init_state() {
    return (exec_state_t){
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
static void exec_jump(exec_state_t *state, uint8_t *bytes, bool zero) {
    const uint8_t cell_value = state->tape[state->tp];
    if ((zero && cell_value == 0) || (!zero && cell_value != 0)) {
        memcpy(&state->ip, bytes + state->ip + 1, sizeof state->ip);
        state->ip += 7; // This puts us at the last byte of the jump index
    }
}

void interpret_chunk(const chunk_t *chunk) {
    exec_state_t state = init_state();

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
