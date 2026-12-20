#pragma once
struct PreviousFrame {
  uint8_t pixels[IndexedCanvas::frameBytes];
  uint16_t colors[16];
};
PreviousFrame *previous=nullptr;
void freeFrame(){delete previous;previous=nullptr;}
void fullFrame(){g.flush();}
void present(){
  if(g.streaming()){freeFrame();return;}
  const auto *pixels=g.data();
  if(!previous){
    fullFrame();
#if defined(ARDUINO_ARCH_ESP32)
#if ARQ_WEB
    if(fetchBusy || (onlineMode && !wifi && !ap))return;
#endif
    if(ESP.getFreeHeap()<84000)return;
#endif
    previous=new(std::nothrow) PreviousFrame;
    if(!previous)return;
  }else if(memcmp(previous->colors,g.palette(),sizeof previous->colors)){
    // A byte can represent different colors after a palette change.
    fullFrame();
  }else{
    constexpr int stride=IndexedCanvas::side/2;
    for(int y=0;y<IndexedCanvas::frameBytes;y+=stride){
      int i=y,end=y+stride;
      while(i<end){
        if(previous->pixels[i]==pixels[i]){i++;continue;}
        int first=i;
        do{previous->pixels[i]=pixels[i];i++;}while(i<end && previous->pixels[i]!=pixels[i]);
        g.sendRun(first,i);
      }
    }
    return;
  }
  memcpy(previous->pixels,pixels,sizeof previous->pixels);
  memcpy(previous->colors,g.palette(),sizeof previous->colors);
}
