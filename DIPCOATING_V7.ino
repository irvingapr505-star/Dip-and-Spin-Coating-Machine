#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <TouchScreen.h>

#include <Servo.h>

MCUFRIEND_kbv tft;

#define BLACK   0x0000
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0                                
#define WHITE   0xFFFF

const int XP = 8, XM = A2, YP = A3, YM = 9;     
const int TS_LEFT = 907, TS_RT = 136, TS_TOP = 942, TS_BOT = 139;     

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);    

Adafruit_GFX_Button bmanual;
Adafruit_GFX_Button bauto;
Adafruit_GFX_Button bhome;

Adafruit_GFX_Button bvolver;
Adafruit_GFX_Button barriba;
Adafruit_GFX_Button babajo;

Adafruit_GFX_Button bretornar;
Adafruit_GFX_Button bspin;
Adafruit_GFX_Button bdip;

Adafruit_GFX_Button brapido;
Adafruit_GFX_Button blento;
Adafruit_GFX_Button bdetener;

Adafruit_GFX_Button bautodip;
Adafruit_GFX_Button bautospin;
Adafruit_GFX_Button batras;

Adafruit_GFX_Button bcambiar;
Adafruit_GFX_Button bdistancia;
Adafruit_GFX_Button bvelentrada;
Adafruit_GFX_Button bvelsalida;
Adafruit_GFX_Button btsecado;
Adafruit_GFX_Button btmojado;
Adafruit_GFX_Button bciclos;
Adafruit_GFX_Button bmas;
Adafruit_GFX_Button bmenos;
Adafruit_GFX_Button badipinicio;

Adafruit_GFX_Button bmodificar;
Adafruit_GFX_Button bsvelocidad;
Adafruit_GFX_Button bstiempo;
Adafruit_GFX_Button bsciclos;
Adafruit_GFX_Button bsmas;
Adafruit_GFX_Button bsmenos;
Adafruit_GFX_Button bcomenzar;

Adafruit_GFX_Button bdregresar;
Adafruit_GFX_Button bdactivar;

Adafruit_GFX_Button bsgirar;
Adafruit_GFX_Button bsparar;

Adafruit_GFX_Button bcancelar;



int pixel_x, pixel_y;

byte pantallaactual = 0;
byte pantallaanterior = 0;

byte altura = 243;          //esta variable no hace nada, cambiar por un calculo real de la distancia del dip coating manual

byte distancia = 0;
byte velentrada = 0;
byte velsalida = 0;
byte tsecado = 0;
int ciclos = 0;
byte tmojado = 0;

byte dipselect = 0;
byte spinselect = 0;

bool endstop;

byte velauto = 0;
byte stiempo = 0;
byte sciclos = 0;

#define STEP 22
#define DIR 23
#define limit 24

Servo ESC;
byte escvelocidad = 10;
int rpms = 10;

bool Touch_getXY(void)
{
    TSPoint p = ts.getPoint();
    pinMode(YP, OUTPUT); // restore shared pins
    pinMode(XM, OUTPUT);
    digitalWrite(YP, HIGH); // because TFT control pins
    digitalWrite(XM, HIGH);
    bool pressed = (p.z > 200 && p.z < 1000);    //Checa si la presión pasa el umbral
    if (pressed) {
        pixel_y = map(p.x, TS_RT, TS_LEFT, 0, tft.height());     //Convierte a coordenadas con pixels
        pixel_x = map(p.y, TS_TOP, TS_BOT, 0, tft.width());
    }
    return pressed;                                             //Esta función devuelve 1 si es valido el touch o 0 si no.
}

