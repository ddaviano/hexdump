#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BYTES_IN_LINES 16

void hexdump(FILE *fptr) {
    unsigned char buffer[BYTES_IN_LINES];
    size_t read_bytes;
    size_t offset = 0;

    while ((read_bytes = fread(buffer, 1, BYTES_IN_LINES, fptr)) > 0) {
        printf("%08zx ", offset);

        for (size_t i = 0; i < BYTES_IN_LINES; i++) {
            if (i < read_bytes) {
                printf("%02X ", buffer[i]);
            } else {
                printf("   ");
            }

            if (i == 7) {
                printf(" ");
            }
        }

        printf("|");
        for (size_t i = 0; i < read_bytes; i++) {
            if (isprint(buffer[i])) {
                printf("%c", buffer[i]);
            } else {
                printf(".");
            }
        }

        printf("|\n");
        offset += read_bytes;
    }

    fprintf(stderr ,"Total byte : %zu\n", offset);
}

int main(int argc, char *argv[]) {
    FILE *fptr = NULL;
    const char *nama = NULL;
    int opt;

    while ((opt = getopt(argc, argv, "f:")) != -1) {
        switch (opt) {
        case 'f':
            if (nama != NULL) goto usage; 

            nama = optarg;
            break;
        default:
            goto usage;
        }
    }


    if (nama != NULL && optind < argc) goto usage;
    if (nama == NULL && optind + 1 < argc) goto usage;

    if (nama == NULL && optind < argc) {
        nama = argv[optind];
    }

    if (nama == NULL || strcmp(nama, "-") == 0) {
        if (isatty(STDIN_FILENO)) {
            fputs("write something. then Ctrl+D\n", stderr);
        }
        fptr = stdin;
    } else {
        fptr = fopen(nama, "rb");

        if (fptr == NULL) {
            perror(nama);
            return EXIT_FAILURE;
        }
    }
    hexdump(fptr);

    if(ferror(fptr)) perror("fread");

    if (fptr != stdin) fclose(fptr);
    

    return EXIT_SUCCESS;

usage:
    fprintf(stderr, "usage: %s -f [-f file | file | -]\n", argv[0]);
    return EXIT_FAILURE;
}
