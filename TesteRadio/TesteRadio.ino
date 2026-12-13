// Diagnostico independente: BLE incluida no core 3.3.10, sem Wi-Fi ou pet.
#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <BLEDevice.h>
#include <BLEHIDDevice.h>
#include <BLESecurity.h>
#include <atomic>
Adafruit_ST7735 tft(2,0,5);
std::atomic<int> attempts{0},stage{0},code{-1},reason{0};
std::atomic<bool> retry{false};
BLECharacteristic *media=nullptr;
class Events : public BLEServerCallbacks {
 void onConnect(BLEServer*) override {attempts++;stage=2;reason=0;}
 void onDisconnect(BLEServer*) override {stage=5;code=-1;retry=true;}
};
class Security : public BLESecurityCallbacks {
 bool onSecurityRequest() override{return true;}
 bool onConfirmPIN(uint32_t) override{return false;}
 void onPassKeyNotify(uint32_t pass) override{code=pass;stage=3;}
#if defined(CONFIG_BLUEDROID_ENABLED) || defined(CONFIG_BT_BLUEDROID_ENABLED)
 void onAuthenticationComplete(esp_ble_auth_cmpl_t result) override{
   code=-1;stage=result.success?4:6;reason=result.success?0:result.fail_reason;
 }
#else
 void onAuthenticationComplete(ble_gap_conn_desc *d) override{
   code=-1;stage=d && d->sec_state.encrypted && d->sec_state.authenticated?4:6;
 }
#endif
};
void setup(){
  SPI.begin(3,-1,4,2);tft.initR(INITR_144GREENTAB);tft.fillScreen(0);
  tft.println("Radio...");
  pinMode(10,INPUT_PULLUP);
  BLEDevice::init("MiniTeste");
  BLEDevice::setSecurityCallbacks(new Security());
  static BLESecurity security;
  security.setAuthenticationMode(true,true,true);
  security.setCapability(ESP_IO_CAP_OUT);
  security.setInitEncryptionKey();security.setRespEncryptionKey();
  security.setForceAuthentication(true);
  auto *srv=BLEDevice::createServer();srv->setCallbacks(new Events());
  static BLEHIDDevice hid(srv);
  uint8_t report[]={5,12,9,1,0xa1,1,0x85,1,0x15,0,0x25,1,0x75,1,0x95,1,9,0xcd,0x81,2,0x95,7,0x81,3,0xc0};
  hid.manufacturer("Arquedy");hid.hidInfo(0,2);hid.reportMap(report,sizeof report);
  media=hid.inputReport(1);hid.startServices();
  BLEAdvertisementData pkt;pkt.setFlags(6);pkt.setName("MiniTeste");
  pkt.setCompleteServices(BLEUUID(uint16_t(0x1812)));pkt.setAppearance(0x03c0);
  auto *adv=BLEDevice::getAdvertising();
  if(!adv->setAdvertisementData(pkt)){stage=6;return;}
  stage=1;adv->start();
}
void loop(){
  static int shown=-1;static bool down=false;
  if(retry.exchange(false)){delay(250);BLEDevice::startAdvertising();}
  int s=stage;
  if(shown!=s){
    shown=s;tft.fillScreen(0);tft.setCursor(3,8);tft.setTextSize(1);
    tft.println(" MiniTeste");tft.println();
    tft.printf(" N%d E%d D%d\n\n",int(attempts),s,int(reason));
    const char* status[]={"Inicio","Anunciando","Conectou","Digite no iPhone","B = Play/Pause","Desconectou","Erro BLE"};
    tft.println(status[s]);
    if(code>=0){tft.setTextSize(2);tft.printf("\n %06d",int(code));}
  }
  bool held=!digitalRead(10);
  if(s==4 && held && !down){
    uint8_t v=1;media->setValue(&v,1);media->notify();delay(60);v=0;media->setValue(&v,1);media->notify();
  }
  down=held;delay(25);
}

