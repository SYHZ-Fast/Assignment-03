#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define INITIAL_CAPACITY 2
#define MAX_LINE_LENGTH 1024

typedef struct {
    char **lines;
    int count;
    int capacity;
} TextEditor;

TextEditor* createEditor();
void insertLine(TextEditor **editor, int index, const char *text);
void deleteLine(TextEditor **editor, int index);
void printAllLines(TextEditor *editor);
void freeAll(TextEditor **editor);
void shrinkToFit(TextEditor **editor);
void saveToFile(TextEditor *editor, const char *filename);
void loadFromFile(TextEditor **editor, const char *filename);
void expandCapacity(TextEditor **editor);
void displayMenu();

TextEditor* createEditor() {
    TextEditor *editor = (TextEditor*)malloc(sizeof(TextEditor));
    if (!editor) {
        fprintf(stderr, "Error: Failed to allocate memory for editor structure\n");
        return NULL;
    }
    
    editor->lines = (char**)malloc(INITIAL_CAPACITY * sizeof(char*));
    if (!editor->lines) {
        fprintf(stderr, "Error: Failed to allocate memory for lines array\n");
        free(editor);
        return NULL;
    }
    
    editor->count = 0;
    editor->capacity = INITIAL_CAPACITY;
    return editor;
}

void expandCapacity(TextEditor **editor) {
    int newCapacity = (*editor)->capacity * 2;
    char **newLines = (char**)realloc((*editor)->lines, newCapacity * sizeof(char*));
    if (!newLines) {
        fprintf(stderr, "Error: Failed to expand editor capacity\n");
        return;
    }
    
    (*editor)->lines = newLines;
    (*editor)->capacity = newCapacity;
    printf("Capacity expanded to %d lines\n", newCapacity);
}

void insertLine(TextEditor **editor, int index, const char *text) {
    if (!editor || !(*editor)) {
        fprintf(stderr, "Error: Invalid editor pointer\n");
        return;
    }
    
    if (index < 0 || index > (*editor)->count) {
        fprintf(stderr, "Error: Invalid index %d\n", index);
        return;
    }
    
    if ((*editor)->count >= (*editor)->capacity) {
        expandCapacity(editor);
    }
    
    for (int i = (*editor)->count; i > index; i--) {
        (*editor)->lines[i] = (*editor)->lines[i - 1];
    }
    
    int length = strlen(text);
    (*editor)->lines[index] = (char*)malloc((length + 1) * sizeof(char));
    if (!(*editor)->lines[index]) {
        fprintf(stderr, "Error: Failed to allocate memory for line\n");
        return;
    }
    
    strcpy((*editor)->lines[index], text);
    (*editor)->count++;
    printf("Line inserted at index %d\n", index);
}

void deleteLine(TextEditor **editor, int index) {
    if (!editor || !(*editor)) {
        fprintf(stderr, "Error: Invalid editor pointer\n");
        return;
    }
    
    if (index < 0 || index >= (*editor)->count) {
        fprintf(stderr, "Error: Invalid index %d\n", index);
        return;
    }
    
    free((*editor)->lines[index]);
    
    memmove(&(*editor)->lines[index], 
            &(*editor)->lines[index + 1], 
            ((*editor)->count - index - 1) * sizeof(char*));
    
    (*editor)->count--;
    printf("Line deleted at index %d\n", index);
}

void printAllLines(TextEditor *editor) {
    if (!editor) {
        fprintf(stderr, "Error: Invalid editor pointer\n");
        return;
    }
    
    printf("\n=== Text Editor Buffer (%d/%d lines) ===\n", 
           editor->count, editor->capacity);
    
    if (editor->count == 0) {
        printf("(Empty buffer)\n");
        return;
    }
    
    for (int i = 0; i < editor->count; i++) {
        printf("%3d: %s\n", i + 1, editor->lines[i]);
    }
    printf("=====================================\n\n");
}

