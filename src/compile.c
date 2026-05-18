#include "compile.h"

#include <stdio.h>
#include <stdlib.h>

struct chunk chunk_create(void) {
    return (struct chunk){
        .bytes = NULL,
        .count = 0,
        .capacity = 0,
    };
}

void chunk_destroy(const struct chunk *chunk) {
    free(chunk->bytes);
}

void chunk_write(struct chunk *chunk, uint8_t byte) {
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

/// The brace stack.
///
/// While compiling, we need to keep track of the opening braces that we have seen in the past so
/// that we can generate jump locations in the bytecode. This data structure implements a
/// statically-sized stack to hold that information.
struct brace_stack {
    size_t locations[MAX_BRACES]; // The location data.
    size_t pointer;               // The stack pointer; points to the next free location
};

static struct brace_stack stack_init(void) {
    return (struct brace_stack){
        .locations = {0},
        .pointer = 0,
    };
}

static void stack_push(struct brace_stack *stack, size_t location) {
    if (stack->pointer < MAX_BRACES) {
        stack->locations[stack->pointer] = location;
        stack->pointer += 1;
    } else {
        fprintf(stderr, "Too many '[' in source (max %d allowed)\n", MAX_BRACES);
        exit(1);
    }
}

static size_t stack_pop(struct brace_stack *stack) {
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
static void emit_byte(struct chunk *chunk, uint8_t byte, size_t *count) {
    chunk_write(chunk, byte);
    *count += 1;
}

static void emit_jump(struct chunk *chunk, struct brace_stack *stack, size_t *count) {
    const size_t location = stack_pop(stack);
    emit_byte(chunk, OP_JUMP, count);

    /// Safety: This works because `uint8_t` has size and alignment 1, which cleanly divides the
    /// size and alignment of `size_t`. Also, casting to a byte pointer is a safe exception to
    /// strict aliasing guaranteed by the standard, so this is completely safe.
    const uint8_t *const bytes = (const uint8_t *)&location;
    for (size_t i = 0; i < sizeof location; i++) {
        chunk_write(chunk, bytes[i]);
    }
}

struct chunk compile_source(const char *source, size_t length) {
    struct chunk chunk = chunk_create();
    struct brace_stack stack = stack_init();
    size_t count = 0;

    for (size_t i = 0; i < length; i++) {
        switch (source[i]) {
        case '>': emit_byte(&chunk, OP_RIGHT, &count); break;
        case '<': emit_byte(&chunk, OP_LEFT, &count); break;
        case '+': emit_byte(&chunk, OP_INCREMENT, &count); break;
        case '-': emit_byte(&chunk, OP_DECREMENT, &count); break;
        case '.': emit_byte(&chunk, OP_OUTPUT, &count); break;
        case ',': emit_byte(&chunk, OP_INPUT, &count); break;

        // FIXME: We need to emit different code for these characters. The left bracket should jump
        // to the right bracket if the current cell is zero, and the right bracket should only jump
        // back to the left if the current cell is nonzero. The logic is curently incorrect.
        case '[': stack_push(&stack, count); break;
        case ']': emit_jump(&chunk, &stack, &count);
        }
    }

    return chunk;
}
