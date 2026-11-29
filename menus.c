#include "menus.h"
#include "cadastros_registros.h"
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "buscas.h"


// Recebe e valida a opção numérica selecionada pelo usuário.
// Retorna zero quando a opção está fora do intervalo permitido.
int escolherOpcao(int limite){
    int opc;
    scanf("%d",&opc);
    if(opc >= 1 && opc <= limite){
        return opc;
    }else{
        printf("\nEscolha errada!\n");
        system("pause");
        return 0;
    }
}

/*
 * Gerencia o submenu de usuários, permitindo realizar
 * novos cadastros, pesquisas e retornar ao menu principal.
 */
void menuUsuario(int *contadorU,int *prefixoU,int *identificadorU,usuario **usuarios){
        int opc;
        do
        {
            opc = 0;
            while (opc == 0)
            {
                printf(
                    "1. Cadastrar Usuário."
                    "\n2. Procurar Usuário."
                    "\n3. Voltar ao menu Principal."
                    "\nDigite a sua escolha:\n"
                );
                opc = escolherOpcao(3);
                system("cls");
            }
            switch (opc)
            {
            case 1:{
              // Amplia o vetor de usuários para permitir um novo cadastro,
              // preservando os registros existentes.
              usuario *temporario = realloc(*usuarios,(*contadorU + 1) * sizeof(usuario));
              if (temporario != NULL)
              {
                *usuarios = temporario;
                cadastroUsuario(usuarios,contadorU,prefixoU,identificadorU);
                salvarRegistro(1,*usuarios,0,NULL,*contadorU,NULL,0);
                printf("Usuário cadastrado com sucesso!\n");
                system("pause");
              }else{
                printf("Não foi possível fazer um novo registro de usuário.\n");
                system("pause");
              }
              system("cls");
            }
                break;
            
            case 2:
            if (*contadorU > 0)
            {
                buscaUsuario(*usuarios,*contadorU);
            }else{
                printf("Nenhum Usuário foi registrado no sistema ainda.\n");
                system("pause");
            }
            system("cls");
                break;
            }
            
        } while (opc != 3);
        
}


/*
 * Gerencia o submenu de livros, permitindo cadastrar,
 * pesquisar e adicionar exemplares ao acervo da biblioteca.
 */
void menuLivro(int *contadorL,int *prefixoL,int *identificadorL,livro **livros){
    int opc;
    do
    {
        opc = 0;
        while (opc == 0)
        {
            printf(
                "1. Cadastrar novo Livro."
                "\n2. Procurar Livro."
                "\n3. Adicionar exemplares."
                "\n4. voltar ao menu Principal."
                "\nDigite a sua escolha:\n"
            );
            opc = escolherOpcao(4);
            system("cls");
        }
        switch (opc)
        {
        case 1:{
            // Amplia o vetor de livros para armazenar um novo registro.
            livro *temporario = realloc(*livros, (*contadorL+1) * sizeof(livro));
            if (temporario != NULL)
            {
                *livros = temporario;
                cadastroLivro(livros,contadorL,prefixoL,identificadorL);
                salvarRegistro(2,*livros,0,NULL,0,NULL,*contadorL);
                printf("Livro cadastrado com sucesso!\n");
                system("pause");
            }else{
                printf("Não foi possível fazer um novo registro de livro.\n");
                system("pause");
            }
            system("cls");
            break;
        }
        case 2:
            if (*contadorL > 0)
            {
                buscaLivro(*livros,*contadorL);
            }else{
                printf("Nenhum Livro foi registrado no sistema ainda.\n");
                system("pause");
            }
            system("cls");
            break;
        // Localiza o livro pelo código e permite acrescentar
        // novos exemplares ao seu estoque.
        case 3:{
            if(*contadorL > 0){
                int indiceL,codigoProcurado;
                printf("Digite o código do livro que deseja aumentar a quantia de exemplares:\n");
                scanf("%d", &codigoProcurado);
                indiceL = buscaNum(2,*livros,*contadorL,codigoProcurado);
                if (indiceL != -1)
                {
                    system("cls");
                    int exemplaresSomados;
                    do
                    {
                        
                        printf("Digite o número de exemplares que serão somados ao livro %s\n", (*livros)[indiceL].titulo);
                        scanf("%d", &exemplaresSomados);
                        if (exemplaresSomados < 1)
                        {
                            printf("\nInsira uma quantia de pelo menos 1 exemplar para ser acrescentado ao livro %s.\n", (*livros)[indiceL].titulo);
                            system("pause");
                        }
                        system("cls");
                    } while (exemplaresSomados < 1);
                    // Atualiza a quantidade de exemplares, restabelece
                    // a disponibilidade do livro e salva as alterações.
                    (*livros)[indiceL].exemplaresDisponiveis += exemplaresSomados;
                    (*livros)[indiceL].disponivel = true;
                    salvarRegistro(2,*livros,0,NULL,0,NULL,*contadorL);
                    printf("Exemplares adicionados com sucesso!\n");
                    system("pause");                   
                }else{
                    printf("Não foi possível encontrar um livro que possua esse código.\n");
                    system("pause");
                }
                
            }else{
                printf("Nenhum Livro foi registrado no sistema ainda.\n");
                system("pause");
            }
            system("cls");
            break;
        }
        }
    } while (opc != 4);

    
}


