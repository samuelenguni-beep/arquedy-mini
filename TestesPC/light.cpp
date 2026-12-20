#include "App.h"
#include <cassert>
using namespace ui;
int main(){
  appBegin();
  static_assert(BACKLIGHT_PIN==6 && KEY_A==8 && KEY_B==10);
  action(RESET,1);action(HOLD,2);
  assert(page==DISPLAY_PREFS && cursor==0);
  action(B,3);assert(screen.brightness==10 && screen.level==26);
  action(A,4);action(B,5);assert(screen.timeout==30);
  action(A,6);action(B,7);assert(!screen.automatic);
  screen=Backlight{};screen.begin(8);
  assert(!screen.automatic && screen.timeout==30 && screen.brightness==10);
  screen.read(false,false,90000,false);assert(screen.level==26);
  action(B,90001);assert(screen.automatic);
  // Prazo de 30 s: cheio até 22 s, ~25% aos 27 s, apagada aos 30 s. Passa pelo rollover.
  Tick t=0xfffffff0u;screen.wake(t);
  screen.read(false,false,t+14999,false);assert(screen.level==26);
  screen.read(false,false,t+22000,false);assert(screen.level==26);
  screen.read(false,false,t+24500,false);assert(screen.level==17);
  screen.read(false,false,t+27000,false);assert(screen.level==7);
  screen.read(false,false,t+28500,false);assert(screen.level==4);
  screen.read(false,false,t+30000,false);assert(screen.level==0);
  // O toque que acorda é consumido e a luz sobe a partir de 1 (tela acesa) até 26 em 10 s.
  assert(screen.read(false,true,t+31000,false)==NONE && screen.level==1 && screen.waking);
  assert(screen.read(true,true,t+35000,false)==NONE);
  assert(screen.read(false,false,t+35010,false)==NONE);
  assert(screen.read(false,false,t+35050,false)==NONE);
  assert(screen.read(true,false,t+35100,false)==NONE);
  screen.read(true,false,t+35150,false);screen.read(false,false,t+35200,false);
  assert(screen.read(false,false,t+35250,false)==A);
  assert(screen.level==11 && screen.waking);
  screen.read(false,false,t+41000,false);assert(screen.level==26 && !screen.waking);
  screen.read(false,false,t+70000,false);assert(!screen.level);
  // Alerta com a luz apagada: acende já e sobe gradualmente.
  screen.read(false,false,t+71000,true);assert(screen.level==1);
  screen.read(false,false,t+76000,true);assert(screen.level==13);
  screen.read(false,false,t+81000,true);assert(screen.level==26);
  // Botão no meio da descida: volta a subir do ponto em que estava, sem apagar.
  screen.read(false,false,t+81000+24500,false);assert(screen.level==17);
  screen.read(true,false,t+81000+24510,false);assert(screen.level==17 && screen.waking);
  screen.read(false,false,t+81000+24510+3400,false);assert(screen.level==25);
  memory.fail="lightC3";assert(!screen.save());
  memory.store["lightC3"]={0,0,0,0};screen=Backlight{};screen.begin(0);
  assert(screen.level==255 && screen.timeout==300);
  screen.hibernate();assert(!screen.level);
  puts("OK: GPIO 6, PWM, persistencia, rollover, despertar, alerta e hibernacao");
}
