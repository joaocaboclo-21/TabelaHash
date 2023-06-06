#include <stdio.h>
#include "tabelaHash.h"

int main() {
    imprimirDadosAlunos();

    size_t tamTabela;
    char operacao;
    struct tabelaHash *tabelaHash;
    int chave;

    scanf("%lu", &tamTabela);
    tabelaHash = gerarTabelaHash(tamTabela);

    scanf(" %c", &operacao);
    while (operacao != 'f') {
        switch (operacao) {
            case 'i':
                scanf("%d", &chave);

                if (!inserir(tabelaHash, tamTabela, chave))
                    printf("Falha ao inserir %d\n", chave);

                break;

            case 'l':
                imprimirTabelaHash(tabelaHash, tamTabela);
                break;

            case 'r':
                scanf("%d", &chave);
                struct nodoHash *nodo = cria_nodo(chave);

                excluir(tabelaHash, tamTabela, nodo);
                break;

            case 'b':
                scanf("%d", &chave);
                if (!buscar(tabelaHash, tamTabela, chave))
                    printf("Chave %d não encontrada\n", chave);
                else
                    printf("Chave %d encontrada\n", chave);
                
                break;
        }

        scanf(" %c", &operacao);
    }

    liberarTabelaHash(tabelaHash, tamTabela);
    return 0;
}
