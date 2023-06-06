#include "tabelaHash.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void matarProgramaFaltaMemoria() {
    fputs("Falha ao alocar memoria.\n", stderr);
    exit(1);
}

struct aluno* getAluno1() {
    struct aluno* retorno = malloc(sizeof(struct aluno));
    if (!retorno) matarProgramaFaltaMemoria();
    retorno->nome = malloc(sizeof("João Marcelo Sales Caboclo Ribeiro "));  // sizeof conta o \0
    if (!retorno->nome)
        matarProgramaFaltaMemoria();
    retorno->nomeDinf = malloc(sizeof("jmscr22"));
    if (!(retorno->nomeDinf))
        matarProgramaFaltaMemoria();

    strcpy(retorno->nome, "João Marcelo Sales Caboclo Ribeiro");
    strcpy(retorno->nomeDinf, "jmscr22");
    retorno->grr = 20221227;

    return retorno;
}

struct aluno* getAluno2() {
    return NULL;
}

void imprimirDadosAlunos() {
    struct aluno* aluno = getAluno1();

    printf("Trabalho de %s\n", aluno->nome);
    printf("Login Dinf %s\n", aluno->nomeDinf);
    printf("GRR %u\n\n", aluno->grr);

    free(aluno->nome);
    free(aluno->nomeDinf);
    free(aluno);

    aluno = getAluno2();
    if (!aluno) return;

    printf("...E... \n\n");
    printf("Trabalho de %s\n", aluno->nome);
    printf("Login Dinf %s\n", aluno->nomeDinf);
    printf("GRR %u\n\n", aluno->grr);

    free(aluno->nome);
    free(aluno->nomeDinf);
    free(aluno);
}

struct nodoHash** criaHash(size_t tamTabela){
    struct nodoHash** vetor = malloc(sizeof(struct nodoHash) * tamTabela);
    return vetor;
}

struct tabelaHash* gerarTabelaHash(size_t tamTabela){
    struct tabelaHash *tabelaHash = malloc(sizeof(struct tabelaHash));
    size_t i;

    tabelaHash->Hash = criaHash(tamTabela);
    tabelaHash->tamanho = tamTabela;

    for (i = 0; i < tamTabela; i++)
        tabelaHash->Hash[i] = NULL;

    return tabelaHash;
}

size_t funcaoHash(size_t tamTabela, int chave){
    if (chave < 0)
        chave = chave * -1;

    return chave % tamTabela;
}

struct nodoHash* cria_nodo(int chave){
    struct nodoHash *novo = malloc(sizeof(struct nodoHash));
    novo->ant = NULL;
    novo->prox = NULL;
    novo->chave = chave;

    return novo;
}

struct nodoHash* inserir(struct tabelaHash tabelaHash[], size_t tamTabela, int chave){
    size_t pos = funcaoHash(tamTabela, chave);
    struct nodoHash *novo;
    novo = cria_nodo(chave);

    if (tabelaHash->Hash[pos] == NULL){ 

        tabelaHash->Hash[pos] = novo;

        return novo;
    }
    else{

        struct nodoHash *atual = tabelaHash->Hash[pos];

        while (atual->prox != NULL){

            if (atual->chave == novo->chave){
                free(novo);
                return NULL;
            }

            if (atual->chave < novo->chave && atual->prox->chave > novo->chave){
                novo->ant = atual;
                novo->prox = atual->prox;

                novo->prox->ant = novo;
                novo->ant->prox = novo;
                return novo;
            }

            else if (atual->chave > novo->chave){
                tabelaHash->Hash[pos] = novo;
                tabelaHash->Hash[pos]->prox = atual;
                atual->ant = tabelaHash->Hash[pos];

                return novo;
            }

            atual = atual->prox;
        }

        if (atual->chave == novo->chave){
                free(novo);
                return NULL;
            }

        if (tabelaHash->Hash[pos]->chave > novo->chave){
            novo->prox = tabelaHash->Hash[pos];
            tabelaHash->Hash[pos]->ant = novo;
            tabelaHash->Hash[pos] = novo;

            return novo;
        }

        atual->prox = novo;
        novo->ant = atual;
        return novo;

    }

    return NULL;
}

void liberarTabelaHash(struct tabelaHash tabelaHash[], size_t tamTabela){
    size_t i;

    for (i = 0; i < tamTabela; i++){
        struct nodoHash *atual = tabelaHash->Hash[i];
        struct nodoHash *prox;

        while (atual != NULL){
            prox = atual->prox;
            free(atual);
            atual = prox;
        }
    }
    free(tabelaHash->Hash);
    free(tabelaHash);
}

void imprimirTabelaHash(struct tabelaHash tabelaHash[], size_t tamTabela){
    size_t i;

    for (i = 0; i < tamTabela; i++){
        printf("%lu ", i);

        struct nodoHash *nodo = tabelaHash->Hash[i];
        while (nodo != NULL){
            printf("[%d] -> ", nodo->chave);
            nodo = nodo->prox;
        }

        printf("NULL\n");
    }

}

struct nodoHash* buscar(struct tabelaHash tabelaHash[], size_t tamTabela, int chave){
    size_t pos = funcaoHash(tamTabela, chave);

    struct nodoHash *atual = tabelaHash->Hash[pos];

    while (atual != NULL){
        if (atual->chave == chave)
            return atual;

        atual = atual->prox;
    }

    return NULL;
}


void excluir(struct tabelaHash tabelaHash[], size_t tamTabela, struct nodoHash* nodo){
    size_t pos = funcaoHash(tamTabela, nodo->chave);

    struct nodoHash *atual = tabelaHash->Hash[pos];

    while (atual != NULL){

        if (atual->chave == nodo->chave){

            if (atual->ant == NULL && atual->prox == NULL){
                tabelaHash->Hash[pos] = NULL;
                free(atual);
                free(nodo);
                nodo = NULL;

                return;

            }
            
            if (atual->ant == NULL){
                tabelaHash->Hash[pos] = atual->prox;
                atual->prox->ant = tabelaHash->Hash[pos];

                free(atual);
                free(nodo);
                nodo = NULL;

                return;
            }


            if (atual->prox != NULL){
                atual->ant->prox = atual->prox;
                atual->prox->ant = atual->ant;

                free(atual);
                free(nodo);
                nodo = NULL;

                return;
            }

            atual->ant->prox = atual->prox;
            free(atual);
            free(nodo);
            nodo = NULL;

            return;
        }

        atual = atual->prox;
    }
    printf("Falha ao remover %d\n", nodo->chave);
    free(nodo);
}