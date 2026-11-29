#include "cadastros_registros.h"
#include "menus.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>



int main() {

    setlocale(LC_ALL, "pt_BR.UTF-8");
    system("cls");
    int contadorU = 0,prefixoU = 100,identificadorU = 0;
    int contadorL = 0,prefixoL = 110,identificadorL = 0;
    int contadorE = 0,prefixoE = 120,identificadorE = 0;
    int opc;
    usuario *usuarios = NULL;
    livro *livros = NULL;
    emprestimo *emprestimos = NULL;

    do
    {
        
        do
        {
            printf(
                "1. Gerenciar Usuários"
                "\n2. Gerenciar Livros"
                "\n3. Gerenciar Empréstimo"
                "\n4. Consultas e Relatórios"
                "\n5. Sair"
                "\nFaça a sua escolha\n"
            );
             opc = escolherOpcao(5);
             system("cls");
        }while (opc == 0);

        switch(opc){
            case 1:
                menuUsuario(&contadorU,&prefixoU,&identificadorU,&usuarios);
                break;
            case 2:
                menuLivro(&contadorL,&prefixoL,&identificadorL,&livros);
                break;
            case 3:
                if(contadorU > 0 && contadorL > 0){
                    menuEmprestimo(&contadorE,&prefixoE,&identificadorE,&emprestimos,usuarios,contadorU,livros,contadorL);
                }else{
                    printf("Antes de entrar nos registros de empréstimo registre pelo menos um usuário e um livro para prosseguir.\n");
                    system("pause");
                }
                system("cls");
                break;
            case 4:

                break;
            case 5:
                printf("Obrigado por utilizar o nosso sistema!\n");
                free(usuarios);
                usuarios = NULL;
                free(livros);
                livros = NULL;
                free(emprestimos);
                emprestimos = NULL;

                break;
        }
        
    } while (opc != 5);
    

    return 0;
}