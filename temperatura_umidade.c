
#include <stdio.h>
#include "pico/stdlib.h"
#include "display.h"
#include "aht10.h"


int main() {
    stdio_init_all(); // Começa a comunicação USB/serial para ver dados no computador
    display_init();   // Liga o display OLED para mostrar as informações
    aht10_i2c_init(); // Prepara a comunicação I2C para conversar com o sensor
    aht10_init();     // Liga o sensor de temperatura e umidade

    while (true) {
        aht10_trigger_measurement(); // Pede para o sensor medir os valores
        float temp = 0, hum = 0;
        // Tenta pegar os dados do sensor
        if (aht10_read(&temp, &hum)) {
            char buffer1[32], buffer2[32];
            // Cria as frases para mostrar temperatura e umidade na tela
            snprintf(buffer1, sizeof(buffer1), "Temp: %.1f C", temp);
            snprintf(buffer2, sizeof(buffer2), "Umid: %.1f%%", hum);
            clear_display(); // Limpa a tela para não misturar as informações
            display_text(buffer1, 0, 0, 1); // Mostra a temperatura na primeira linha
            display_text_no_clear(buffer2, 0, 16, 1); // Mostra a umidade na segunda linha
            // Se a umidade estiver alta, avisa na tela
            if (hum > 70.0) {
                display_text_no_clear("ALERTA: Umidade > 70%", 0, 32, 1);
            }
            // Se a temperatura estiver baixa, avisa na tela também
            if (temp < 20.0) {
                display_text_no_clear("ALERTA: Temp < 20C", 0, 48, 1);
            }
            show_display(); // Atualiza o display para mostrar tudo
        } else {
            // Se não conseguir ler o sensor, avisa que deu erro
            display_text("Falha sensor", 10, 24, 2);
            show_display();
        }
        sleep_ms(2000); // Espera 2 segundos antes de medir de novo
    }
    return 0;
}
