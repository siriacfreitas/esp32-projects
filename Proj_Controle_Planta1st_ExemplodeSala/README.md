# Controle PI de uma planta de 1ª ordem

Exemplo feito em sala na disciplina EGM0029, Sistemas Embarcados para Controle e Automação (UFRN, 2025.2). O ESP32-S3 lê a saída da planta pelo ADC, calcula um controlador proporcional-integral a cada 1 ms e envia o sinal de controle por um DAC R-2R de 8 bits.

## Como funciona

1. Um `esp_timer` executa a malha de controle a cada 1 ms.
2. O ADC1 lê a saída da planta, com 12 bits.
3. O PI usa `Kc = 2,075` e `Ki = 1,06`, na forma `Kc (s + Ki) / s`.
4. A referência alterna entre 0,5 V e 1,0 V a cada 20 s.

## Ligações

| Sinal | Pino do ESP32-S3 |
| --- | --- |
| Saída da planta (entrada do ADC) | GPIO 1 |
| DAC R-2R | GPIO 4 a GPIO 11 |

## Como compilar

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```
