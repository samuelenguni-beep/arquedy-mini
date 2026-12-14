#pragma once
#include <Adafruit_ILI9341.h>
#include <Adafruit_FT6206.h>
#include <esp32-hal-rgb-led.h>
#include "TouchInput.h"
#include "SoundS3.h"
namespace ui {
SPIClass displaySPI(HSPI);
Adafruit_ILI9341 lcd(&displaySPI,46,10,-1);
Adafruit_FT6206 sensor;
arq::Finger finger;
bool touchOK=false;
int applied=-1;
uint16_t faceColor=0;
void light(int value){
  if(applied!=value){analogWrite(45,value);applied=value;}
}
void rgb(uint16_t c){
  static int last=-1;
  if(last==c)return;
  last=c;
  rgbLedWrite(42,(c>>11)*60/31,((c>>5)&63)*60/63,(c&31)*60/31);
}
void boardBegin(){
  Serial.begin(115200);
  pinMode(45,OUTPUT);light(0);rgb(0);
  displaySPI.begin(12,13,11,10);
  lcd.begin(40000000);lcd.setRotation(1);lcd.fillScreen(0);light(255);
  Wire.begin(16,15);
  pinMode(17,INPUT_PULLUP);pinMode(18,OUTPUT);
  digitalWrite(18,LOW);delay(10);digitalWrite(18,HIGH);delay(100);
  touchOK=sensor.begin(40,&Wire);
  sound::begin();
  if(!sound::worker)Serial.println("Falha I2S / ES8311 0x18");
  if(!touchOK){
    Serial.println("Falha FT6336G 0x38");
    lcd.setTextSize(2);lcd.print("Falha touch 0x38");delay(1800);
  }
}
bool point(int &x,int &y){
  if(!touchOK || !sensor.touched())return false;
  TS_Point p=sensor.getPoint();
  if((!p.x && !p.y) || p.x<0 || p.x>240 || p.y<0 || p.y>320)return false;
  x=p.y<320?p.y:319;y=p.x<240?239-p.x:0;return true;
}
// Expand the 128x128 artwork in strips without a full 320x240 framebuffer.
void largeFrame(uint16_t *src,uint16_t *prev){
  static uint16_t strip[240*8];
  for(int y=0;y<240;y+=8){
    int first=y*128/240,end=(y+7)*128/240+1;
    if(prev && !memcmp(prev+128*first,src+128*first,(end-first)*256))continue;
    for(int row=0;row<8;row++){
      auto line=src+128*((y+row)*128/240);
      for(int x=0;x<240;x++)strip[row*240+x]=line[x*128/240];
    }
    lcd.drawRGBBitmap(0,y,strip,240,8);
  }
  if(prev)memcpy(prev,src,32768);
}
}
