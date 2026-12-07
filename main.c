#include "vga.h"

#include <string.h>

// Put '#define' 's here, such as colors.

int main(void) {
    // Initialize screen and associated data.
    screen scr = {};
    memset(&scr, 0, sizeof(scr));

    // Set the tile side length to 10.
    scr._TileSideLength = 10;

    // Initialize VGA, all fields of screen are now valid.
    vga_init(&scr);

    // Main game loop:
    do {
        // Clears the screen to have a blank slate to draw on!
        vga_cls(&scr);

        // ---- DRAW HERE ----

        // Put any drawing to the screen between cls and swap!
        // You can work between these two very clearly marked comments
        // and I will be happy!

        // Example:
        // draw_square(&scr, 0, 0, COLOR(7, 0, 0)); // Draws a red square at the top left corner.

        // ---- END OF DRAW HERE ----

        // This swap step swaps the active and back buffers,
        // which causes the new frame to display on the screen.
        vga_swap(&scr);

        // Some form of delay should happen here, in order to control frame timing.
    } while (1);
}