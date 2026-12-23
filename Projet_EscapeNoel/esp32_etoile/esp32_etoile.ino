// Capteur reed : GPIO 27 et GND. Bouton d'aide : GPIO 26 et GND.
// DEL : GPIO 25 (pour un ruban, passer par un MOSFET avec sa propre alimentation).
const int REED = 27, BOUTON = 26, DEL = 25;
int avantReed = HIGH, avantBouton = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(REED, INPUT_PULLUP);
  pinMode(BOUTON, INPUT_PULLUP);
  pinMode(DEL, OUTPUT);
}

void loop() {
  int reed = digitalRead(REED), bouton = digitalRead(BOUTON);
  if (reed == LOW && avantReed == HIGH) Serial.println("STAR");
  if (bouton == LOW && avantBouton == HIGH) Serial.println("HELP");
  avantReed = reed;
  avantBouton = bouton;

  if (Serial.available()) {
    String ordre = Serial.readStringUntil('\n');
    if (ordre == "LED 1") digitalWrite(DEL, HIGH);
    if (ordre == "LED 0") digitalWrite(DEL, LOW);
  }
  delay(50);
}
