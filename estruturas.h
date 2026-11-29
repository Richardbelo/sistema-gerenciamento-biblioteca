#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#include <stdbool.h>

// Representa uma data utilizada nos registros do sistema.
typedef struct
{
    int anos;
    int meses;
    int dias;
}data;

// Armazena os dados de um empréstimo e seus vínculos
// com os registros de usuários e livros.
typedef struct
{
    data dataEmprestimo;
    data dataEntrega;
    int matriculaUsuario;
    int codigoLivro;
    int codigoEmprestimo;
    bool emprestimoAtivo; // true: ativo; false: devolvido.
}emprestimo;

// Armazena as informações cadastrais de um usuário.
typedef struct
{
    int matricula;
    char nome[101];
    char curso[51];
    char telefone[16];
    data dataCadastro;
}usuario;

// Armazena as informações bibliográficas e a
// disponibilidade de exemplares de um livro.
typedef struct
{
    int codigo;
    char autor[81];
    char titulo[101];
    char editora[61];
    int anoPublicacao; // Negativo para anos anteriores a Cristo.
    int exemplaresDisponiveis;
    bool disponivel; // true quando existem exemplares disponíveis.
}livro;



#endif