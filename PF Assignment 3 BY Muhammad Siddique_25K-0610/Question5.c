#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 10
#define READ_CHUNK_SIZE 128

struct TextEditor {
    char** lines;
    int numLines;
    int capacity;
};

void initializeEditor(struct TextEditor* editor) {
    editor->numLines = 0;
    editor->capacity = INITIAL_CAPACITY;
    editor->lines = (char**)malloc(editor->capacity * sizeof(char*));

    if (editor->lines == NULL) {
        printf("Error: Initial allocation failed.\n");
        exit(EXIT_FAILURE);
    }
}

void freeAll(struct TextEditor* editor) {
    int i;
    for (i = 0; i < editor->numLines; i++) {
        free(editor->lines[i]);
    }
    free(editor->lines);
    editor->lines = NULL;
    editor->numLines = 0;
    editor->capacity = 0;
}

int growCapacity(struct TextEditor* editor) {
    int newCapacity = editor->capacity * 2;
    char** newLines = (char**)realloc(editor->lines, newCapacity * sizeof(char*));

    if (newLines == NULL) {
        printf("Error: Memory expansion failed.\n");
        return 0;
    }

    editor->lines = newLines;
    editor->capacity = newCapacity;
    return 1;
}

char* readLongLine(FILE* stream) {
    char* line = NULL;
    size_t lineLength = 0;
    size_t bufferSize = READ_CHUNK_SIZE;
    char* buffer = (char*)malloc(bufferSize);

    if (buffer == NULL) return NULL;

    int c;
    int i = 0;
    while ((c = fgetc(stream)) != EOF && c != '\n') {
        if (i >= bufferSize - 1) {
            bufferSize *= 2;
            char* newBuffer = (char*)realloc(buffer, bufferSize);
            if (newBuffer == NULL) {
                free(buffer);
                return NULL;
            }
            buffer = newBuffer;
        }
        buffer[i++] = (char)c;
    }

    if (i == 0 && c == EOF) {
        free(buffer);
        return NULL;
    }

    lineLength = i;
    line = (char*)malloc(lineLength + 1);
    if (line == NULL) {
        free(buffer);
        return NULL;
    }

    strncpy(line, buffer, lineLength);
    line[lineLength] = '\0';

    free(buffer);
    return line;
}

int insertLine(struct TextEditor* editor, int index, const char* text) {
    if (index < 0 || index > editor->numLines) {
        printf("Error: Invalid index.\n");
        return 0;
    }

    if (editor->numLines == editor->capacity) {
        if (!growCapacity(editor)) return 0;
    }

    size_t textLen = strlen(text);
    char* newLine = (char*)malloc(textLen + 1);
    if (newLine == NULL) return 0;
    
    strcpy(newLine, text);

    if (index < editor->numLines) {
        memmove(&editor->lines[index + 1], &editor->lines[index], 
                (editor->numLines - index) * sizeof(char*));
    }

    editor->lines[index] = newLine;
    editor->numLines++;
    return 1;
}

int deleteLine(struct TextEditor* editor, int index) {
    if (index < 0 || index >= editor->numLines) {
        printf("Error: Invalid index.\n");
        return 0;
    }

    free(editor->lines[index]);

    memmove(&editor->lines[index], &editor->lines[index + 1], 
            (editor->numLines - index - 1) * sizeof(char*));

    editor->numLines--;
    return 1;
}

void printAllLines(struct TextEditor* editor) {
    int i;
    printf("\n--- Editor Content ---\n");
    for (i = 0; i < editor->numLines; i++) {
        printf("%d: %s\n", i + 1, editor->lines[i]);
    }
    printf("----------------------\n");
}

int shrinkToFit(struct TextEditor* editor) {
    if (editor->numLines == editor->capacity) return 1;

    int newCapacity = (editor->numLines > 0) ? editor->numLines : INITIAL_CAPACITY;
    char** newLines = (char**)realloc(editor->lines, newCapacity * sizeof(char*));

    if (newLines == NULL) return 0;

    editor->lines = newLines;
    editor->capacity = newCapacity;
    return 1;
}

int saveToFile(struct TextEditor* editor, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) return 0;

    int i;
    for (i = 0; i < editor->numLines; i++) {
        fprintf(file, "%s\n", editor->lines[i]);
    }

    fclose(file);
    printf("Saved %d lines to '%s'.\n", editor->numLines, filename);
    return 1;
}

int loadFromFile(struct TextEditor* editor, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) return 0;

    freeAll(editor);
    initializeEditor(editor);

    char* lineContent;
    while ((lineContent = readLongLine(file)) != NULL) {
        if (editor->numLines == editor->capacity) {
            if (!growCapacity(editor)) {
                free(lineContent);
                fclose(file);
                return 0;
            }
        }
        editor->lines[editor->numLines] = lineContent;
        editor->numLines++;
    }

    fclose(file);
    shrinkToFit(editor);
    printf("Loaded %d lines from '%s'.\n", editor->numLines, filename);
    return 1;
}

int main() {
    struct TextEditor editor;
    initializeEditor(&editor);
    
    int choice;
    do {
        printf("\n1. Insert Line\n2. Delete Line\n3. Print All\n4. Shrink Memory\n5. Save to File\n6. Load from File\n7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: {
                int index;
                char* text;
                printf("Enter index: ");
                scanf("%d", &index);
                getchar(); 
                printf("Enter text: ");
                text = readLongLine(stdin);
                if (text != NULL) {
                    insertLine(&editor, index, text);
                    free(text);
                }
                break;
            }
            case 2: {
                int index;
                printf("Enter index to delete: ");
                scanf("%d", &index);
                deleteLine(&editor, index - 1); 
                break;
            }
            case 3: {
                printAllLines(&editor);
                break;
            }
            case 4: {
                shrinkToFit(&editor);
                printf("Memory shrunk to fit content.\n");
                break;
            }
            case 5: {
                char filename[100];
                printf("Enter filename: ");
                scanf("%s", filename);
                saveToFile(&editor, filename);
                break;
            }
            case 6: {
                char filename[100];
                printf("Enter filename: ");
                scanf("%s", filename);
                loadFromFile(&editor, filename);
                break;
            }
            case 7: {
                printf("Exiting...\n");
                break;
            }
            default: {
                printf("Invalid choice.\n");
                break;
            }
        }
    } while(choice != 7);

    freeAll(&editor);
    return 0;
}

// DMA is very useful because when the array int arr[50]; is created it means it has a fixed size of 50
// which can not be modified later. But if array is created like
/*
    int* arr = (int*)malloc(50*sizeof(int));
    its size can be modified according to our conidtions later.
    moreover its also benfiial in terms of managing the soace complexity because the
    arrays which are reated dynamically can be freed once used.
    so it reduces work load on the memory.
    In our case we modify the size of array as per our requirements so it is useful
*/
