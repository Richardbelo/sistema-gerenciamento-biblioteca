#ifndef CADASTROS_REGISTROS_H
#define CADASTROS_REGISTROS_H
#include "estruturas.h"

int gerarIdentificador(int *prefixo, int *identificador);

void gerarData(data *dataRegistrar);

void salvarRegistro(int tipo,const void *registro,int contadorE,const usuario *vetorU,int contadorU,const livro *vetorL,int contadorL);

void cadastroUsuario(usuario **usuarios, int *contadorU, int *prefixoU,int *identificadorU);

void cadastroLivro(livro **livros, int *contadorL, int *prefixoL, int *identificadorL);

void registroEmprestimo(emprestimo **emprestimos,int *contadorE,int *prefixoE,int *identificadorE);


#endif