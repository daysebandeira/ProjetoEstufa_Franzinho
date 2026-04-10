# ProjetoEstufa_Franzinho
# Estufa Inteligente com Franzininho WiFi LAB01

## Descrição do Projeto

Este projeto implementa um sistema embarcado para monitoramento e controle de uma estufa agrícola utilizando a placa Franzininho WiFi LAB01 (ESP32-C3). O sistema é capaz de:

- Monitorar temperatura, umidade e luminosidade
- Exibir dados em display OLED
- Controlar temperatura com base em setpoint
- Registrar dados em memória (SPIFFS)
- Permitir interação via menu no display
- Permitir leitura de logs via comunicação serial


## Tecnologias Utilizadas

- ESP-IDF
- FreeRTOS
- SPIFFS
- I2C (OLED)
- ADC (LDR)
- GPIO (DHT11 e controle)


## Estrutura do Projeto

project/
├── main/
│   └── main.c
├── components/
│   ├── sensor/
│   ├── display/
│   ├── menu/
│   ├── control/
│   ├── storage/
│   └── serial/
├── CMakeLists.txt
└── README.md

##  Instalação e Execução

### 1. Configurar ambiente ESP-IDF
. $HOME/esp/esp-idf/export.sh


### 2. Configurar o projeto
idf.py menuconfig


### 3. Compilar
idf.py build

### 4. Gravar na placa
idf.py flash

### 5. Monitor serial
idf.py monitor


## Funcionamento

### Monitoramento
- Sensores são lidos a cada 2 segundos
- Valores exibidos no OLED

### Controle
- Se temperatura > setpoint → ativa ventilação

### Registro de Dados
- Dados salvos em `/spiffs/log.txt`
- Intervalo configurável

### Serial
Comandos disponíveis:

READ  -> exibe logs
CLEAR -> apaga logs
STATUS -> estado atual

## Interface OLED

Menu interativo:

- Ajustar setpoint
- Ligar/Desligar sistema
- Ativar/Desativar log

## Diagrama de Blocos

[DHT11] ─┐
         ├──> [ESP32-C3] ───> [OLED]
[LDR] ───┘         │
                   ├──> [Relé/Ventilador]
                   └──> [SPIFFS]

## Registro de Dados

Arquivo: `/spiffs/log.txt`

Formato:
Temp,Umid,Luz
28.5,65,72

Controle via menu:
- Log ON/OFF

##  Relatório Técnico

### Conceitos Aplicados

- Sistemas embarcados com ESP32-C3
- Multitarefa com FreeRTOS
- Interface homem-máquina (OLED + botões)
- Persistência de dados (SPIFFS)
- Comunicação serial

### Justificativas Técnicas

- ESP32-C3: baixo custo e Wi-Fi integrado
- SPIFFS: armazenamento leve e eficiente
- FreeRTOS: permite execução concorrente
- OLED: baixo consumo e boa visualização


##  Exemplos de Uso

### Exemplo 1: Monitoramento
Sistema exibe dados em tempo real no display.

### Exemplo 2: Controle automático
Ventilação acionada automaticamente.

### Exemplo 3: Leitura de logs
Usuário digita:
READ


##  Conclusão

O projeto integra diversos conceitos fundamentais de sistemas embarcados, demonstrando uma solução completa e escalável para agricultura inteligente.

##  Melhorias Futuras

- Integração com IoT (MQTT)
- Dashboard Web
- Controle PID
- Aplicativo mobile


##  Autor

Dayse Bandeira
