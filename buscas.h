#ifndef BUSCAS_H
#define BUSCAS_H
#include "estruturas.h"

int buscaNum(int tipo,const void *listaProcurada,int contador,int valorProcurado);

int buscaChar(int tipo,const void *listaProcurada,int campo,int contador,const char *caracteresProcurado);

void buscaEmprestimo(
    const emprestimo *emprestimos, int contadorE,
    const usuario *usuarios, int contadorU,
    const livro *livros, int contadorL
);

void buscaLivro(const livro *livros, int contadorL);

void buscaUsuario(const usuario *usuarios, int contadorU);

#endif