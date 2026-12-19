#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
using Tick=uint32_t;
Tick millis(){return 9000;}
#include "BootC3.h"
#include "RadioPolicy.h"
struct String:std::string {
  using std::string::string;
  String(const std::string &s):std::string(s){}
  int indexOf(char c)const{return find(c)==npos?-1:int(find(c));}
  String substring(int i)const{return substr(i);}
  String substring(int i,int j)const{return substr(i,j-i);}
};
const char *ARQ_SSID="private-test", *ARQ_PASSWORD="test-pass";
enum { WIFI_STA=1,WIFI_AP_STA=3,SAD=0 };
bool ap=false,netNap=false,ntpDone=false,gotNtp=false,radioOnly=false,onlineMode=false;
Tick apSince=0;
char hotKey[]="local-test";
int failures=0;
void notice(const char*,int,Tick){failures++;}
void freeFrame(){}
struct Storage {
  String saved;
  String getString(const char*,const char*){return saved;}
} memory;
struct MockWifi {
  bool sleep=false,fail=false,started=false;
  std::string target;
  void persistent(bool){}
  bool setSleep(bool value){assert(value);sleep=value;return false;}
  bool mode(int){assert(sleep);return started=!fail;}
  void setAutoReconnect(bool){assert(started);}
  bool softAP(const char*,const char*){assert(started);target="AP";return true;}
  void begin(const char* ssid,const char*){
    assert(started && sleep && bootC3::trace.step==bootC3::STEP_JOIN);
    target=ssid;
  }
} WiFi;
// WIFI_INIT
int main(){
  assert(!radio::wifiDue(7999,false,false,0));
  assert(radio::wifiDue(8000,false,false,0));
  networkBegin();
  assert(onlineMode && WiFi.target=="private-test" && bootC3::trace.step==bootC3::STEP_WAIT_IP);
  memory.saved="saved-test\nexample";WiFi={};networkBegin();
  assert(WiFi.target=="saved-test");
  WiFi={};WiFi.fail=true;networkBegin();
  assert(!onlineMode && WiFi.target.empty() && failures==1);
  WiFi={};memory.saved="";ARQ_SSID="";networkBegin();
  assert(onlineMode && ap && WiFi.target=="AP");
  puts("OK: WiFi startup, BLE coexistence, saved network, failed STA and AP");
}
