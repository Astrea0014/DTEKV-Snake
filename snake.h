#ifndef __SNAKE_H__
#define __SNAKE_H__

#include "vga.h"
#include "draw.h"

#define COLOR_SNAKE COLOR(0, 7, 0)  // Green, #00FF00

typedef struct _snake_part {
    struct _snake_part* _Next;
    point _Point;
} snake_part;

/**
 * @brief Initializes a new snake with the position in the middle of a screen.
 * @param[in] _Screen The screen to base measurements on.
 * @param[out] _Snake A variable to receive the pointer to the snake.
 */
void snake_init(screen* _Screen, snake_part** _Snake);

/**
 * @brief Advances the snake one step forward in the provided direction.
 * @param[in,out] _Snake The snake to advance.
 * @param _Direction A point where only X or Y is nonzero that describes the direction of which to move the snake.
 */
void snake_advance(snake_part** _Snake, point _Direction);

/**
 * @brief Adds one element to the snakes head.
 * @param[in,out] _Snake The snake to add to.
 * @param _Direction A point where only X or Y is nonzero that describes the direction of which to move the snake.
 */
void snake_append(snake_part** _Snake, point _Direction);

/**
 * @brief Draws the provided snake to the provided screen.
 * @param[in] _Screen The screen to draw the snake to.
 * @param[in] _Snake The snake to draw.
 */
void snake_draw(screen* _Screen, snake_part* _Snake);

#endif // !__SNAKE_H__