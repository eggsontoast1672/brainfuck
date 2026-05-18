#pragma once

#include <stddef.h>
#include <stdint.h>

/// A Brainfuck opcode.
///
/// These are all of the instructions that the interpreter knows how to execute. Some of them have
/// operands which will always appear next to them in the bytecode.
enum opcode_e {
    OP_RIGHT,        // Shift the tape pointer right
    OP_LEFT,         // Shift the tape pointer left
    OP_INCREMENT,    // Increment the current cell
    OP_DECREMENT,    // Decrement the current cell
    OP_OUTPUT,       // Output the character in the current cell, interpreted as ascii
    OP_INPUT,        // Write the ascii value of the next character from stdin to the current cell
    OP_JUMP_ZERO,    // Jump to the location specified by the next number if the cell is zero
    OP_JUMP_NONZERO, // Jump to the location specified by the next number if the cell is nonzero
};

/// A chunk of bytecode.
///
/// This is basically a vector of bytes. Before execution, the text of a Brainfuck program gets
/// compiled to a very simple bytecode format to make it easier to interpret. In particular, the
/// jump locations are resolved during this process using the bracket characters, since figuring
/// that out at runtime would be a pain. The compilation process spits out a chunk which the VM can
/// execute.
struct chunk {
    uint8_t *bytes;  // The instructions of the chunk.
    size_t count;    // The number of instructions in the chunk.
    size_t capacity; // The number of bytes allocated to the chunk.
};

/// Create an empty chunk.
struct chunk chunk_create(void);

/// Free the memory allocated to a chunk.
void chunk_destroy(const struct chunk *chunk);

/// Write a single byte to the chunk's code.
///
/// If the operating system fails to allocate more memory for the new byte, the program will crash
/// at runtime. The program is so simple that there is hardly any point in handling the failure in
/// a different way.
void chunk_write(struct chunk *chunk, uint8_t byte);

/// Compile a string of Brainfuck source code.
///
/// The length of the source code is accepted as a parameter. Since the source code can be very
/// long, it would not be efficient to use the standard `strlen` proceduce to compute the length,
/// which is why it is accepted explicitly.
struct chunk compile_source(const char *source, size_t length);
