#include <TM1637Display.h>

//ena from the stepper controller is not used
//stepper variables
const bool HIGH_IS_FORWARDS = true;
bool setToForwards = HIGH_IS_FORWARDS;
const int PULSE_DELAY_MICROSECONDS = 375;
const int PULSES_PER_REV = 200; 
int PUL = 26;
int DIR = 30;
int loopCounter;
const int upButtonPin = 52;  
const int dnButtonPin = 48;
const int stButtonPin = 44; 
 
// button states
int upButtonState = 0;         
int upLastButtonState = 0; 
int dnButtonState = 0;         
int dnLastButtonState = 0; 
int stButtonState = 0;         
int stLastButtonState = 0; 

// digital display
#define CLK 41
#define DIO 35
TM1637Display display(CLK, DIO);

//system variables
int cycleCount = 8;

    void setup() {
      pinMode(upButtonPin, INPUT);
      pinMode(dnButtonPin, INPUT);
      pinMode(stButtonPin, INPUT);
      display.setBrightness(0x0a); //max brightness
      display.showNumberDec(cycleCount);
      setup_motor();
      Serial.begin(9600);
    }


void loop() {
    upButtonState = digitalRead(upButtonPin);
    dnButtonState = digitalRead(dnButtonPin);
    stButtonState = digitalRead(stButtonPin);

    delay(50);    
    if (upButtonState != upLastButtonState) {
      if (upButtonState == HIGH) { cycleCount++; }
      Serial.println(upButtonState);
      display.showNumberDec(cycleCount);
      upLastButtonState = upButtonState;
    }

    if (dnButtonState != dnLastButtonState) {
      if (dnButtonState == HIGH) { cycleCount--; }
      Serial.println(dnButtonState);
      display.showNumberDec(cycleCount);
      dnLastButtonState = dnButtonState;
    }

   if (stButtonState != stLastButtonState) {
      if (stButtonState == HIGH) { startMotor(cycleCount); }
      Serial.println(stButtonState);
      stLastButtonState = stButtonState;
    }    
    display.showNumberDec(cycleCount);

}



void startMotor(int cycleCount) {
//one revolution = 16, cycles * 16 for spin count
    int numRevs = cycleCount * 16;
    spin_motor(numRevs);
    delay(2000);
 }

void pulse_motor() {
    digitalWrite(PUL, HIGH);
    delayMicroseconds(PULSE_DELAY_MICROSECONDS);
    digitalWrite(PUL, LOW);
    delayMicroseconds(PULSE_DELAY_MICROSECONDS);
 }

void spin_motor(int num_revs) {
    int numPulses = num_revs * PULSES_PER_REV;
    for (int i = 0; i < numPulses; i++) {
       pulse_motor();
    }
 }

void setup_motor() {
   pinMode(PUL, OUTPUT);
   pinMode(DIR, OUTPUT);
   digitalWrite(DIR, HIGH_IS_FORWARDS ? HIGH : LOW);
   setToForwards = true;  
  }
