#include "snake.h"

#define SNAKE_SDRAM_LOCATION 0x00010000

snake_part* _snake_new_part() {
    static uint32_t offset = 0;

    snake_part* part = (snake_part*)(SNAKE_SDRAM_LOCATION + offset);
    offset += sizeof(snake_part);
    
    for (int i = 0; i < sizeof(part); i++)
        ((uint8_t*)part)[i] = 0;

    return part;
}

snake_part* _snake_second_last(snake_part* _Snake) {
    while (1) {
        if (_Snake->_Next && !_Snake->_Next->_Next)
            return _Snake;
        _Snake = _Snake->_Next;
    }
}

/**
 * @brief Sums the points and stores the result in point 1.
 * @param[in,out] _Point1 The first point, and the location to store the new point.
 * @param[in] _Point2 The second point. 
 */
void sum_point(point* _Point1, point* _Point2) {
    _Point1->_X += _Point2->_X;
    _Point1->_Y += _Point2->_Y;
}

void snake_init(screen* _Screen, snake_part** _Snake) {
    snake_part* part = _snake_new_part();
    
    // Places the snake in the middle.
    point pt = { _Screen->_LogicalWidth / 2, _Screen->_LogicalHeight / 2 };
    part->_Next = _snake_new_part();
    part->_Point = pt;

    *_Snake = part;
    part = part->_Next;

    part->_Point = pt;
    part->_Point._X++;
}

void snake_advance(snake_part** _Snake, point _Direction) {
    snake_part* currentFirst = *_Snake;                         // Store the address of the currently first element.

    snake_part* secondLast = _snake_second_last(currentFirst);  // Find the second last element.
    snake_part* currentLast = secondLast->_Next;                // Store the address of the last element.
    secondLast->_Next = (snake_part*)0;                         // Set the second last's next element to zero,
                                                                // making it the new last element.

    currentLast->_Point = currentFirst->_Point;                 // Set the last element point, that is now not part
                                                                // of the chain, to the currently first elements position.
    sum_point(&currentLast->_Point, &_Direction);               // Adds dx to x and dy to y.

    currentLast->_Next = currentFirst;                          // Set the currently free elements next element to the
                                                                // first element, now making this the new first element.
    *_Snake = currentLast;                                      // Overwrite the pointer to the first element.

    // This entire function is made so that the tail element, which is being removed, is repurposed into the new head
    // element. The reason for doing it this way as opposed to just using an array is to only have to change two elements
    // every frame the snake moves, because the order of the positions in the snake is not dependent on the memory being
    // contingent.
}

void snake_append(snake_part** _Snake, point _Direction) {
    snake_part* currentFirst = *_Snake;
    
    snake_part* newFirst = _snake_new_part();
    newFirst->_Next = currentFirst;

    newFirst->_Point = currentFirst->_Point;
    sum_point(&newFirst->_Point, &_Direction);

    *_Snake = newFirst;

    // This function is much simpler than the advance one, as it just appends to the head, which has the rest of the snake
    // standing still for one frame.
}

void snake_draw(screen* _Screen, snake_part* _Snake) {
    do {
        draw_circle_pt(_Screen, &_Snake->_Point, COLOR_SNAKE);
        _Snake = _Snake->_Next;
    } while (_Snake);
}