#pragma once

#include <stddef.h>
#include <stdint.h>

#include "compile.h"

#define TAPE_LENGTH INT16_MAX

/// The execution state of a Brainfuck program.
///
/// This struct holds all of the information necessary for a re-entrant interpreter to pick up
/// where it left off. Of course, this means that the current state is intrinsically logically
/// divorced from the actual bytecode, which is something the interpreter must account for.
typedef struct {
    uint8_t tape[TAPE_LENGTH]; // The tape.
    size_t ip;                 // The instruction pointer.
    size_t tp;                 // The tape pointer.
} exec_state_t;

/// Interpret a chunk of Brainfuck code.
void interpret_chunk(const chunk_t *chunk);
