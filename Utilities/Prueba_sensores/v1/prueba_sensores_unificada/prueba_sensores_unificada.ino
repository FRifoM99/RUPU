/*
Este programa permite la verificación de varios modulos del robot Rupus en una prueba intensiva, esto incluye:
      1. Encoders
      2. Motores
      3. Sensor distancia
      4. Sensores infra-rojo
-Requisitos: Libreria Encoder.h <http://www.pjrc.com/teensy/td_libs_Encoder.html>
-Cofiguracion: Al visualizar por consola los valores entregados por los encoders, verificar si el incremento/disminucion observado coincide 
                con el sentido de giro de las ruedas del Robot (adelante/atras).
*/
#include <Encoder.h>
#include <analogWrite.h>
#include <VL53L0X.h>

/*  Pines canal A driver motor derecho*/
#define ain1  16  //invertir pines de control (ain1, ain2) en caso de que el sentido de giro no corresponda.
#define ain2  27
#define pwm_a  17

/*  Pines canal B driver motor izquierdo*/
#define bin1  13  //invertir pines de control (bin1, bin2) en caso de que el sentido de giro no corresponda.
#define bin2  12
#define pwm_b  14

#define resolucionPWM 1023 //Resolucion de la PWM: 0-1023 -> duty cycle: 0-100%

Encoder encoder_der(5, 23);          //Corresponde a la estructura "encoder_der(PIN1, PIN2)" que lee los pulsos desde del encoder de la rueda derecha (invertir orden de ser necesario)
Encoder encoder_izq(18, 19);         //Corresponde a la estructura "encoder_izq(PIN1, PIN2)" que lee los pulsos desde del encoder de la rueda izquierda (invertir orden de ser necesario)
int estado = 1;    //Verifica en que estado de prueba se esta

//Inicializacion sensor distancia
VL53L0X sensor;

double Input_d=0;         //Variable que almacena la distancia medida por el sensor
int cuenta=0;             //Variable que cuenta las veces que se repite una medición para discriminar su validez
#define offset_sensor 4   //Valor de ajuste del sensor en [cm]


void setup() {
  Serial.begin(115200);

  //Setup para sensor distancia
  configuracion_sensor_d(); //Fucion que configura el sensor VL53L0X
  
  //Setup para sensores infrarrojos
  pinMode(25, OUTPUT);     //PIN S0
  pinMode(26, OUTPUT);     //PIN S1
  pinMode(2, OUTPUT);      //PIN S2
  pinMode(4, OUTPUT);      //PIN S3 
}

void loop() {                       //Se imprime en pantalla las cuentas de los encoder utilizando la funcion encoder.read()
  
  unsigned long tiempo_semilla = millis();

  //Reiniciar valores de encoder
  encoder_der.write(0);
  encoder_izq.write(0);
  
  while ((millis() - tiempo_semilla)<=5000) {

    if (estado == 1) {
      Serial.print(encoder_izq.read()); 
      Serial.print(" - ");
      Serial.print(encoder_der.read());
      Serial.println();
    }
    else if(estado == 2) { 
      Input_d = distancia();
      Serial.println(Input_d);
    }
    
    else if(estado == 3){
       for(byte i=0;i<=15;i++){         //Ciclo que permite recorrer el i+1 canal del multiplexor
      digitalWrite(25, i & 0x01  );  //Permite extraer el bit 2^0 del numero i, el valor se asigna al pin de control S04
      digitalWrite(26, i & 0x02  );  //Permite extraer el bit 2^1 del numero i, el valor se asigna al pin de control S1
      digitalWrite(2, i & 0x04  );   //Permite extraer el bit 2^2 del numero i, el valor se asigna al pin de control S2
      digitalWrite(4, i & 0x08 );    //Permite extraer el bit 2^3 del numero i, el valor se asigna al pin de control S3
      Serial.print(analogRead(39));  //Imprime en pantalla la lectura analogica del pin IO39 el cual esta conectado al pin de salida "SIG" del MUX1
      Serial.print(" - ");
      }
      Serial.println(); 
    }

    else {
      motor(200,200);
    }
  }

  //Detener motor
  motor(0,0);

  // Limpiar cualquier dato residual en el buffer
  while (Serial.available() > 0) {
    Serial.read(); // Vacía el buffer
  }

  Serial.print("Indique número de prueba a realizar: 1) encoder, 2) Sensor distancia, 3) Sensores infrarrojos 4) motores?");
  while (Serial.available() == 0) {
  }

  estado = Serial.parseInt();

}