void shrinkToFit(TextEditor **editor) {
    if (!editor || !(*editor)) {
        fprintf(stderr, "Error: Invalid editor pointer\n");
        return;
    }
    
    if ((*editor)->count == 0) {
        if ((*editor)->capacity != INITIAL_CAPACITY) {
            char **newLines = (char**)realloc((*editor)->lines, 
                                             INITIAL_CAPACITY * sizeof(char*));
            if (newLines) {
                (*editor)->lines = newLines;
                (*editor)->capacity = INITIAL_CAPACITY;
                printf("Capacity shrunk to %d\n", INITIAL_CAPACITY);
            }
        }
        return;
    }
    
    if ((*editor)->count < (*editor)->capacity) {
        char **newLines = (char**)realloc((*editor)->lines, 
                                         (*editor)->count * sizeof(char*));
        if (!newLines) {
            fprintf(stderr, "Error: Failed to shrink capacity\n");
            return;
        }
        
        (*editor)->lines = newLines;
        (*editor)->capacity = (*editor)->count;
        printf("Capacity shrunk to fit: %d lines\n", (*editor)->capacity);
    }
}

void saveToFile(TextEditor *editor, const char *filename) {
    if (!editor) {
        fprintf(stderr, "Error: Invalid editor pointer\n");
        return;
    }
    
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s' for writing: %s\n", 
                filename, strerror(errno));
        return;
    }
    
    for (int i = 0; i < editor->count; i++) {
        fprintf(file, "%s\n", editor->lines[i]);
    }
    
    fclose(file);
    printf("Buffer saved to '%s' (%d lines)\n", filename, editor->count);
}

void loadFromFile(TextEditor **editor, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s' for reading: %s\n", 
                filename, strerror(errno));
        return;
    }
    
    char buffer[MAX_LINE_LENGTH];
    int lineCount = 0;
    
    while (fgets(buffer, MAX_LINE_LENGTH, file)) {
        int len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
        
        insertLine(editor, (*editor)->count, buffer);
        lineCount++;
    }
    
    fclose(file);
    printf("Loaded %d lines from '%s'\n", lineCount, filename);
}

void freeAll(TextEditor **editor) {
    if (!editor || !(*editor)) {
        return;
    }
    
    for (int i = 0; i < (*editor)->count; i++) {
        free((*editor)->lines[i]);
    }
    
    free((*editor)->lines);
    free(*editor);
    *editor = NULL;
    
    printf("All memory freed successfully\n");
}

void displayMenu() {
    printf("\n=== Text Editor Menu ===\n");
    printf("1. Insert line\n");
    printf("2. Delete line\n");
    printf("3. Print all lines\n");
    printf("4. Save to file\n");
    printf("5. Load from file\n");
    printf("6. Shrink to fit\n");
    printf("7. Exit\n");
    printf("Choice: ");
}

int main() {
    TextEditor *editor = createEditor();
    if (!editor) {
        return 1;
    }
    
    int choice;
    char buffer[MAX_LINE_LENGTH];
    char filename[100];
    int index;
    
    printf("=== Minimal Line-Based Text Editor ===\n");
    printf("Using dynamic memory allocation for efficient storage\n");
    
    while (1) {
        displayMenu();
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();
        
        switch (choice) {
            case 1:
                printf("Enter line index (0-%d): ", editor->count);
                scanf("%d", &index);
                getchar();
                printf("Enter text: ");
                fgets(buffer, MAX_LINE_LENGTH, stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                insertLine(&editor, index, buffer);
                break;
                
            case 2:
                printf("Enter line index to delete (0-%d): ", editor->count - 1);
                scanf("%d", &index);
                deleteLine(&editor, index);
                break;
                
            case 3:
                printAllLines(editor);
                break;
                
            case 4:
                printf("Enter filename to save: ");
                fgets(filename, 100, stdin);
                filename[strcspn(filename, "\n")] = '\0';
                saveToFile(editor, filename);
                break;
                
            case 5:
                printf("Enter filename to load: ");
                fgets(filename, 100, stdin);
                filename[strcspn(filename, "\n")] = '\0';
                loadFromFile(&editor, filename);
                break;
                
            case 6:
                shrinkToFit(&editor);
                break;
                
            case 7:
                printf("Exiting...\n");
                freeAll(&editor);
                return 0;
                
            default:
                printf("Invalid choice\n");
        }
    }
    
    return 0;
}