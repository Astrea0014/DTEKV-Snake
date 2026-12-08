#include "vga.h"
#include "draw.h"
#include "io.h"
#include "snake.h"

// Put '#define' 's here, such as colors
#define COLOR_APPLE COLOR(7, 0, 0)  // Red, #FF0000

int main(void) {
    // Initialize screen and associated data.
    screen scr = {0};

    // Set the tile side length to 10.
    scr._TileSideLength = 10;

    // Initialize VGA, all fields of screen are now valid.
    vga_init(&scr);

    // Initializes a new snake.
    snake_part* snake = (snake_part*)0;
    snake_init(&scr, &snake);

    point left  = { -1,  0 };
    point up    = {  0,  1 };
    point right = {  1,  0 };
    point down  = {  0, -1 };

    snake_append(&snake, left);
    snake_append(&snake, left);

    int x = 0;

    // Main game loop:
    do {
        switch (x / 3 % 4) {
            case 0:
                snake_advance(&snake, left);
                break;
            case 1:
                snake_advance(&snake, up);
                break;
            case 2:
                snake_advance(&snake, right);
                break;
            case 3:
                snake_advance(&snake, down);
                break;
        }

        x++;

        // Clears the screen to have a blank slate to draw on!
        vga_cls(&scr);

        // ---- DRAW HERE ----

        // Draws the snake on the screen.
        snake_draw(&scr, snake);

        // ---- END OF DRAW HERE ----

        // This swap step swaps the active and back buffers,
        // which causes the new frame to display on the screen.
        vga_swap(&scr);

        // Some form of delay should happen here, in order to control frame timing.

        for (int i = 0; i < 2000000; i++) {
            volatile int temp = i;
            (void)temp;
        }
    } while (1);
}

void handle_interrupt(void) { }