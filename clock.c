#include "clock.h"

#define TIMER_REGISTER_BASE 0x04000020

/* The status register.
 * Bit 0: SET when timeout triggers an interrupt.
 * Needs to be set to 0 after acknowledgning an interrupt happening.
 */
#define TIMER_STATUS         *( volatile uint16_t* )( TIMER_REGISTER_BASE + 0x00 )

/* The timer control register.
 * Bit 0: SET starts the timer.
 * Bit 1: SET restarts the timer after each timeout.
 * Bit 2: SET generates an interrupt on every timeout.
 */
#define TIMER_CONTROL       *( volatile uint16_t* )( TIMER_REGISTER_BASE + 0x04 )

/* The amount of clock cycles it takes for the timer to timeout.
 * Since the DTEK-V board aspires to run at 30 MHz (30 000 000 Hz), 1ms is about 30 000 cycles.
 */
#define TIMER_PERIOD_LOW    *( volatile uint16_t* )( TIMER_REGISTER_BASE + 0x08 )
#define TIMER_PERIOD_HIGH   *( volatile uint16_t* )( TIMER_REGISTER_BASE + 0x0C )

#define CYCLE_FREQUENCY     30000000

#include "io.h"

void clock_init(uint32_t _TimeoutMs) {    
    uint32_t timeout = _TimeoutMs * (CYCLE_FREQUENCY / 1000);   // Period is cycles per second, divided by 1000 to get cycles per ms,
                                                                // and then multiplied by the provided timeout.

    TIMER_PERIOD_LOW = timeout & 0xFFFF;
    TIMER_PERIOD_HIGH = timeout >> 0x10;
    TIMER_STATUS = 0;                                       // Set to zero in order to initialize a deterministic value.

    TIMER_CONTROL = 0b0111;                                 // SET bit 0, 1 and 2 for cyclic behavior with interrupts.
                                                            // This starts the timer.
}

// Save the tick state globally. Volatile is important here as
// an interrupt can happen at any time.
volatile bool tick = false;

bool clock_tick(void) {
    if (tick) {         // If a timeout happened recently.
        tick = false;   // Reset its state.
        return true;    // Indicate that a tick occurred.
    }

    return false;       // Else indicate no tick occurred.
}

void clock_oninterrupt(void) {
    if (TIMER_STATUS & 1) {  // Checks if the source of the interrupt was the timer.
        tick = true;        // If so, set the tick state.
        TIMER_STATUS = 0;    // Clear the event.
    }
}