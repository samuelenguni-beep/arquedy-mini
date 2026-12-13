#include "App.h"
#include <cassert>
int main(){
 using namespace ui;appBegin();timer=20000;
 present();assert(pixelsWritten==16384);pixelsWritten=0;present();assert(!pixelsWritten);
 for(int i:{0,1,127,128,16383})g.getBuffer()[i]=1;
 present();assert(pixelsWritten==5);
 action(RESET,timer);assert(page==ENERGY);action(B,timer);assert(extra.portable);
 action(A,timer);assert(page==HIBERNATE);action(A,timer);assert(cursor==1);
 action(B,timer);assert(page==POWER_OFF);action(B,timer);assert(!ending);
 life.coins=123;cfg.cups=4;sessionSets=6;assist.mark(321);watch=Watch{100,timer,true};
 for(auto k:{"resume1","auxB","plus1","v4b"}){
   memory.fail=k;
   if(k==std::string("auxB"))memory.fail=cfg.seq%2?"auxB":"auxA";
   if(k==std::string("plus1"))memory.fail=extra.seq%2?"plus2":"plus1";
   if(k==std::string("v4b"))memory.fail=state.seq%2?"v4b":"v4a";
   action(RESET,timer);assert(ending);finishPower(timer);assert(!parked && !ending);
 }
 memory.fail="";action(RESET,timer);finishPower(timer);assert(parked);
 timer+=100000;appTick();assert(watch.total==100);
 auto good=memory.store["resume1"];memory.store["resume1"][10]^=1;
 watch={};resumeAll(timer);assert(!watch.running);
 memory.store["resume1"]=good;state={};extra={};assist={};sessionSets=0;
 load();resumeAll(timer);assert(life.coins==123 && cfg.cups==4 && extra.portable);
 assert(sessionSets==6 && assist.lap[0]==321 && watch.running && watch.total==100);
 watch.update(timer+13);assert(watch.total==113);assert(!memory.getBytesLength("resume1"));
 puts("OK: pixel diff, shutdown, 4 NVS failures, corrupt resume, restart, elapsed time");
}