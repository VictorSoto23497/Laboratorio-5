//-----------------------------------------------------
//Universidad del Valle de Guatemala
//BE3029- Electrónica Digital 2
//Victor Soto 23497
//sot23497@uvg.edu.gt
//19/08/2025
//Nombre:Borrador Proyecto
//Mcu:ESP32 dev kit
//Entradas:Boton
//Salidas:Servo,LEDS,Display
//-----------------------------------------------------


//-----------------------------------------------------
//Librerias
#include <Arduino.h>
#include <stdint.h>
#include "driver/ledc.h"

#include <LiquidCrystal.h>
//-----------------------------------------------------


int cont=0;

void initBoton1(void);
volatile bool btn1pressed;
volatile uint32_t lastISRbtn1=0;



volatile bool btn2pressed;
volatile uint32_t lastISRbtn2 = 0;
void initBoton2(void);

#define BTNI 0
#define BTND 17

#define Poten1 15
#define Poten2 4

#define en 13
#define rs 27
#define d4 33
#define d5 32
#define d6 22
#define d7 23

LiquidCrystal lcd(rs,en,d4,d5,d6,d7);


volatile float ADC1;
volatile float ADC2;
void IRAM_ATTR BTNI_ISR(void){
  uint32_t tiempoActual = millis();
  if (tiempoActual - lastISRbtn1 > 150) {
    btn1pressed = true;
    cont++;
    lastISRbtn1 = tiempoActual;
  }
}

void IRAM_ATTR BTND_ISR(void){
  uint32_t tiempoActual2 = millis();
  if (tiempoActual2 - lastISRbtn2 > 150) {
    btn2pressed = true;
    cont--;
    lastISRbtn2 = tiempoActual2;
  }
}






void setup() {
  Serial.begin(115200);
  initBoton1();
  initBoton2();
  pinMode(Poten1,INPUT);
  pinMode(Poten2,INPUT);
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Pot 1:");
  lcd.setCursor(8,0);
  lcd.print("Pot 2:");
  lcd.setCursor(11,0);
  lcd.print("Cont:");
}

void loop() {
  if (btn1pressed){
    btn1pressed = false;
  }
  if(btn2pressed){
    btn2pressed=false;
  }
  if(cont>256){
    cont=0;
  }
  if(cont<0){
    cont=256;
  }
  lcd.setCursor(13, 1); 
  lcd.print("    ");
  lcd.setCursor(13, 1); 
  lcd.print(cont);

  ADC1=analogRead(Poten1);
  lcd.setCursor(0, 1); 
  lcd.print("    ");
  lcd.setCursor(0,1);
  lcd.print(ADC1,1);

  ADC2=analogRead(Poten2);
  float voltaje = (ADC2 /4095) * 3.3;
  lcd.setCursor(8, 1); 
  lcd.print("    ");
  lcd.setCursor(8,1);
  lcd.print(voltaje,1);

  delay(100);
}

void initBoton1(void){
  pinMode(BTNI,INPUT_PULLUP);
  attachInterrupt(BTNI,&BTNI_ISR,FALLING);
}
void initBoton2(void){
  pinMode(BTND,INPUT_PULLUP);
  attachInterrupt(BTND,&BTND_ISR,FALLING);
}