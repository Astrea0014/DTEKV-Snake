#include "vga.h"
#include "clock.h"
#include "draw.h"
#include "io.h"
#include "snake.h"
#include "collision.h"

#include "dtekv-lib.h"

// Put '#define' 's here, such as colors
#define COLOR_APPLE     COLOR(7, 0, 0)  // Red, #FF0000

#define FRAME_TIME_MS   350

extern void enable_interrupt(void);

void score_event() {
    static uint32_t score = 0;
    score++;
    display_number(score);
}

point next_apple(screen* _Screen) {
    static int n = 0;
    n++;

    point pt;
    pt._X = (4537 * n) % _Screen->_LogicalWidth;
    pt._Y = (2863 * n) % _Screen->_LogicalHeight;

    return pt;
}

int main(void) {
    // Initialize screen and associated data.
    screen scr = {0};

    // Set the tile side length to 10.
    scr._TileSideLength = 10;

    // Initialize VGA, all fields of screen are now valid.
    vga_init(&scr);

    // Initializes and starts the clock.
    clock_init(FRAME_TIME_MS);

    // Enables interrupts from the clock.
    enable_interrupt();

    // Turn off / clear the 7-segment displays.
    display_number(0);

    // Initializes a new snake.
    snake_part* snake = (snake_part*)0;
    snake_init(&scr, &snake);

    // The next direction set and derived from the input.
    point direction = { 0, 0 };

    // Where the apple is.
    point apple = { 2, 2 };

    // Main game loop:
    do {
        // If the snake and the apple collide.
        if (collision_point(snake, apple)) {
            score_event();                      // Append score.
            snake_append(&snake, direction);    // Append a segment.
            
            do {
                apple = next_apple(&scr);
            } while (collision_point(snake, apple));
        }
        else if (direction._X != 0 || direction._Y != 0)
            snake_advance(&snake, direction);

        // If this happens you lose!
        if (collision_self(snake) || collision_boundary(snake, &scr))
            break;

        // Clears the screen to have a blank slate to draw on!
        vga_cls(&scr);

        // ---- DRAW HERE ----

        draw_circle_pt(&scr, &apple, COLOR_APPLE);

        // Draws the snake on the screen.
        snake_draw(&scr, snake);

        // ---- END OF DRAW HERE ----

        // This swap step swaps the active and back buffers,
        // which causes the new frame to display on the screen.
        vga_swap(&scr);

        // Waits for the clock to tick in order to enter the new frame.
        while (!clock_tick()) {
            // Continuously reads the button inputs between the frames.

            uint8_t buttons = get_button_states();

            // The logic for each check is as follows:
            // Check if the button is set.
            // If it is set, check so that the snake is currently not moving in the opposite direction.
            // If not, set the direction for the corresponding button press.
            
            if (buttons & BUTTON_LEFT && direction._X != 1) {
                direction._X = -1;
                direction._Y = 0;
            }

            if (buttons & BUTTON_RIGHT && direction._X != -1) {
                direction._X = 1;
                direction._Y = 0;
            }

            if (buttons & BUTTON_UP && direction._Y != 1) {
                direction._X = 0;
                direction._Y = -1;
            }

            if (buttons & BUTTON_DOWN && direction._Y != -1) {
                direction._X = 0;
                direction._Y = 1;
            }
        }
    } while (1);
}

void handle_interrupt(unsigned cause) {
    (void)cause;

    // Check and handle timeout interrupts.
    clock_oninterrupt();
}