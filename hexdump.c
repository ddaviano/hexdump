#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BYTES_IN_LINES 16

void hexdump(FILE *fptr, size_t limit) {
    unsigned char buffer[BYTES_IN_LINES];
    size_t read_bytes;
    size_t offset = 0;

    while(1) {
        size_t request = BYTES_IN_LINES;
        if(limit > 0) {
            if(offset >= limit) break;
            if(limit - offset < request) request = limit - offset;
        }

        read_bytes = fread(buffer, 1, request, fptr);
        if(read_bytes == 0) break;

        printf("%08zx ", offset);

        for(size_t i = 0;i < BYTES_IN_LINES;i++) {
            if(i < read_bytes) {
                printf("%02X ", buffer[i]);
            } else {
                printf("   ");
            }

            if(i == 7) {
                printf(" ");
            }
        }

        printf("|");
        for(size_t i = 0;i < read_bytes;i++) {
            if(isprint(buffer[i])) {
                printf("%c", buffer[i]);
            } else {
                printf(".");
            }
        }

        printf("|\n");

        offset += read_bytes; 
    }

    printf("Total byte : %zu\n", offset);
}

int main(int argc, char *argv[]) {
    FILE *fptr = NULL;
    const char *nama = NULL;
    size_t limit = 0;
    int opt;

    while ((opt = getopt(argc, argv, "f:n:")) != -1) {
        switch (opt) {
        case 'f':
            if (nama != NULL) goto usage; 

            nama = optarg;
            break;
        case 'n': {
                char *end;
                if(optarg[0] == '-') {
                    fprintf(stderr, "Invalid byte count : %s\n", optarg);
                    return EXIT_FAILURE;
                }
                limit = strtoul(optarg, &end, 10);
                if(*end != '\0' || limit == 0) {
                    fprintf(stderr, "Invalid byte count: %s\n", optarg);
                    return EXIT_FAILURE;
                }
                break;
            }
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
    hexdump(fptr, limit);

    if(ferror(fptr)) perror("fread");

    if (fptr != stdin) fclose(fptr);
    

    return EXIT_SUCCESS;

usage:
    fprintf(stderr, "usage: %s [-n count] [-f file | file | -]\n", argv[0]);
    return EXIT_FAILURE;
}
