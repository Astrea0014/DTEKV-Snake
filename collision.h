#ifndef __COLLISION_H__
#define __COLLISION_H__

#include "vga.h"
#include "draw.h"
#include "snake.h"

#include <stdbool.h>

/**
 * @brief Checks if any part of the snake collides with a point.
 * @param _Snake The snake.
 * @param _Point The point.
 * @return True if they collide, otherwise false.
 */
bool collision_point(snake_part* _Snake, point _Point);

/**
 * @brief Checks if the snake head collides with any segment of itself.
 * @param _Snake The snake.
 * @return True if they collide, otherwise false.
 */
bool collision_self(snake_part* _Snake);

/**
 * @brief Checks if the snake collides with a boundary.
 * @param _Snake The snake.
 * @param _Screen The screen where the snake is drawn.
 * @return True if they collide, otherwise false.
 */
bool collision_boundary(snake_part* _Snake, screen* _Screen);

#endif // !__COLLISION_H__