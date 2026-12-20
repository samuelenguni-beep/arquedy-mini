// Gravação do Fit na NVS: quanto cada ação grava e o que sobra depois de uma queda de energia.
// Usa o FitWire.h e o FitStore.h do firmware com uma NVS de mentira que conta os bytes gravados.
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
namespace fit {
#include "../ArquedyMini/FitWire.h"
#include "../ArquedyMini/FitStore.h"
}
struct Nvs {
  std::map<std::string,std::vector<uint8_t>> kv;
  size_t written=0;
  size_t putBytes(const char *k,const void *v,size_t n){
    auto b=static_cast<const uint8_t*>(v);kv[k].assign(b,b+n);written+=n;return n;
  }
  size_t getBytes(const char *k,void *v,size_t n){
    auto it=kv.find(k);
    if(it==kv.end()||it->second.size()>n)return 0;
    memcpy(v,it->second.data(),it->second.size());return it->second.size();
  }
  size_t getBytesLength(const char *k){auto it=kv.find(k);return it==kv.end()?0:it->second.size();}
  bool remove(const char *k){return kv.erase(k)>0;}
};
static char response[3586];
static fit::Plan load(const std::string &path){
  std::ifstream f(path,std::ios::binary);assert(f);
  std::stringstream s;s<<f.rdbuf();std::string t=s.str();
  assert(t.size()<sizeof response-1);memcpy(response,t.c_str(),t.size()+1);
  fit::Plan p;int g=0;assert(fit::parse(response,p,g));return p;
}
int main(int argc,char **argv){
  using namespace fit;
  std::string dir=argc>1?argv[1]:"tests/fixtures";
  static_assert(sizeof(Row)<=52,"linha da ficha cresceu");
  static_assert(sizeof(Plan)<=2800,"ficha gravada cresceu");
  Nvs nvs;Plan ram=load(dir+"/ritmo_sync.txt");Cursor cur;
  assert(savePlan(nvs,ram,cur)&&nvs.written==sizeof(Plan));
  // Duas séries confirmadas: cada uma grava só o cursor.
  nvs.written=0;
  assert(consume(nvs,ram,cur)&&consume(nvs,ram,cur));
  assert(cur.used==2&&nvs.written==2*sizeof(Cursor)&&sizeof(Cursor)<=36);
  assert(ram.count==4&&ram.left==4&&!strcmp(ram.row[0].id,"20d97792c854a93e"));
  // Queda de energia: a ficha recarregada é a mesma da RAM.
  Plan back;Cursor got;
  assert(loadPlan(nvs,back,got)&&got.used==2&&back.count==4&&back.left==4);
  assert(!memcmp(back.row,ram.row,sizeof(Row)*4));
  // Ficha nova do Ritmo com as mesmas séries: nada a gravar além dos números do painel.
  Plan same=ram;same.water+=250;
  assert(!rowsChanged(ram,same));
  // Ficha nova com outras séries: grava inteira e o cursor some.
  Plan cut=load(dir+"/ritmo_sync_cortada.txt");
  assert(rowsChanged(ram,cut));
  assert(savePlan(nvs,cut,cur)&&!cur.used&&!nvs.getBytesLength(CURSOR_KEY));
  assert(loadPlan(nvs,back,got)&&!got.used&&back.count==4&&back.left==6);
  // Queda entre gravar a ficha nova e apagar o cursor: o cursor antigo não bate e é ignorado.
  // A ficha nova ainda traz as séries 1 e 2, mas o cursor era de outra ficha (base diferente).
  Cursor stale;stale.used=2;strcpy(stale.base,"070d7647b09eb4c6");strcpy(stale.next,"20d97792c854a93e");
  nvs.putBytes(CURSOR_KEY,&stale,sizeof stale);
  assert(loadPlan(nvs,back,got)&&!got.used&&back.count==4&&!strcmp(back.row[0].id,"934aa02e101a49d2"));
  // O mesmo cursor com a base certa vale.
  strcpy(stale.base,"934aa02e101a49d2");nvs.putBytes(CURSOR_KEY,&stale,sizeof stale);
  assert(loadPlan(nvs,back,got)&&got.used==2&&back.count==2&&!strcmp(back.row[0].id,"20d97792c854a93e"));
  // Última série do lote: cursor sem próxima série.
  Plan one=cut;one.count=1;one.left=1;cur=Cursor{};
  assert(savePlan(nvs,one,cur)&&consume(nvs,one,cur)&&one.count==0&&one.left==0);
  assert(loadPlan(nvs,back,got)&&got.used==1&&back.count==0&&back.left==0);
  assert(!consume(nvs,one,cur));
  // Sem ficha gravada ou com tamanho antigo: -1 e ficha vazia.
  Nvs empty;assert(!loadPlan(empty,back,got)&&back.count==0);
  std::vector<uint8_t> old(3300,0);empty.kv[PLAN_KEY]=old;assert(!loadPlan(empty,back,got));
  // Fila: 20 confirmações seguidas gravam 3 vezes (8, 16 e quando esvazia), não 20.
  int unsaved=0,saves=0;
  for(unsigned left=19;;left--){if(ackSaveDue(left,unsaved))saves++;if(!left)break;}
  assert(saves==3&&unsaved==0);
  puts("gravacao Fit OK");
}
