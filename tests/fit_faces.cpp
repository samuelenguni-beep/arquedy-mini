#include <cassert>
#include <cstdio>
#include <initializer_list>
#include "../ArquedyMini/Face.h"
using namespace arq;
struct Bounds {
  void drawPixel(int x,int y,int){assert(x>=0&&x<128&&y>=12&&y<73);}
  void drawLine(int x,int y,int a,int b,int c){drawPixel(x,y,c);drawPixel(a,b,c);}
  void fillTriangle(int x,int y,int a,int b,int u,int v,int c){drawLine(x,y,a,b,c);drawPixel(u,v,c);}
  void fillRect(int x,int y,int w,int h,int c){drawLine(x,y,x+w-1,y+h-1,c);}
  void fillRoundRect(int x,int y,int w,int h,int,int c){fillRect(x,y,w,h,c);}
  void drawRoundRect(int x,int y,int w,int h,int,int c){fillRect(x,y,w,h,c);}
  void fillCircle(int x,int y,int r,int c){fillRect(x-r,y-r,2*r+1,2*r+1,c);}
};
int main(){
  assert(fitAge(0)==0&&fitAge(1)==1&&fitAge(10)==6&&fitAge(25)==15);
  assert(fitAge(50)==30&&fitAge(75)==50&&fitAge(100)==80);
  for(int i=1;i<=100;i++)assert(fitAge(i)>=fitAge(i-1));
  assert(!ageLine(0,4)&&!ageLine(1,1));
  Bounds g;
  Life life;
  for(int lv:{1,10,25,50,75,100}){
    assert(ageLine(lv,4)&&ageLine(lv,8));
    for(int gear=0;gear<=4;gear++)for(int size=0;size<=2;size++){
      life.gear=gear;life.size=size;
      Portrait p;
      for(int m=0;m<MOOD_COUNT;m++)for(unsigned t=0;t<5000;t+=80){
        p.tracking=true;p.gazeX=t<2500?-8:8;p.gazeY=t<2500?-6:6;
        p.paint(g,Mood(m),t,t,life,0,t,5,lv);
      }
    }
  }
  puts("rostos Fit OK");
}
