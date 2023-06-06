#ifndef TABELA_HASH_H
#define TABELA_HASH_H

#include <stddef.h>

struct tabelaHash{
    struct nodoHash **Hash;
    size_t tamanho;
};

struct nodoHash{
    int chave;
    //demais itens do nodo que você julgar necessários aqui
    struct nodoHash *prox;
    struct nodoHash *ant;
};

struct aluno{
    char* nome;//nome completo
    char* nomeDinf;//nome de usuário nas servidoras do dinf
    unsigned int grr;
};

struct aluno* getAluno1();

//retorne NULL se o aluno2 não existir
struct aluno* getAluno2();

void imprimirDadosAlunos();

//aloca a tabela hash na memória
struct tabelaHash* gerarTabelaHash(size_t tamTabela);

//insere a chave na tabela hash. Duplicatas não são permitidas.
//Retorna o nodo inserido, ou NULL em caso de problemas (ex.: caso a chave seja uma duplicata)
struct nodoHash* inserir(struct tabelaHash tabelaHash[], size_t tamTabela, int chave);

//deleta a tabela hash
void liberarTabelaHash(struct tabelaHash tabelaHash[], size_t tamTabela);

//imprime na tela a tabela completa
void imprimirTabelaHash(struct tabelaHash tabelaHash[], size_t tamTabela);

//busca o nodo com o chave, ou retorna NULL caso tal nodo não exista
struct nodoHash* buscar(struct tabelaHash tabelaHash[], size_t tamTabela, int chave);

//exclui o nodo apontado
void excluir(struct tabelaHash tabelaHash[], size_t tamTabela, struct nodoHash* nodo);

struct nodoHash* cria_nodo(int chave);

#endif // TABELA_HASH_H