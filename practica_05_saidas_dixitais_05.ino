/*
Autor: Daniel García Regueira
Data: 10/12/2026
Funcionamento: control dunha liña de iluminación e dun motor de 
corrente continua mediante o uso de relés e transistores.
*/

//Defínese o pin inicial e a cantidade de bombillas da liña
#define pinInicial 12
#define cantidadeBombillas 6

//Asígnase o pin do motor ao pin inmediatamente seguinte á iluminación
int pinMotor = pinInicial - cantidadeBombillas;

//Asígnase un tempo de espera para o control la iluminación
int tempoEspera = 500;

void setup()
{
  //Asignanse todos os pins como saídas
  for (int i = pinInicial; i > cantidadeBombillas; i --){
    pinMode(i, OUTPUT);
  }
  pinMode(pinMotor, OUTPUT);
  
  //Iniciase Serial para poder introducir ordes polo teclado
  Serial.begin(9600);
  Serial.println("Iniciando control, introduza unha das ordes dispoñibles para comezar: ON, ECO01, ECO02.");
  Serial.println("Para deter o funcionamento, introduza OFF, ou unha orde distinta das mencionadas.");
}

void loop()
{
  //Recolle a orde introducida e executaa
  if (Serial.available()){
    String orde = Serial.readString();
    if (orde == "ON"){
      Serial.println("Comezando orde ON.");
      comezarOrdeON();
    }
    else if (orde == "ECO01"){
      Serial.println("Comezando orde ECO01.");
      comezarOrdeECO01();
    }
    else if (orde == "ECO02"){
      Serial.println("Comezando orde ECO02.");
      comezarOrdeECO02();
    }
    else {
      Serial.println("Detendo funcionamento");
      comezarOrdeOFF();
    }
  }  
}

//Acende todos os pins en orde descendente
void comezarOrdeON(){
  int i = pinInicial;
  while (i > cantidadeBombillas){  
  	digitalWrite(i, HIGH);
    delay(tempoEspera);
    i--;
  }
  digitalWrite(pinMotor, HIGH);
}

//Acende unicamente os pins impares e o motor
void comezarOrdeECO01(){
  int i = pinInicial;
  while (i > cantidadeBombillas){
    if (i % 2 == 1){  
  	  digitalWrite(i, HIGH);
    }
    else {
      digitalWrite(i, LOW);
    }
    i--;  
  }
  digitalWrite(pinMotor, HIGH);
}

//Acende unicamente os pins pares e o motor
void comezarOrdeECO02(){
  int i = pinInicial;
  while (i > cantidadeBombillas){
    if (i % 2 == 0){  
  	  digitalWrite(i, HIGH);
    }
    else {
      digitalWrite(i, LOW);
    }
    i--;  
  }
  digitalWrite(pinMotor, HIGH);
}

//Apaga todos os pins en orde descendente
void comezarOrdeOFF(){
  int i = pinInicial;
  while (i > cantidadeBombillas){  
  	digitalWrite(i, LOW);
    delay(tempoEspera);
    i--;
  }
  digitalWrite(pinMotor, LOW);
}