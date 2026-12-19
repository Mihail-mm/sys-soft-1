#include "lang/parser.h"
#include "lang/tree_writer.h"
#include <stdlib.h>
#include <string.h>

static char *read_source(const char *path) {
    FILE *file = fopen(path, "rb");
    if (!file) return NULL;
    long size = -1;
    if (fseek(file, 0, SEEK_END) == 0) size = ftell(file);
    char *text = NULL;
    if (size >= 0 && fseek(file, 0, SEEK_SET) == 0) text = malloc((size_t)size + 1);
    int ok = text && fread(text, 1, (size_t)size, file) == (size_t)size;
    if (fclose(file) != 0 || !ok || memchr(text, 0, (size_t)size)) {
        free(text);
        return NULL;
    }
    text[size] = '\0';
    return text;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: lab1 input.txt output.json|output.dot\n");
        return EXIT_FAILURE;
    }
    char *source = read_source(argv[1]);
    if (!source) {
        fprintf(stderr, "%s: cannot read text file\n", argv[1]);
        return EXIT_FAILURE;
    }
    ParseResult result = parse(source);
    free(source);
    for (Diagnostic *e = result.errors; e; e = e->next)
        fprintf(stderr, "%s:%d:%d: %s\n", argv[1], e->position.line, e->position.column + 1, e->message);
    if (result.out_of_memory) fprintf(stderr, "Out of memory\n");

    const char *extension = strrchr(argv[2], '.');
    int dot = extension && strcmp(extension, ".dot") == 0;
    int ok = !result.out_of_memory && result.tree && (!dot || !result.errors);
    if (ok) {
        FILE *out = fopen(argv[2], "wb");
        ok = out && (dot ? write_dot(out, result.tree) : write_json(out, result.tree));
        if (out && fclose(out) != 0) ok = 0;
        if (ok) printf("AST written to %s\n", argv[2]);
        else fprintf(stderr, "%s: cannot write tree\n", argv[2]);
    }
    if (result.errors) ok = 0;
    free_result(&result);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
