#define TRIG 10
#define ECHO 9

float x1 = 0;  // Distancia en reposo
float x2 = 0;  // Distancia estirada
float diferencia = 0;  // Elongación del resorte
float gravedad = 0;
float k = 19;  // Constante del resorte en N/m
float masa = 0.1;  // Masa en kg

bool x1_guardado = false;
bool x2_guardado = false;

void setup() {
  Serial.begin(9600);
  delay(50);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  
  Serial.println("=== MEDIDOR DE ELONGACION DE RESORTE ===");
  Serial.println("Instrucciones:");
  Serial.println("1. Pon el resorte en REPOSO y envia 'R' o 'r'");
  Serial.println("2. ESTIRA el resorte y envia 'E' o 'e'");
  Serial.println("3. Envia 'M' o 'm' para ver mediciones continuas");
  Serial.println("4. Envia 'G' o 'g' para calcular la gravedad");
  Serial.println("========================================\n");
}

void loop() {
  // Verificar si hay comandos del usuario
  if (Serial.available() > 0) {
    char comando = Serial.read();
    
    if (comando == 'R' || comando == 'r') {
      x1 = medirDistancia();
      x1_guardado = true;
      Serial.print("✓ X1 (reposo) guardado: ");
      Serial.print(x1);
      Serial.println(" cm");
      
      if (x2_guardado) {
        calcularDiferencia();
      }
    }
    else if (comando == 'E' || comando == 'e') {
      x2 = medirDistancia();
      x2_guardado = true;
      Serial.print("✓ X2 (estirado) guardado: ");
      Serial.print(x2);
      Serial.println(" cm");
      
      if (x1_guardado) {
        calcularDiferencia();
      }
    }
    else if (comando == 'M' || comando == 'm') {
      if (x1_guardado && x2_guardado) {
        mostrarMedicionContinua();
      } else {
        Serial.println("⚠ Primero debes guardar X1 (R) y X2 (E)");
      }
    }
    else if (comando == 'G' || comando == 'g') {
      if (x1_guardado && x2_guardado) {
        calcularGravedad();
      } else {
        Serial.println("⚠ Primero debes guardar X1 (R) y X2 (E)");
      }
    }
  }
  
  delay(100);
}

float medirDistancia() {
  long duracion;
  float distancia;
  
  // Enviar pulso de disparo
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  
  // Leer duración del pulso de respuesta
  duracion = pulseIn(ECHO, HIGH, 25000UL);
  
  // Calcular distancia (cm)
  distancia = duracion * 0.0343 / 2;
  
  if (duracion == 0 || distancia < 2 || distancia > 400) {
    Serial.println("⚠ Error en la medición, intenta de nuevo");
    return 0;
  }
  
  return distancia;
}

void calcularDiferencia() {
  diferencia = abs(x2 - x1);  // Valor absoluto de la diferencia
  
  Serial.println("\n--- RESULTADOS ---");
  Serial.print("X1 (reposo): ");
  Serial.print(x1);
  Serial.println(" cm");
  
  Serial.print("X2 (estirado): ");
  Serial.print(x2);
  Serial.println(" cm");
  
  Serial.print("DIFERENCIA (elongación): ");
  Serial.print(diferencia);
  Serial.println(" cm");
  Serial.println("------------------\n");
}

void mostrarMedicionContinua() {
  Serial.println("\n=== MODO MEDICION CONTINUA ===");
  Serial.println("Envia cualquier tecla para detener\n");
  
  while (Serial.available() == 0) {
    float distanciaActual = medirDistancia();
    
    if (distanciaActual > 0) {
      float elongacionActual = abs(distanciaActual - x1);
      
      Serial.print("Distancia: ");
      Serial.print(distanciaActual);
      Serial.print(" cm | Elongación: ");
      Serial.print(elongacionActual);
      Serial.println(" cm");
    }
    
    delay(500);
  }
  
  // Limpiar el buffer
  while (Serial.available() > 0) {
    Serial.read();
  }
  
  Serial.println("\n=== Medición detenida ===\n");
}

void calcularGravedad() {
  // Convertir diferencia de cm a metros
  float diferenciaMetros = diferencia / 100.0;
  
  // Calcular gravedad usando la ley de Hooke: F = k * x y F = m * g
  // Por lo tanto: g = (k * x) / m
  gravedad = (k * diferenciaMetros) / masa;
  
  Serial.println("\n--- CALCULO DE GRAVEDAD ---");
  Serial.print("Elongación: ");
  Serial.print(diferencia);
  Serial.print(" cm (");
  Serial.print(diferenciaMetros);
  Serial.println(" m)");
  
  Serial.print("Constante k: ");
  Serial.print(k);
  Serial.println(" N/m");
  
  Serial.print("Masa: ");
  Serial.print(masa);
  Serial.println(" kg");
  
  Serial.print("GRAVEDAD calculada: ");
  Serial.print(gravedad);
  Serial.println(" m/s²");
  Serial.println("---------------------------\n");
}
