#pragma once
#include "Core.h"
namespace arq {
struct Finger {
  Tick last=0, start=0;
  int x=0,y=0,dx=0,dy=0,context=0;
  bool down=false,ignore=false, automatic=true;
  int light=255;
  enum Command { IDLE, LEFT, RIGHT, HOME, PALETTE, LONG_B, LONGER_B,
                 PREV, NEXT, ROW_UP, ROW_MID, ROW_DOWN };
  Command sample(bool pressed,int px,int py,Tick now,int scene,bool menu,bool face){
    if(pressed){
      if(!down){
        ignore=ignore || light==0;
        x=px;y=py;dx=dy=0;start=now;context=scene;
      }
      down=true;last=now;light=255;
      if(context!=scene)ignore=true;
      if(abs(px-x)>abs(dx))dx=px-x;
      if(abs(py-y)>abs(dy))dy=py-y;
      return IDLE;
    }
    if(!down){
      ignore=false;
      if(automatic && light!=0)light=now-last>=120000?0:now-last>=60000?128:255;
      if(!automatic)light=255;
      return IDLE;
    }
    if(now-last<18)return IDLE; // filter brief gaps in FT6336 reports
    down=false;
    bool cancel=ignore || scene!=context;
    ignore=false;
    if(cancel)return IDLE;
    Tick d=last-start;
    if(x<240 && menu && abs(dy)>=32 && abs(dy)>abs(dx))return dy<0?NEXT:PREV;
    if(abs(dx)>25 || abs(dy)>25)return IDLE;
    if(x>=240){
      if(y<60)return d>=900?HOME:LEFT;
      if(y>=180)return PALETTE;
      if(y>=120)return HOME;
    }else if(menu){
      if(y<35 || y>=192)return IDLE;
      return y<91?ROW_UP:y<142?ROW_MID:ROW_DOWN;
    }else if(!face && x<120)return d>=900?HOME:LEFT;
    return d>=3000?LONGER_B:d>=900?LONG_B:RIGHT;
  }
};
}
