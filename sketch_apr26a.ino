const int lm35Pin = A0;      // Broche analogique pour le LM35
const int buzzerPin = 7;     // Broche numérique pour le buzzer
float temperature;           // Variable pour stocker la température
bool hasBuzzerSounded = false; // Variable pour suivre si le buzzer a déjà sonné

void setup() {
  pinMode(buzzerPin, OUTPUT);  // Configurer le buzzer en sortie
  Serial.begin(9600);          // Démarrer la communication série
  Serial.println("Démarrage du moniteur de température...");
}

void loop() {
  // Lire la valeur analogique du LM35
  int valeurAnalogique = analogRead(lm35Pin);
  
  // Convertir la valeur en température (10mV par °C, résolution 10 bits)
  temperature = (valeurAnalogique * 5.0 / 1023) * 100;
  
  // Afficher la température sur le moniteur série
  Serial.print("Température : ");
  Serial.print(temperature);
  Serial.println(" °C");
  
  // Vérifier si la température atteint ou dépasse 50°C
  if (temperature >= 50 && !hasBuzzerSounded) {
    Serial.println("ALERTE : Température critique !"); // Message d'alerte
    digitalWrite(buzzerPin, HIGH);  // Activer le buzzer
    delay(3000);                    // Sonner pendant 3 secondes
    digitalWrite(buzzerPin, LOW);   // Désactiver le buzzer
    hasBuzzerSounded = true;        // Empêcher de sonner à nouveau
  } 
  
  // Réinitialiser l'alarme si la température redescend en dessous de 30°C
  if (temperature < 30) {
    hasBuzzerSounded = false;
    Serial.println("Température revenue à la normale."); // Message de retour à la normale
  }
  
  delay(1000);  // Attendre 1 seconde entre chaque lecture
}