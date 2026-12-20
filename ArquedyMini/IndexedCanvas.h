#pragma once
// Included inside ui, after lcd. Two 4-bit indices per byte, RGB565 on the TFT.
// The palette belongs to one frame. A 17th color flushes the frame and draws
// directly until the next clear, without allocating memory during TLS.
class IndexedCanvas final : public Adafruit_GFX {
public:
  static constexpr int side=128, frameBytes=side*side/2;
private:
  uint8_t pixels[frameBytes];
  uint16_t colors[16]={};
  uint8_t used=0,last=0;
  bool direct=false;

  int indexFor(uint16_t c){
    if(direct)return -1;
    if(used && colors[last]==c)return last;
    for(int i=0;i<used;i++)if(colors[i]==c)return last=i;
    if(used==16){
      flush();
      direct=true;
      return -1;
    }
    colors[used]=c;
    return last=used++;
  }
  void put(int pos,uint8_t id){
    auto &p=pixels[pos/2];
    p=(pos&1)?(p&0xf0)|id:(p&15)|(id<<4);
  }
public:
  IndexedCanvas():Adafruit_GFX(side,side){fillScreen(0);}
  bool streaming()const{return direct;}
  const uint8_t *data()const{return pixels;}
  const uint16_t *palette()const{return colors;}
  void fillScreen(uint16_t c) override{
    direct=false;used=1;last=0;colors[0]=c;
    memset(pixels,0,sizeof pixels);
  }
  void drawPixel(int16_t x,int16_t y,uint16_t c) override{
    if(x<0 || x>=side || y<0 || y>=side)return;
    int id=indexFor(c);
    if(id<0){lcd.drawPixel(x,y,c);return;}
    put(y*side+x,id);
  }
  void drawFastHLine(int16_t x,int16_t y,int16_t w,uint16_t c) override{
    if(y<0 || y>=side)return;
    int left=w<0?x+w+1:x, right=w<0?x+1:x+w;
    if(left<0)left=0;
    if(right>side)right=side;
    if(left>=right)return;
    int id=indexFor(c);
    if(id<0){lcd.drawFastHLine(left,y,right-left,c);return;}
    int p=y*side+left, end=y*side+right;
    if(p&1)put(p++,id);
    if(p<end){
      memset(pixels+p/2,id*17,(end-p)/2);
      if(end&1)put(end-1,id);
    }
  }
  void drawFastVLine(int16_t x,int16_t y,int16_t h,uint16_t c) override{
    if(x<0 || x>=side)return;
    int top=h<0?y+h+1:y, bottom=h<0?y+1:y+h;
    if(top<0)top=0;
    if(bottom>side)bottom=side;
    if(top>=bottom)return;
    int id=indexFor(c);
    if(id<0){lcd.drawFastVLine(x,top,bottom-top,c);return;}
    for(int i=top;i<bottom;i++)put(i*side+x,id);
  }
  // Byte offsets, within one row. Each pair is sent in one SPI transfer.
  void sendRun(int first,int end)const{
    uint16_t row[side];
    int n=0;
    for(int i=first;i<end;i++){
      row[n++]=colors[pixels[i]>>4];
      row[n++]=colors[pixels[i]&15];
    }
    lcd.drawRGBBitmap((first*2)%side,first*2/side,row,n,1);
  }
  void flush()const{
    if(direct)return;
    for(int p=0;p<frameBytes;p+=side/2)sendRun(p,p+side/2);
  }
};
