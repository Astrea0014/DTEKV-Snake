#include "draw.h"

#include <math.h>

void _draw(screen* _Screen, uint8_t _X, uint8_t _Y, uint8_t _Color, uint8_t* _Mask) {
    for (uint8_t i = 0; i < _Screen->_TileSideLength; i++)
        for (uint8_t j = 0; j < _Screen->_TileSideLength; j++) {
            uint32_t bitIndex = i * _Screen->_TileSideLength + j;
            if (_Mask && !(_Mask[bitIndex / (sizeof(*_Mask) * 8)] & (1 << bitIndex % 8)))
                continue;
            
            _Screen->_ScreenBuffer[
                (_Y * _Screen->_TileSideLength + i) * _Screen->_ScreenWidth + 
                (_X * _Screen->_TileSideLength + j)
            ] = _Color;
        }

    // As the screen buffer is interpreted as a one dimensional array, but the
    // physical representation is in two dimensions, the accessor represents the
    // offset in the Y direction by multiplying it by the width of the Y dimension,
    // in this case the scren width. The X coordinate stays the same, and is added to
    // the Y coordinate to produce the final array index.
}

void draw_square(screen* _Screen, uint8_t _X, uint8_t _Y, uint8_t _Color) {
    _draw(_Screen, _X, _Y, _Color, (uint8_t*)0);
}

void draw_square_pt(screen* _Screen, point* _Point, uint8_t _Color) {
    draw_square(_Screen, _Point->_X, _Point->_Y, _Color);
}

void draw_circle(screen* _Screen, uint8_t _X, uint8_t _Y, uint8_t _Color) {
    float radius = (_Screen->_TileSideLength - 1) / 2.0f;
    
    uint8_t mask[512 / 8];

    for (int i = 0; i < sizeof(mask); i++)
        mask[i] = 0;

    for (int i = 0; i < _Screen->_TileSideLength; i++)
        for (int j = 0; j < _Screen->_TileSideLength; j++) {
            // Distance formula with subtracting both operands by radius
            // as to "center" the middle of the circle.
            float distance = (i - radius) * (i - radius) + 
                             (j - radius) * (j - radius);

            if (distance > (radius - 0.5) * (radius - 0.5))
                continue;
            
            uint32_t bitIndex = i * _Screen->_TileSideLength + j;
            mask[bitIndex / 8] |= (1 << (bitIndex % 8));
        }

    _draw(_Screen, _X, _Y, _Color, mask);
}

void draw_circle_pt(screen* _Screen, point* _Point, uint8_t _Color) {
    draw_circle(_Screen, _Point->_X, _Point->_Y, _Color);
}