#include <stdio.h>
#include <stdlib.h>

#include "compile.h"
#include "debug.h"
#include "interpret.h"

/// Read the contents of a file to a string.
///
/// The returned string is allocated on the heap and needs to be freed manually. It is also not
/// null-terminated, because no part of the program requires it to be. The length of the returned
/// string is written to the size parameter, and passing `NULL` to that pointer will result in a
/// segmentation fault.
///
/// The program will crash if the file could not be opened for any reason, if memory for the
/// contents cannot be allocated, or of any amount of the file could not be read.
static char *read_file(const char *path, size_t *out_size) {
    FILE *const file = fopen(path, "r");
    if (file == NULL) {
        perror("read_file: failed to open file");
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    *out_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *const contents = malloc(*out_size);
    if (contents == NULL) {
        perror("read_file: failed to allocate memory");
        exit(1);
    }

    if (fread(contents, 1, *out_size, file) < *out_size) {
        perror("read_file: failed to read file");
        exit(1);
    }

    return contents;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: bf <file>\n");
        exit(1);
    }

    size_t source_length;
    char *source = read_file(argv[1], &source_length);
    const chunk_t chunk = compile_source(source, source_length);
    free(source);

    debug_chunk(&chunk);
    fprintf(stderr, "---\n");

    interpret_chunk(&chunk);
    chunk_destroy(&chunk);
}
