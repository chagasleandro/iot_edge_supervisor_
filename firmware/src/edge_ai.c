#include "edge_ai.h"
#include <stdio.h>

void edge_init(void) {
    // Inicializar interpreter TFLM — carregar modelo quantizado (.tflite)
    puts("edge-ai: init (placeholder)");
}

int edge_infer_and_mark(void) {
    // Recebe janelas de dados do sensors buffer, executa inferência e
    // retorna um score de anomalia (0-100) — aqui simulamos
    static int counter = 0;
    counter++;
    int score = (counter % 20 == 0) ? 80 : 5; // simula um pico
    if (score > 70) {
        puts("edge-ai: anomaly detected");
        return 1; // anomaly
    }
    return 0; // ok
}
