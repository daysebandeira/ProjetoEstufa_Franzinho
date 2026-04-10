/*
Projeto: Estufa Inteligente - ESP-IDF
Placa: Franzininho WiFi LAB01 (ESP32-C3)
Funcionalidades:
- Leitura DHT11 (temperatura/umidade)
- Leitura LDR (ADC)
- Display OLED SSD1306 (I2C)
- Controle por setpoint
- Armazenamento SPIFFS
- Comunicação Serial
*/

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/adc.h"
#include "esp_adc_cal.h"
#include "esp_log.h"
#include "esp_spiffs.h"
#include "driver/i2c.h"

#define DHT_PIN GPIO_NUM_4
#define RELAY_PIN GPIO_NUM_5
#define LDR_CHANNEL ADC1_CHANNEL_0

static const char *TAG = "ESTUFA";

float temperatura = 0;
float umidade = 0;
int luminosidade = 0;
float setpoint = 30.0;
bool sistema_ligado = true;

// --- Simulação DHT11 ---
void read_dht11() {
    // Simulação (substituir por driver real)
    temperatura = 25 + (esp_random() % 10);
    umidade = 50 + (esp_random() % 20);
}

// --- Leitura LDR ---
void read_ldr() {
    luminosidade = adc1_get_raw(LDR_CHANNEL);
}

// --- Controle ---
void control_task(void *pvParameter) {
    while (1) {
        if (sistema_ligado) {
            if (temperatura > setpoint) {
                gpio_set_level(RELAY_PIN, 1);
            } else {
                gpio_set_level(RELAY_PIN, 0);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

// --- Leitura sensores ---
void sensor_task(void *pvParameter) {
    while (1) {
        read_dht11();
        read_ldr();
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

// --- Log SPIFFS ---
void log_task(void *pvParameter) {
    FILE *f;
    while (1) {
        f = fopen("/spiffs/log.csv", "a");
        if (f) {
            fprintf(f, "%0.2f,%0.2f,%d\n", temperatura, umidade, luminosidade);
            fclose(f);
        }
        vTaskDelay(pdMS_TO_TICKS(60000));
    }
}

// --- Serial ---
void serial_task(void *pvParameter) {
    char cmd[20];
    while (1) {
        if (fgets(cmd, sizeof(cmd), stdin)) {
            if (strncmp(cmd, "STATUS", 6) == 0) {
                printf("Temp: %.2f\n", temperatura);
                printf("Umid: %.2f\n", umidade);
                printf("Luz: %d\n", luminosidade);
            }
        }
    }
}

// --- Inicialização SPIFFS ---
void init_spiffs() {
    esp_vfs_spiffs_conf_t conf = {
        .base_path = "/spiffs",
        .partition_label = NULL,
        .max_files = 5,
        .format_if_mount_failed = true
    };
    esp_vfs_spiffs_register(&conf);
}

void app_main(void) {
    gpio_set_direction(RELAY_PIN, GPIO_MODE_OUTPUT);

    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(LDR_CHANNEL, ADC_ATTEN_DB_11);

    init_spiffs();

    xTaskCreate(sensor_task, "sensor_task", 2048, NULL, 5, NULL);
    xTaskCreate(control_task, "control_task", 2048, NULL, 5, NULL);
    xTaskCreate(log_task, "log_task", 4096, NULL, 5, NULL);
    xTaskCreate(serial_task, "serial_task", 4096, NULL, 5, NULL);
}

/*
=================== ESQUEMÁTICO (TEXTO) ===================

DHT11:
 VCC -> 3.3V
 GND -> GND
 DATA -> GPIO4 (com resistor pull-up 10k)

LDR:
 Um lado -> 3.3V
 Outro -> GPIO0 + resistor 10k para GND (divisor de tensão)

OLED SSD1306:
 VCC -> 3.3V
 GND -> GND
 SDA -> GPIO8
 SCL -> GPIO9

Relé:
 IN -> GPIO5
 VCC -> 5V (ou módulo compatível 3.3V)
 GND -> GND

Botões:
 Um lado -> GND
 Outro -> GPIO (com pull-up interno)

===========================================================
*/
