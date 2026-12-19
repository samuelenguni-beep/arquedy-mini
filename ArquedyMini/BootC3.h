#pragma once
#ifdef ARDUINO_ARCH_ESP32
#include <esp_system.h>
#include <esp_attr.h>
#endif

// Only the UI task records progress. Never store credentials or write flash.
namespace bootC3 {
enum Step : uint32_t { STEP_UNKNOWN, STEP_START, STEP_STORAGE, STEP_BLUETOOTH, STEP_WIFI_START, STEP_WIFI_UP,
                       STEP_FETCH, STEP_TASKS, STEP_LIFE_SYNC, STEP_LOCAL, STEP_READY, STEP_RESTART,
                       STEP_PS, STEP_STA, STEP_AUTO, STEP_NET_READ, STEP_JOIN,
                       STEP_WAIT_IP, STEP_AP, STEP_HTTP, STEP_NTP, STEP_COUNT };
const char *label(Step step){
  static const char *const names[]={"Sem registro","Inicio","Memoria","Bluetooth",
    "WiFi inicio","WiFi ligado","HTTPS","Agenda","Vida","Local","Executando","Reinicio",
    "WiFi modem","WiFi STA","WiFi reconectar","WiFi memoria","WiFi begin",
    "Aguardando IP","WiFi AP","Painel HTTP","Relogio NTP"};
  static_assert(sizeof names/sizeof *names==STEP_COUNT,"boot labels");
  return names[step<STEP_COUNT?step:STEP_UNKNOWN];
}
struct Trace {uint32_t magic,step,seconds;};
#ifdef ARDUINO_ARCH_ESP32
RTC_NOINIT_ATTR static volatile Trace trace;
#else
static volatile Trace trace;
#endif
constexpr uint32_t magic=0x43523315;
Step previous=STEP_UNKNOWN;
uint32_t uptime=0;
const char *reason="Normal";
bool recovery=false,show=false;
void mark(Step step){
  trace.seconds=millis()/1000;
  trace.step=step;
#ifdef ARDUINO_ARCH_ESP32
  Serial.printf("[C3] %lu ms %s heap=%lu max=%lu stack=%lu\n",
    (unsigned long)millis(),label(step),(unsigned long)ESP.getFreeHeap(),
    (unsigned long)ESP.getMaxAllocHeap(),(unsigned long)uxTaskGetStackHighWaterMark(nullptr));
#endif
}
void start(bool fault,bool software,bool retained){
  bool valid=retained && trace.magic==magic && trace.step<STEP_COUNT;
  previous=valid?Step(trace.step):STEP_UNKNOWN;
  uptime=valid?trace.seconds:0;
  recovery=fault || (software && valid && previous!=STEP_RESTART && uptime<60);
  show=recovery;
  trace.magic=magic;
  mark(STEP_START);
}
void begin(){
#ifdef ARDUINO_ARCH_ESP32
  Serial.begin(115200);
  auto r=esp_reset_reason();
  bool fault=true;
  switch(r){
    case ESP_RST_PANIC:reason="Panic";break;
    case ESP_RST_TASK_WDT:reason="Task watchdog";break;
    case ESP_RST_INT_WDT:reason="Int watchdog";break;
    case ESP_RST_WDT:reason="Watchdog";break;
    case ESP_RST_BROWNOUT:reason="Brownout";break;
    default:fault=false;reason=r==ESP_RST_SW?"Software":"Normal";break;
  }
  start(fault,r==ESP_RST_SW,fault || r==ESP_RST_SW);
  Serial.printf("[C3] reset=%d %s ultima=%s tempo=%lus\n",int(r),reason,label(previous),(unsigned long)uptime);
#else
  start(false,false,false);
#endif
}
}
