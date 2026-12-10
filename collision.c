#include "collision.h"

// In order for this function to be usable for spawning apples,
// it needs to check every segment of the snake.
bool collision_point(snake_part* _Snake, point _Point) {
    if (!_Snake)
        return false;

    do {
        if (_Snake->_Point._X == _Point._X &&
            _Snake->_Point._Y == _Point._Y)
            return true;

        _Snake = _Snake->_Next;
    } while (_Snake);
    
    return false;
}

bool collision_self(snake_part* _Snake) {
    // Checks if the head collides with any other part of the body.
    return collision_point(_Snake->_Next, _Snake->_Point);
}

// Since every segment inherits the position of the head, only the head matters here.
bool collision_boundary(snake_part* _Snake, screen* _Screen) {
    if (_Snake->_Point._X < 0)
        return true;
    if (_Snake->_Point._X >= _Screen->_LogicalWidth)
        return true;

    if (_Snake->_Point._Y < 0)
        return true;
    if (_Snake->_Point._Y >= _Screen->_LogicalHeight)
        return true;

    return false;
}