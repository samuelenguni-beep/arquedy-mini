#pragma once
#include "Life.h"
#include <math.h>
namespace arq {
inline uint16_t tint(Mood m,int palette){
  if(palette)return palette==1?0x07ff:palette==2?0xac7f:0x47fa;
  switch(m){
    case SWEET:case SHY:case LOVE_EYES:return 0xfb78;
    case STAR:case FUN:case PROUD:case LAUGH:return 0xff25;
    case ASLEEP:case DREAM:case SAD:case SLEEPY:return 0x9499;
    case ANGRY:case ANNOYED:return 0xfaa6;
    case MUSIC:return 0xb4ff;
    case HAPPY:return 0x76fb;
    default:return 0x76fb;
  }
}
// Zero mantém o rosto clássico quando o Ritmo não está vinculado.
inline int fitAge(int lv){
  if(lv<=0)return 0;
  if(lv<10)return 1+(lv-1)*5/9;
  if(lv<25)return 6+(lv-10)*9/15;
  if(lv<50)return 15+(lv-25)*15/25;
  if(lv<75)return 30+(lv-50)*20/25;
  return lv<100?50+(lv-75)*30/25:80;
}
inline const char* ageLine(int lv,unsigned roll){
  if(lv<=0||roll%4)return nullptr;
  const bool alt=(roll/4)%2;
  if(lv<10)return alt?"Me da colo?":"O que e isso?";
  if(lv<25)return alt?"Bora brincar?":"Olha o que eu fiz!";
  if(lv<50)return alt?"Treino ou selfie?":"Hoje e perna, ne?";
  if(lv<75)return alt?"Juntos ate o fim!":"Uma de cada vez.";
  if(lv<100)return alt?"Sem pressa, chefe.":"Constancia conta.";
  return alt?"Aprendo todo dia.":"Ainda dou aula!";
}
struct Portrait{
  bool tracking=false;
  int gazeX=0,gazeY=0;
  float x=0,y=0,openness[2]={1,1};
  int tx=0,ty=0;
  Tick blink=0,look=0,gap=3800,hold=2800;
  template<class Canvas> void paint(Canvas&g,Mood m,Tick n,Tick elapsed,const Life&life,int palette,uint32_t dice,int level,int fitLv=0){
    const int scale=life.size,w=12+4*scale,h=16+4*scale;
    const auto c=tint(m,palette);
    const bool nap=m==ASLEEP || m==DREAM;
    uint16_t mask=nap?0x18e5:0x21e9;
    const bool baby=fitLv>0&&fitLv<10,child=fitLv>=10&&fitLv<25;
    const bool teen=fitLv>=25&&fitLv<50,adult=fitLv>=50&&fitLv<75;
    const bool veteran=fitLv>=75&&fitLv<100,master=fitLv>=100;
    const uint16_t shell=nap?0x528a:0xef7d,silver=nap?0x738e:0xbdf7;
    // A barra superior termina em y=11 e a legenda começa em y=73.
    if(fitLv){
      g.fillRoundRect(20,16,88,56,20,shell);
      for(int side=-1;side<=1;side+=2)
        g.fillRoundRect(61+side*46,34,6,19,3,nap?0x3186:0x05f6);
    }
    g.fillRoundRect(23,fitLv?19:16,82,fitLv?50:54,18,fitLv&&!nap?0x0843:mask);
    if(fitLv&&!nap)mask=0x0843;
    bool smile=m==HAPPY || m==FUN || m==LAUGH || m==PROUD;
    bool bug=m==FLY || m==BUTTERFLY;
    float wave=sinf(n*0.0025f);
    if(n-blink>=gap){blink=n;gap=2400+dice%4100;}
    if(n-look>=hold){look=n;hold=2100+(dice>>12)%4100;tx=int(dice%11)-5;ty=int((dice>>8)%7)-3;}
    int bx=64+int(sinf(elapsed*.002f)*46),by=26+int(8*cosf(elapsed*.004f));
    int dx=bug?(bx-64)/5:nap || m==FOCUSED?0:tx;
    int dy=bug?-6:nap?0:ty;
    if(tracking && !nap){dx=gazeX;dy=gazeY;}
    x+=(dx-x)*.22f;y+=(dy-y)*.22f;
    int cx=64+int(x),cy=39+int(y+wave*(nap?3:1.6f));
    if(m==MUSIC)cy+=int(4*sinf(.012f*n));
    if(m==LAUGH)cy+=int(3*sinf(.025f*n));
    if(m==SNEEZE && elapsed>700 && elapsed<1150){cy+=6;cx+=int(3*sinf(.09f*n));}
    if(fitLv){cy=cy<35?35:cy>44?44:cy;}
    auto line=[&](int a,int b,int d,int e,int col){g.drawLine(a,b,d,e,col);g.drawLine(a,b+1,d,e+1,col);};
    auto arc=[&](int a,int b,int radius,int bend){
      for(int k=-radius;k<=radius;k++)g.fillCircle(a+k,b+bend*(radius*radius-k*k)/(radius*radius),1,c);
    };
    auto heart=[&](int a,int b,int r){
      g.fillCircle(a-r,b,r,0xfb78);g.fillCircle(a+r,b,r,0xfb78);
      g.fillTriangle(a-r*2,b,a+r*2,b,a,b+3*r,0xfb78);
    };
    if(baby){
      g.drawRoundRect(60,13,9,7,3,c);line(62,19,65,16,c);
      if(!nap)for(int side=-1;side<=1;side+=2)line(cx+side*28,52,cx+side*24,51,0xfb78);
    }
    if(child||adult){
      const uint16_t band=child?0xfaa6:0x05d4;
      g.fillRoundRect(23,17,82,6,3,band);
      if(child)g.fillTriangle(100,20,114,13,110,25,band);
      else g.fillCircle(64,20,4,0xff25);
    }
    if(teen||veteran||master){
      for(int side=-1;side<=1;side+=2){
        int a=64+side*33;
        if(teen){
          line(64+side*17,14,a,16,0xac7f);line(a,16,64+side*46,34,0xac7f);
          g.fillRoundRect(58+side*46,31,12,24,5,0x89fe);
          line(61+side*46,41,67+side*46,41,shell);
        }else{
          g.fillTriangle(a-side*8,16,a+side*13,25,a+side*5,32,silver);
          int ex=cx+side*17;
          line(ex-8,25,ex,22,silver);line(ex,22,ex+8,25,silver);
        }
      }
      if(teen&&m==DRY)line(cx+10,27,cx+25,21,c);
      if(master){
        g.fillTriangle(42,63,86,63,64,72,silver);
        g.fillRoundRect(53,62,22,3,1,mask);
        if(!nap&&life.gear!=2&&life.gear!=3){
          for(int k=-1;k<=1;k++)g.fillTriangle(59+9*k,21,69+9*k,21,64+9*k,13,0xff25);
          g.fillRect(51,21,27,2,0xff25);g.fillCircle(64,19,2,0xf986);
        }
      }
    }
    for(int i=0;i<2;i++){
      int s=i?1:-1,ex=cx+s*(16+scale),ey=cy;
      float factor=1;
      if(nap || (m==WINK && i) || (m==SNEEZE && elapsed>=700 && elapsed<1200))factor=.08f;
      else if(m==BORED || m==SLEEPY || m==YAWN)factor=.52f;
      else if(m==CURIOUS || m==CONFUSED){ey+=s*3;factor=i?.76f:1.04f;}
      else if(m==SURPRISE)factor=1.17f;
      else if(m==FOCUSED || m==THINK)factor=.72f;
      openness[i]+=(factor-openness[i])*.34f;
      float blinkScale=n-blink<160?fabsf(float(n-blink)-80)/80:1;
      int eh=3+int((h-3)*openness[i]*blinkScale);
      int left=ex-w/2,top=ey-eh/2;
      if(m==LOVE_EYES)heart(ex,ey-3,5);
      else if(m==STAR){line(ex-8,ey,ex+8,ey,c);line(ex,ey-9,ex,ey+9,c);line(ex-5,ey-5,ex+5,ey+5,c);line(ex-5,ey+5,ex+5,ey-5,c);}
      else if(nap || smile || (m==WINK && i))arc(ex,ey+2,w/2,nap?3:-4);
      else {
        g.fillRoundRect(left,top,w,eh,eh<w?eh/2:w/3,c);
        if(m==ANNOYED || m==ANGRY || m==FOCUSED || m==SAD)
          g.fillTriangle(left,top,left+w,top,ex+(m==SAD?s:-s)*w/2,top+eh/3,mask);
        if(m==ANGRY)line(ex-s*9,ey-11,ex+s*9,ey-15,c);
        if(m==CONFUSED && !i)line(ex-6,ey-14,ex+6,ey-16,c);
      }
      if(m==PROUD)line(ex-6,ey-12,ex+6,ey-14,c);
      if(m==FUN)g.fillCircle(ex+s*10,ey+10,2,0xfb78);
      if(m==SHY)line(ex-4,ey+13,ex+4,ey+13,0xfb38);
      if(m==SWEET || m==SHY)line(ex-4,ey+14,ex+4,ey+14,0xfb38);
      if(life.gear==1||(veteran&&!nap)){g.drawRoundRect(ex-w/2-4,ey-13,w+8,26,6,0xbdf7);line(cx-8,cy,cx+8,cy,0xbdf7);}
      if(life.gear==4 || (m==MUSIC&&!teen))g.fillRoundRect(cx+s*38-3,cy-7,7,17,3,0xb4ff);
    }
    int my=cy+16;
    if(fitLv&&my>57)my=57;
    if(!nap){
    if(m==SURPRISE || m==YAWN || m==LAUGH || m==SNEEZE){
      int r=m==YAWN?5+int(2*sinf(.005f*elapsed)):6;
      g.fillCircle(cx,my,r,c);g.fillCircle(cx,my,r-2,mask);
    }else if(m==BORED || m==FOCUSED || m==THINK)line(cx-6,my,cx+6,my,c);
    else if(m==DRY&&baby){g.fillCircle(cx,my,4,c);g.fillCircle(cx,my,2,mask);}
    else if(m==DRY&&teen)line(cx-6,my+2,cx+6,my-1,c);
    else if(m==DRY){arc(cx,my,7,4);}
    else if(m==CONFUSED){line(cx-6,my+2,cx+6,my-2,c);}
    else arc(cx,my,smile?8:7,(m==ANNOYED || m==ANGRY || m==SAD)?-4:smile?5:4);
    }
    if(m==SAD || m==SWEAT)g.fillCircle(cx+32,cy+(m==SAD?14:-14)+int(n/80%11),3,0x453f);
    if(m==SWEET || m==DREAM)heart(cx+29,23+int(wave*3),3);
    if(m==ASLEEP){int b=22+int(wave*3);line(106,b,112,b,c);line(112,b,106,b+6,c);line(106,b+6,112,b+6,c);}
    if(m==THINK || m==SLEEPY)for(int j=0;j<=int(n/420%3);j++)g.fillCircle(89+6*j,24,1,c);
    if(bug){
      if(m==BUTTERFLY){int r=2+int(fabsf(sinf(n*.025f))*3);g.fillCircle(bx-r,by,r,0xfafa);g.fillCircle(bx+r,by,r,0xac7f);}
      g.fillCircle(bx,by,2,0xff42);g.drawPixel(bx-4,by-3,0xffff);g.drawPixel(bx+4,by-3,0xffff);
    }
    if(life.gear==2){g.fillTriangle(cx-12,17,cx-12,29,cx,23,0xfb78);g.fillTriangle(cx+12,17,cx+12,29,cx,23,0xfb78);}
    if(life.gear==3){for(int k=-1;k<=1;k++)g.fillTriangle(cx+8*k-5,29,cx+8*k+5,29,cx+8*k,17,0xff25);}
    if(level>=3 && !nap && !bug){g.drawPixel(cx-37,33,c);g.drawPixel(cx+37,33,c);}
    if(level>=5 && !nap && !bug){line(cx-40,30,cx-40,34,c);line(cx+40,30,cx+40,34,c);}
  }
};
}

