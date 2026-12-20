#pragma once
#if __has_include("Private.h")
#include "Private.h"
#else
#define ARQ_SSID ""
#define ARQ_PASSWORD ""
#endif
#define ARQ_BLE 0
#define ARQ_LED 1
#define ARQ_WEB 1
// Bateria no GPIO 1 pelo divisor da placa SpotPear C3-1.44. ARQ_BATTERY 0 desliga a leitura;
// ARQ_BATTERY_DIVISOR calibra (tensao da bateria / tensao no pino).
#ifndef ARQ_BATTERY
#define ARQ_BATTERY 1
#endif
#ifndef ARQ_BATTERY_PIN
#define ARQ_BATTERY_PIN 1
#endif
#ifndef ARQ_BATTERY_DIVISOR
#define ARQ_BATTERY_DIVISOR 2.0
#endif
constexpr int CS_PIN=2, DC_PIN=0, RST_PIN=5, MOSI_PIN=4, CLK_PIN=3;
constexpr int KEY_A=8, KEY_B=10;
constexpr int UTC_OFFSET=-3*3600;


#ifndef ARQ_CITY
#define ARQ_CITY "Sao Paulo"
#endif
#ifndef ARQ_COORDS
#define ARQ_COORDS "latitude=-23.55&longitude=-46.63"
#endif

constexpr int BACKLIGHT_PIN=6;
#ifndef ARQ_BACKLIGHT_ACTIVE_LOW
#define ARQ_BACKLIGHT_ACTIVE_LOW 0
#endif
