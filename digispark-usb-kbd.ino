
/* This program is for the Digispark (ATTiny85 MCU) USB board.
 * 
 * This acts like a USB keyboard and presses ENTER whenever P0 is pulled to GND.
 */


#include "DigiKeyboard.h"


#define DEBOUNCE_DELAY 2000
#define PIN_LED 1     /* Model A had LED on GPIO1 */
#define PIN_BUTTON 0  /* GPIO0 for button input */
int button = 1;
int button_old = 1;
int debounce = 0;

void setup() {
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, HIGH);
  pinMode(PIN_BUTTON, INPUT);
  digitalWrite(PIN_BUTTON, HIGH);   // enable weak pullup
  DigiKeyboard.sendKeyStroke(0);    // Send an initial keystroke to force it to enumerate as HID
}


void loop() { 
  debounce++;
  if (debounce < DEBOUNCE_DELAY)
    return;
  debounce = 0;
    
  button = digitalRead(PIN_BUTTON);
  digitalWrite(PIN_LED, button);
  
  // Check when button is pressed. Pulls to GND when pressed.
  if (button == button_old)
    return;
  button_old = button;
  if (button == HIGH)   // button was released
    return;

  digitalWrite(PIN_LED, button);
  // this is generally not necessary but with some older systems it seems to
  // prevent missing the first character after a delay:
  DigiKeyboard.sendKeyStroke(0);
  
  // Type out this string letter by letter on the computer (assumes US-style
  // keyboard)
  DigiKeyboard.println("");
}
