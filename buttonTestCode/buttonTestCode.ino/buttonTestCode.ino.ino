constexpr int BLUE_BUTTON_PIN =44;
// this constant won't change:
struct ButtonState
{

  ButtonState(int buttonPinId)
  {
    m_button_pin = buttonPinId;
    pinMode(buttonPinId, INPUT);
    digitalWrite(buttonPinId, HIGH);
  }

  int PollButton()const
  {
     return digitalRead(m_button_pin);
  }
  
  private:
    
    int m_button_pin;
    unsigned long m_lastChangeTicks;  
    
};
int poll_button(int buttonToPoll);
ButtonState BLUE_BUTTON(44);



// Variables will change:
int buttonPushCounter = 0;   
int buttonState = 0;         
int lastButtonState = 0;     
const int BLUE_PIN = 48;

void setup()
{
    Serial.begin(9600);
}

void loop() {

  delay(500);
  const int state = BLUE_BUTTON.PollButton();
  switch (state)
  {
    case HIGH:
      Serial.println("Blue button is high.");
      break;
     case LOW:
     Serial.println("Blue button is low.");
     break;
     default:
      Serial.println("Blue button is undefined state");
      break;
  }
  
}



/*  // read the pushbutton input pin:
  buttonState = digitalRead(BLUE_PIN);
  Serial.println(now());
  // compare the buttonState to its previous state
   delay(250);
   
  if (buttonState != lastButtonState) {
    // if the state has changed, increment the counter

    if (buttonState == LOW) {
      // if the current state is HIGH then the button went from off to on:
      Serial.println("on");
    } else {
      // if the current state is LOW then the button went from on to off:
      Serial.println("off");
    }
  }
  // save the current state as the last state, for next time through the loop
  lastButtonState = buttonState;*/
