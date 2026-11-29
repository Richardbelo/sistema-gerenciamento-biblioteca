#ifndef BUSCAS_H
#define BUSCAS_H
#include "estruturas.h"

/*
 * Busca um registro por identificador numérico.
 * tipo: 1 - Usuário, 2 - Livro, 3 - Empréstimo.
 * listaProcurada: vetor de registros.
 * contador: quantidade de registros.
 * valorProcurado: identificador desejado.
 * Retorna o índice encontrado ou -1 caso não encontre.
 */
int buscaNum(int tipo, const void *listaProcurada,
             int contador, int valorProcurado);

/*
 * Busca um registro por correspondência textual parcial.
 * tipo: 1 - Usuário, 2 - Livro.
 * listaProcurada: vetor de registros.
 * campo: 0 - Nome, 1 - Título, 2 - Autor, 3 - Editora.
 * contador: quantidade de registros.
 * caracteresProcurado: texto utilizado na pesquisa.
 * Retorna o índice confirmado pelo usuário ou -1
 * caso nenhum registro seja confirmado.
 */
int buscaChar(int tipo, const void *listaProcurada,
              int campo, int contador,
              const char *caracteresProcurado);

/*
 * Permite consultar empréstimos por código.
 * Recebe os vetores de empréstimos, usuários e livros
 * e suas respectivas quantidades de registros.
 * Não modifica os registros.
 */
void buscaEmprestimo(
    const emprestimo *emprestimos, int contadorE,
    const usuario *usuarios, int contadorU,
    const livro *livros, int contadorL
);

/*
 * Permite consultar livros por código, título, autor
 * ou editora.
 * Recebe o vetor de livros e sua quantidade de registros.
 */
void buscaLivro(const livro *livros, int contadorL);

/*
 * Permite consultar usuários por matrícula ou nome.
 * Recebe o vetor de usuários e sua quantidade de registros.
 */
void buscaUsuario(const usuario *usuarios, int contadorU);

#endif