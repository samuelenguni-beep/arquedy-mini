// Simula os botões, o display e a NVS sem carregar a pilha de rede do ESP32.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <new>
#include <string>
using std::min;
using Tick=uint32_t;
#define ARQ_API_URL "https://example.org/v1/resumo"
#define ARQ_API_TOKEN "test"
enum Event{A,B,BOTH,RESET,HOLD};
enum {PAIR,PLAYER,WATER,FACE,DRY,SAD,HAPPY,PROUD,STAR,FOCUSED,white,cyan,gold,muted};
int page=PLAYER,hour=12,UTC_OFFSET=0;
bool nv=true,onlineMode=true,wifi=true,taskDue=false;
Tick lastInput=0;
struct {
  size_t putBytes(const char*,const void*,size_t n){return n;}
  size_t getBytes(const char*,void*,size_t){return 0;}
  size_t getBytesLength(const char*){return 0;}
  void remove(const char*){}
} memory;
struct {int cups,waterGoal,day;} cfg;
struct {int pending,delayed;bool changed;void drink(Tick){}} assist;
struct {bool portable;int sarcasm;} extra;
struct {bool sleeping(int){return false;}} life;
struct {void show(Tick){} void wake(Tick){}} screen;
namespace phone {int pin=-1;}
struct {
  void fillRect(int x,int y,int w,int h,int){assert(x>=0&&x+w<=128&&y>=34&&y+h<=83);}
  void fillRoundRect(int x,int y,int w,int h,int,int c){fillRect(x,y,w,h,c);}
  void fillCircle(int x,int y,int r,int c){fillRect(x-r,y-r,2*r+1,2*r+1,c);}
  void fillTriangle(int,int,int,int,int,int,int){}
} g;
std::string lines;
void textLine(const char*s,int,int=0,int size=1){assert(strlen(s)*6*size<=128);lines+=s;}
void notice(const char*,int,Tick,int=0){}
void bell(const char*,Tick){}
void networkBegin(){}
Tick millis(){return 1000;}
unsigned esp_random(){return 1;}
int constrain(int n,int lo,int hi){return std::max(lo,min(n,hi));}
unsigned received=0;
void receiveFitXP(const char *owner,uint32_t total,Tick){
  assert(!strcmp(owner,"abcd12345678"));received=total;
}
#include "../ArquedyMini/Fit.h"
int main(){
  using namespace fit;
  static_assert(sizeof(EventRow)==32&&sizeof(request)==160&&sizeof(response)==3586,"Memoria Fit");
  box.linked=true;
  strcpy(box.token,"test");
  plan.count=plan.left=2;
  auto &row=plan.row[0];
  strcpy(row.id,"0123456789abcdef");
  strcpy(row.name,"Bicicleta");
  row.cardio=1;row.qty=20;row.rest=90;
  plan.row[1].qty=12;plan.row[1].grams=22500;
  draw(1);
  assert(lines.find("Serie")==std::string::npos&&lines.find("20 min")!=std::string::npos);
  action(HOLD,2);action(B,3);action(HOLD,4);action(A,5);
  assert(box.count==1&&box.rows[0].qty==21&&!remaining&&plan.count==1);
  assert(prepare(6)&&strstr(request,"|set|0123456789abcdef|0|21|"));
  strcpy(response,"cardio");accept(true,7);
  assert(!box.count);
  lines.clear();draw(8);
  assert(lines.find("Serie")!=std::string::npos&&lines.find("22.50 kg x 12")!=std::string::npos);
  row.cardio=1;row.qty=300;
  action(HOLD,9);action(B,10);assert(row.qty==300);
  row.qty=1;action(A,11);assert(row.qty==1);
  action(HOLD,12);action(A,13);
  assert(prepare(14)&&strstr(request,"|0|1|"));
  strcpy(response,"different");accept(true,15);
  assert(blocked&&box.count==1);
  lines.clear();draw(16);assert(lines.find("kg")==std::string::npos);
  blocked=false;page=PAIR;
  for(int i=0;i<=201;i++){plan.total=i;lines.clear();draw(9);}
  box.count=0;urgent=true;assert(prepare(20)&&strstr(request,"|sync|xp"));
  const char *body="fit|0|0|2000|1|1|1|3|0|800|0|800|-|0|0|-\nend";
  strcpy(response,body);accept(true,21);assert(!failed&&!received);
  strcpy(response,body);strcat(response,"\nxp|abcd12345678|92");accept(true,22);
  assert(!received);
  strcpy(response,body);strcat(response,"\nxp|abcd12345678|92!");accept(true,23);
  assert(received==92);
  puts("cardio e painel Fit OK");
}
