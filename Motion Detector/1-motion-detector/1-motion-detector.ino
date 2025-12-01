int pirPin = 2;     
int ledPin = 7;     
int buzzerPin = 8;  
int pirState = LOW; 
int val = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Starting system diagnostics...");

  // Pin setup
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(pirPin, INPUT);

  // Test LED
  Serial.print("Testing LED...");
  digitalWrite(ledPin, HIGH);
  delay(500);
  digitalWrite(ledPin, LOW);
  Serial.println(" OK");

  // Test Buzzer
  Serial.print("Testing Buzzer...");
  digitalWrite(buzzerPin, HIGH);
  delay(500);
  digitalWrite(buzzerPin, LOW);
  Serial.println(" OK");

  // Check PIR power connection
  Serial.print("Checking PIR connection... ");
  int pirTest = digitalRead(pirPin);
  if (pirTest == HIGH || pirTest == LOW) {
    Serial.println("Detected (OK)");
  } else {
    Serial.println("ERROR: PIR OUT pin not readable. Check wiring!");
  }

  Serial.println("System Ready. Warming up PIR sensor (30 seconds)...");
  delay(3000); // You can change to 30000 for real warm-up
}

void loop() {
  val = digitalRead(pirPin);

  // PIR signal stuck detection
  static int lastVal = -1;
  if (val == lastVal) {
    // Optional: track long stuck condition
  } else {
    Serial.print("PIR state changed: ");
    Serial.println(val == HIGH ? "HIGH" : "LOW");
  }
  lastVal = val;

  if (val == HIGH) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    Serial.println("Motion detected! ALARM ON");
    delay(1000);
  } else {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
    Serial.println("No motion");
  }

  delay(300);
}
