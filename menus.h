#ifndef MENUS_H
#define MENUS_H
#include "estruturas.h"

int escolherOpcao(int limite);

void menuUsuario(int *contadorU,int *prefixoU,int *identificadorU,usuario **usuarios);

void menuLivro(int *contadorL,int *prefixoL,int *identificadorL,livro **livros);

void menuEmprestimo(int *contadorE,int *prefixoE,int *identificadorE,emprestimo **emprestimos,const usuario *usuarios,int contadorU,livro *livros,int contadorL);
#endif
