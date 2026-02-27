
const int ledVerde = 13;
const int ledAmarillo = 12;
const int ledRojo = 11;
const int boton = 2;

// Variables
int modo = 5;
unsigned long tiempoAnterior = 0;
unsigned long intervalo = 1000;

int estadoSemaforo = 0;
bool estadoParpadeo = false;

void setup() {
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAmarillo, OUTPUT);
  pinMode(ledRojo, OUTPUT);
  pinMode(boton, INPUT_PULLUP);
}

void loop() {

  static bool ultimoEstadoBoton = HIGH;
  bool lectura = digitalRead(boton);

  if (lectura == LOW && ultimoEstadoBoton == HIGH) {
    modo++;
    if (modo > 5) modo = 1;
  }

  ultimoEstadoBoton = lectura;

  unsigned long tiempoActual = millis();

  switch (modo) {

    case 1: // Solo verde
      digitalWrite(ledVerde, HIGH);
      digitalWrite(ledAmarillo, LOW);
      digitalWrite(ledRojo, LOW);
      break;

    case 2: // Todos parpadeando
      if (tiempoActual - tiempoAnterior >= 500) {
        tiempoAnterior = tiempoActual;
        estadoParpadeo = !estadoParpadeo;

        digitalWrite(ledVerde, estadoParpadeo);
        digitalWrite(ledAmarillo, estadoParpadeo);
        digitalWrite(ledRojo, estadoParpadeo);
      }
      break;

    case 3: // Amarillo intermitente
      if (tiempoActual - tiempoAnterior >= 500) {
        tiempoAnterior = tiempoActual;
        estadoParpadeo = !estadoParpadeo;
        digitalWrite(ledAmarillo, estadoParpadeo);
      }
      digitalWrite(ledVerde, LOW);
      digitalWrite(ledRojo, LOW);
      break;

    case 4: // Apagar todo
      digitalWrite(ledVerde, LOW);
      digitalWrite(ledAmarillo, LOW);
      digitalWrite(ledRojo, LOW);
      break;

    case 5: // Modo semáforo automático
      if (tiempoActual - tiempoAnterior >= intervalo) {
        tiempoAnterior = tiempoActual;
        estadoSemaforo++;

        if (estadoSemaforo > 2) estadoSemaforo = 0;

        digitalWrite(ledVerde, estadoSemaforo == 0);
        digitalWrite(ledAmarillo, estadoSemaforo == 1);
        digitalWrite(ledRojo, estadoSemaforo == 2);
      }
      break;
  }

}
