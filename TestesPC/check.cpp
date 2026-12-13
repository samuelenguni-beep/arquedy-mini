#include "App.h"
#include <cassert>
int main(){
  using namespace ui;appBegin();
  for(timer=0;timer<65000;timer+=40)appTick();
  assert(page==FACE);
  action(A,timer);action(A,timer);action(B,timer);assert(page==CHRONO);
  action(B,timer);action(BACK,timer);timer+=5000;appTick();assert(watch.total==5000);
  for(int i=0;i<COUNT;i++){page=Screen(i);draw(timer);}
  page=COUNTDOWN;action(A,timer);assert(cfg.minutes==6);
  action(B,timer);assert(assist.timer.running);
  action(BACK,timer);timer+=360000;appTick();assert(assist.first()==4);
  action(B,timer);assert(!assist.pending);
  page=WATER;action(B,timer);assert(cfg.cups==1);action(HOLD,timer);assert(!cfg.cups);
  page=ALARM;action(B,timer);action(A,timer);action(B,timer);action(A,timer);action(B,timer);
  assert(cfg.alarm[0]==481 && cfg.active==1);
  page=OPTIONS;cursor=0;action(B,timer);assert(cfg.work==2);
  puts("OK: fluxo offline 65s, menus, cronometro, timer em segundo plano, copos, ajuste de alarmes");
}
