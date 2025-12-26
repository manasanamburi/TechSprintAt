int alcoholPin = A0;
int buzzer = 8;
int relay = 9;
int engineLED = 7;

int threshold = 500;
unsigned long startTime = 0;
bool warningStarted = false;
bool engineStopped = false;

void setup() {
  pinMode(buzzer, OUTPUT);
  pinMode(relay, OUTPUT);
  pinMode(engineLED, OUTPUT);

  
  digitalWrite(relay, HIGH);      
  digitalWrite(engineLED, HIGH);  

  Serial.begin(9600);
}

void loop() {
  int alcoholValue = analogRead(alcoholPin);
  Serial.println(alcoholValue);

  
  if (alcoholValue > threshold && !engineStopped) {

    digitalWrite(buzzer, HIGH);  

    if (!warningStarted) {
      startTime = millis();     
      warningStarted = true;
    }

    
    if (millis() - startTime >= 5000) {
      digitalWrite(relay, LOW);     
      digitalWrite(engineLED, LOW); 
      digitalWrite(buzzer, HIGH);   
      engineStopped = true;
    }
  }

  
  if (alcoholValue < threshold - 50) {  
    warningStarted = false;
    engineStopped = false;

    digitalWrite(buzzer, LOW);
    digitalWrite(relay, HIGH);      
    digitalWrite(engineLED, HIGH);
  }

  delay(200);
}
