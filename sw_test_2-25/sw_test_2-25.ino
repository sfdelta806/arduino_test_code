int cycleUp = 53;
int cycleDown = 52;
int upVal = 0;
int downVal = 0;
int cycleCount = 1;
int buttonStateUp=0;
int buttonStateDown=0;
int lastButtonStateUp = 0;
int lastButtonStateDown = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(cycleUp, INPUT);
  pinMode(cycleDown, INPUT);
  Serial.begin(9600);
}


void loop() {
  // put your main code here, to run repeatedly

    if (buttonStateUp != lastButtonStateUp) {
     upVal = digitalRead(cycleUp);
         if (upVal==LOW) {
           cycleCount++;
         }
    }
    lastButtonStateUp = digitalRead(cycleUp);

    if (buttonStateDown != lastButtonStateDown) {
     downVal = digitalRead(cycleDown);
         if (downVal==LOW) {
          cycleCount--; 
         }
    }
    lastButtonStateDown = digitalRead(cycleDown);
     
    Serial.print(cycleCount);    
}

