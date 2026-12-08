# Snake

This is a snake game for the DTEK-V board using VGA as output, the seven segment displays for displaying score, and GPIO for input.

This project was made by Douglas Lyman and Agnes Lind.

## Compilation

## GPIO

The GPIO pins are used in combination with tactile buttons on an external breadbord for game input.
Pins 0-3 are used for such purposes where pin 0 is left, pin 1 is right, pin 2 is up and pin 3 is down.

Consequently, these pins are located at the very left hand side of the GPIO port.
Pin 0 is located in the bottom left corner, pin 1 is located in the top left corner, pin 2 is located to the right of pin 0, and pin 3 is located to the right of pin 1.