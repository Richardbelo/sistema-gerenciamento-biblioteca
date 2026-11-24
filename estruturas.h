#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#include <stdbool.h>

typedef struct 
{
    int anos;
    int meses;
    int dias;
}data;

typedef struct 
{
    data dataEmprestimo;
    data dataEntrega;
    int matriculaUsuario;
    int codigoLivro;
    int codigoEmprestimo;
    bool emprestimoAtivo;
}emprestimo;

typedef struct 
{
    int matricula;
    char nome[101];
    char curso[51];
    char telefone[16];
    data dataCadastro;
}usuario;

typedef struct 
{
    int codigo;
    char autor[81];
    char titulo[101];
    char editora[61];
    int anoPublicacao;
    int exemplaresDisponiveis;
    bool disponivel;
}livro;



#endif