void setup() {
  Serial.begin(9600);

  tft.begin(0x9486);
  tft.setRotation(1);
  tft.setTextWrap(false);

  tft.fillScreen(BLACK);
  delay(50);
  bmanual.initButton(&tft, 120, 120, 200, 80, WHITE, YELLOW, BLACK, "MANUAL", 3);  //(&tft, x0, y0, width x, height y, color boton, color texto y apagado, color borde, text, tam)
  bauto.initButton(&tft, 360, 120, 200, 80, WHITE, GREEN, BLACK, "AUTOMATICO", 3);
  bhome.initButton(&tft, 240, 220, 400, 50, WHITE, RED, BLACK, "CALIBRAR MOVIMIENTO", 3);

  bretornar.initButton(&tft, 120, 280, 200, 50, WHITE, RED, BLACK, "RETORNAR", 3);
  bdip.initButton(&tft, 120, 150, 220, 150, WHITE, BLUE, BLACK, "DIP COATING", 3);
  bspin.initButton(&tft, 360, 150, 220, 150, WHITE, MAGENTA, BLACK, "SPIN COATING", 3);

  barriba.initButton(&tft, 360, 100, 200, 80, WHITE, BLUE, BLACK, "SUBIR (+)", 3);
  babajo.initButton(&tft, 360, 220, 200, 80, WHITE, CYAN, BLACK, "BAJAR (-)", 3);
  bvolver.initButton(&tft, 120, 280, 200, 50, WHITE, RED, BLACK, "VOLVER", 3);

  brapido.initButton(&tft, 360, 100, 200, 80, WHITE, YELLOW, BLACK, "RAPIDO", 3);
  blento.initButton(&tft, 360, 220, 200, 80, WHITE, GREEN, BLACK, "LENTO", 3);
  bdetener.initButton(&tft, 120, 280, 200, 80, WHITE, RED, BLACK, "DETENER", 3);

  batras.initButton(&tft, 120, 280, 200, 50, WHITE, RED, BLACK, "ATRAS", 3);
  bautodip.initButton(&tft, 120, 150, 220, 150, WHITE, BLUE, BLACK, "AUTO DIP", 3);
  bautospin.initButton(&tft, 360, 150, 220, 150, WHITE, MAGENTA, BLACK, "AUTO SPIN", 3);

  bcambiar.initButton(&tft, 100, 290, 200, 50, WHITE, RED, BLACK, "CAMBIAR", 3);
  bmas.initButton(&tft, 400, 240, 170, 30, WHITE, GREEN, BLACK, "MAS (+)", 2);
  bmenos.initButton(&tft, 400, 290, 170, 30, WHITE, BLUE, BLACK, "MENOS (-)", 2);
  bdistancia.initButton(&tft, 80, 70, 150, 50, WHITE, CYAN, BLACK, "DISTANCIA", 2);
  bvelentrada.initButton(&tft, 80, 130, 150, 50, WHITE, MAGENTA, BLACK, "VEL ENTRADA", 2);
  bvelsalida.initButton(&tft, 80, 190, 150, 50, WHITE, YELLOW, BLACK, "VEL SALIDA", 2);
  btsecado.initButton(&tft, 320, 70, 150, 50, WHITE, RED, BLACK, "T SECADO", 2);
  bciclos.initButton(&tft, 320, 130, 150, 50, WHITE, BLUE, BLACK, "CICLOS", 2);
  btmojado.initButton(&tft, 320, 190, 150, 50, BLACK, WHITE, BLACK, "T MOJADO", 2);
  badipinicio.initButton(&tft, 260, 260, 100, 70, BLACK, WHITE, BLACK, "INICIO", 2);

  bmodificar.initButton(&tft, 100, 290, 200, 50, WHITE, RED, BLACK, "MODIFICAR", 3);
  bsmas.initButton(&tft, 400, 240, 170, 30, WHITE, GREEN, BLACK, "MAS (+)", 2);
  bsmenos.initButton(&tft, 400, 290, 170, 30, WHITE, BLUE, BLACK, "MENOS (-)", 2);
  bsvelocidad.initButton(&tft, 90, 100, 150, 100, BLACK, BLUE, BLACK, "VELOCIDAD", 2);
  bstiempo.initButton(&tft, 90, 210, 150, 100, BLACK, MAGENTA, BLACK, "TIEMPO", 2);
  bsciclos.initButton(&tft, 320, 100, 150, 100, BLACK, CYAN, BLACK, "CICLOS", 2);
  bcomenzar.initButton(&tft, 260, 270, 100, 80, BLACK, YELLOW, BLACK, "COMENZAR", 2);

  bdregresar.initButton(&tft, 100, 290, 200, 50, WHITE, RED, BLACK, "REGRESAR", 2);
  bdactivar.initButton(&tft, 320, 150, 150, 50, WHITE, RED, BLACK, "EMPEZAR", 2);

  bsparar.initButton(&tft, 100, 290, 200, 50, WHITE, RED, BLACK, "PARAR", 2);
  bsgirar.initButton(&tft, 320, 150, 150, 50, WHITE, RED, BLACK, "GIRAR", 2);

  bcancelar.initButton(&tft, 120, 250, 200, 100, WHITE, RED, BLACK, "CANCELAR", 3);
  
  pantallainicial();

  pinMode(STEP, OUTPUT);
  pinMode(DIR, OUTPUT);
  pinMode(limit, INPUT);

  ESC.attach(44 ,1000,2000);
  analogWrite(44, 0);
  ESC.write(0);
  }

  void pantallainicial(){
  tft.setCursor(40,20);
  tft.setTextSize(2);
  tft.setTextColor(WHITE);
  tft.print("Dip Coating Machine V1 Firmware 1.0");
  tft.drawFastHLine(0, 40, 480, WHITE);
  tft.setCursor(10,300);
  tft.print("Programado Por Irving Perez Roque FIME");

  bmanual.drawButton(false);  //dibuja el boton en estado no presionado con fondo negro
  bauto.drawButton(false);
  bhome.drawButton(false);
  }

  void pantallaamodo(){
    tft.setCursor(20,10);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Seleccionar Funcionamiento");
    tft.drawFastHLine(0, 40, 480, WHITE);
    bdip.drawButton(false);
    bspin.drawButton(false);
    bretornar.drawButton(false);
  }

  void pantalladip(){
    tft.setCursor(20,10);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Control de Altura Manual");
    tft.drawFastHLine(0, 40, 480, WHITE);
    tft.setCursor(20,80);
    tft.setTextSize(3);
    tft.print("Posicion:");
    tft.setCursor(20, 120);
    tft.setTextSize(6);
    tft.fillRect(20, 120 ,126 ,30, BLACK);
    tft.print(altura);
    tft.print("mm");
    bvolver.drawButton(false);
    barriba.drawButton(false);
    babajo.drawButton(false);

  }

  void pantallaspin(){
    tft.setCursor(20,10);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Control de Giro Manual");
    tft.drawFastHLine(0, 40, 480, WHITE);
    tft.setCursor(10,60);
    tft.setTextSize(3);
    tft.print("PWM:");
    tft.setCursor(10, 140);
    tft.setTextSize(3);
    tft.print("RPMs:");

    tft.fillRect(130, 60, 130, 35, BLACK);
    tft.setTextColor(WHITE);
    tft.setCursor(130, 60);
    tft.setTextSize(5);
    tft.print(escvelocidad);
    tft.fillRect(130, 140, 130, 35, BLACK);
    tft.setCursor(130, 140);
    tft.setTextSize(5);
    rpms = map(escvelocidad, 0, 255, 0, 3000);
    tft.print(rpms);
    Serial.println(escvelocidad);
    Serial.println(rpms);

    brapido.drawButton(false);
    blento.drawButton(false);
    bdetener.drawButton(false);
    esccontrol();
  }

  void pantallaautomatico(){
    tft.setCursor(20,10);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Elegir Modo Automatico");
    tft.drawFastHLine(0, 40, 480, WHITE);
    bautodip.drawButton(false);
    bautospin.drawButton(false);
    batras.drawButton(false);
  }

  void pantallaautodip(){
    tft.setCursor(20,10);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Parametros AutoDip");
    tft.drawFastHLine(0, 40, 480, WHITE);
    dipvalores();
    bcambiar.drawButton(false);
    bmas.drawButton(false);
    bmenos.drawButton(false);
    bdistancia.drawButton(false);
    bvelentrada.drawButton(false);
    bvelsalida.drawButton(false);
    btsecado.drawButton(false);
    bciclos.drawButton(false);
    btmojado.drawButton(false);
    badipinicio.drawButton(false);
  }

  void pantallaautospin(){
    tft.setCursor(20,10);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Parametros AutoSpin");
    tft.drawFastHLine(0, 40, 480, WHITE);
    spinvalores();
    bmodificar.drawButton(false);
    bsvelocidad.drawButton(false);
    bstiempo.drawButton(false);
    bsciclos.drawButton(false);
    bsmas.drawButton(false);
    bsmenos.drawButton(false);
    bcomenzar.drawButton(false);

  }

  void ciclodip(){
    tft.setCursor(20,10);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Dip Coating Automatico");
    tft.drawFastHLine(0, 40, 480, WHITE);
    tft.setTextSize(2);
    tft.setCursor(20, 60);
    tft.print("Distancia:");
    tft.setCursor(170, 60);
    tft.print(distancia);
    tft.setCursor(20, 90);
    tft.print("Vel Entrada:");
    tft.setCursor(170, 90);
    tft.print(velentrada);
    tft.setCursor(20,120);
    tft.print("Vel Salida:");
    tft.setCursor(170,120);
    tft.print(velsalida);
    tft.setCursor(20,150);
    tft.print("T Secado:");
    tft.setCursor(170, 150);
    tft.print(tsecado);
    tft.setCursor(20, 180);
    tft.print("N Ciclos:");
    tft.setCursor(170,180);
    tft.print(ciclos);
    tft.setCursor(20,210);
    tft.print("T Mojado");
    tft.setCursor(170,210);
    tft.print(tmojado);
    tft.setCursor(240,70);
    tft.setTextSize(2);
    tft.setTextColor(WHITE);
    tft.print("PRESIONAR PARA");
    tft.setCursor(240,90);
    tft.print("COMENZAR:");
    tft.setTextSize(3);
    tft.setCursor(200, 210);
    tft.print("FASE ACTUAL DIP:");
    bdregresar.drawButton(false);
    bdactivar.drawButton(false);
  }

  void ciclospin(){
    tft.setCursor(20,10);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Spin Coating Automatico");
    tft.drawFastHLine(0, 40, 480, WHITE);
    tft.setTextSize(2);
    tft.setCursor(20, 60);
    tft.print("Velocidad: ");
    tft.setCursor(170, 60);
    tft.print(velauto);
    tft.setCursor(20, 90);
    tft.print("Tiempo: ");
    tft.setCursor(170, 90);
    tft.print(stiempo);
    tft.setCursor(20,120);
    tft.print("Ciclos: ");
    tft.setCursor(170,120);
    tft.print(sciclos);
    tft.setCursor(240,70);
    tft.setTextSize(2);
    tft.setTextColor(WHITE);
    tft.print("PRESIONAR PARA");
    tft.setCursor(240,90);
    tft.print("COMENZAR:");
    tft.setTextSize(3);
    tft.setCursor(200, 210);
    tft.print("FASE ACTUAL SPIN:");
    bsgirar.drawButton(false);
    bsparar.drawButton(false);
  }

  void pantallalevel(){
    tft.setCursor(20,10);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Calibracion Movimiento");
    tft.drawFastHLine(0, 40, 480, WHITE);
    tft.fillRect(10, 50, 460, 120, YELLOW);
    tft.setCursor(20, 60);
    tft.setTextColor(BLACK);
    tft.setTextSize(3);
    tft.print("EL BRAZO SE MOVERA");
    tft.setCursor(20, 100);
    tft.print("HACIA ARRIBA, NO TOCAR,");
    tft.setCursor(20, 140);
    tft.print("REMOVER OBJETOS CERCANOS.");
    bcancelar.drawButton(false);
    tft.setCursor(230, 200);
    tft.setTextSize(3);
    tft.setTextColor(WHITE);
    tft.print("Estado Endstop");

    if(endstop == HIGH){
      tft.setCursor(280,250);
      tft.setTextSize(3);
      tft.setTextColor(GREEN);
      tft.print("ACTIVADO");
    }
    else{
      tft.print("DESACTIVADO");
    }
    tft.setTextSize(2);
    tft.setTextColor(WHITE);
    tft.setCursor(230, 300);
    tft.print("Inicio en 3.2.1..");
    //home();

  }

  void loop(){
    posicion();
  }

  void esccontrol(){
    byte spin = map(escvelocidad, 0, 255, 0, 180);
    ESC.write(spin);
  }

  void escmas(){
    escvelocidad = escvelocidad + 10;
  }

  void escmenos(){
    escvelocidad = escvelocidad - 10;
  }

  void dipmas(){

    switch(dipselect){
      case 1:
      if(distancia <= 100){
        distancia = distancia + 1;
        }
        break;

      case 2:
      if(velentrada <= 10){
        velentrada = velentrada + 1;
        }
        break;
      
      case 3:
      if(velsalida <= 10){
        velsalida = velsalida + 1;
        }
        break;

      case 4:
      if(tsecado <= 300){
        tsecado = tsecado + 1;
        }
        break;

      case 5:
      if(ciclos <= 50){
        ciclos = ciclos + 1;
        }
        break;

      case 6:
      if(tmojado <= 300){
        tmojado = tmojado + 1;
        }
        break;

    }
    dipvalores();
  }

  void dipmenos(){

    switch(dipselect){
      case 1:
      if(distancia >= 1){
        distancia = distancia - 1;
        }
        break;

      case 2:
      if(velentrada >= 2){
        velentrada = velentrada - 1;
        }
        break;

      case 3:
      if(velsalida >= 2){
        velsalida = velsalida - 1;
        }
        break;

      case 4:
      if(tsecado >= 10){
        tsecado = tsecado - 1;
        }
        break;

      case 5:
      if(ciclos >= 2){
        ciclos = ciclos - 1;
        }
        break;

      case 6:
      if(tmojado >= 10){
        tmojado = tmojado - 1;
        }
        break;

    }
    dipvalores();
  }

  void dipvalores(){
    tft.setTextSize(3);
    tft.setTextColor(WHITE, BLACK);
    tft.fillRect(160, 60, 54, 24, BLACK);
    tft.setCursor(160, 60);
    tft.print(distancia);
    tft.fillRect(160, 120, 54, 24, BLACK);
    tft.setCursor(160, 120);
    tft.print(velentrada);
    tft.fillRect(160, 180, 54, 24, BLACK);
    tft.setCursor(160, 180);
    tft.print(velsalida);
    tft.fillRect(400, 60, 54, 24, BLACK);
    tft.setCursor(400, 60);
    tft.print(tsecado);
    tft.fillRect(400, 120, 54, 24, BLACK);
    tft.setCursor(400, 120);
    tft.print(ciclos);
    tft.fillRect(400, 180, 54, 24, BLACK);
    tft.setCursor(400, 180);
    tft.print(tmojado);
  }
  
  void spinmas(){

    switch(spinselect){
      case 1:
      if(velauto <= 255){
        velauto = velauto + 10;
        }
        break;

      case 2:
      if(stiempo <= 200){
        stiempo = stiempo + 10;
        }
        break;
      
      case 3:
      if(sciclos <= 200){
        sciclos = sciclos + 1;
        }
        break;

    }
    spinvalores();
  }

  void spinmenos(){

    switch(spinselect){
      case 1:
      if(velauto >= 10){
        velauto = velauto - 10;
        }
        break;

      case 2:
      if(stiempo >= 10){
        stiempo = stiempo - 10;
        }
        break;

      case 3:
      if(sciclos >= 10){
        sciclos = sciclos - 10;
        }
        break;

    }
    spinvalores();
  }
  
  void spinvalores(){
    tft.setTextSize(3);
    tft.setTextColor(WHITE, BLACK);
    tft.fillRect(180, 90, 54, 24, BLACK);
    tft.setCursor(180, 90);
    tft.print(velauto);
    tft.fillRect(180, 200, 54, 24, BLACK);
    tft.setCursor(180, 200);
    tft.print(stiempo);
    tft.fillRect(400, 80, 54, 24, BLACK);
    tft.setCursor(400, 80);
    tft.print(sciclos);
  }
  
  void muevedipman(){
      for(int i=0; i<50; i++){ ///Dos pasos, 200 uno solo.
        digitalWrite(STEP, HIGH);
        delay(10);
        digitalWrite(STEP, LOW);
        delay(10);
      }
    }
  
  
  void home(){
    while(endstop = digitalRead(limit)){
        digitalWrite(DIR, LOW);
        digitalWrite(STEP, HIGH);
        delay(10);
        digitalWrite(STEP, LOW);
        delay(10);
    }
    
    digitalWrite(DIR, LOW);
    digitalWrite(STEP, LOW);
  }
  
  void dipaction(){

    tft.setTextSize(3);
    tft.setTextColor(GREEN);
    tft.setCursor(220, 250);
    tft.print("BAJANDO");

    while(ciclos > 0){
      int pulsos = (distancia * 25); // con esos 25 pulsos avanza 1mm.
      int duracion1 = ((velentrada / 2) * 10) / 2; //asumiendo que velentrada esta en mm/s
      int duracion2 = ((velsalida / 2) * 10) / 2;  //asumiendo que velsalida esta en mm/s
      int tiempo1 = tmojado * 1000;
      int tiempo2 = tsecado * 1000;

      for( int a = 0; a <= pulsos; a++){ 
        digitalWrite(DIR, HIGH);
        digitalWrite(STEP, HIGH);
        delay(duracion1);
        digitalWrite(STEP, LOW);
        delay(duracion1);

        bool down = Touch_getXY();
        bdregresar.press(down && bdregresar.contains(pixel_x, pixel_y));
        if(bdregresar.justPressed()){
          return;
        }
      }

      tft.fillRect(220, 250, 150, 24, BLACK);
      tft.setCursor(220, 250);
      tft.print("SUMERGIDO");
      delay(tiempo1);
      tft.fillRect(240, 250, 150, 24, BLACK);
      tft.setCursor(220, 250);
      tft.print("SUBIENDO");

    for( int b = 0; b <= pulsos; b++){
        digitalWrite(DIR, LOW);
        digitalWrite(STEP, HIGH);
        delay(duracion2);
        digitalWrite(STEP, LOW);
        delay(duracion2);

        bool down = Touch_getXY();
        bdregresar.press(down && bdregresar.contains(pixel_x, pixel_y));
        if(bdregresar.justPressed()){
          return;
        }
      }

      tft.fillRect(220, 250, 150, 24, BLACK);
      tft.setCursor(220, 250);
      tft.print("SECANDO");
      delay(tiempo2);
      tft.fillRect(220, 250, 150, 24, BLACK);
      tft.setCursor(220, 250);
      tft.print("TERMINADO");
      delay(3000);
      tft.fillRect(220, 250, 180, 24, BLACK);
      ciclos = ciclos - 1;
    }
    ciclos = 0;
  }

  void spinaction(){

    while(sciclos > 0){
    tft.setCursor(220,250);
    tft.setTextSize(3);
    tft.setTextColor(GREEN);
    tft.print("ACELERANDO");
    delay(3000);
    tft.setCursor(220,250);
    tft.fillRect(220, 250, 190, 24, BLACK);
    tft.print("GIRANDO");

    int giro = map(velauto, 0, 255, 0 ,180);
    ESC.write(velauto);
    int espera = stiempo * 1000;
    delay(espera);
    tft.setCursor(220,250);
    tft.fillRect(220, 250, 170, 24, BLACK);
    tft.print("PARANDO");
    delay(3000);
    tft.setCursor(220,250);
    tft.fillRect(220, 250, 170, 24, BLACK);
    ESC.write(0);
    sciclos--;
    }
    tft.setCursor(220,250);
    tft.fillRect(220, 250, 170, 24, BLACK);
    tft.print("TERMINADO");
  }

  void posicion(){
    bool down = Touch_getXY();
    
    switch(pantallaactual){

      case 0:
        bmanual.press(down && bmanual.contains(pixel_x, pixel_y));
        bauto.press(down && bauto.contains(pixel_x, pixel_y));
        bhome.press(down && bhome.contains(pixel_x, pixel_y));
        if (bmanual.justPressed()) {
          pantallaactual = 1;
          bmanual.drawButton(true);
        }
        if (bauto.justPressed()) {
          pantallaactual = 4;
          bauto.drawButton(true);
        }
        if (bhome.justPressed()) {
          pantallaactual = 9;
          bhome.drawButton(true);
        }
        break;

        case 1:

        bdip.press(down && bdip.contains(pixel_x, pixel_y));
        bspin.press(down && bspin.contains(pixel_x, pixel_y));
        bretornar.press(down && bretornar.contains(pixel_x, pixel_y));

        if (bdip.justPressed()) {
          pantallaactual = 2;
          bdip.drawButton(true);

        }
        if (bspin.justPressed()) {
          pantallaactual = 3;
          analogWrite(44, 0);
          bspin.drawButton(true);
        }
        if (bretornar.justPressed()) {
          pantallaactual = 0;
          bretornar.drawButton(true);
        }
        break;

        case 2:

        bvolver.press(down && bvolver.contains(pixel_x, pixel_y));
        barriba.press(down && barriba.contains(pixel_x, pixel_y));
        babajo.press(down && babajo.contains(pixel_x, pixel_y));

        if (bvolver.justPressed()) {
          pantallaactual = 1;
          digitalWrite(DIR, LOW);
          digitalWrite(STEP, LOW);
          bvolver.drawButton(true);
        }
        if (barriba.justPressed()) {
          digitalWrite(DIR, LOW);
          muevedipman();

          tft.setCursor(20, 120);
          tft.setTextSize(6);
          tft.setTextColor(WHITE);
          tft.fillRect(20, 120 ,110 ,50, BLACK);
          if(altura < 250){
            altura = altura + 2;
          }
          tft.print(altura);

          barriba.drawButton(true);
          delay(10);
          barriba.drawButton(false);
          delay(10);
        }
        if (babajo.justPressed()) {
          digitalWrite(DIR, HIGH);
          muevedipman();

          tft.setCursor(20, 120);
          tft.setTextSize(6);
          tft.setTextColor(WHITE);
          tft.fillRect(20, 120 ,110 ,50, BLACK);
          if(altura > 1){
            altura = altura - 2;
          }
          tft.print(altura);

          babajo.drawButton(true);
          delay(10);
          babajo.drawButton(false);
          delay(10);
        }
        break;

        case 3:

        bdetener.press(down && bdetener.contains(pixel_x, pixel_y));
        brapido.press(down && brapido.contains(pixel_x, pixel_y));
        blento.press(down && blento.contains(pixel_x, pixel_y));

        if (bdetener.justPressed()) {
          analogWrite(44, 0);
          pantallaactual = 1;
          bdetener.drawButton(true);
        }
        if (brapido.justPressed()) {
          escmas();

          tft.fillRect(130, 60, 130, 35, BLACK);
          tft.setTextColor(WHITE);
          tft.setCursor(130, 60);
          tft.setTextSize(5);
          tft.print(escvelocidad);
          tft.fillRect(130, 140, 130, 35, BLACK);
          tft.setCursor(130, 140);
          tft.setTextSize(5);
          rpms = map(escvelocidad, 0, 255, 0, 3000);
          tft.print(rpms);
          Serial.println(escvelocidad);
          Serial.println(rpms);
          esccontrol();

          brapido.drawButton(true);
          delay(50);
          brapido.drawButton(false);
          delay(50);
        }
        if (blento.justPressed()) {
          escmenos();

          tft.fillRect(130, 60, 130, 35, BLACK);
          tft.setTextColor(WHITE);
          tft.setCursor(130, 60);
          tft.setTextSize(5);
          tft.print(escvelocidad);
          tft.fillRect(130, 140, 130, 35, BLACK);
          tft.setCursor(130, 140);
          tft.setTextSize(5);
          rpms = map(escvelocidad, 0, 255, 0, 3000);
          tft.print(rpms);
          Serial.println(escvelocidad);
          Serial.println(rpms);
          esccontrol();

          blento.drawButton(true);
          delay(50);
          blento.drawButton(false);
          delay(50);
        }
        break;

        case 4:
        batras.press(down && batras.contains(pixel_x, pixel_y));
        bautodip.press(down && bautodip.contains(pixel_x, pixel_y));
        bautospin.press(down && bautospin.contains(pixel_x, pixel_y));

        if (bautospin.justPressed()) {
          pantallaactual = 6;
          bautospin.drawButton(true);
        }
        if (bautodip.justPressed()) {
          pantallaactual = 5;
          bautodip.drawButton(true);
        }
        if (batras.justPressed()) {
          pantallaactual = 0;
          batras.drawButton(true);
        }
        break;

        case 5: 
        bcambiar.press(down && bcambiar.contains(pixel_x, pixel_y));
        bmas.press(down && bmas.contains(pixel_x, pixel_y));
        bmenos.press(down && bmenos.contains(pixel_x, pixel_y));
        bdistancia.press(down && bdistancia.contains(pixel_x, pixel_y));
        bvelentrada.press(down && bvelentrada.contains(pixel_x, pixel_y));
        bvelsalida.press(down && bvelsalida.contains(pixel_x, pixel_y));
        btsecado.press(down && btsecado.contains(pixel_x, pixel_y));
        bciclos.press(down && bciclos.contains(pixel_x, pixel_y));
        btmojado.press(down && btmojado.contains(pixel_x, pixel_y));
        badipinicio.press(down && badipinicio.contains(pixel_x, pixel_y));
        
  
        if (bcambiar.justPressed()) {
          pantallaactual = 4;
          bcambiar.drawButton(true);
        }
        if (bmas.justPressed()) {
          bmas.drawButton(true);
          delay(50);
          bmas.drawButton(false);
          delay(50);
          dipmas();
        }
        if (bmenos.justPressed()) {
          bmenos.drawButton(true);
          delay(50);
          bmenos.drawButton(false);
          delay(50);
          dipmenos();
        }
        if (bdistancia.justPressed()) {
          dipselect = 1;
          bdistancia.drawButton(true);
          delay(500);
          bdistancia.drawButton(false);
          delay(500);
        }
        if (bvelentrada.justPressed()) {
          dipselect = 2;
          bvelentrada.drawButton(true);
          delay(500);
          bvelentrada.drawButton(false);
          delay(500);
        }
        if (bvelsalida.justPressed()) {
          dipselect = 3;
          bvelsalida.drawButton(true);
          delay(500);
          bvelsalida.drawButton(false);
          delay(500);
        }
        if (btsecado.justPressed()) {
          dipselect = 4;
          btsecado.drawButton(true);
          delay(500);
          btsecado.drawButton(false);
          delay(500);
        }
        if (bciclos.justPressed()) {
          dipselect = 5;
          bciclos.drawButton(true);
          delay(500);
          bciclos.drawButton(false);
          delay(500);
        }
        if (btmojado.justPressed()) {
          dipselect = 6;
          btmojado.drawButton(true);
          delay(500);
          btmojado.drawButton(false);
          delay(500);
        }
        if (badipinicio.justPressed()) {
          badipinicio.drawButton(true);
          delay(500);
          badipinicio.drawButton(false);
          delay(500);
          pantallaactual = 7;
        }
        break; 

      case 6: 
        bmodificar.press(down && bmodificar.contains(pixel_x, pixel_y));
        bsmas.press(down && bsmas.contains(pixel_x, pixel_y));
        bsmenos.press(down && bsmenos.contains(pixel_x, pixel_y));
        bsvelocidad.press(down && bsvelocidad.contains(pixel_x, pixel_y));
        bstiempo.press(down && bstiempo.contains(pixel_x, pixel_y));
        bsciclos.press(down && bsciclos.contains(pixel_x, pixel_y));
        bcomenzar.press(down && bcomenzar.contains(pixel_x, pixel_y));
        
  
        if (bmodificar.justPressed()) {
          pantallaactual = 4;
          bmodificar.drawButton(true);
        }
        if (bsmas.justPressed()) {
          bsmas.drawButton(true);
          delay(50);
          bsmas.drawButton(false);
          delay(50);
          spinmas();
        }
        if (bsmenos.justPressed()) {
          bsmenos.drawButton(true);
          delay(50);
          bsmenos.drawButton(false);
          delay(50);
          spinmenos();
        }
        if (bsvelocidad.justPressed()) {
          spinselect = 1;
          bsvelocidad.drawButton(true);
          delay(500);
          bsvelocidad.drawButton(false);
          delay(500);
        }
        if (bstiempo.justPressed()) {
          spinselect = 2;
          bstiempo.drawButton(true);
          delay(500);
          bstiempo.drawButton(false);
          delay(500);
        }
        if (bsciclos.justPressed()) {
          spinselect = 3;
          bsciclos.drawButton(true);
          delay(500);
          bsciclos.drawButton(false);
          delay(500);
        }
        
        if (bcomenzar.justPressed()) {
          bcomenzar.drawButton(true);
          delay(50);
          bcomenzar.drawButton(false);
          delay(50);
          pantallaactual = 8;
        }
        break;

      case 7:
        bdregresar.press(down && bdregresar.contains(pixel_x, pixel_y));
        bdactivar.press(down && bdactivar.contains(pixel_x, pixel_y));
        
  
        if (bdregresar.justPressed()) {
          pantallaactual = 0;
          bdregresar.drawButton(true);
        }
        if (bdactivar.justPressed()) {
          bdactivar.drawButton(true);
          dipaction();
          bdactivar.drawButton(false);
        }
        break;
      
      
      case 8:
        bsgirar.press(down && bsgirar.contains(pixel_x, pixel_y));
        bsparar.press(down && bsparar.contains(pixel_x, pixel_y));
        
  
        if (bsparar.justPressed()) {
          pantallaactual = 0;
          bsparar.drawButton(true);
        }
        if (bsgirar.justPressed()) {
          bsgirar.drawButton(true);
          spinaction();
          bsgirar.drawButton(false);
        }
        break;
        

      case 9:
        bcancelar.press(down && bcancelar.contains(pixel_x, pixel_y));
        home();
  
        if (bcancelar.justPressed()) {
          pantallaactual = 0;
          bcancelar.drawButton(true);
        }
        break;

    }

    if(pantallaactual != pantallaanterior){
      if (pantallaactual == 0) {
      tft.fillScreen(BLACK);
      pantallainicial();
    }
    if(pantallaactual == 1){
      tft.fillScreen(BLACK);
      pantallaamodo();
    }
    if(pantallaactual == 2){
      tft.fillScreen(BLACK);
      pantalladip();
    }
    if(pantallaactual == 3){
      tft.fillScreen(BLACK);
      pantallaspin();
    }
    if(pantallaactual == 4){
      tft.fillScreen(BLACK);
      pantallaautomatico();
    }
    if(pantallaactual == 5){
      tft.fillScreen(BLACK);
      pantallaautodip();
    }
    if(pantallaactual == 6){
      tft.fillScreen(BLACK);
      pantallaautospin();
    }
    if(pantallaactual == 7){
      tft.fillScreen(BLACK);
      ciclodip();
    }
    if(pantallaactual == 8){
      tft.fillScreen(BLACK);
      ciclospin();
    }
    if(pantallaactual == 9){
      tft.fillScreen(BLACK);
      pantallalevel();
    }

    pantallaanterior = pantallaactual;
    }

  

  }
