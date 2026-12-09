#include <stdio.h>
#include "jogo.h"

void listar_jogos(Jogo jogos[], int qtd) {
    int i;
    if (qtd == 0) {
        printf("Nenhuma luta registrada.\n");
        return;
    }

    printf("\n--- LUTAS REGISTRADAS ---\n");
    for (i = 0; i < qtd; i++) {
        const char *fase;
        switch (jogos[i].fase) {
            case 1: fase = "Oitavas"; break;
            case 2: fase = "Quartas"; break;
            case 3: fase = "Semifinal"; break;
            default: fase = "Final"; break;
        }
        printf("Jogo %d | %s | Participantes: %d x %d | Vencedor: ID %d\n",
               jogos[i].id, fase, jogos[i].participante1,
               jogos[i].participante2, jogos[i].vencedor);
    }
}
