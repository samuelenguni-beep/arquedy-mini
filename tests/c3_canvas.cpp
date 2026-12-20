#include <cassert>
#include <cstdint>
#include <cstring>
#include <new>
#include <random>

struct Adafruit_GFX {
  Adafruit_GFX(int,int){}
  virtual void drawPixel(int16_t,int16_t,uint16_t)=0;
  virtual void fillScreen(uint16_t)=0;
  virtual void drawFastHLine(int16_t,int16_t,int16_t,uint16_t)=0;
  virtual void drawFastVLine(int16_t,int16_t,int16_t,uint16_t)=0;
};
struct Display {
  uint16_t pixels[128][128]={};
  void drawPixel(int x,int y,uint16_t c){
    if(x>=0 && y>=0 && x<128 && y<128)pixels[y][x]=c;
  }
  void drawFastHLine(int x,int y,int w,uint16_t c){
    for(int i=0;i<abs(w);i++)drawPixel(x+(w<0?-i:i),y,c);
  }
  void drawFastVLine(int x,int y,int h,uint16_t c){
    for(int i=0;i<abs(h);i++)drawPixel(x,y+(h<0?-i:i),c);
  }
  void drawRGBBitmap(int x,int y,uint16_t *p,int w,int h){
    assert(x>=0 && y>=0 && y<128 && x+w<=128 && w>0 && h==1);
    memcpy(&pixels[y][x],p,w*sizeof(uint16_t));
  }
} lcd,expected;
#include "../ArquedyMini/IndexedCanvas.h"
IndexedCanvas g;
#define ARDUINO_ARCH_ESP32 1
#define ARQ_WEB 1
struct Heap { unsigned bytes=100000; unsigned getFreeHeap(){return bytes;} } ESP;
bool fetchBusy=false,onlineMode=true,wifi=true,ap=false;
#include "../ArquedyMini/DisplayFrame.h"
int main(){
  static_assert(IndexedCanvas::frameBytes==8192);
  static_assert(sizeof(PreviousFrame)==8224);
  std::mt19937 rng(31);
  for(int f=0;f<160;f++){
    if(f%8==0)freeFrame();
    fetchBusy=f%8==0;
    ESP.bytes=fetchBusy?64444:100000;
    uint16_t bg=f/4;
    g.fillScreen(bg);
    for(auto &row:expected.pixels)for(auto &p:row)p=bg;
    int count=f%8==7?22:12;
    for(int i=0;i<count;i++){
      g.drawPixel(i,0,100+i);expected.drawPixel(i,0,100+i);
    }
    assert(g.streaming()==(count>15));
    for(int j=0;j<400;j++){
      int x=int(rng()%200)-36,y=int(rng()%200)-36,w=int(rng()%401)-200;
      uint16_t c=100+rng()%count;
      switch(rng()%3){
        case 0:g.drawFastHLine(x,y,w,c);expected.drawFastHLine(x,y,w,c);break;
        case 1:g.drawFastVLine(x,y,w,c);expected.drawFastVLine(x,y,w,c);break;
        default:g.drawPixel(x,y,c);expected.drawPixel(x,y,c);
      }
    }
    present();
    assert(!memcmp(lcd.pixels,expected.pixels,sizeof lcd.pixels));
    if(fetchBusy || g.streaming())assert(!previous);
  }
  freeFrame();
}
