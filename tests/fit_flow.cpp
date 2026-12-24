// Fluxo do Treino Ritmo com o Fit.h e o Backlight.h do firmware e uma placa de mentira:
// escolher o exercício, sincronizar, reiniciar no meio, descanso com a tela apagada.
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <initializer_list>
#include <map>
#include <new>
#include <sstream>
#include <string>
#include <vector>
#include "../ArquedyMini/Core.h"
#define ARQ_BACKLIGHT_ACTIVE_LOW 0
#define ARQ_API_URL "https://example.invalid/v1/resumo"
#define ARQ_API_TOKEN "teste"
constexpr int UTC_OFFSET=-3*3600;
static uint32_t board=0;
static uint32_t millis(){return board;}
static uint32_t esp_random(){return 7;}
template<class T> T constrain(T v,T a,T b){return v<a?a:v>b?b:v;}
template<class T> T min(T a,T b){return a<b?a:b;}
namespace ui {
using namespace arq;
struct Nvs {
  std::map<std::string,std::vector<uint8_t>> kv;
  size_t putBytes(const char *k,const void *v,size_t n){auto b=static_cast<const uint8_t*>(v);kv[k].assign(b,b+n);return n;}
  size_t getBytes(const char *k,void *v,size_t n){
    auto it=kv.find(k);if(it==kv.end()||it->second.size()>n)return 0;
    memcpy(v,it->second.data(),it->second.size());return it->second.size();
  }
  size_t getBytesLength(const char *k){auto it=kv.find(k);return it==kv.end()?0:it->second.size();}
  bool remove(const char *k){return kv.erase(k)>0;}
} memory;
struct Canvas {
  void fillRect(int,int,int,int,int){}
  void fillRoundRect(int,int,int,int,int,int){}
  void fillCircle(int,int,int,int){}
  void fillTriangle(int,int,int,int,int,int,int){}
} g;
struct {uint32_t day=0;int cups=0,waterGoal=8;} cfg;
struct {bool changed=false;int pending=0,delayed=0;void drink(Tick){}} assist;
struct {bool portable=false;int sarcasm=0;} extra;
struct {bool sleeping(int){return false;}} life;
namespace phone {int pin=-1;}
enum Screen {FACE,PAIR,PLAYER,WATER} page=FACE;
bool nv=true,wifi=true,onlineMode=true,taskDue=false;
int hour=12;
Tick lastInput=0;
Keys keys;
constexpr uint16_t white=0xffff,muted=0x9d37,cyan=0x76fb,gold=0xfe29;
#include "../ArquedyMini/Backlight.h"
std::string shown,said;
void notice(const char *s,Mood,Tick,Tick=2600){said=s;}
void bell(const char *s,Tick n){screen.wake(n);notice(s,HAPPY,n);}
void textLine(const char *s,int,uint16_t=white,int=1){shown+=s;shown+='\n';}
void networkBegin(){}
uint32_t receivedXP=0;
void receiveFitXP(const char *owner,uint32_t total,Tick){
  assert(!strcmp(owner,"abcd12345678"));
  receivedXP=total;
}
#include "../ArquedyMini/Fit.h"
}
using namespace ui;
static std::string row(char id,int set,int total,const char *name){
  char b[96];snprintf(b,sizeof b,"%s%c|%d|%d|20000|10|60|0|%s\n","00000000000000"  "0",id,set,total,name);return b;
}
static std::string sheet(std::initializer_list<std::string> rows){
  std::string s="fit|0|0|2000|0|1|0|3|0|800|0|800|abcdef|"+std::to_string(rows.size())+"|"+std::to_string(rows.size())+"|-\n";
  for(auto &r:rows)s+=r;
  return s+"end";
}
static void receive(const std::string &text,Tick n){strcpy(fit::response,text.c_str());fit::sending=false;fit::accept(true,n);}
static void reply(const char *text,Tick n){strcpy(fit::response,text);fit::sending=true;fit::accept(true,n);}
static const char *current(){return fit::plan.row[0].name;}
static bool sees(const char *s){shown.clear();fit::draw(board);return shown.find(s)!=std::string::npos;}
// Um ciclo da placa: igual ao appTick, sem botões.
static void idleUntil(Tick end){
  for(;board<end;board+=100){
    fit::tick(board);
    screen.brief=fit::box.linked&&(page==PAIR||page==PLAYER);
    screen.read(false,false,board,false);
  }
}
int main(){
  const std::string remada1=row('1',1,2,"Remada alta"),remada2=row('2',2,2,"Remada alta"),
    rosca1=row('3',1,2,"Rosca direta"),rosca2=row('4',2,2,"Rosca direta"),supino=row('5',1,1,"Supino reto");
  board=10000;screen.begin(board);page=PLAYER;fit::box.linked=true;fit::previousTick=board;
  const auto initial=sheet({remada1,remada2,rosca1,rosca2,supino});
  receive(initial,board);
  assert(receivedXP==0);
  receive(initial+"\nxp|abcd12345678|92!",board);
  assert(receivedXP==92);
  assert(!strcmp(current(),"Remada alta")&&sees("B Trocar exercicio"));

  // Remada ocupada: B abre a lista já no próximo; B faz esse.
  fit::action(B,board);
  assert(fit::picking&&sees("Supino reto")&&sees("2/3  Faltam 2")&&sees("B Fazer"));
  fit::action(A,board);assert(sees("3/3  Falta 1"));
  fit::action(A,board);assert(sees("1/3"));
  fit::action(A,board);fit::action(B,board);
  assert(!fit::picking&&!strcmp(current(),"Rosca direta")&&fit::plan.count==5&&fit::plan.left==5);
  assert(!strcmp(fit::plan.row[2].name,"Remada alta")&&fit::plan.row[2].set==1);

  // Reinício: a escolha está gravada.
  fit::Plan back;fit::Cursor cur;assert(fit::loadPlan(memory,back,cur)&&!strcmp(back.row[0].id,"0000000000000003"));

  // Confirma a série: vai para a fila com o id certo e o descanso começa.
  fit::action(A,board);
  assert(fit::box.count==1&&!strcmp(fit::box.rows[0].id,"0000000000000003")&&fit::remaining==60000);
  assert(fit::loadPlan(memory,back,cur)&&cur.used==1&&back.count==4&&!strcmp(back.row[0].id,"0000000000000004"));

  // A lista abre no descanso (B 3 s) e não para a contagem; B curto continua pausando.
  fit::action(B,board);assert(fit::paused&&!fit::picking);fit::action(B,board);assert(!fit::paused);
  fit::action(RESET,board);assert(fit::picking);
  // Com a lista aberta a ficha não muda por baixo do dedo; esquecida, fecha sozinha em 30 s.
  fit::box.count=0;assert(!fit::prepare(board));
  const Tick opened=board;lastInput=board;idleUntil(opened+30200);
  assert(!fit::picking&&fit::remaining&&fit::remaining<=30000);

  // Tela: apagada durante o descanso, acende sozinha e com brilho cheio no fim dele.
  assert(screen.timeout==300&&screen.level==0);
  idleUntil(opened+59000);assert(screen.level==0&&fit::remaining);
  idleUntil(opened+60200);assert(!fit::remaining&&screen.level==255&&said=="Fim do descanso");
  idleUntil(opened+89000);assert(screen.level>0);
  idleUntil(opened+90300);assert(screen.level==0);

  // O Ritmo devolve a ordem original, sem a série feita: o exercício escolhido continua.
  receive(sheet({remada1,remada2,rosca2,supino}),board);
  assert(!strcmp(current(),"Rosca direta")&&fit::plan.row[0].set==2&&!strcmp(fit::plan.row[1].name,"Remada alta"));
  // Acabou a rosca: volta para a remada, que tinha ficado para trás.
  fit::action(A,board);assert(!strcmp(current(),"Remada alta")&&fit::plan.row[0].set==1);
  reply("ok",board);
  receive(sheet({remada1,remada2,supino}),board);assert(!strcmp(current(),"Remada alta"));
  // Escolher de novo com a remada pela metade e voltar a ela depois.
  fit::remaining=0;fit::action(A,board);reply("ok",board);fit::remaining=0;
  fit::action(B,board);fit::action(B,board);assert(!strcmp(current(),"Supino reto"));
  fit::action(B,board);fit::action(B,board);assert(!strcmp(current(),"Remada alta")&&fit::plan.row[0].set==2);

  // O ajuste de carga é da série exibida: trocar de exercício não o leva junto.
  fit::action(HOLD,board);fit::action(B,board);fit::action(HOLD,board);fit::action(HOLD,board);
  assert(!fit::edit&&fit::adjusted&&fit::plan.row[0].qty==11);
  fit::action(B,board);fit::action(B,board);assert(!fit::adjusted&&fit::plan.row[0].qty==10);

  // Só um exercício: não há o que trocar, B volta a sincronizar.
  receive(sheet({remada2}),board);assert(sees("B Sincronizar"));
  fit::urgent=false;fit::action(B,board);assert(!fit::picking&&fit::urgent);
  // Outra sessão: vale a ordem dela.
  std::string other=sheet({supino,remada2});other.replace(other.find("abcdef"),6,"fedcba");
  receive(other,board);assert(!strcmp(current(),"Supino reto"));

  // Automático desligado: fora do treino a tela fica acesa; no treino apaga em 30 s.
  screen.automatic=false;page=FACE;screen.show(board);idleUntil(board+60000);assert(screen.level==255);
  page=PLAYER;screen.show(board);idleUntil(board+30200);assert(screen.level==0);
  // Código de vínculo na tela: não vale o prazo curto.
  screen.automatic=true;fit::box.linked=false;page=PAIR;screen.show(board);idleUntil(board+60000);assert(screen.level==255);
  // Prazo escolhido continua o mesmo nas outras telas.
  assert(screen.timeout==300);

  // Lista com 48 séries de 16 exercícios: o último pode ser escolhido e nada se perde.
  fit::Plan p;p.count=p.left=48;
  for(int i=0;i<48;i++){snprintf(p.row[i].id,17,"%016x",i);snprintf(p.row[i].name,20,"Ex %d",i/3);p.row[i].set=short(i%3+1);}
  assert(fit::groupOf(p,"000000000000002f")==45&&fit::groupOf(p,"x")==-1&&fit::groupEnd(p,45)==48);
  assert(fit::bringFront(p,45)&&!strcmp(p.row[2].id,"000000000000002f")&&!strcmp(p.row[3].id,"0000000000000000")&&!strcmp(p.row[47].id,"000000000000002c"));
  assert(!fit::bringFront(p,0)&&!fit::bringFront(p,-1)&&!fit::bringFront(p,48));
  // Dois exercícios seguidos com o mesmo nome curto: a série recomeça e separa os dois.
  for(int i=0;i<6;i++)strcpy(p.row[i].name,"Igual");
  assert(fit::groupEnd(p,0)==3&&fit::groupEnd(p,3)==6);
  auto &reset=fit::restart;
  assert(!reset.hold(true,0)&&!reset.hold(true,4999));
  assert(!reset.hold(false,5000)&&!reset.hold(true,5001));
  assert(!reset.hold(true,10000)&&reset.hold(true,10001));
  // Uma resposta que já estava em voo ou sem XP não pode confirmar.
  fit::box.linked=true;reset.begin(10001);
  receive(initial+"\nxp|abcd12345678|92!",board);
  assert(!reset.ready);
  fit::urgent=true;fit::box.count=0;fit::edit=0;fit::picking=false;
  assert(fit::prepare(board));receive(initial,board);assert(!reset.ready);
  fit::urgent=true;assert(fit::prepare(board));
  receive(initial+"\nxp|abcd12345678|92!",board);assert(reset.ready);
  fit::baseline=180;
  assert(fit::workouts(179)==0&&fit::fitLevel(fit::workouts(180))==1);
  assert(fit::fitLevel(fit::workouts(183))==2&&fit::fitLevel(fit::workouts(380))==100);
  puts("fluxo Fit OK");
}
