int pinSubir = 20;  // Pin para dirección "subir"
int pinBajar = 21;  // Pin para dirección "bajar"

void setup() {
  pinMode(pinSubir, OUTPUT);
  pinMode(pinBajar, OUTPUT);
  
  // Iniciamos la comunicación serial
  Serial.begin(9600);
  
  // Inicializamos ambos apagados
  digitalWrite(pinSubir, LOW);
  digitalWrite(pinBajar, LOW);
  Serial.println("Motor quieto");
}

void loop() {
  // --- Girar hacia arriba ---
  digitalWrite(pinSubir, HIGH);
  digitalWrite(pinBajar, LOW);
  Serial.println("Motor subiendo...");
  delay(2000);

  // --- Detener ---
  digitalWrite(pinSubir, LOW);
  digitalWrite(pinBajar, LOW);
  Serial.println("Motor quieto");
  delay(1000);

  // --- Girar hacia abajo ---
  digitalWrite(pinSubir, LOW);
  digitalWrite(pinBajar, HIGH);
  Serial.println("Motor bajando...");
  delay(2000);

  // --- Detener ---
  digitalWrite(pinSubir, LOW);
  digitalWrite(pinBajar, LOW);
  Serial.println("Motor quieto");
  delay(1000);
}
