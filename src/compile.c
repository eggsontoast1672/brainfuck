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
