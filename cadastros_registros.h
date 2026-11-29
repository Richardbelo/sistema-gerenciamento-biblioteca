#ifndef CADASTROS_REGISTROS_H
#define CADASTROS_REGISTROS_H
#include "estruturas.h"

/*
 * Gera e retorna um identificador numérico.
 * Recebe e atualiza o prefixo e o identificador incremental.
 */
int gerarIdentificador(int *prefixo, int *identificador);

/*
 * Solicita e valida uma data.
 * Armazena o ano, o mês e o dia na estrutura recebida.
 */
void gerarData(data *dataRegistrar);

/*
 * Salva os registros no arquivo de texto correspondente.
 * tipo: 1 - Usuário, 2 - Livro, 3 - Empréstimo.
 * registro: vetor de registros a serem salvos.
 * Recebe os contadores e os vetores auxiliares necessários
 * para recuperar os dados vinculados aos empréstimos.
 */
void salvarRegistro(int tipo,const void *registro,int contadorE,const usuario *vetorU,int contadorU,const livro *vetorL,int contadorL);

/*
 * Cadastra um novo usuário no vetor recebido.
 * Atualiza o contador e os parâmetros de geração da matrícula.
 */
void cadastroUsuario(usuario **usuarios, int *contadorU, int *prefixoU,int *identificadorU);

/*
 * Cadastra um novo livro no vetor recebido.
 * Atualiza o contador e os parâmetros de geração do código.
 */
void cadastroLivro(livro **livros, int *contadorL, int *prefixoL, int *identificadorL);

/*
 * Registra um novo empréstimo no vetor recebido.
 * Define o prazo de devolução de sete dias e o status ativo.
 * Atualiza o contador e os parâmetros de geração do código.
 */
void registroEmprestimo(emprestimo **emprestimos,int *contadorE,int *prefixoE,int *identificadorE);


#endif