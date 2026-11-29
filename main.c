#include "cadastros_registros.h"
#include "menus.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>


/*
 * Função principal responsável pela inicialização do sistema,
 * recuperação dos registros, gerenciamento dos menus
 * e liberação da memória ao encerrar o programa.
 */


int main() {

    setlocale(LC_ALL, "pt_BR.UTF-8");
    system("cls");
    // Inicializa os contadores de registros e os componentes
    // utilizados na geração de identificadores únicos.
    int contadorU = 0,prefixoU = 100,identificadorU = 0;
    int contadorL = 0,prefixoL = 110,identificadorL = 0;
    int contadorE = 0,prefixoE = 120,identificadorE = 0;
    int opc;
    // Inicializa os vetores dinâmicos de usuários, livros e empréstimos.
    usuario *usuarios = NULL;
    livro *livros = NULL;
    emprestimo *emprestimos = NULL;
    char linha[120];
    // Recupera os registros de usuários armazenados em arquivo,
    // reconstruindo o vetor dinâmico na inicialização do sistema.
FILE *arquivoU = fopen("usuarios.txt", "r");

if (arquivoU != NULL) {
    char linha[120];
    // Ignora as linhas que compõem o cabeçalho do arquivo.
    fgets(linha, sizeof(linha), arquivoU);
    fgets(linha, sizeof(linha), arquivoU);

    if (fgets(linha, sizeof(linha), arquivoU) != NULL) {
        bool validador;
        
        do
        {
            // Amplia o vetor dinamicamente e interrompe o carregamento
            // caso não seja possível alocar memória.
            usuario *temp = realloc(usuarios,(contadorU+1) * sizeof(*usuarios));
            if (temp == NULL)
            {
                break;
            }
            usuarios = temp;
            validador = fscanf(arquivoU,"Nome do usuário: %100[^\n]\n", usuarios[contadorU].nome) == 1;
            if(validador){
                fscanf(arquivoU,"Curso: %50[^\n]\n",usuarios[contadorU].curso);
                fscanf(arquivoU,"Matrícula: %d\n", &usuarios[contadorU].matricula);
                fscanf(arquivoU,"Telefone: %15[^\n]\n", usuarios[contadorU].telefone);
                fscanf(arquivoU,"Data de cadastro: %02d/%02d/%d\n", &usuarios[contadorU].dataCadastro.dias, &usuarios[contadorU].dataCadastro.meses,  &usuarios[contadorU].dataCadastro.anos);
                fgets(linha, sizeof(linha), arquivoU);
                contadorU++;
            }
        } while (validador);

        // Recupera o prefixo e o identificador a partir do último
        // registro carregado, garantindo a continuidade dos códigos.
        if (contadorU > 0)
        {
            int resto = usuarios[contadorU-1].matricula % 10;
            prefixoU = usuarios[contadorU-1].matricula - resto;
            identificadorU = resto + 1;
        }
        
    }

    fclose(arquivoU);
}
// Recupera os registros de livros armazenados em arquivo,
// incluindo suas informações bibliográficas e disponibilidade.
FILE * arquivoL = fopen("livros.txt","r");
if (arquivoL != NULL) {
    char linha[120];
    // Ignora as linhas que compõem o cabeçalho do arquivo.
    fgets(linha, sizeof(linha), arquivoL);
    fgets(linha, sizeof(linha), arquivoL);

    if (fgets(linha, sizeof(linha), arquivoL) != NULL) {

        bool validador;
        do
        {
            // Amplia o vetor dinamicamente e interrompe o carregamento
            // caso não seja possível alocar memória.
            livro *temp = realloc(livros,(contadorL+1) * sizeof(*livros));
            if (temp == NULL)
            {
                break;
            }
            livros = temp;
            validador = fscanf(arquivoL,"Título do livro: %100[^\n]\n", livros[contadorL].titulo) == 1;
            if(validador){
                char era[5];
                fscanf(arquivoL,"Ano de publicação: %d %4s\n", &livros[contadorL].anoPublicacao,era);
                // Representa os anos anteriores a Cristo com valores negativos.
                if(strcmp(era, "a.C.") == 0){
                    livros[contadorL].anoPublicacao *= -1;
                }
                fscanf(arquivoL,"Código: %d\n", &livros[contadorL].codigo);
                fscanf(arquivoL,"Autoria: %80[^\n]\n", livros[contadorL].autor);
                fscanf(arquivoL,"Editora: %60[^\n]\n", livros[contadorL].editora);
                fgets(linha, sizeof(linha), arquivoL);
                fscanf(arquivoL,"Exemplares disponíveis: %d\n", &livros[contadorL].exemplaresDisponiveis);
                // Restabelece o status de disponibilidade do livro
                // conforme a quantidade de exemplares disponíveis.
                if (livros[contadorL].exemplaresDisponiveis > 0)
                {
                    livros[contadorL].disponivel = true;
                }else{
                    livros[contadorL].disponivel = false;
                }
                
                fgets(linha, sizeof(linha), arquivoL);
                contadorL++;
            }
        } while (validador);

        // Recupera o prefixo e o identificador a partir do último
        // registro carregado, garantindo a continuidade dos códigos.
        if (contadorL > 0)
        {
            int resto = livros[contadorL -1].codigo % 10;
            prefixoL = livros[contadorL -1].codigo - resto;
            identificadorL = resto + 1;
        }
        
        
    }

    fclose(arquivoL);
}
// Recupera o histórico de empréstimos, restabelecendo
// os vínculos entre usuários, livros, datas e status.
FILE *arquivoE = fopen("emprestimos.txt", "r");

if (arquivoE != NULL) {
    char linha[120];
    // Ignora as linhas que compõem o cabeçalho do arquivo.
    fgets(linha, sizeof(linha), arquivoE);
    fgets(linha, sizeof(linha), arquivoE);

    if (fgets(linha, sizeof(linha), arquivoE) != NULL) {
        bool validador;
        do
        {
            // Amplia o vetor dinamicamente e interrompe o carregamento
            // caso não seja possível alocar memória.
            emprestimo *temp = realloc(emprestimos,(contadorE+1) * sizeof(*emprestimos));
            if (temp == NULL)
            {
                break;
            }
            emprestimos = temp;
            validador = fscanf(arquivoE,"Código do Empréstimo: %d\n", &emprestimos[contadorE].codigoEmprestimo) == 1;
            if(validador){
                fgets(linha, sizeof(linha), arquivoE);
                fscanf(arquivoE,"Matricula do Usuário: %d\n", &emprestimos[contadorE].matriculaUsuario);
                fgets(linha, sizeof(linha), arquivoE);
                fscanf(arquivoE,"Código do Livro: %d\n", &emprestimos[contadorE].codigoLivro);
                fscanf(arquivoE,"Data do pedido: %02d/%02d/%d\n", &emprestimos[contadorE].dataEmprestimo.dias, &emprestimos[contadorE].dataEmprestimo.meses, &emprestimos[contadorE].dataEmprestimo.anos);
                fscanf(arquivoE,"Data de entrega: %02d/%02d/%d\n", &emprestimos[contadorE].dataEntrega.dias, &emprestimos[contadorE].dataEntrega.meses, &emprestimos[contadorE].dataEntrega.anos);
                fgets(linha, sizeof(linha), arquivoE);
                // Remove os caracteres de quebra de linha para permitir
                // a comparação e a recuperação do status do empréstimo.
                linha[strcspn(linha,"\r\n")] = '\0';
                if (strcmp(linha, "Ainda está ativo") == 0){
                  emprestimos[contadorE].emprestimoAtivo = true;
                }else{
                emprestimos[contadorE].emprestimoAtivo = false;
                }
            fgets(linha, sizeof(linha), arquivoE);
            contadorE++;
            }  
        } while (validador);

        // Recupera o prefixo e o identificador a partir do último
        // registro carregado, garantindo a continuidade dos códigos.
        if (contadorE > 0)
        {
            int resto = emprestimos[contadorE-1].codigoEmprestimo % 10;
            prefixoE = emprestimos[contadorE-1].codigoEmprestimo - resto;
            identificadorE = resto + 1;
        }
        
    }

    fclose(arquivoE);
}

    // Mantém o menu principal em execução até que
    // o usuário selecione a opção de encerramento.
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

        // Direciona o fluxo do programa conforme a funcionalidade selecionada.
        switch(opc){
            case 1:
                menuUsuario(&contadorU,&prefixoU,&identificadorU,&usuarios);
                break;
            case 2:
                menuLivro(&contadorL,&prefixoL,&identificadorL,&livros);
                break;
            case 3:
                // Permite o gerenciamento de empréstimos somente quando
                // existe pelo menos um usuário e um livro cadastrados.
                if(contadorU > 0 && contadorL > 0){
                    menuEmprestimo(&contadorE,&prefixoE,&identificadorE,&emprestimos,usuarios,contadorU,livros,contadorL);
                }else{
                    printf("Antes de entrar nos registros de empréstimo registre pelo menos um usuário e um livro para prosseguir.\n");
                    system("pause");
                }
                system("cls");
                break;
            case 4:
            // Disponibiliza a consulta dos registros armazenados em arquivos
            // de texto, utilizando o editor de texto do Windows.
            int opcao;
                do
                {
                    printf(
                        "1. Abrir o aruivo de usuários"
                        "\n2. Abrir o arquivo de livros"
                        "\n3. Abrir o arquivo de empréstimos"
                        "\nDigite a sua opção:\n"
                    );
                    opcao = escolherOpcao(3);
                    system("cls");
                } while (opcao == 0);
               
                 switch(opcao){
                    case 1:
                        if (contadorU > 0)
                        {
                            system("start notepad.exe usuarios.txt");
                        }else{
                            printf("Nenhum usuário registrado no sistema ainda.\n");
                            system("pause");
                        }
                        system("cls");
                        break;
                    case 2:
                        if (contadorL > 0)
                        {
                            system("start notepad.exe livros.txt");
                        }else{
                            printf("Nenhum livro registrado no sistema ainda.\n");
                            system("pause");
                        }
                        system("cls");
                        break;
                    case 3:
                        if (contadorE > 0)
                        {
                            system("start notepad.exe emprestimos.txt");
                        }else{
                            printf("Nenhum empréstimo registrado no sistema ainda.\n");
                            system("pause");
                        }
                        system("cls");
                        break;
                    }
                    break;
            case 5:
                printf("Obrigado por utilizar o nosso sistema!\n");
                // Libera a memória alocada dinamicamente e redefine
                // os ponteiros antes do encerramento do sistema.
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