/*
 * Gerencia as operações de empréstimo, pesquisa e devolução,
 * mantendo a integração entre os registros de usuários,
 * livros e empréstimos.
 */
void menuEmprestimo(int *contadorE,int *prefixoE,int *identificadorE,emprestimo **emprestimos,const usuario *usuarios,int contadorU,livro *livros,int contadorL){
    int opc;
    do
    {
        do
        {
            printf(
                "1. Registrar Empréstimo"
                "\n2. Procurar Empréstimo"
                "\n3. Registrar Devolução"
                "\n4. Voltar ao menu Principal"
                "\nDigite a sua escolha:\n"
            );
            opc = escolherOpcao(4);
            system("cls");

            switch (opc)
            {
            case 1:{
            // Verifica a existência do usuário e do livro
            // antes de prosseguir com o registro do empréstimo.
            int indiceU,indiceL,codigoProcurado,matriculaProcurada;
            printf("Insira o número da matrícula do usuário que está solicitando o empréstimo:\n");
            scanf("%d", &matriculaProcurada);
            indiceU = buscaNum(1,usuarios,contadorU,matriculaProcurada);
            if(indiceU == -1){
                printf("\nNão foi cadastrado esse número de matricula!\n");
                system("pause");
                system("cls");
                break;
            }
            printf("Insira o número do código do livro que será emprestado:\n");
            scanf("%d", &codigoProcurado);
            indiceL= buscaNum(2,livros,contadorL,codigoProcurado);
            if(indiceL == -1){
                printf("\nNão foi cadastrado esse código de livro!\n");
                system("pause");
            }else{
                // Autoriza o empréstimo somente quando existem
                // exemplares disponíveis no acervo.
                if(livros[indiceL].exemplaresDisponiveis > 0){
                    emprestimo *temporario = realloc(*emprestimos,(*contadorE+1) * sizeof(emprestimo));
                    if(temporario != NULL){
                        // Reduz a quantidade de exemplares disponíveis e altera
                        // o status do livro caso o estoque seja esgotado.
                        livros[indiceL].exemplaresDisponiveis--;
                        if(livros[indiceL].exemplaresDisponiveis == 0){
                        livros[indiceL].disponivel = false;
                     }
                        *emprestimos = temporario;
                        // Vincula o empréstimo ao usuário e ao livro selecionados,
                        // realiza o registro e atualiza os arquivos de dados.
                        (*emprestimos)[*contadorE].matriculaUsuario = matriculaProcurada;
                        (*emprestimos)[*contadorE].codigoLivro = codigoProcurado;
                        registroEmprestimo(emprestimos,contadorE,prefixoE,identificadorE);
                        salvarRegistro(2,livros,0,NULL,0,NULL,contadorL);
                        salvarRegistro(3,*emprestimos,*contadorE,usuarios,contadorU,livros,contadorL);
                        printf("Empréstimo registrado com sucesso!\n");
                        system("pause");
                    }else{
                        printf("\nNão foi possível fazer um novo registro de Empréstimo.\n");
                        system("pause");
                    }
                }else{
                    printf("\nO livro %s não possui exemplares disponíveis para empréstimo.\n", livros[indiceL].titulo);
                    system("pause");
                }
            }
        }
                system("cls");
                break;
            case 2:
            if (*contadorE > 0)
            {
                buscaEmprestimo(*emprestimos,*contadorE,usuarios,contadorU,livros,contadorL);
            }else{
                printf("Nenhum Empréstimo foi registrado no sistema ainda.\n");
                system("pause");
            }
            system("cls");
                break;
            // Localiza o empréstimo pelo código e verifica
            // se ele permanece ativo para realizar a devolução.    
            case 3:{
            int indiceE,indiceL,codigoProcurado;
                if (*contadorE > 0)
             {
                printf("Insira o código do empréstimo que será devolvido:\n");
                scanf("%d", &codigoProcurado);
                indiceE = buscaNum(3,*emprestimos,*contadorE,codigoProcurado);
                    if (indiceE != -1)
                    {
                        if((*emprestimos)[indiceE].emprestimoAtivo){
                        indiceL = buscaNum(2,livros,contadorL,(*emprestimos)[indiceE].codigoLivro);
                        // Devolve o exemplar ao estoque, restabelece a disponibilidade
                        // do livro e encerra o empréstimo, salvando as alterações.
                        livros[indiceL].exemplaresDisponiveis++;
                        livros[indiceL].disponivel = true;
                        (*emprestimos)[indiceE].emprestimoAtivo = false;
                         salvarRegistro(2,livros,0,NULL,0,NULL,contadorL);
                         salvarRegistro(3,*emprestimos,*contadorE,usuarios,contadorU,livros,contadorL);
                         printf("Devolução registrada com sucesso!\n");
                         system("pause");
                        }else{
                            printf("Esse empréstimo já foi devolvido.\n");
                            system("pause");
                        }
                    }else{
                        printf("Não foi possível encontrar um empréstimo que possua esse código.\n");
                        system("pause");
                    }
                
                }else{
                    printf("Nenhum empréstimo foi registrado ainda.\n");
                    system("pause");
                }
                system("cls");
                break;
            }
        }  
        } while (opc == 0);
        
    } while (opc != 4);
    
}