// 1. DEFINIREA PINILOR
const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 8;

const int ledVerde1 = 2;
const int ledVerde2 = 3;
const int ledGalben1 = 4;
const int ledGalben2 = 5;
const int ledRosu1 = 6;
const int ledRosu2 = 7;

long durata;
int distanta;

void setup() {
  Serial.begin(9600); 

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  for (int i = 2; i <= 7; i++) {
    pinMode(i, OUTPUT);
  }
}

void loop() {
  // --- CITIREA DISTANȚEI ---
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  durata = pulseIn(echoPin, HIGH);
  distanta = durata * 0.034 / 2;
  
  Serial.print("Distanta: ");
  Serial.print(distanta);
  Serial.println(" cm");


  // --- LOGICA PENTRU LED-URI SUCCESIVE ȘI BUZZER ---
  
  if (distanta > 60) {
    // Peste 60 cm: Totul oprit
    aprindeLeduri(LOW, LOW, LOW, LOW, LOW, LOW);
    noTone(buzzerPin);
  } 
  
  else if (distanta <= 60 && distanta > 50) {
    // Treapta 1 (50-60cm): Primul LED verde
    aprindeLeduri(HIGH, LOW, LOW, LOW, LOW, LOW);
    tone(buzzerPin, 1000); 
    delay(50); 
    noTone(buzzerPin); 
    delay(500); // Beep foarte rar
  } 
  
  else if (distanta <= 50 && distanta > 40) {
    // Treapta 2 (40-50cm): Ambele LED-uri verzi
    aprindeLeduri(HIGH, HIGH, LOW, LOW, LOW, LOW);
    tone(buzzerPin, 1000); 
    delay(50); 
    noTone(buzzerPin); 
    delay(400); // Beep rar
  } 
  
  else if (distanta <= 40 && distanta > 30) {
    // Treapta 3 (30-40cm): Verzi + primul galben
    aprindeLeduri(HIGH, HIGH, HIGH, LOW, LOW, LOW);
    tone(buzzerPin, 1000); 
    delay(50); 
    noTone(buzzerPin); 
    delay(300); // Beep mediu
  } 
  
  else if (distanta <= 30 && distanta > 20) {
    // Treapta 4 (20-30cm): Verzi + ambele galbene
    aprindeLeduri(HIGH, HIGH, HIGH, HIGH, LOW, LOW);
    tone(buzzerPin, 1000); 
    delay(50); 
    noTone(buzzerPin); 
    delay(200); // Beep rapid
  } 
  
  else if (distanta <= 20 && distanta > 10) {
    // Treapta 5 (10-20cm): Verzi + galbene + primul roșu
    aprindeLeduri(HIGH, HIGH, HIGH, HIGH, HIGH, LOW);
    tone(buzzerPin, 1000); 
    delay(50); 
    noTone(buzzerPin); 
    delay(100); // Beep foarte rapid
  } 
  
  else if (distanta <= 10 && distanta > 0) {
    // Treapta 6 (Sub 10cm): Toate LED-urile aprinse (STOP)
    aprindeLeduri(HIGH, HIGH, HIGH, HIGH, HIGH, HIGH);
    tone(buzzerPin, 1000); // Sunet continuu
    delay(50); // Pauză mică pentru stabilitatea senzorului
  }
}

// --- FUNCȚIA AJUTĂTOARE ---
void aprindeLeduri(bool v1, bool v2, bool g1, bool g2, bool r1, bool r2) {
  digitalWrite(ledVerde1, v1);
  digitalWrite(ledVerde2, v2);
  digitalWrite(ledGalben1, g1);
  digitalWrite(ledGalben2, g2);
  digitalWrite(ledRosu1, r1);
  digitalWrite(ledRosu2, r2);
}
