#ifndef BTCONNECT_H
#define BTCONNECT_H


#include <Arduino.h>

#include "esp_bt.h"         // Necessário para a config do controller
#include "esp_bt_main.h"    // Necessário para o Bluedroid
#include "esp_bt_device.h"
#include "esp_gap_bt_api.h" // Necessário para o GAP

class BTConnect {
  public:
    BTConnect();
    void btbegin();
    void connections_bt(const char* bt_name = "MOCHI_BT");
    void searchBT();
    void requestJsonData();
  protected:
  static int contador;
  static const char* classificar_sinal(int rssi);
  static void bt_gap_cb(esp_bt_gap_cb_event_t event, esp_bt_gap_cb_param_t *param);
};
 
#endif