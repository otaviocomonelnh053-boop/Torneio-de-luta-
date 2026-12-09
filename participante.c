#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "participante.h"

static void ler_texto(char texto[], int tamanho) {
    fgets(texto, tamanho, stdin);
    texto[strcspn(texto, "\n")] = '\0';
}

static int ler_numero(void) {
    char linha[30];
    fgets(linha, sizeof(linha), stdin);
    return atoi(linha);
}

int indice_por_id(Participante participantes[], int qtd, int id) {
    int i;
    for (i = 0; i < qtd; i++) {
        if (participantes[i].id == id && participantes[i].ativo)
            return i;
    }
    return -1;
}

int contar_ativos(Participante participantes[], int qtd) {
    int i, total = 0;
    for (i = 0; i < qtd; i++)
        if (participantes[i].ativo) total++;
    return total;
}

void cadastrar_participante(Participante participantes[], int *qtd) {
    int maiorId = 0, i;

    if (*qtd >= MAX_PARTICIPANTES) {
        printf("Limite de participantes atingido.\n");
        return;
    }

    for (i = 0; i < *qtd; i++)
        if (participantes[i].id > maiorId) maiorId = participantes[i].id;

    participantes[*qtd].id = maiorId + 1;
    participantes[*qtd].ativo = 1;

    printf("Nome do participante: ");
    ler_texto(participantes[*qtd].nome, TAM_NOME);

    if (strlen(participantes[*qtd].nome) == 0) {
        printf("Nome vazio. Cadastro cancelado.\n");
        return;
    }

    (*qtd)++;
    printf("Participante cadastrado com sucesso!\n");
}

void listar_participantes(Participante participantes[], int qtd) {
    int i;
    printf("\n--- PARTICIPANTES ---\n");
    for (i = 0; i < qtd; i++)
        if (participantes[i].ativo)
            printf("ID: %d | Nome: %s\n",
                   participantes[i].id, participantes[i].nome);
}

void buscar_participante(Participante participantes[], int qtd) {
    int id, pos;
    printf("Digite o ID do participante: ");
    id = ler_numero();

    pos = indice_por_id(participantes, qtd, id);
    if (pos == -1)
        printf("Participante nao encontrado.\n");
    else
        printf("ID: %d | Nome: %s\n",
               participantes[pos].id, participantes[pos].nome);
}

void alterar_participante(Participante participantes[], int qtd) {
    int id, pos;
    char novoNome[TAM_NOME];

    printf("ID do participante que deseja alterar: ");
    id = ler_numero();
    pos = indice_por_id(participantes, qtd, id);

    if (pos == -1) {
        printf("Participante nao encontrado.\n");
        return;
    }

    printf("Novo nome: ");
    ler_texto(novoNome, TAM_NOME);

    if (strlen(novoNome) > 0) {
        strcpy(participantes[pos].nome, novoNome);
        printf("Cadastro alterado!\n");
    } else {
        printf("Nome vazio. Alteracao cancelada.\n");
    }
}

void excluir_participante(Participante participantes[], int qtd) {
    int id, pos;
    printf("ID do participante que deseja excluir: ");
    id = ler_numero();

    pos = indice_por_id(participantes, qtd, id);
    if (pos == -1) {
        printf("Participante nao encontrado.\n");
        return;
    }

    participantes[pos].ativo = 0;
    printf("Participante excluido!\n");
}
