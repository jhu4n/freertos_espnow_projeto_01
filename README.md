# ESP-NOW com ESP32 – Controle PWM e Sensor AHT10

Projeto utilizando **ESP32 + ESP-NOW** para comunicação sem fio entre dois dispositivos:
- **Mestre**: envia comandos (PWM do LED) e recebe dados
- **Escravo**: controla PWM do LED e envia medições de temperatura e umidade (AHT10)

## 📡 Tecnologias utilizadas
- ESP-IDF v5.1.6
- ESP-NOW
- FreeRTOS
- I2C
- Sensor AHT10
- PWM (LEDC)

## 🧩 Estrutura do projeto

