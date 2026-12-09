#include <stdio.h>
#include <stdlib.h>
#include "participante.h"
#include "jogo.h"
#include "torneio.h"
#include "arquivo.h"

static int ler_opcao(void) {
    char linha[30];
    fgets(linha, sizeof(linha), stdin);
    return atoi(linha);
}

int main(void) {
    Participante participantes[MAX_PARTICIPANTES];
    Jogo jogos[MAX_JOGOS];
    int qtdP = 0, qtdJ = 0, opcao;

    carregar_dados(participantes, &qtdP, jogos, &qtdJ);
    printf("Sistema de Gerenciamento - Torneio de Luta\n");
    printf("%d participante(s) carregado(s).\n", contar_ativos(participantes, qtdP));

    do {
        printf("\n========== MENU PRINCIPAL ==========\n");
        printf("1 - Cadastrar participante\n");
        printf("2 - Listar participantes\n");
        printf("3 - Buscar participante\n");
        printf("4 - Alterar participante\n");
        printf("5 - Excluir participante\n");
        printf("6 - Iniciar torneio\n");
        printf("7 - Listar lutas registradas\n");
        printf("0 - Salvar e sair\n");
        printf("Escolha uma opcao: ");

        opcao = ler_opcao();

        switch (opcao) {
            case 1:
                cadastrar_participante(participantes, &qtdP);
                salvar_dados(participantes, qtdP, jogos, qtdJ);
                break;
            case 2:
                listar_participantes(participantes, qtdP);
                break;
            case 3:
                buscar_participante(participantes, qtdP);
                break;
            case 4:
                alterar_participante(participantes, qtdP);
                salvar_dados(participantes, qtdP, jogos, qtdJ);
                break;
            case 5:
                excluir_participante(participantes, qtdP);
                salvar_dados(participantes, qtdP, jogos, qtdJ);
                break;
            case 6:
                iniciar_torneio(participantes, qtdP, jogos, &qtdJ);
                salvar_dados(participantes, qtdP, jogos, qtdJ);
                break;
            case 7:
                listar_jogos(jogos, qtdJ);
                break;
            case 0:
                salvar_dados(participantes, qtdP, jogos, qtdJ);
                printf("Dados salvos. Encerrando o sistema.\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
