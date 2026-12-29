// --- Inclusão de Bibliotecas ---
#include <freertos/FreeRTOS.h>   // Biblioteca do sistema operacional de tempo real
#include <freertos/task.h>      // Funções de gerenciamento de tarefas (vTaskDelay)
#include <driver/gpio.h>        // Driver para controle dos pinos GPIO
#include <esp_timer.h>          // Driver para o timer de alta resolução do ESP32
#include "display.h"            // Nosso driver para o display de 7 segmentos

// --- Variáveis Globais ---
// Flag para comunicação entre a interrupção do timer (ISR) e o loop principal.
// 'volatile' informa ao compilador que a variável pode mudar a qualquer momento.
volatile BaseType_t f_led = 0;

// Contador principal do programa (0-9).
volatile int count = 0;

// --- Protótipo da Função de Interrupção ---
// Declara a função que será chamada pelo timer.
// 'IRAM_ATTR' garante que o código da função seja colocado na memória RAM interna,
// o que é recomendado para rotinas de interrupção.
void IRAM_ATTR timer_isr(void *arg);


// --- Função Principal ---
void app_main(void)
{
    // --- Configuração do Display ---
    // Pinos dos segmentos a, b, c, d, e, f, g.
    const int segs[7] = {
        GPIO_NUM_4, GPIO_NUM_5, GPIO_NUM_6,
        GPIO_NUM_7, GPIO_NUM_8, GPIO_NUM_9, GPIO_NUM_10
    };
    display_init(segs); // Sem isso os pinos não são configurados como saída.

    // --- Configuração do Timer de Alta Resolução ---
    // Define os argumentos para a criação do timer, especificando a função de callback.
    const esp_timer_create_args_t timer_args = {
        .callback = &timer_isr,
        .name = "Timer"
    };
    esp_timer_handle_t timer_handler; // Handle (identificador) para o timer

    // Cria a instância do timer com os argumentos definidos.
    esp_timer_create(&timer_args, &timer_handler);
    // Inicia o timer para disparar periodicamente a cada 1.000.000 microssegundos (1 segundo).
    esp_timer_start_periodic(timer_handler, 1000000); 

    // --- Loop Principal ---
    for(;;){ // Loop infinito
      // Verifica se a flag foi acionada pela interrupção do timer.
      if (f_led){
        f_led = 0; // Zera a flag para "consumir" o evento do timer.
        count++;   // Incrementa o contador.
        // Se o contador passar de 9, ele retorna para 0.
        if (count >= 10){
          count = 0;
        }
      }

      // Atualiza o display com o dígito atual.
      display_set(segs, count);
      
      // Pausa a tarefa por 100ms para não sobrecarregar a CPU.
      vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}

// --- Rotina de Serviço de Interrupção (ISR) do Timer ---
// Esta função é executada automaticamente pelo hardware a cada 1 segundo.
void IRAM_ATTR timer_isr(void *arg)
{
    // Aciona a flag, sinalizando para o loop principal que 1 segundo se passou.
    f_led = 1;
}
