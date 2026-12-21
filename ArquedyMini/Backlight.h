#pragma once
// Inside ui. One NVS record, independent of the pet and its backup.
#include "Dimmer.h"
struct Backlight {
  unsigned brightness=100,timeout=300;
  bool automatic=true,suppress=false;
  // Ritmo e Treino Ritmo: apaga em 30 s mesmo com prazo maior ou automático desligado.
  bool brief=false;
  static constexpr unsigned BRIEF_S=30;
  bool autoOff()const{return automatic||brief;}
  unsigned limit()const{return brief&&timeout>BRIEF_S?BRIEF_S:timeout;}
  Tick last=0;
  int level=-1;
  static int duty(int value){return ARQ_BACKLIGHT_ACTIVE_LOW?255-value:value;}
  void apply(int value){
    if(value==level)return;
    level=value;
#ifdef ARDUINO_ARCH_ESP32
    analogWrite(BACKLIGHT_PIN,duty(value));
#endif
  }
  int pwm()const{return (brightness*255+50)/100;}
  // Subida gradual ao acordar (Dimmer.h): parte de from no instante rampAt.
  bool waking=false;
  int from=0;
  Tick rampAt=0;
  // Brilho cheio na hora: partida e prévia do ajuste de brilho.
  void show(Tick n){last=n;waking=false;apply(pwm());}
  // Atividade: reinicia a contagem e sobe devagar até o brilho escolhido.
  void wake(Tick n){
    last=n;
    if(level<0||level>pwm()){show(n);return;}
    if(!waking&&level<pwm()){waking=true;from=level;rampAt=n;}
  }
  // Aplica o menor entre a subida do despertar e a descida da inatividade.
  void step(Tick n){
    int up=pwm();
    if(waking){up=dimmer::rise(from,pwm(),n-rampAt);if(up>=pwm())waking=false;}
    const int down=autoOff()?dimmer::idle(pwm(),n-last,limit()*1000):pwm();
    apply(up<down?up:down);
  }
  void begin(Tick n){
    uint32_t pref=300100;
    if(nv && memory.getBytesLength("lightC3")==sizeof pref &&
       memory.getBytes("lightC3",&pref,sizeof pref)==sizeof pref){
      unsigned b=pref%1000,t=(pref/1000)%1000;
      if(b>=10 && b<=100 && b%10==0 && (t==30 || t==60 || t==120 || t==300) && pref<2000000){
        brightness=b;timeout=t;automatic=pref<1000000;
      }
    }
    show(n);
  }
  bool save(){
    uint32_t pref=timeout*1000+brightness+(automatic?0:1000000);
    return nv && memory.putBytes("lightC3",&pref,sizeof pref)==sizeof pref;
  }
  void nextTimeout(){timeout=timeout==30?60:timeout==60?120:timeout==120?300:30;}
  Event read(bool a,bool b,Tick n,bool keepOn){
    // Consume the entire wake gesture, including a held button or chord.
    if(!level && (a || b)){suppress=true;keys=Keys{};lastInput=n;}
    if(suppress){
      wake(n);step(n);
      if(a || b)released=n;
      else if(n-released>=32)suppress=false;
      return NONE;
    }
    Event e=keys.read(a,b,n);
    if(a || b || e!=NONE || keepOn || !autoOff())wake(n);
    step(n);
    return e;
  }
  Tick released=0;
  void hibernate(){
    waking=false;apply(0);
#ifdef ARDUINO_ARCH_ESP32
    // Keep the transistor off when LEDC and the digital domain power down.
    pinMode(BACKLIGHT_PIN,OUTPUT);
    digitalWrite(BACKLIGHT_PIN,duty(0)?HIGH:LOW);
    gpio_hold_en(gpio_num_t(BACKLIGHT_PIN));
    gpio_deep_sleep_hold_en();
#endif
  }
} screen;
