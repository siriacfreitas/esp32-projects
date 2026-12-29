# Projetos com ESP32

Atividades da disciplina EGM0029, Sistemas Embarcados para Controle e Automação (UFRN, 2025.2), em C com **ESP-IDF**.

| Projeto | O que faz | Periféricos |
| --- | --- | --- |
| [Proj01](Proj01_Contador_Pushbutton) | Contador de 0 a 9 acionado por botão | GPIO, interrupção |
| [Proj02](Proj02_Contador_Timer) | Contador automático, um passo por segundo | esp_timer |
| [Proj03](Proj03_Medidor_Analogico) | Medidor analógico em display de 7 segmentos | ADC |
| [Proj06](Proj06_Contador_MAX7219) | Contador de pulsos em matriz de LED 8x8 | PCNT, SPI |
| [Proj07](Proj07_UART_Read) | Dígito recebido pela serial e exibido no display | UART |
| [Proj09](Proj09_seca_ControladorPI_Motor) | Controle PI de velocidade de motor CC | LEDC (PWM), GPTimer, encoder |
| [Controle de planta de 1ª ordem](Proj_Controle_Planta1st_ExemplodeSala) | Controlador PI, exemplo feito em sala | ADC, esp_timer, DAC R-2R |

## Como compilar

Os pinos usados são do ESP32-S3. Com o ESP-IDF 5.x instalado, entre na pasta do projeto e rode:

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```
