#ifndef MENUS_H
#define MENUS_H
#include "estruturas.h"

/*
 * Recebe uma opção numérica dentro do limite informado.
 * Retorna 0 quando a opção está fora do intervalo permitido.
 */
int escolherOpcao(int limite);

/*
 * Gerencia o cadastro e a pesquisa de usuários.
 * Permite atualizar o vetor, o contador e os identificadores.
 */
void menuUsuario(int *contadorU,int *prefixoU,int *identificadorU,usuario **usuarios);

/*
 * Gerencia o cadastro, a pesquisa e a adição de exemplares.
 * Permite atualizar o vetor, o contador e os identificadores.
 */
void menuLivro(int *contadorL,int *prefixoL,int *identificadorL,livro **livros);

/*
 * Gerencia o registro, a pesquisa e a devolução de empréstimos.
 * Atualiza os registros de empréstimos e a disponibilidade dos livros.
 * Utiliza os dados dos usuários para identificar os solicitantes.
 */
void menuEmprestimo(int *contadorE,int *prefixoE,int *identificadorE,emprestimo **emprestimos,const usuario *usuarios,int contadorU,livro *livros,int contadorL);
#endif