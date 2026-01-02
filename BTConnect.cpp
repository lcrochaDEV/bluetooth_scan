#include "BTConnect.h"

// Inicializamos o contador estático fora da classe
int BTConnect::contador = 0;

BTConnect::BTConnect(){}

void BTConnect::connections_bt(const char* bt_name) {}

void BTConnect::requestJsonData(){}

void BTConnect::btbegin() {
    Serial.println("Iniciando Sistema...");
    // 1. Inicializa o controlador em modo Dual (Classic + BLE)
    // Usamos BTDM (Dual Mode) para garantir compatibilidade futura
    esp_bt_controller_config_t bt_cfg = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
    if (esp_bt_controller_init(&bt_cfg) != ESP_OK) {
        Serial.println("Erro: Falha no Controller");
        return;
    }

    if (esp_bt_controller_enable(ESP_BT_MODE_BTDM) != ESP_OK) {
        Serial.println("Erro: Falha ao habilitar BTDM");
        return;
    }

    // 2. Inicializa a pilha Bluedroid
    if (esp_bluedroid_init() != ESP_OK) {
        Serial.println("Erro: Falha no Bluedroid");
        return;
    }

    if (esp_bluedroid_enable() != ESP_OK) {
        Serial.println("Erro: Falha ao habilitar Bluedroid");
        return;
    }

    // 3. Registra o Callback de eventos (GAP)
    esp_bt_gap_register_callback(bt_gap_cb);

    Serial.println("Bluetooth Classic Inicializado.\n");
}
void BTConnect::searchBT(){
    Serial.println("--- LISTA DE DISPOSITIVOS ENCONTRADOS ---");
    contador = 0; // Reseta antes de iniciar nova busca
    esp_bt_gap_start_discovery(ESP_BT_INQ_MODE_GENERAL_INQUIRY, 5, 0);
}
// Função para classificar a qualidade do sinal
const char* BTConnect::classificar_sinal(int rssi) {
    if (rssi >= -60) return "EXCELENTE";
    if (rssi >= -75) return "BOM";
    if (rssi >= -90) return "MEDIO";
    return "FRACO";
}
void BTConnect::bt_gap_cb(esp_bt_gap_cb_event_t event, esp_bt_gap_cb_param_t *param) {
    // Evento disparado quando um dispositivo é encontrado
    if (event == ESP_BT_GAP_DISC_RES_EVT) {
        contador++;
        
        // Formata o endereço MAC
        char bda_str[18];
        uint8_t *bda = param->disc_res.bda;
        snprintf(bda_str, sizeof(bda_str), "%02X:%02X:%02X:%02X:%02X:%02X", 
                 bda[0], bda[1], bda[2], bda[3], bda[4], bda[5]);

        int rssi = -100;
        char name[32] = "Desconhecido";

        // Extrai propriedades (Nome e RSSI)
        for (int i = 0; i < param->disc_res.num_prop; i++) {
            esp_bt_gap_dev_prop_t *prop = &param->disc_res.prop[i];
            if (prop->type == ESP_BT_GAP_DEV_PROP_BDNAME) {
                size_t len = (prop->len > 31) ? 31 : prop->len;
                memcpy(name, prop->val, len);
                name[len] = '\0';
            } else if (prop->type == ESP_BT_GAP_DEV_PROP_RSSI) {
                rssi = *(int8_t *)(prop->val);
            }
        }

        // Imprime a linha formatada conforme o exemplo
        Serial.printf("%02d. [%s] %d dBm | MAC: %s | Nome: %s\n", 
                      contador, classificar_sinal(rssi), rssi, bda_str, name);
    }

    // Evento disparado quando o estado da busca muda
  if (event == ESP_BT_GAP_DISC_STATE_CHANGED_EVT) {
      // Verificamos se o estado é 0 (IDLE/FINISHED) de forma numérica 
      // para evitar erro de constante não declarada
      if (param->disc_st_chg.state == 0) { 
          Serial.println("----------------------------------------------------------------------");
          Serial.printf("Busca finalizada. Total de dispositivos: %d\n", contador);
      }
  }
}