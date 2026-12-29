# Projeto 09: Controle PI de velocidade de motor CC

Controlador proporcional-integral embarcado no ESP32-S3. O firmware mede a velocidade do motor por um encoder óptico, calcula a ação de controle a cada 1 ms e aciona o motor por PWM.

**Disciplina:** EGM0029, Sistemas Embarcados para Controle e Automação (UFRN, 2025.2)

## Como funciona

1. **Medição:** cada furo do disco do encoder gera uma interrupção no GPIO 47. O GPTimer, a 1 MHz, mede o tempo entre dois furos, e esse período é convertido em um valor de 0 a 255.
2. **Controle:** um `esp_timer` executa o PI a cada 1 ms.
3. **Atuação:** o sinal de controle, limitado entre 0 e 255, define o PWM de 4 kHz no GPIO 35.
4. **Teste:** a referência alterna entre 80 e 180 a cada 250 ms, para observar a resposta ao degrau.
5. **Visualização:** a velocidade medida sai em um DAC R-2R de 8 bits, para leitura no osciloscópio.

## Parâmetros

| Parâmetro | Valor |
| --- | --- |
| Ganho `Kc` | 2,075 |
| Ganho `Ki` | 1,06 |
| Período de amostragem | 1 ms |
| Frequência do PWM | 4 kHz, 8 bits |

A lei de controle segue a forma `Kc (s + Ki) / s`.

## Ligações

| Sinal | Pino do ESP32-S3 |
| --- | --- |
| Encoder | GPIO 47 |
| PWM do motor (entrada do driver) | GPIO 35 |
| DAC R-2R | GPIO 4 a GPIO 11 |

## Medições em bancada

Período entre dois furos do encoder para cada tensão aplicada ao motor:

| Tensão | Período |
| --- | --- |
| 6 V | 0,96 ms |
| 5 V | 1,17 ms |
| 4 V | 1,48 ms |
| 3 V | 2,00 ms |
| 2 V | 3,20 ms |
| 1 V | 7,60 ms |

As anotações originais estão em [Notes.txt](Notes.txt).

## Como compilar

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```
