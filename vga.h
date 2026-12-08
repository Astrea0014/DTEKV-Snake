#ifndef __VGA_H__
#define __VGA_H__

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Represents some details about the screen.
 */
typedef struct {
    /**
     * @brief Represents the length in pixels of a side of
     *        an on screen tile.
     * @attention This property needs to be set before the
     *            instance is passed to 'vga_init'.
     */
    uint8_t _TileSideLength;
    
    /**
     * @brief Represents the width of the screen, in pixels.
     */
    uint16_t _ScreenWidth;

    /**
     * @brief Represents the height of the screen, in pixels.
     */
    uint16_t _ScreenHeight;

    /**
     * @brief Represents the logical width in tiles. Derived from _ScreenWidth and _TileSideLength.
     */
    uint16_t _LogicalWidth;

    /**
     * @brief Represents the logical height in tiles. Derived from _ScreenHeight and _TileSideLength.
     */
    uint16_t _LogicalHeight;

    /**
     * @brief Points to the current back buffer for writing.
     */
    volatile uint8_t* _ScreenBuffer;

    /**
     * @brief The size of the screen buffer in bytes.
     */
    uint32_t _ScreenSize;
} screen;

/**
 * @brief Initializes the renderer.
 * @param[out] _Screen A pointer to an empty buffer to receive the screen details.
 */
void vga_init(screen* _Screen);

/**
 * @brief Clears the back buffer.
 * @param[in,out] _Screen A pointer to the screen buffer to clear.
 */
void vga_cls(screen* _Screen);

/**
 * @brief Swaps the currently active screen buffer.
 * @param[in,out] _Screen A reference to the screen to swap the buffer. 
 */
void vga_swap(screen* _Screen);

/**
 * @brief Debug function that can be used to check whether the provided screen buffer is the active one.
 * @param[in] _ScreenBuffer A pointer to the screen buffer to check against.
 * @return Whether the provided screen buffer is the active screen buffer.
 */
bool _vga_is_active(uint8_t* _ScreenBuffer);

/**
 * @brief Gets the swap status bit from the status register in the VGA controller.
 * @return true/SET if a swap is pending, false/UNSET if a swap is completed.
 */
bool _vga_swap_status();

#endif // !__VGA_H__