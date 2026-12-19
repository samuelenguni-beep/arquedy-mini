#define ARQ_LIFE_URL "https://example.invalid/v1/vida"
#define ARQ_LIFE_TOKEN "00000000000000000000000000000000"
#include "App.h"
#include <cassert>
namespace ui {
#include "PersonaSync.h"
}
using namespace ui;

int main(){
  appBegin();timer=20000;hour=12;
  assert(persona.valid());
  auto id=persona.identity;
  persona.pat(true,false,false);personaDirty=true;
  memory.fail="mind2";assert(!savePersona() && personaError);
  memory.fail="";assert(savePersona() && persona.irritation);
  memory.store["mind2"][16]^=1;
  loadPersona();assert(persona.identity==id && !persona.irritation);
  for(int i=0;i<4;i++)persona.pat(true,false,false);
  assert(persona.emotion(DRY)==ANGRY);
  int angry=persona.irritation;persona.pat(false,true,true);
  assert(persona.irritation==angry-20);
  for(int i=0;i<30;i++)persona.minute(false);
  assert(!persona.irritation);
  persona.date(20101,1500);
  for(int i=0;i<5;i++)persona.study(21);
  assert(persona.trophies==1 && persona.best()==5);
  assert(!persona.date(20101,1500));
  persona.date(20102,1501);
  assert(!persona.points && persona.days[1].focus==5 && strstr(persona.letter,"20h"));
  page=MENU;selected=PET_HOUSE;action(B,timer);assert(visit==HOUSE);
  for(int i=0;i<4;i++){draw(timer);action(A,timer);}
  assert(!persona.room);action(B,timer);assert(visit==HOME_FACE);
  page=MENU;selected=PET_PROFILE;action(B,timer);assert(visit==PROFILE);draw(timer);action(BACK,timer);
  page=MENU;selected=PET_MAIL;action(B,timer);assert(visit==MAIL && !persona.unread);draw(timer);action(B,timer);
  assert(letters::wants(timer));letters::prepare(timer);
  assert(strstr(letters::payload,"20101 1 5 0 0 0 0 0 0 0 5"));
  strcpy(letters::response,"20102|87|1|Boa tarde");letters::accept(true,timer);
  assert(persona.unread && cloudSignal && cloudCpu==87);
  persona.unread=0;letters::accept(true,timer);assert(!persona.unread);
  strcpy(letters::response,"20102|101|1|Invalid");letters::accept(true,timer);
  assert(!letters::success && !strcmp(persona.letter,"Boa tarde"));
  assert(!(HabitRule{AT_HOUR,24,0}.valid()));
  persona.rules[0]={CPU_HIGH,80,1};
  synced=true;duration=0;focus.running=true;personaTick(timer);
  assert(!persona.fired);focus.running=false;personaTick(timer+2000);
  assert(persona.fired==1 && reaction==SWEAT);
  persona.date(20109,1501);assert(persona.best()==-1 && !persona.fired);
  printf("OK: persona (%zu bytes), NVS, botoes, visitas, temporadas, sincronizacao e regras\n",sizeof persona);
}
