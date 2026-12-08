#include "vga.h"

#include "io.h"

/* Since the screen buffers are pre allocated,
   this is the only available resolution. */
#define DISPLAY_WIDTH   320
#define DISPLAY_HEIGHT  240

/* All addresses for different VGA stuff. */
#define VGA_CONTROLLER_DMA_BASE 0x04000100
/* Represents the active screen buffer.
 * Can be read from to obtain the address of the
   currently active screen buffer.
 * Can be written to in order to trigger the VGA
   controller to swap the active and back buffers.
 */
#define VGA_ACTIVE_BUFFER       *( volatile uint32_t* )( VGA_CONTROLLER_DMA_BASE + 0x00 )
/* Represents the back buffer.
 * Can be read from to obtain the address of the
   currently set back buffer.
 * Can be written to in order to set the back buffer.
 */
#define VGA_BACK_BUFFER         *( volatile uint32_t* )( VGA_CONTROLLER_DMA_BASE + 0x04 )
/* Represents the screen resolution.
 * X/Width is represented by bits 0-15.
 * Y/Height is represented by bits 16-31.
 * This register is read only.
 */
#define VGA_RESOLUTION_BASE     ( VGA_CONTROLLER_DMA_BASE + 0x08 )
#define VGA_RESOLUTION_X       *( volatile uint16_t* )( VGA_RESOLUTION_BASE )
#define VGA_RESOLUTION_Y       *( volatile uint16_t* )( VGA_RESOLUTION_BASE + 0x04 )
/* Represents the current buffer status.
 * Only really useful checking bit 0, that indicates whether a swap
   is pending or whether one has already happened.
   SET      = Swap pending
   UNSET    = Swap done
 */
#define VGA_STATUS              ( VGA_CONTROLLER_DMA_BASE + 0x0C )
#define VGA_STATUS_SWAP_PENDING !!( *( volatile uint8_t* )VGA_STATUS & 1 )

/* The first display buffer. */
#define VGA_DISPLAY_BUFFER_1    0x08000000
/* The second display buffer, which is located 320 * 240
   consecutive bytes after the first one.
 */
#define VGA_DISPLAY_BUFFER_2    ( VGA_DISPLAY_BUFFER_1 + ( DISPLAY_WIDTH * DISPLAY_HEIGHT ) )

void vga_init(screen* _Screen) {
    // I have no idea whatsoever but this code here makes it so that
    // the buffer switching does work, and makes it so that the first
    // buffer does not lose a zero when switching???
    // -- DO NOT REMOVE --
    VGA_BACK_BUFFER = VGA_DISPLAY_BUFFER_1;
    VGA_ACTIVE_BUFFER = 1;

    while (VGA_STATUS_SWAP_PENDING) { }

    VGA_BACK_BUFFER = VGA_DISPLAY_BUFFER_2;
    // -- !DO NOT REMOVE --

    _Screen->_ScreenWidth = DISPLAY_WIDTH;
    _Screen->_ScreenHeight = DISPLAY_HEIGHT;
    _Screen->_LogicalWidth = _Screen->_ScreenWidth / _Screen->_TileSideLength;
    _Screen->_LogicalHeight = _Screen->_ScreenHeight / _Screen->_TileSideLength;
    _Screen->_ScreenBuffer = (uint8_t*)VGA_DISPLAY_BUFFER_2;
    _Screen->_ScreenSize = _Screen->_ScreenWidth * _Screen->_ScreenHeight;
}

void vga_cls(screen* _Screen) {
    for (uint32_t i = 0; i < _Screen->_ScreenSize; i++)
        _Screen->_ScreenBuffer[i] = 0;
}

void vga_swap(screen* _Screen) {
    VGA_ACTIVE_BUFFER = 1;
    while (VGA_STATUS_SWAP_PENDING) { }

    _Screen->_ScreenBuffer = (volatile uint8_t*)VGA_BACK_BUFFER;
}