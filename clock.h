#ifndef __CLOCK_H__
#define __CLOCK_H__

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Initializes and starts the timer.
 * @param _TimeoutMs The number of milliseconds to wait between each tick.
 */
void clock_init(uint32_t _TimeoutMs);

/**
 * @brief Checks whether the clock has ticked yet. Returns immediately.
 * @return True if the clock has recently ticked, otherwise false.
 */
bool clock_tick();

/**
 * @brief Should only be called from the handle_interrupt routine. Checks and handles timeout interrupts.
 */
void clock_oninterrupt();

#endif // !__CLOCK_H__