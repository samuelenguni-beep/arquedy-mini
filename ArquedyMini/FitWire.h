#pragma once
// Formato da resposta de /v1/ritmo/sincronizar (gerada por exchange() no Ritmo).
// Incluído dentro de namespace fit pelo Fit.h e pelo teste tests/fit_contract.cpp:
// não inclui cabeçalhos e usa só strtok_r, sscanf, strlen e strcmp.
// Campos pequenos em 16 e 8 bits: 52 bytes por linha em vez de 64 (a ficha gravada cai ~0,6 KB).
// grams fica em 32 bits porque vai até 1.000.000 (1000 kg).
// O nível 1–10 do protocolo permanece intacto para clientes antigos.
// O Mini calcula o nível visual também para fichas salvas antes da atualização.
inline int fitLevel(int workouts){
  return workouts<=0?1:workouts>=200?100:1+workouts*99/200;
}
struct Row {
  int grams;
  short set,total,qty,rest,cardio;
  char id[17],name[20];
};
struct Plan {
  char session[17]={},message[181]={};
  int water=0,goal=2000,total=0,level=1,week=0,days=0,minutes=0,kg=0,target=0,first=0,left=0,count=0;
  Row row[48]={};
};
// Altera text (strtok_r). Resposta inteira: cabeçalho, count linhas e "end".
bool parse(char *text,Plan &p,int &generation){
  char *saveLine=nullptr,*line=strtok_r(text,"\n",&saveLine);
  if(!line||sscanf(line,"fit|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%16[^|]|%d|%d|%180[^\n]",
    &generation,&p.water,&p.goal,&p.total,&p.level,&p.week,&p.days,&p.minutes,&p.kg,&p.target,&p.first,p.session,&p.left,&p.count,p.message)!=15||
    p.count<0||p.count>48||p.goal<250||p.level<1||p.level>10)return false;
  for(int i=0;i<p.count;i++){
    auto &r=p.row[i];line=strtok_r(nullptr,"\n",&saveLine);
    if(!line||sscanf(line,"%16[0-9a-f]|%hd|%hd|%d|%hd|%hd|%hd|%19[^\n]",r.id,&r.set,&r.total,&r.grams,&r.qty,&r.rest,&r.cardio,r.name)!=8||strlen(r.id)!=16)return false;
  }
  line=strtok_r(nullptr,"\n",&saveLine);return line&&!strcmp(line,"end");
}

// 12 dígitos hexadecimais, total decimal e marcador final contra corte de rede.
inline bool readAward(const char *p,char (&owner)[13],unsigned int &total){
  for(int i=0;i<12;i++){
    const char c=*p++;
    if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')))return false;
    owner[i]=c;
  }
  owner[12]=0;
  if(*p++!='|'||*p<'0'||*p>'9')return false;
  total=0;
  while(*p>='0'&&*p<='9'){
    if(total>99999999u)return false;
    total=total*10+unsigned(*p++-'0');
  }
  return *p=='!'&&!p[1];
}
