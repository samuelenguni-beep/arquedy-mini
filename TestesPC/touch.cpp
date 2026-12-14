#include <cassert>
#include <cstdio>
#include "TouchInput.h"
#include "FT6336.h"
using F=arq::Finger;
using arq::Tick;
int main(){
  int sx=0,sy=0;
  uint8_t packet[]={1,0x80,209,0x31,24}; // contact, track 3, portrait (209,280)
  assert(ft6336::decode(packet,sx,sy)==ft6336::DOWN && sx==280 && sy==30);
  packet[0]=0;assert(ft6336::decode(packet,sx,sy)==ft6336::UP);
  packet[0]=2;assert(ft6336::decode(packet,sx,sy)==ft6336::CANCEL);
  packet[0]=1;packet[2]=255;assert(ft6336::decode(packet,sx,sy)==ft6336::CANCEL);
  uint8_t edge[]={1,0,0,0,0};
  assert(ft6336::decode(edge,sx,sy)==ft6336::DOWN && sx==0 && sy==239);
  F f;
  auto feed=[&](bool pressed,Tick t,int x=160,int y=80,int scene=0){
    return f.sample(pressed,x,y,t,scene,scene==1,scene==0);
  };
  feed(false,59999);assert(f.light==255);
  feed(false,60000);assert(f.light==128);
  feed(false,119999);assert(f.light==128);
  feed(false,120000);assert(f.light==0);
  feed(true,121000);assert(f.light==255);
  feed(true,125000);assert(feed(false,125020)==F::IDLE);
  Tick t=126000;
  auto tap=[&](int x,int y,Tick d,int scene=0,int dy=0){
    feed(true,t,x,y,scene);
    feed(true,t+d,x,y+dy,scene);
    assert(feed(false,t+d+8,0,0,scene)==F::IDLE);
    t+=d+30;
    return feed(false,t,0,0,scene);
  };
  assert(tap(48,120,80)==F::RIGHT);
  assert(tap(48,120,900)==F::LONG_B);
  assert(tap(48,120,3000)==F::LONGER_B);
  assert(tap(260,30,90)==F::LEFT);
  assert(tap(260,90,2999)==F::LONG_B);
  assert(tap(260,90,3000)==F::LONGER_B);
  assert(tap(260,150,40)==F::HOME);
  assert(tap(260,210,40)==F::PALETTE);
  assert(tap(100,60,40,1)==F::ROW_UP);
  assert(tap(100,116,40,1)==F::ROW_MID);
  assert(tap(100,167,40,1)==F::ROW_DOWN);
  assert(tap(100,60,160,1,70)==F::PREV);
  assert(tap(100,130,160,1,-70)==F::NEXT);
  assert(tap(40,100,40,3)==F::LEFT);
  assert(tap(180,100,40,3)==F::RIGHT);
  feed(true,t,180,100);assert(feed(false,t+50,0,0,200)==F::IDLE);
  f.last=UINT32_MAX-100;feed(false,59900);assert(f.light==128);
  feed(false,119900);assert(f.light==0);
  f.automatic=false;feed(false,200000);assert(f.light==255);
  puts("OK: gestos, menu, jogos, alerta durante toque, brilho, despertar e rollover");
}
