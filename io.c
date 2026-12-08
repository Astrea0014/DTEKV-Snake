#include "io.h"

#define GPIO_BASE               0x040000E0
#define GPIO_DATA               *( volatile uint32_t* )( GPIO_BASE + 0x00 )
#define GPIO_DIRECTION          *( volatile uint32_t* )( GPIO_BASE + 0x04 )

// Honorable mention:
#define GPIO_TEST(pin)          !!( GPIO_DATA & ( 1 << pin ) )

/* Bits for the seven segment display.
 * Note that setting a bit in the GPIO ends up
   turning off the corresponding segment LED.
 */
#define SEGMENT_TOP             ( 1 << 0 )
#define SEGMENT_TOP_RIGHT       ( 1 << 1 )
#define SEGMENT_BOTTOM_RIGHT    ( 1 << 2 )
#define SEGMENT_BOTTOM          ( 1 << 3 )
#define SEGMENT_BOTTOM_LEFT     ( 1 << 4 )
#define SEGMENT_TOP_LEFT        ( 1 << 5 )
#define SEGMENT_MIDDLE          ( 1 << 6 )
#define SEGMENT_DOT             ( 1 << 7 )

/* Predefined bits for displaying different numbers. */
#define DIGIT_BLANK             0xFF
#define DIGIT_0                 ( SEGMENT_MIDDLE | SEGMENT_DOT )
#define DIGIT_1                 ( SEGMENT_TOP | SEGMENT_BOTTOM | SEGMENT_BOTTOM_LEFT | SEGMENT_TOP_LEFT | SEGMENT_MIDDLE | SEGMENT_DOT )
#define DIGIT_2                 ( SEGMENT_BOTTOM_RIGHT | SEGMENT_TOP_LEFT | SEGMENT_DOT )
#define DIGIT_3                 ( SEGMENT_BOTTOM_LEFT | SEGMENT_TOP_LEFT | SEGMENT_DOT )
#define DIGIT_4                 ( SEGMENT_TOP | SEGMENT_BOTTOM | SEGMENT_BOTTOM_LEFT | SEGMENT_DOT )
#define DIGIT_5                 ( SEGMENT_TOP_RIGHT | SEGMENT_BOTTOM_LEFT | SEGMENT_DOT )
#define DIGIT_6                 ( SEGMENT_TOP_RIGHT | SEGMENT_DOT )
#define DIGIT_7                 ( SEGMENT_BOTTOM | SEGMENT_BOTTOM_LEFT | SEGMENT_TOP_LEFT | SEGMENT_MIDDLE | SEGMENT_DOT )
#define DIGIT_8                 ( SEGMENT_DOT )
#define DIGIT_9                 ( SEGMENT_BOTTOM_LEFT | SEGMENT_DOT )
#define DIGIT_A                 ( SEGMENT_BOTTOM | SEGMENT_DOT )
#define DIGIT_B                 ( SEGMENT_TOP | SEGMENT_TOP_RIGHT | SEGMENT_DOT )
#define DIGIT_C                 ( SEGMENT_TOP_RIGHT | SEGMENT_BOTTOM_RIGHT | SEGMENT_MIDDLE | SEGMENT_DOT )
#define DIGIT_D                 ( SEGMENT_TOP | SEGMENT_TOP_LEFT | SEGMENT_DOT )
#define DIGIT_E                 ( SEGMENT_TOP_RIGHT | SEGMENT_BOTTOM_RIGHT | SEGMENT_DOT )
#define DIGIT_F                 ( DIGIT_E | SEGMENT_BOTTOM )

/**
 * @brief An array of all digits in order to access the bitset by runtime index.
 */
static const uint8_t _Digits[] = { DIGIT_0, DIGIT_1, DIGIT_2, DIGIT_3, DIGIT_4, DIGIT_5, DIGIT_6, DIGIT_7, DIGIT_8, DIGIT_9, DIGIT_A, DIGIT_B, DIGIT_C, DIGIT_D, DIGIT_E, DIGIT_F };

#define DISPLAY_BASE            0x04000050
#define DISPLAY(x)              ( DISPLAY_BASE + ( 0x10 * x ) )
#define DISPLAY_DATA(x)        *( volatile uint8_t* ) DISPLAY( x )

bool is_button_down(uint8_t _Button) {
    if (_Button == BUTTON_NONE)
        return false;
    
    return GPIO_DATA & _Button;
}

uint8_t get_button_states() {
    // Masks off the first four bits, as they are the
    // only relevant data here.
    return GPIO_DATA & 0xF;
}

uint32_t intpow(uint32_t base, uint32_t exp) {
    if (exp == 0)
        return 1;
    
    uint32_t result = base;

    for (uint32_t i = 1; i < exp; i++)
        result *= base;

    return result;
}

void display_number(uint32_t _Number) {
    // Six iterations for six displays.
    for (int i = 0; i < 6; i++) {
        // Simple exponent/power of.
        // Elected to implement our own because standard lib only
        // has floating point versions.
        uint32_t pow = intpow(10, i);

        // If the next result of pow is larger than the original
        // number, all remanining digit operations will be zero.
        // So instead, turn off the display.
        if (pow > _Number) {
            DISPLAY_DATA(i) = DIGIT_BLANK;
            continue;
        }
        
        // Extracts a single digit from the number by using
        // integer division to truncate all numbers smaller than
        // pow and truncating any numbers above 10 after that.
        uint32_t digit = (_Number / pow) % 10;

        // Sets the display data of display i to the correct bit flags,
        // as digit now represents a singular digit 0-9.
        DISPLAY_DATA(i) = _Digits[digit];
    }
}

void display_hex(uint32_t _Number) {
    for (int i = 0; i < 6; i++) {
        uint32_t pow = intpow(0x10, i);

        if (pow > _Number) {
            DISPLAY_DATA(i) = DIGIT_BLANK;
            continue;
        }

        uint32_t digit = (_Number / pow) % 0x10;
        DISPLAY_DATA(i) = _Digits[digit];
    }
}