const bool HIGH_IS_FORWARDS = true;
bool setToForwards = HIGH_IS_FORWARDS;
const int PULSE_DELAY_MICROSECONDS = 375;
const int PULSES_PER_REV = 200; //just a guess
int PUL = 26;
int DIR = 24;
int ENA = 22;
int loopCounter;

void setup_motor();

void spin_motor(int num_revs);

void pulse_motor();

void direction_change();

void setup()
{
  setup_motor();
  Serial.begin(9600);
}

void direction_change()
{
    if (setToForwards) //ok now going to reverse
    {
      int currentSetting = HIGH_IS_FORWARDS ? HIGH : LOW;
      int reverseSetting = HIGH_IS_FORWARDS ? LOW : HIGH;
      digitalWrite(PUL, currentSetting);
      delay(1);
      digitalWrite(PUL, reverseSetting);      
      setToForwards = false;
    }
    else //ok currently forwards so go to reverse
    {
      int currentSetting = HIGH_IS_FORWARDS ? LOW : HIGH;
      int reverseSetting = HIGH_IS_FORWARDS ? HIGH : LOW;
      digitalWrite(PUL, currentSetting);
      delay(1);
      digitalWrite(PUL, reverseSetting);      
      setToForwards = true;
    }
}

void pulse_motor()
{
    digitalWrite(PUL, HIGH);
    delayMicroseconds(PULSE_DELAY_MICROSECONDS);
    digitalWrite(PUL, LOW);
    delayMicroseconds(PULSE_DELAY_MICROSECONDS);
}

void spin_motor(int num_revs)
{
  int numPulses = num_revs * PULSES_PER_REV;
  for (int i = 0; i < numPulses; i++)
  {
    pulse_motor();
  }
}

void setup_motor()
{
  pinMode(PUL, OUTPUT);
  pinMode(DIR, OUTPUT);
  digitalWrite(DIR, HIGH_IS_FORWARDS ? HIGH : LOW);
  setToForwards = true;  
}
void loop()
{
  direction_change();
  int numRevsToTest = 16;
  Serial.println("1 rev");
  spin_motor(numRevsToTest);
  Serial.println("Waiting");
  delay(2000);

}
