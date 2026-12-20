#pragma once
// Gravação da ficha do Fit na NVS, com o mínimo de escrita na flash.
// Incluído dentro de namespace fit pelo Fit.h e pelo teste tests/fit_store.cpp.
// M tem a interface de Preferences: putBytes, getBytes, getBytesLength e remove.
constexpr const char *PLAN_KEY="fitP2",*CURSOR_KEY="fitPc";
// Séries confirmadas no Mini desde a última gravação da ficha. Confirmar uma série grava só
// isto (35 bytes) em vez da ficha inteira. base e next amarram o cursor à ficha gravada:
// base era a primeira série dela e next é a que ficou em primeiro.
struct Cursor {
  uint8_t used=0;
  char base[17]={},next[17]={};
};
// Carrega a ficha e aplica o cursor. false sem ficha (ou ficha de formato antigo).
// Um cursor de outra ficha (queda entre gravar a ficha e apagar o cursor) não bate e é ignorado.
template<class M> bool loadPlan(M &m,Plan &p,Cursor &cur){
  p=Plan{};cur=Cursor{};
  if(m.getBytesLength(PLAN_KEY)!=sizeof p||m.getBytes(PLAN_KEY,&p,sizeof p)!=sizeof p||
     p.count<0||p.count>48||p.goal<=0){p=Plan{};return false;}
  Cursor c;
  if(m.getBytesLength(CURSOR_KEY)!=sizeof c||m.getBytes(CURSOR_KEY,&c,sizeof c)!=sizeof c)return true;
  c.base[16]=c.next[16]=0;
  if(!c.used||c.used>p.count||strcmp(c.base,p.row[0].id)||strcmp(c.next,c.used<p.count?p.row[c.used].id:""))return true;
  memmove(p.row,p.row+c.used,(p.count-c.used)*sizeof(Row));
  p.count-=c.used;p.left-=c.used;cur=c;
  return true;
}
// Série confirmada: sai da ficha na RAM e só o cursor vai para a flash.
template<class M> bool consume(M &m,Plan &p,Cursor &cur){
  if(p.count<=0||cur.used>=48)return false;
  if(!cur.used)strcpy(cur.base,p.row[0].id);
  memmove(p.row,p.row+1,(--p.count)*sizeof(Row));p.left--;
  cur.used++;strcpy(cur.next,p.count?p.row[0].id:"");
  return m.putBytes(CURSOR_KEY,&cur,sizeof cur)==sizeof cur;
}
// Mudou o que o Mini mostra como séries (sessão, quantidade ou linhas)?
inline bool rowsChanged(const Plan &a,const Plan &b){
  return strcmp(a.session,b.session)||a.count!=b.count||a.left!=b.left||memcmp(a.row,b.row,a.count*sizeof(Row));
}
// Grava a ficha inteira e descarta o cursor.
template<class M> bool savePlan(M &m,const Plan &p,Cursor &cur){
  if(m.putBytes(PLAN_KEY,&p,sizeof p)!=sizeof p)return false;
  if(cur.used){m.remove(CURSOR_KEY);cur=Cursor{};}
  return true;
}
// Números do painel (água, nível, peso) sem mudança nas séries: no máximo uma gravação a cada 30 min.
constexpr unsigned long PANEL_SAVE_MS=1800000;
// Respostas ok do Ritmo: a fila é gravada quando esvazia ou a cada ACK_BATCH confirmações.
// Depois de uma queda o Mini reenvia no máximo ACK_BATCH-1 eventos já aceitos; o Ritmo
// responde ok de novo, porque série e copo têm id próprio (o reenvio não duplica nada).
constexpr int ACK_BATCH=8;
inline bool ackSaveDue(unsigned left,int &unsaved){
  if(!left||++unsaved>=ACK_BATCH){unsaved=0;return true;}
  return false;
}
