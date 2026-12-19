#include "App.h"
#include <cassert>
int main(){
  using namespace bootC3;
  appBegin();
  assert(!recovery && !show);
  timer=10200;
  mark(STEP_FETCH);
  start(true,false,true);
  assert(show && recovery && previous==STEP_FETCH && uptime==10);
  displayText.clear();ui::draw(timer);
  assert(displayText.find("MODO LOCAL")!=std::string::npos);
  assert(displayText.find("HTTPS")!=std::string::npos);
  for(timer=10300;timer<75300;timer+=50)appTick();
  assert(show && ui::screen.level);
  mark(STEP_RESTART);start(false,true,true);
  assert(!show && !recovery);
  timer=9200;mark(STEP_WIFI_START);start(false,true,true);
  assert(show && recovery && previous==STEP_WIFI_START);
  start(false,false,false);
  assert(!recovery && previous==STEP_UNKNOWN && uptime==0);
  trace.step=9999;start(true,false,true);
  assert(recovery && previous==STEP_UNKNOWN);
  puts("OK: reset, modo local, painel de diagnostico, reinicio previsto e registro invalido");
}
