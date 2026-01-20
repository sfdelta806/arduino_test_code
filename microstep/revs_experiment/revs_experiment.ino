const int PUL = 26;
const int DIR = 24;
//const int ENA = 22;

void setup()
{
  pinMode(PUL, OUTPUT);
  pinMode(DIR, OUTPUT);
  digitalWrite(PUL, LOW);
  digitalWrite(DIR, LOW);  
  Serial.begin(9600);
}

void pulse_motor()
{
  digitalWrite(DIR, LOW);
  digitalWrite(PUL, HIGH);
}

void loop()
{
  delay(2000);
  Serial.println("Starting forwards");
  for (int i = 0; i < 6400; i++)
  {
    digitalWrite(DIR, LOW);
    digitalWrite(PUL, HIGH);
    delay(1);
    digitalWrite(PUL, LOW);
    delay(1);    
  }
  delay(2000);
  Serial.println("Done forwards, starting  backwards.");
  for (int i=0; i<6400; i++)   //Backward 5000 steps
  {
    digitalWrite(DIR,HIGH);
    digitalWrite(PUL,HIGH);
    delay(1);
    digitalWrite(PUL,LOW);
    delay(1);
  }
  
}
