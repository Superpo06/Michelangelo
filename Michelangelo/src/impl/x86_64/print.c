#include "print.h"

// Screen dimensions
const static unsigned int NUM_COLS = 80;
const static unsigned int NUM_ROWS = 25;

// Character struct
struct Char {
    unsigned char character;
    unsigned char color;
};

// VGA buffer
struct Char* buffer = (struct Char*) 0xb8000;
unsigned int col = 0;
unsigned int row = 0;
unsigned char color = PRINT_COLOR_WHITE | (PRINT_COLOR_BLACK << 4);

// Clear a single row
void clear_row(unsigned int r) {
    struct Char empty = { ' ', color };
    unsigned int c;
    for(c = 0; c < NUM_COLS; c++){
        buffer[c + NUM_COLS * r] = empty;
    }
}

// Clear the whole screen
void print_clear() {
    unsigned int r;
    for(r = 0; r < NUM_ROWS; r++){
        clear_row(r);
    }
}

// Scroll or move to new line
void print_newline() {
    col = 0;

    if(row < NUM_ROWS - 1){
        row++;
        return;
    }

    unsigned int r, c;
    for(r = 1; r < NUM_ROWS; r++){
        for(c = 0; c < NUM_COLS; c++){
            buffer[c + NUM_COLS * (r - 1)] = buffer[c + NUM_COLS * r];
        }
    }

    clear_row(NUM_ROWS - 1);
}

// Print a single character
void print_char(char character){
    if(character == '\n'){
        print_newline();
        return;
    }

    if(col >= NUM_COLS){
        print_newline();
    }

    buffer[col + NUM_COLS * row] = (struct Char){
        (unsigned char) character,
        color
    };

    col++;
}

// Print a string
void print_str(char* str){
    unsigned int i = 0;
    while(1){
        char character = str[i];
        if(character == '\0'){
            return;
        }
        print_char(character);
        i++;
    }
}

// Set the current color
void print_set_color(unsigned char foreground, unsigned char background){
    color = foreground + (background << 4);
}
