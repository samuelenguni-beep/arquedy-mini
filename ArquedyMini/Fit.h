#pragma once
// Included inside ui. Only the UI task touches the queue and the cached plan.
namespace fit {
#include "FitWire.h"
#include "FitStore.h"
Outbox box;
Plan plan;
int baseline=0;
int workouts(int total){return total>baseline?total-baseline:0;}
// Somente uma consulta iniciada DEPOIS dos cinco segundos pode confirmar.
struct Restart {
  Tick since=0,held=0;
  bool holding=false,waiting=false,inFlight=false,ready=false;
  bool hold(bool both,Tick now){
    if(!both||waiting){holding=false;return false;}
    if(!holding){holding=true;held=now;}
    if(now-held<5000)return false;
    holding=false;return true;
  }
  void begin(Tick now){since=now;waiting=true;ready=inFlight=false;}
} restart;
bool pairing=false,urgent=false,failed=false,blocked=false,sending=false;
char pin[7]={},request[160],url[240],response[3586];
int edit=0,slide=0;
// Lista de exercícios aberta no Treino Ritmo; choice é a primeira linha do exercício marcado.
bool picking=false;
int choice=0;
constexpr Tick PICK_MS=30000;
Tick attempt=0,remaining=0,previousTick=0,startedPair=0,changedSlide=0;
uint32_t waterDay=0;
bool paused=false;
// adjusted: carga ou quantidade da primeira série mudou no Mini e ainda não foi confirmada.
bool adjusted=false;
// silent: a fila parou por falta de resposta (rede, gateway ou Ritmo), não por conflito.
bool silent=false;
int strikes=0;
constexpr uint16_t pickBlue=0x334d;
constexpr int MAX_STRIKES=8; // cerca de 6 min com Wi-Fi, uma tentativa a cada 45 s
// Última ação no Treino Ritmo, fim de descanso ou sessão recebida. 0 = nenhuma.
Tick activeAt=0;
constexpr Tick NIGHT_GUARD=600000;
// Gravação na flash: séries tiradas da ficha desde a última gravação dela, confirmações da
// fila ainda não gravadas e quando a ficha foi gravada inteira pela última vez.
Cursor cursor;
int unsaved=0;
Tick planSavedAt=0;
uint32_t today(){return (time(nullptr)+UTC_OFFSET)/86400;}
// Última gravação do Fit na NVS falhou (fila ou ficha). Aparece como Erro NVS em Sistema.
bool storeError=false;
bool save(){
  if(nv && saveQueue(memory,box)){unsaved=0;storeError=false;return true;}
  storeError=true;notice("Erro memoria Fit",SAD,millis());return false;
}
void begin(){
  if(!nv)return;
  // Fila de tamanho fixo das versões anteriores (2,1 KB mesmo vazia): regrava só o usado.
  if(loadQueue(memory,box)==WIDE)save();
  // Formato antigo da ficha (linhas de 64 bytes): sai da NVS; a próxima sincronização baixa de novo.
  if(memory.getBytesLength("fitP1"))memory.remove("fitP1");
  if(box.linked){
    const bool wide=memory.getBytesLength(PLAN_KEY)==sizeof(Plan);
    // Ficha de tamanho fixo (2,7 KB): regrava compacta, já sem as séries do cursor.
    if(loadPlan(memory,plan,cursor)&&wide&&plan.count<48&&!savePlan(memory,plan,cursor))storeError=true;
  }
  waterDay=cfg.day;
}
void randomHex(char *out,int words){
  for(int i=0;i<words;i++)snprintf(out+i*8,9,"%08lx",(unsigned long)esp_random());
}
bool enqueue(EventRow row){
  if(box.count>=64 || blocked){notice("Confira fila Fit",DRY,millis());return false;}
  if(time(nullptr)<1700000000){notice("Acerte o relogio",DRY,millis());return false;}
  row.stamp=time(nullptr);
  box.rows[box.count++]=row;
  if(!save()){box.count--;return false;}
  urgent=true;return true;
}
void drink(bool undo,Tick n){
  EventRow item={};
  char cup[17];strcpy(cup,box.lastCup);
  const uint32_t day=box.cupDay;
  if(undo){
    if(!box.lastCup[0]||box.cupDay!=today()){notice("Sem copo do Mini",DRY,n);return;}
    strcpy(item.id,box.lastCup);item.kind='u';box.lastCup[0]=0;
  }else{randomHex(item.id,2);item.kind='w';strcpy(box.lastCup,item.id);box.cupDay=today();}
  // Uma gravação só: o copo entra na fila já com o último copo do dia atualizado.
  if(!enqueue(item)){strcpy(box.lastCup,cup);box.cupDay=day;return;}
  if(undo){if(plan.water>=250)plan.water-=250;}
  else{plan.water+=250;assist.drink(n);}
  cfg.cups=min(100,plan.water/250);assist.changed=true;
  notice(undo?"-250 ml":plan.water>=plan.goal?"Meta atingida!":"+250 ml",HAPPY,n);
}
void wake(){
#if defined(ARQ_API_URL) && defined(ARQ_API_TOKEN)
  if(!onlineMode)networkBegin();
  if(!box.linked){
    if(!box.token[0]){randomHex(box.token,8);if(!save()){box.token[0]=0;return;}}
    pairing=true;startedPair=millis();
  }
  urgent=true;
#else
  notice("Configure a API",DRY,millis());
#endif
}
bool prepare(Tick n){
#if defined(ARQ_API_URL) && defined(ARQ_API_TOKEN)
  if(blocked||(!box.count&&(edit||picking))||(!pairing&&!box.linked))return false;
  if(!urgent&&attempt &&n-attempt<(failed?45000u:pairing?6000u:page==PLAYER||page==PAIR||page==WATER?15000u:extra.portable?300000u:60000u))return false;
  const char *base=ARQ_API_URL,*path=strstr(base,"/v1/resumo");
  if(!path||strncmp(base,"https://",8)||path-base>205)return false;
  snprintf(url,sizeof url,"%.*s/v1/ritmo/sincronizar",int(path-base),base);
  sending=box.count!=0;
  restart.inFlight=restart.waiting&&!sending&&!pairing;
  if(sending){
    auto &r=box.rows[0];
    snprintf(request,sizeof request,"%s|%s|%s|%lu|%u|%lu|%d",box.token,r.kind=='s'?"set":r.kind=='w'?"drink":"undo",r.id,(unsigned long)r.grams,unsigned(r.qty),(unsigned long)r.stamp,box.generation);
  }else snprintf(request,sizeof request,"%s|%s",box.token,pairing?"pair":"sync|xp");
  attempt=n;urgent=false;return true;
#else
  return false;
#endif
}
// Envio da fila sem resposta válida. Depois de várias seguidas a fila para e libera o descarte.
void strike(Tick n){
  if(++strikes<MAX_STRIKES)return;
  blocked=silent=true;strikes=0;notice("Fila sem resposta",DRY,n);
}
void accept(bool ok,Tick n){
  failed=true;
  // Sem resposta: grava as confirmações pendentes antes de o Mini poder dormir sem rede.
  if(!ok){if(unsaved)save();if(sending)strike(n);return;}
  if(!strcmp(response,"revoked")){
    if(box.count){blocked=true;notice("Vinculo revogado",DRY,n);return;}
    box=Outbox{};plan=Plan{};save();memory.remove(PLAN_KEY);memory.remove(CURSOR_KEY);cursor=Cursor{};
    remaining=0;edit=0;picking=false;pin[0]=0;notice("Desvinculado",DRY,n);return;
  }
  if(sending){
    if(!strcmp(response,"different")||!strcmp(response,"closed")||!strcmp(response,"invalid")){
      blocked=true;notice("Revisar fila Fit",DRY,n);return;
    }
    if(strcmp(response,"ok")&&strcmp(response,"record")&&strcmp(response,"cardio")){strike(n);return;}
    strikes=0;
    if(!strcmp(response,"record"))notice("Novo recorde!",STAR,n);
    if(!strcmp(response,"cardio"))notice("Cardio feito!",PROUD,n);
    memmove(box.rows,box.rows+1,(--box.count)*sizeof(EventRow));
    if(ackSaveDue(box.count,unsaved))save();
    urgent=true;failed=false;return;
  }
  if(!box.linked&&!pairing)return;
  if(pairing&&strlen(response)==10&&!strncmp(response,"pin|",4)){
    strcpy(pin,response+4);failed=false;return;
  }
  if(box.count||edit||picking){urgent=true;return;}
  // parse() tokeniza a ficha. Guarde apenas um ponteiro para o sufixo opcional.
  const char *xp=strstr(response,"\nend\nxp|");
  Plan *p=new(std::nothrow) Plan();
  int generation=0;
  if(!p||!parse(response,*p,generation)){delete p;return;}
  keepCurrent(*p,plan);
  // Mantém o ajuste feito no Mini enquanto a mesma série segue em primeiro na ficha.
  if(adjusted&&plan.count&&p->count&&!strcmp(plan.session,p->session)&&!strcmp(plan.row[0].id,p->row[0].id)){
    p->row[0].qty=plan.row[0].qty;p->row[0].grams=plan.row[0].grams;
  }else adjusted=false;
  if(strcmp(plan.session,p->session)){remaining=0;paused=false;}
  bool start=strcmp(plan.session,p->session)&&p->count;
  if(start){lastInput=n;activeAt=n;edit=0;}
  if(fitLevel(workouts(p->total))>fitLevel(workouts(plan.total)))notice("Subi de nivel!",STAR,n);
  else if(p->total>plan.total)notice("Orgulho de voce!",PROUD,n);
  else if(start)notice("Bora treinar!",FOCUSED,n);
  else if(p->water>=p->goal&&plan.water<plan.goal)notice("Meta de agua!",HAPPY,n);
  if(start&&page==FACE&&!taskDue&&!assist.pending&&phone::pin<0&&!life.sleeping(hour)){page=PLAYER;screen.wake(n);}
  // Séries mudaram: grava já. Só números do painel: no máximo a cada 30 min.
  const bool rows=rowsChanged(plan,*p),panel=memcmp(&plan,p,sizeof plan);
  plan=*p;
  if(rows||(panel&&(!planSavedAt||n-planSavedAt>=PANEL_SAVE_MS))){
    if(savePlan(memory,plan,cursor))planSavedAt=n;
    else{storeError=true;notice("Ficha so na RAM",DRY,n);}
  }
  delete p;
  if(xp){
    char owner[13];unsigned int total=0;
    if(readAward(xp+8,owner,total)){
      receiveFitXP(owner,total,n);
      if(restart.inFlight&&restart.waiting)restart.ready=true;
    }
  }
  waterDay=today();
  cfg.cups=min(100,plan.water/250);cfg.waterGoal=min(24,(plan.goal+249)/250);
  if(plan.water>=plan.goal){assist.pending&=~8;assist.delayed&=~8;}
  if(!box.linked||generation!=box.generation){box.linked=true;box.generation=generation;save();}
  pairing=false;pin[0]=0;failed=false;
}
void tick(Tick n){
  if(pairing&&n-startedPair>=300000){pairing=false;pin[0]=0;}
  if(box.linked&&time(nullptr)>1700000000&&today()>waterDay){
    if(waterDay)plan.water=0;
    waterDay=today();urgent=true;
  }
  if(page==PAIR&&box.linked&&!blocked&&!extra.portable&&n-changedSlide>12000){
    slide=(slide+1)%5;changedSlide=n;
  }
  if(remaining&&!paused){
    Tick dt=n-previousTick;
    if(dt>=remaining){
      // Acende na hora, com o brilho cheio: a tela costuma estar apagada desde os 30 s.
      remaining=0;activeAt=n;bell("Fim do descanso",n);screen.show(n);
    }
    else remaining-=dt;
  }
  previousTick=n;
  // Lista esquecida aberta seguraria a sincronização.
  if(picking&&n-lastInput>=PICK_MS)picking=false;
}
// A hibernação noturna espera o descanso, o pareamento, 10 min após a última ação do treino
// e a fila enquanto ela está sendo enviada. Fila sem rede ou em conflito não impede o sono.
bool holdNight(Tick n){
  if((remaining&&!paused)||pairing)return true;
  if(activeAt&&n-activeAt<NIGHT_GUARD)return true;
  return box.count&&wifi&&!failed&&!blocked;
}
// Abre a lista já no próximo exercício. Com um só na ficha não há o que trocar.
bool openList(){
  choice=groupEnd(plan,0);
  return picking=choice<plan.count;
}
void choose(Tick n){
  picking=false;
  if(!bringFront(plan,choice))return;
  adjusted=false;
  if(savePlan(memory,plan,cursor))planSavedAt=n;
  else{storeError=true;notice("Ficha so na RAM",DRY,n);}
}
void action(Event e,Tick n){
  if(e==BOTH&&box.linked){drink(false,n);return;}
  if(page==PAIR){
    if(e==A){slide=(slide+1)%5;changedSlide=n;}
    // B tenta a fila de novo. Um conflito real volta a parar na primeira resposta.
    if(e==B){if(blocked){blocked=silent=false;strikes=0;}wake();}
    if(e==RESET&&blocked&&box.count){
      memmove(box.rows,box.rows+1,(--box.count)*sizeof(EventRow));
      save();blocked=silent=false;strikes=0;urgent=true;notice("Evento descartado",DRY,n);
    }
    return;
  }
  activeAt=n;
  if(blocked)return;
  if(!box.linked||!plan.count){if(e==B)wake();return;}
  if(picking){
    if(e==A){choice=groupEnd(plan,choice);if(choice>=plan.count)choice=0;}
    if(e==B)choose(n);
    return;
  }
  // B 3 s abre a lista também durante o descanso, que continua contando.
  if(e==RESET&&!edit){if(!openList())notice("So tem este",DRY,n,1500);return;}
  Row &r=plan.row[0];
  if(e==HOLD){edit=(edit+1)%(r.cardio?2:3);return;}
  if(edit){
    int delta=e==A?-1:e==B?1:0;
    const int qty=r.qty,grams=r.grams;
    if(edit==1)r.qty=constrain(r.qty+delta,1,r.cardio?300:100);
    else r.grams=constrain(r.grams+delta*500,0,1000000);
    if(r.qty!=qty||r.grams!=grams)adjusted=true;
    return;
  }
  if(e==B){if(remaining)paused=!paused;else if(!openList())wake();return;}
  if(e!=A||remaining)return;
  if(r.cardio&&(r.qty<1||r.qty>300)){notice("Ajuste os minutos",DRY,n);return;}
  if(!r.qty){notice("Ajuste a quantidade",DRY,n);return;}
  // O Ritmo identifica o cardio pelo id. qty transporta minutos no mesmo evento set.
  const bool cardio=r.cardio;
  EventRow item={};strcpy(item.id,r.id);item.kind='s';item.grams=cardio?0:r.grams;item.qty=r.qty;
  if(!enqueue(item))return;
  adjusted=false;
  remaining=!cardio&&plan.left>1?r.rest*1000u:0;paused=false;previousTick=n;
  consume(memory,plan,cursor);
  notice(cardio?"Cardio na fila":extra.sarcasm>=60?"Mais uma, fera!":"Boa serie!",PROUD,n);
}
void draw(Tick n){
  char b[64];
  if(blocked){
    textLine(silent?"Fila sem resposta":"Conflito na fila",26,gold);
    auto &r=box.rows[0];
    // Depois de consumir a linha, a fila antiga não distingue cardio de força.
    if(r.kind=='s'&&r.grams)snprintf(b,sizeof b,"%u / %.1f kg",unsigned(r.qty),r.grams/1000.0);
    else if(r.kind=='s')snprintf(b,sizeof b,"Qtd ou min: %u",unsigned(r.qty));
    else snprintf(b,sizeof b,"%s 250 ml",r.kind=='w'?"Agua":"Desfazer");
    textLine(b,45);
    textLine("Confira no Ritmo",64);textLine("Em Ritmo: B tenta",85);textLine("B 3s descarta 1",100,gold);return;
  }
  if(!box.linked){
    textLine("Perfil > Arquedy",30);
    textLine(pin[0]?pin:"------",51,gold,2);
    textLine(failed?"Falha na API":pairing?"Aguardando...":"B Gerar codigo",89,cyan);
    textLine("A 1s Voltar",108,muted);return;
  }
  snprintf(b,sizeof b,"%s  Fila %u",failed||!wifi?"Offline":"WiFi",box.count);textLine(b,114,muted);
  if(page==PLAYER){
    if(!plan.count){textLine(plan.left? "Baixe o proximo lote":plan.session[0]=='-'?"Inicie pelo Ritmo":"Feche pelo Ritmo",43);textLine("B Sincronizar",85,cyan);return;}
    if(picking){
      int total=0,at=0,top=0;
      for(int i=0;i<plan.count;i=groupEnd(plan,i)){if(i==choice)at=total;total++;}
      if(at>3)top=at-3;
      for(int i=0,k=0;i<plan.count&&k<top+4;i=groupEnd(plan,i),k++){
        if(k<top)continue;
        const int y=26+(k-top)*13;
        if(k==at)g.fillRoundRect(2,y-3,124,13,3,pickBlue);
        textLine(plan.row[i].name,y,k==at?gold:white);
      }
      auto &p=plan.row[choice];const int open=groupEnd(plan,choice)-choice;
      if(p.cardio)snprintf(b,sizeof b,"%d/%d  %d min",at+1,total,p.qty);
      else snprintf(b,sizeof b,"%d/%d  %s %d",at+1,total,open==1?"Falta":"Faltam",open);
      textLine(b,81,muted);textLine("A Prox   B Fazer",97,cyan);return;
    }
    const bool others=groupEnd(plan,0)<plan.count;
    auto &r=plan.row[0];textLine(r.name,25,cyan);
    if(r.cardio){
      textLine("Tempo de cardio",37);
      snprintf(b,sizeof b,"%d min",r.qty);textLine(b,49,edit?gold:white,2);
    }else{
      snprintf(b,sizeof b,"Serie %d/%d",r.set,r.total);textLine(b,40);
      snprintf(b,sizeof b,"%.2f kg x %d",r.grams/1000.0,r.qty);textLine(b,55,edit?gold:white);
    }
    if(edit){textLine(r.cardio?"Minutos A- B+":edit==2?"Carga A- B+":"Qtd A- B+",74,gold);textLine(r.cardio?"B 1s Voltar":"B 1s Avancar",94);}
    else if(remaining){snprintf(b,sizeof b,"%s %lus",paused?"Pausa":"Descanso",(unsigned long)((remaining+999)/1000));textLine(b,71,gold);textLine(paused?"B Retomar":"B Pausar",85);if(others)textLine("B 3s Trocar",98,muted);}
    else{textLine(r.cardio?"A Salvar tempo":"A Confirmar",71,cyan);textLine(others?"B Trocar exercicio":"B Sincronizar",85);textLine("B 1s Ajustar",98,muted);}
    // Última série deste exercício: mostra qual vem depois.
    if(!edit&&others&&remaining&&groupEnd(plan,0)==1&&n%5000<2000){
      g.fillRect(0,94,128,15,0);snprintf(b,sizeof b,"Prox %.14s",plan.row[1].name);textLine(b,98,cyan);
    }
    return;
  }
  if(slide==0){
    const int level=fitLevel(workouts(plan.total));
    snprintf(b,sizeof b,"Nivel %d / 100",level);textLine(b,24,gold);
    // Desenho direto no canvas existente, sem sprites ou buffers extras.
    const int radius=10+level/20;
    const uint16_t body=level>=90?gold:level>=60?0xc39f:level>=30?0x476d:cyan;
    if(level>=80)g.fillCircle(64,59,19,0x420d);
    for(int side:{-1,1}){
      int x=64+side*28;
      if(level>=20){
        g.fillRoundRect(side<0?x:74,60,18,5,2,body);
        g.fillCircle(x,60,4,body);
      }
      if(level>=40){
        g.fillRect(x-9,58,19,3,white);
        for(int d:{-7,7})g.fillRoundRect(x+d-2,level>=70?49:53,5,level>=70?21:13,2,level>=70?gold:cyan);
      }
      if(level>=80)g.fillTriangle(64+side*43,53,64+side*50,43,64+side*46,57,gold);
    }
    g.fillCircle(64,59,radius,body);
    if(level>=10)g.fillRoundRect(63-radius,51,2*radius+2,3,1,level>=90?0xf986:gold);
    for(int x:{59,69})g.fillCircle(x,58,2,0);
    g.fillRect(61,63,7,2,0);
    if(level>=50)g.fillCircle(64,73,4,gold);
    if(level>=60)g.fillCircle(64,73,2,0xf986);
    if(level==100){
      for(int x:{57,64,71})g.fillTriangle(x-4,46,x,36,x+4,46,gold);
      g.fillRect(53,46,23,2,gold);
    }
    g.fillRect(14,79,100,3,0x4208);
    g.fillRect(14,79,level,3,body);
    snprintf(b,sizeof b,"%d treinos",workouts(plan.total));textLine(b,84);
  }else if(slide==1){
    snprintf(b,sizeof b,"Semana %d/%d",plan.week,plan.days);textLine(b,34,cyan);
    snprintf(b,sizeof b,"Cardio %d min",plan.minutes);textLine(b,55);
    snprintf(b,sizeof b,"%d/%d ml",plan.water,plan.goal);textLine(b,77,gold);
  }else if(slide==2){
    snprintf(b,sizeof b,"Peso %.1f kg",plan.kg/10.0);textLine(b,32);
    snprintf(b,sizeof b,"Variacao %+.1f",(plan.kg-plan.first)/10.0);textLine(b,52);
    snprintf(b,sizeof b,"Meta %.1f kg",plan.target/10.0);textLine(plan.target?b:"Meta nao definida",73,cyan);
  }else{
    textLine("Avaliacao do Ritmo",25,cyan);
    if(plan.message[0]=='-')textLine("Sem resumo recente",52);
    else for(int i=0;i<5;i++){
      int pos=(slide-3)*90+i*18;if(pos>=int(strlen(plan.message)))break;
      snprintf(b,sizeof b,"%.18s",plan.message+pos);textLine(b,39+i*11);
    }
  }
  textLine("A Prox. B Atualizar",99,cyan);
}
}
