#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 256
#define MAX_LINES 64

static const char *art = 
        "        \\_\\_    _/_/    /  \n"
        "            \\__/       /   \n"
        "    _______/(oo)     _/    \n"
        "/\\/(       /(__)           \n"
        "   ||-----||\n"
        "   ||     ||\n";


void print_space(){
    printf("                        ");
}

void print_speech_bubble(const char **lines, int line_count) {
    if (line_count == 0) return;

    int max_len = 0;
    for (int i = 0; i < line_count; i++) {
        int len = strlen(lines[i]);
        if (len > max_len) max_len = len;
    }

    print_space();
    for (int i = 0; i < max_len + 2; i++) printf("-");
    printf("\n");

    for (int i = 0; i < line_count; i++) {
        int len = strlen(lines[i]);
        int padding = max_len - len;
    
        print_space();
        printf(" ");
        printf("%s", lines[i]);
        for (int j = 0; j < padding; j++) printf(" ");
        printf(" \n");
    }

    print_space();
    for (int i = 0; i < max_len + 2; i++) printf("-");
    printf("\n");
}

int main(int argc, char *argv[]) {
    char *input_buffer = NULL;
    size_t buffer_size = 0;
    const char *lines[MAX_LINES];
    int line_count = 0;

    if (argc > 1) {
        int total_length = 0;
        for (int i = 1; i < argc; i++) {
            total_length += strlen(argv[i]) + 1; 
        }

        char *combined = malloc(total_length);
        if (!combined) {
            perror("Failed to allocate memory");
            return EXIT_FAILURE;
        }
        combined[0] = '\0';

        for (int i = 1; i < argc; i++) {
            strcat(combined, argv[i]);
            if (i < argc - 1) strcat(combined, " ");
        }

        lines[line_count++] = combined;
    } else {
        printf("Enter your message (Ctrl+D to end):\n");
        while (getline(&input_buffer, &buffer_size, stdin) != -1 && line_count < MAX_LINES) {
            input_buffer[strcspn(input_buffer, "\n")] = '\0';
            lines[line_count] = strdup(input_buffer);
            if (!lines[line_count]) {
                perror("Failed to duplicate string");
                return EXIT_FAILURE;
            }
            line_count++;
        }
        free(input_buffer);
    }

    print_speech_bubble(lines, line_count);
    printf("%s", art);

    for (int i = 0; i < line_count; i++) {
        free((void *)lines[i]);
    }

    return EXIT_SUCCESS;
}
