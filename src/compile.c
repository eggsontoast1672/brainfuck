#include "compile.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

chunk_t chunk_create(void) {
    return (chunk_t){
        .bytes = NULL,
        .count = 0,
        .capacity = 0,
    };
}

void chunk_destroy(const chunk_t *chunk) {
    free(chunk->bytes);
}

void chunk_write(chunk_t *chunk, uint8_t byte) {
    if (chunk->count >= chunk->capacity) {
        const size_t new_cap = chunk->capacity ? chunk->capacity * 2 : 1;
        uint8_t *const bytes = realloc(chunk->bytes, new_cap);
        if (bytes == NULL) {
            perror("chunk_write: failed to allocate memory");
            exit(1);
        }

        chunk->bytes = bytes;
        chunk->capacity = new_cap;
    }

    chunk->bytes[chunk->count] = byte;
    chunk->count += 1;
}

#define MAX_BRACES UINT16_MAX

/// The type of a location index for jump instructions.
typedef size_t location_t;

/// The brace stack.
///
/// While compiling, we need to keep track of the opening braces that we have seen in the past so
/// that we can generate jump locations in the bytecode. This data structure implements a
/// statically-sized stack to hold that information.
typedef struct {
    location_t locations[MAX_BRACES]; // The location data.
    size_t pointer;                   // The stack pointer; points to the next free location
} brace_stack_t;

static brace_stack_t stack_init(void) {
    return (brace_stack_t){
        .locations = {0},
        .pointer = 0,
    };
}

static void stack_push(brace_stack_t *stack, location_t location) {
    if (stack->pointer < MAX_BRACES) {
        stack->locations[stack->pointer] = location;
        stack->pointer += 1;
    } else {
        fprintf(stderr, "Too many '[' in source (max %d allowed)\n", MAX_BRACES);
        exit(1);
    }
}

static location_t stack_pop(brace_stack_t *stack) {
    if (stack->pointer > 0) {
        stack->pointer -= 1;
        return stack->locations[stack->pointer];
    } else {
        fprintf(stderr, "Unmatched ']' in source\n");
        exit(1);
    }
}

/// Write an opcode and bump the number of operations.
///
/// I admit that this function is not that useful. However, I like it because it makes the switch
/// statement in the main compile loop look nice.
static void emit_byte(chunk_t *chunk, uint8_t byte, size_t *count) {
    chunk_write(chunk, byte);
    *count += 1;
}

static void emit_jump_open(chunk_t *chunk, brace_stack_t *stack, size_t *count) {
    emit_byte(chunk, OP_JUMP_ZERO, count);
    stack_push(stack, *count - 1);

    // We have not encountered the closing brace yet, so we cannot possibly know where to jump at
    // this point. For this reason, we set the jump index to a placeholder value. We also push this
    // location to the brace stack, so we know where to back-patch later.
    for (size_t i = 0; i < sizeof(location_t); i++) {
        chunk_write(chunk, 0);
    }
}

static void emit_jump_close(chunk_t *chunk, brace_stack_t *stack, size_t *count) {
    const location_t opening_bracket = stack_pop(stack);

    // TODO: If the size of `location_t` ever becomes less than the size of `size_t`, this operation
    // might be truncating the index. This is not possible in this case, but in the future, we may
    // want to error out if truncation would have occurred (or at least warn).
    const location_t closing_bracket = *count;

    emit_byte(chunk, OP_JUMP_NONZERO, count);

    /// Safety: This works because `uint8_t` has size and alignment 1, which cleanly divides the
    /// size and alignment of `size_t`. Also, casting to a byte pointer is a safe exception to
    /// strict aliasing guaranteed by the standard, so this is completely safe.
    const uint8_t *const bytes = (const uint8_t *)&opening_bracket;
    for (size_t i = 0; i < sizeof(location_t); i++) {
        chunk_write(chunk, bytes[i]);
    }

    memcpy(chunk->bytes + opening_bracket + 1, &closing_bracket, sizeof closing_bracket);
}

chunk_t compile_source(const char *source, size_t length) {
    chunk_t chunk = chunk_create();
    brace_stack_t stack = stack_init();
    size_t count = 0;

    for (size_t i = 0; i < length; i++) {
        switch (source[i]) {
        case '>': emit_byte(&chunk, OP_RIGHT, &count); break;
        case '<': emit_byte(&chunk, OP_LEFT, &count); break;
        case '+': emit_byte(&chunk, OP_INCREMENT, &count); break;
        case '-': emit_byte(&chunk, OP_DECREMENT, &count); break;
        case '.': emit_byte(&chunk, OP_OUTPUT, &count); break;
        case ',': emit_byte(&chunk, OP_INPUT, &count); break;
        case '[': emit_jump_open(&chunk, &stack, &count); break;
        case ']': emit_jump_close(&chunk, &stack, &count); break;
        }
    }

    return chunk;
}
