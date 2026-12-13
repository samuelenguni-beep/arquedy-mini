#pragma once
// Included by App.h inside ui, after the portal and power controls.
#if ARQ_WEB
namespace online {
using namespace feeds;
struct Cache {
  Batch data;
  Tick at=0,attempt=0;
  bool valid=false,failed=false;
};
Cache cache[TOTAL];
const Tick periods[]={900000,21600000,3600000,1800000};
std::atomic<int> completed{0}; // 1 success, -1 failure. Single producer.
int current=-1,manual=-1;
Tick lastRequest=0,lastWarning=0;
bool rainPending=false;
Batch result;
std::atomic<bool> pauseFetch{false};
bool interrupted(){return pauseFetch || phone::protecting(millis());}
const char *const api[]={
  "https://api.open-meteo.com/v1/forecast?" ARQ_COORDS
  "&current=temperature_2m,weather_code&hourly=precipitation_probability,precipitation,temperature_2m&forecast_hours=6&timezone=America%2FSao_Paulo",
  "https://site.api.espn.com/apis/site/v2/sports/soccer/all/teams/2026/schedule?lang=pt&region=br&fixture=true",
  "https://site.api.espn.com/apis/site/v2/sports/soccer/all/teams/2026/schedule?lang=pt&region=br",
  "https://g1.globo.com/rss/g1/"
};
bool download(Source id,int year){
  char url[320];
  if(id==RESULTS)snprintf(url,sizeof url,"%s&season=%d",api[id],year);
  else snprintf(url,sizeof url,"%s",api[id]);
  Reader* reader=new(std::nothrow) Reader(id);
  if(!reader)return false;
  esp_http_client_config_t options={};
  options.url=url;options.crt_bundle_attach=esp_crt_bundle_attach;
  options.timeout_ms=5500;options.disable_auto_redirect=true;
  options.buffer_size=1536;options.buffer_size_tx=768;
  options.user_agent="ArquedyMini/0.9.3";
  auto client=esp_http_client_init(&options);
  bool ok=false;
  if(client && !interrupted()){
    esp_http_client_set_header(client,"Accept-Encoding","identity");
    if(esp_http_client_open(client,0)==ESP_OK){
      esp_http_client_fetch_headers(client);
      if(esp_http_client_get_status_code(client)==200){
        char buf[512];
        Tick start=millis();
        int size=0;
        while(!interrupted() && size<700000 && millis()-start<15000 && !reader->broken && !reader->done()){
          int n=esp_http_client_read(client,buf,sizeof buf);
          if(n<=0)break;
          for(int i=0;i<n;i++)reader->push(buf[i]);
          size+=n;
          if(size%8192<512)delay(1);
        }
        ok=reader->finish();
        if(ok)result=reader->out;
      }
      esp_http_client_close(client);
    }
  }
  if(client)esp_http_client_cleanup(client);
  delete reader;
  return ok;
}
void worker(void* param){
  Source id=Source((intptr_t)param);
  time_t now=time(nullptr);struct tm d={};localtime_r(&now,&d);
  int year=d.tm_year+1900;
  bool ok=download(id,year);
  if(ok && !interrupted() && id==RESULTS && !result.count)ok=download(id,year-1);
  completed.store(interrupted()?-2:ok?1:-1);
  vTaskDelete(nullptr);
}
void request(int id,Tick n){
  if(current==id || busyWeb(n)){notice("Aguarde...",DRY,n);return;}
  if(!onlineMode)networkBegin();
  manual=id;notice("Solicitado",CURIOUS,n,1000);
}
void tick(Tick n){
  if(fetchBusy && (page==PAIR || phone::protecting(n)))pauseFetch=true;
  int outcome=completed.exchange(0);
  if(outcome==-2){
    current=-1;fetchBusy=false;lastRequest=n;
    return;
  }
  if(outcome && current>=0){
    Cache& slot=cache[current];slot.failed=outcome<0;slot.attempt=n;
    if(outcome>0){
      slot.valid=true;slot.data=result;slot.at=n;
      if(current==WEATHER)rainPending=result.rain && (!lastWarning || n-lastWarning>=3600000);
    }
    current=-1;fetchBusy=false;lastRequest=n;
  }
  if(rainPending && n-cache[WEATHER].at>900000)rainPending=false;
  if(rainPending && page==FACE && !assist.pending && phone::pin<0 && !life.sleeping(hour) &&
     n-noticed>=duration){
    rainPending=false;lastWarning=n;bell("Chuva possivel em 1h",n);
  }
  if(phone::protecting(n) || fetchBusy || !wifi || !onlineMode || ap || !synced || time(nullptr)<1700000000 ||
     busyWeb(n) || n<5000 || n-lastRequest<1400 || page==GAMES || page==PAIR ||
     page==POWER_OFF || page==HIBERNATE || phone::pin>=0 || (phone::linked() && !phone::secure))return;
  int id=manual;
  if(id<0){
    for(int i=0;i<TOTAL;i++){
      const Cache& s=cache[i];
      if(!s.attempt || n-s.attempt>=(s.failed?300000:periods[i])){id=i;break;}
    }
  }
  if(id<0)return;
  manual=-1;
  if(ESP.getFreeHeap()<112000)freeFrame();
  pauseFetch=false;current=id;fetchBusy=true;
  if(ESP.getFreeHeap()<67000 || ESP.getMaxAllocHeap()<18000 ||
     xTaskCreate(worker,"arq_web",9216,(void*)(intptr_t)id,1,nullptr)!=pdPASS)completed=-1;
}
int indexForPage(){
  return page==LOCAL_WEATHER?WEATHER:page==HEADLINES?NEWS:cursor>=3?RESULTS:NEXT;
}
void actionFeed(Event e,Tick n){
  if(e==A){
    if(page==FOOTBALL){
      int next=(cursor+1)%6;
      int id=next>=3?RESULTS:NEXT;
      if(next%3 && next%3>=cache[id].data.count)next=id==NEXT?3:0;
      cursor=next;
    }else {int count=cache[indexForPage()].data.count;cursor=count?(cursor+1)%count:0;}
  }
  if(e==B)request(indexForPage(),n);
}
void drawFeed(Tick n){
  int id=indexForPage();auto &slot=cache[id];char line[42];
  int idx=page==FOOTBALL?cursor%3:cursor;
  if(idx>=slot.data.count)idx=0;
  const char *sub=id==WEATHER?ARQ_CITY:id==NEXT?"Proximos":id==RESULTS?"Resultados":"g1";
  snprintf(line,sizeof line,"%s %d/%d",sub,slot.data.count?idx+1:0,slot.data.count);
  textLine(line,24,gold);
  if(slot.valid && slot.data.count){
    auto& card=slot.data.list[idx];
    if(id==NEWS){
      // Bounded, paginated summary, 4 lines per page.
      char group[320];snprintf(group,sizeof group,"%s. %s",card.title,card.detail);
      size_t offset=0;int starts[22]={},rows=0;
      while(group[offset] && rows<21){
        starts[rows++]=offset;
        size_t k=0;while(k<20 && group[offset+k])k++;
        if(k==20 && group[offset+k] && group[offset+k]!=' '){
          size_t j=k;while(j && group[offset+j]!=' ')--j;if(j)k=j;
        }
        offset+=k;while(group[offset]==' ')offset++;
      }
      starts[rows]=offset;
      int cluster=((n-lastInput)/6200)%((rows+3)/4);
      for(int j=0;j<4 && 4*cluster+j<rows;j++){
        int r=4*cluster+j;
        snprintf(line,sizeof line,"%.*s",int(starts[r+1]-starts[r]>20?20:starts[r+1]-starts[r]),group+starts[r]);
        textLine(line,37+j*12,r==0?cyan:white);
      }
      snprintf(line,sizeof line,"%d/%d",cluster+1,(rows+3)/4);textLine(line,84,muted);
    }else{
      scroll(card.title,42,n-lastInput);scroll(card.detail,61,n-lastInput);
      textLine(id==WEATHER?(slot.data.rain && n-slot.at<900000?"Risco de chuva":"Open-Meteo"):"ESPN / UTC-3",80,cyan);
    }
  }else textLine(slot.valid?"Sem jogos":"Sem dados",52);
  snprintf(line,sizeof line,"%s%lum",slot.failed?"Falhou / ha ":"Ha ",(unsigned long)((n-slot.at)/60000));
  const char *status=(!onlineMode && !netNap)?"WiFi desligado":!wifi&&!netNap?"Sem WiFi":
    !synced?"Aguardando hora":current==id?"Atualizando...":manual==id?"Na fila":
    slot.valid?line:slot.failed?"Falha / B repetir":netNap?"WiFi em repouso":"Aguardando";
  textLine(status,96,slot.failed?gold:muted);textLine("A Prox   B Atualiza",112);
}
}
#endif
