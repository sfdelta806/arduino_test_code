/*
 * Captain Hook
 *
 * Created: 3/28/2016 7:21:00 PM
 * Author : Carrie Sundra
 *
 * Copyright (c) 2016, Alpenglow Yarn.  All rights reserved.
 *
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, 
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, 
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS 
 * OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, 
 * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, 
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */ 

/*
 * The SkeinTwister aka Captain Hook
 *
 * Controls power to a DC motor, based on input from:
 * - Foot pedal (GO)
 * - Firmness knob (STOP SETTING)
 * - Motor current feedback (STOP)
 *
 * Based on ATTiny85 processor, 8 pins
 * Default is internal oscillator set to 8 MHz
 * Divided down to run at 1 MHz
 *
 * Pin 1 - Reset
 * Pin 2 - PB3 - Output to FET
 * Pin 3 - PB4 - Output to LED
 * Pin 4 - GND
 * Pin 5 - AIN0 - Input, motor current
 * Pin 6 - AIN1 - Input, firmness knob
 * Pin 7 - INT0 - Input, foot pedal
 * Pin 8 - 5V
 *
 *
 */


#define F_CPU 1000000UL				// Main CPU Clock: 1 MHz, needs to be declared before delay.h

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/power.h>

static inline void initFootPedal (void) {
	PORTB |= (1 << PB2);			// sets pull-up to VCC
	MCUCR |= (1 << ISC01);			// INT0 triggers on falling edge
	GIMSK |= (1 << INT0);			// enables INT0
};

static inline void initAC (void) {	
	DIDR0 |= (1 << AIN1D) | (1 << AIN0D);	// disables digital input buffers on comparator pins (reduces power)
	ACSR |= (1 << ACIS1) | (1 << ACIS0);	// sets comparator interrupt to rising edge
	ACSR |= (1 << ACIE);					// enables comparator interrupt (separate call)
}

static inline void initOutputs (void) {
	DDRB |= (1 << PB3) | (1 << PB4);		// sets FET and LED pins 2, 3 to outputs
}

static inline void initLEDtimer (void) {
	TCCR1 |= (1 << CS13) | (1 << CS12);		// sets to F_CPU/2048, every full cycle is ~ 0.5s
	GTCCR |= (1 << COM1B0);					// connects output to OC1B line (PB4) and toggles on match
	OCR1B = 255;							// 2x OCR1B = milliseconds LED on/off time
	OCR1C = 255;							// resets timer at OCR1C, maybe not needed
}

static inline void initDebounceTimer (void) {
	TCCR0A = 0;								// no outputs connected, normal count-up mode
	TIMSK |= (1 << OCIE0A);					// enable interrupt
	OCR0A = 30;								// debounce time in ms
}

ISR(INT0_vect) {
	TCNT0 = 0;				// clears debounce timer
	TCCR0B |= (1 << CS02) | (1 << CS00);	// sets clock to /1024 (1 MHz, 1 tick is about 1 ms)
	
}

ISR(ANA_COMP_vect) {
	PORTB &= ~(1 << PB3);	// Turns off FET when current setting is reached
}

ISR(TIMER0_COMPA_vect) {
	TCCR0B &= ~((1 << CS02) | (1 << CS00));				// Stops timer
	if (bit_is_clear(PINB, PB2)) PORTB ^= (1 << PB3);	// Toggles motor FET
}

/*
Loop is completely interrupt-based.
Foot pedal interrupt turns on the motor.
Foot pedal interrupt turns off the motor - or - 
Comparator interrupt turns off the motor when the desired twist firmness is reached.
 - inputs to the comparator are motor current and firmness knob/trim pot setting.
 
 Future additions:
- Soft start to minimize initial current spike.  Will also allow a lower knob setting.
- Possibly a timer to shut off the motor after X seconds, just for a backup. 
*/

int main(void)
{
    initFootPedal();
	initAC();
	initOutputs();
	initLEDtimer();
	initDebounceTimer();
	
	sei();
	
    while (1) 
    {
    }
}

