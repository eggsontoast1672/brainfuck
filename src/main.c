#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define TAPE_LENGTH INT16_MAX

enum opcode_e {
    OP_LEFT,
    OP_RIGHT,
    OP_INCREMENT,
    OP_DECREMENT,
    OP_OUTPUT,
    OP_INPUT,
    OP_JUMP,
};

/// The execution state of a Brainfuck program.
///
/// This struct holds all of the information necessary for a re-entrant
/// interpreter to pick up where it left off. Of course, this means that the
/// current state is intrinsically logically divorced from the actual bytecode,
/// which is something the interpreter must account for.
struct exec_state {
    uint8_t tape[TAPE_LENGTH]; // The tape.
    size_t ip;                 // The instruction pointer.
    size_t tp;                 // The tape pointer.
};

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

static void interpret_bytes(uint8_t *bytes, size_t count) {
    struct exec_state state = init_state();

    while (state.ip < count) {
        switch (bytes[state.ip]) {
        case OP_LEFT: exec_left(&state); break;
        case OP_RIGHT: exec_right(&state); break;
        case OP_INCREMENT: state.tape[state.tp] += 1; break;
        case OP_DECREMENT: state.tape[state.tp] -= 1; break;
        case OP_OUTPUT: putchar(state.tape[state.tp]); break;
        case OP_INPUT: state.tape[state.tp] = getchar(); break;
        case OP_JUMP: exec_jump(&state, bytes); break;
        }

        state.ip += 1;
    }
}

int main(void) {
    printf("Hello, world!\n");
    return 0;
}
