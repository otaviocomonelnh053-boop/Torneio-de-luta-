#include <stdio.h>
#include "torneio.h"
#include "arquivo.h"

static int proximo_id_jogo(Jogo jogos[], int qtdJ) {
    int i, maior = 0;
    for (i = 0; i < qtdJ; i++)
        if (jogos[i].id > maior) maior = jogos[i].id;
    return maior + 1;
}

static void executar_fase(int ids[], int quantidade, int fase,
                          Participante participantes[], int qtdP,
                          Jogo jogos[], int *qtdJ, int vencedores[]) {
    int i;

    for (i = 0; i < quantidade; i += 2) {
        int pos1 = indice_por_id(participantes, qtdP, ids[i]);
        int pos2 = indice_por_id(participantes, qtdP, ids[i + 1]);
        int escolha, vencedor;

        if (pos1 == -1 || pos2 == -1) {
            printf("Erro: participante nao encontrado. Torneio interrompido.\n");
            vencedores[i / 2] = -1;
            continue;
        }

        printf("\nLuta: %s x %s\n",
               participantes[pos1].nome, participantes[pos2].nome);
        do {
            printf("Quem venceu? (1 - %s / 2 - %s): ",
                   participantes[pos1].nome, participantes[pos2].nome);
            scanf("%d", &escolha);
            while (getchar() != '\n');
        } while (escolha != 1 && escolha != 2);

        vencedor = (escolha == 1) ? ids[i] : ids[i + 1];
        vencedores[i / 2] = vencedor;

        if (*qtdJ < MAX_JOGOS) {
            Jogo novo;
            novo.id = proximo_id_jogo(jogos, *qtdJ);
            novo.fase = fase;
            novo.participante1 = ids[i];
            novo.participante2 = ids[i + 1];
            novo.vencedor = vencedor;
            jogos[*qtdJ] = novo;
            (*qtdJ)++;
            salvar_dados(participantes, qtdP, jogos, *qtdJ);
        }
        printf("Vencedor: %s\n", participantes[indice_por_id(
               participantes, qtdP, vencedor)].nome);
    }
}

static void oitavas(int ids[], Participante p[], int qtdP,
                    Jogo j[], int *qtdJ, int vencedores[]) {
    printf("\n========== OITAVAS DE FINAL ==========\n");
    executar_fase(ids, 16, 1, p, qtdP, j, qtdJ, vencedores);
}

static void quartas(int ids[], Participante p[], int qtdP,
                    Jogo j[], int *qtdJ, int vencedores[]) {
    printf("\n========== QUARTAS DE FINAL ==========\n");
    executar_fase(ids, 8, 2, p, qtdP, j, qtdJ, vencedores);
}

static void semifinais(int ids[], Participante p[], int qtdP,
                       Jogo j[], int *qtdJ, int vencedores[]) {
    printf("\n========== SEMIFINAIS ==========\n");
    executar_fase(ids, 4, 3, p, qtdP, j, qtdJ, vencedores);
}

static int final_torneio(int ids[], Participante p[], int qtdP,
                         Jogo j[], int *qtdJ) {
    int vencedor[1];
    printf("\n========== GRANDE FINAL ==========\n");
    executar_fase(ids, 2, 4, p, qtdP, j, qtdJ, vencedor);
    return vencedor[0];
}

void iniciar_torneio(Participante participantes[], int qtdP,
                     Jogo jogos[], int *qtdJ) {
    int ids[16], v8[8], v4[4], v2[2];
    int i, total = 0, campeao, pos;

    for (i = 0; i < qtdP; i++)
        if (participantes[i].ativo && total < 16)
            ids[total++] = participantes[i].id;

    if (total != 16) {
        printf("O torneio precisa de exatamente 16 participantes ativos.\n");
        printf("Participantes cadastrados: %d\n", total);
        return;
    }

    oitavas(ids, participantes, qtdP, jogos, qtdJ, v8);
    quartas(v8, participantes, qtdP, jogos, qtdJ, v4);
    semifinais(v4, participantes, qtdP, jogos, qtdJ, v2);
    campeao = final_torneio(v2, participantes, qtdP, jogos, qtdJ);

    pos = indice_por_id(participantes, qtdP, campeao);
    if (pos != -1)
        printf("\n***** CAMPEAO DO TORNEIO: %s *****\n",
               participantes[pos].nome);
}
