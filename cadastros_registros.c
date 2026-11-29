#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cadastros_registros.h"
#include "buscas.h"


/*
 * Centraliza a persistência dos registros de usuários,
 * livros e empréstimos em seus respectivos arquivos de texto.
 */
void salvarRegistro(int tipo,const void *registro,int contadorE,const usuario *vetorU,int contadorU,const livro *vetorL,int contadorL){
    // Seleciona o tipo de registro e regrava o arquivo correspondente
    // com os dados atualmente armazenados em memória.
    switch (tipo)
    {
    case 1:{
       const usuario *usuarios = registro;
       FILE *arquivo = fopen("usuarios.txt","w");
       if(arquivo == NULL){
        printf("Não foi possível abrir o arquivo usuarios.txt\n");
        system("pause");
        break;
       }
       fprintf(arquivo,"=====================================================\n");
       fprintf(arquivo,"USUÁRIOS REGISTRADOS ATUALMENTE:\n");
       fprintf(arquivo,"=====================================================\n");
       for(int i = 0;i < contadorU;i++){
        fprintf(arquivo,"Nome do usuário: %s\n", usuarios[i].nome);
        fprintf(arquivo,"Curso: %s\n", usuarios[i].curso);
        fprintf(arquivo,"Matrícula: %d\n", usuarios[i].matricula);
        fprintf(arquivo,"Telefone: %s\n", usuarios[i].telefone);
        fprintf(arquivo,"Data de cadastro: %02d/%02d/%d\n", usuarios[i].dataCadastro.dias,usuarios[i].dataCadastro.meses,usuarios[i].dataCadastro.anos);
        fprintf(arquivo,"=====================================================\n");
       }
       fclose(arquivo);
        break;
    }
    case 2:{
        const livro *livros = registro;
        FILE *arquivo = fopen("livros.txt","w");
        if(arquivo == NULL){
          printf("Não foi possível abrir o arquivo livros.txt\n");
          system("pause");
          break;
        }
       fprintf(arquivo,"=====================================================\n");
       fprintf(arquivo,"LIVROS REGISTRADOS ATUALMENTE:\n");
       fprintf(arquivo,"=====================================================\n");
       for(int i = 0;i < contadorL;i++){
            fprintf(arquivo,"Título do livro: %s\n", livros[i].titulo);
            if(livros[i].anoPublicacao > 0){
             fprintf(arquivo,"Ano de publicação: %d d.C.\n", livros[i].anoPublicacao);
            }else
            {
             fprintf(arquivo,"Ano de publicação: %d a.C.\n", -livros[i].anoPublicacao);   
            }
            
            fprintf(arquivo,"Código: %d\n", livros[i].codigo);
            fprintf(arquivo,"Autoria: %s\n", livros[i].autor);
            fprintf(arquivo,"Editora: %s\n", livros[i].editora);
            if(livros[i].disponivel){
                fprintf(arquivo,"Livro disponível para empréstimo.\n");
            }else{
                fprintf(arquivo,"Livro indisponível para empréstimo\n");
            }
            fprintf(arquivo,"Exemplares disponíveis: %d\n", livros[i].exemplaresDisponiveis);
            fprintf(arquivo,"=====================================================\n");
       }
       fclose(arquivo);
       break;
    }
    case 3:{
        const emprestimo *emprestimos = registro; 
        int indiceL,indiceU;
        FILE *arquivo = fopen("emprestimos.txt","w");

        if(arquivo == NULL){
            printf("Não foi possível acessar o arquivo emprestimos.txt\n");
            system("pause");
            break;
        }
       fprintf(arquivo,"=====================================================\n");
       fprintf(arquivo,"EMPRÉSTIMOS REGISTRADOS ATUALMENTE:\n");
       fprintf(arquivo,"=====================================================\n");
       // Recupera os dados dos usuários e livros vinculados aos
       // empréstimos para complementar as informações do arquivo.
       for(int i = 0;i < contadorE;i++){
        fprintf(arquivo,"Código do Empréstimo: %d\n", emprestimos[i].codigoEmprestimo);
        indiceU = buscaNum(1,vetorU,contadorU,emprestimos[i].matriculaUsuario);
        fprintf(arquivo,"Nome do Usuário: %s\n", vetorU[indiceU].nome);
        fprintf(arquivo,"Matricula do Usuário: %d\n", emprestimos[i].matriculaUsuario);
        indiceL = buscaNum(2,vetorL,contadorL,emprestimos[i].codigoLivro);
        fprintf(arquivo,"Título do Livro: %s\n", vetorL[indiceL].titulo);
        fprintf(arquivo,"Código do Livro: %d\n", emprestimos[i].codigoLivro);
        fprintf(arquivo,"Data do pedido: %02d/%02d/%d\n", emprestimos[i].dataEmprestimo.dias, emprestimos[i].dataEmprestimo.meses, emprestimos[i].dataEmprestimo.anos);
        fprintf(arquivo,"Data de entrega: %02d/%02d/%d\n", emprestimos[i].dataEntrega.dias, emprestimos[i].dataEntrega.meses, emprestimos[i].dataEntrega.anos);
       if(emprestimos[i].emprestimoAtivo){
            fprintf(arquivo,"Ainda está ativo\n");
        }else{
            fprintf(arquivo,"Livro Devolvido\n");
        }
        fprintf(arquivo,"=====================================================\n");
       }
       fclose(arquivo);
       break;
    }
    }
}

/*
 * Solicita e valida os componentes de uma data,
 * respeitando os intervalos de anos, meses e dias definidos.
 */
void gerarData(data *dataRegistrar){
    bool validador;
    do
    {
        system("cls");
       printf("Digite o ano do registro de 2017 a 2026:\n");
       scanf("%d", &dataRegistrar->anos);
       if (dataRegistrar->anos >= 2017 && dataRegistrar->anos <= 2026)
       {
        validador = true;
       }else{
        printf("Ano registrado está menor que o mínimo ou maior que o máximo\n");
        system("pause");
        validador = false;
       }
       
    } while (!validador);
    
     do
    {
        system("cls");
       printf("Digite o mês do registro de 1 a 12:\n");
       scanf("%d", &dataRegistrar->meses);
       if (dataRegistrar->meses >= 1 && dataRegistrar->meses <= 12)
       {
        validador = true;
       }else{
        printf("Mês registrado está menor que o mínimo ou maior que o máximo\n");
        system("pause");
        validador = false;
       }
    } while (!validador);
  // Determina a quantidade máxima de dias do mês informado,
  // considerando inclusive a ocorrência de anos bissextos.  
  int limiteDias;
  if(dataRegistrar->meses == 2){
     if((dataRegistrar->anos % 4 == 0 && dataRegistrar->anos % 100 != 0)|| dataRegistrar->anos % 400 == 0){
            limiteDias = 29;
     }else{
            limiteDias = 28;
     }
       }else{
        if (dataRegistrar->meses == 4 ||dataRegistrar->meses == 6 ||dataRegistrar->meses == 9||dataRegistrar->meses == 11){
            limiteDias = 30;
        }else{
            limiteDias = 31;
        }
       }

            do
    {
        system("cls");
       printf("Digite o dia do registro de 1 a %d:\n", limiteDias);
       scanf("%d", &dataRegistrar->dias);
       if (dataRegistrar->dias >= 1 && dataRegistrar->dias <= limiteDias)
       {
        validador = true;
        system("cls");
       }else{
        printf("O dia informado está fora do intervalo permitido.\n");
        system("pause");
        validador = false;
       }
    } while (!validador);

}

/*
 * Gera identificadores sequenciais utilizando um prefixo
 * e um identificador incremental para cada tipo de registro.
 */
int gerarIdentificador(int *prefixo, int *identificador){
    // Avança o prefixo a cada dez registros e reinicia
    // o identificador incremental.
    if(*identificador == 10){
        *prefixo += 100;
        *identificador = 0;
    }

    int identificante = *prefixo + *identificador;
    (*identificador)++;

    return identificante; 
}

/*
 * Preenche os dados cadastrais de um novo usuário,
 * atribuindo uma matrícula e registrando a data de cadastro.
 */
void cadastroUsuario(usuario **usuarios, int *contadorU, int *prefixoU,int *identificadorU){
    (*usuarios)[*contadorU].matricula = gerarIdentificador(prefixoU,identificadorU);
    getchar();
    
    printf("Digite o nome do novo usuário:\n");
    fgets((*usuarios)[*contadorU].nome,sizeof((*usuarios)[*contadorU].nome),stdin);
    (*usuarios)[*contadorU].nome[strcspn((*usuarios)[*contadorU].nome, "\n")] = '\0';
    system("cls");

    printf("Digite o curso de %s:\n", (*usuarios)[*contadorU].nome);
    fgets((*usuarios)[*contadorU].curso,sizeof((*usuarios)[*contadorU].curso),stdin);
    (*usuarios)[*contadorU].curso[strcspn((*usuarios)[*contadorU].curso, "\n")] = '\0';
    system("cls");

    printf("digite o contato de %s:\n", (*usuarios)[*contadorU].nome);
    fgets((*usuarios)[*contadorU].telefone,sizeof((*usuarios)[*contadorU].telefone),stdin);
    (*usuarios)[*contadorU].telefone[strcspn((*usuarios)[*contadorU].telefone, "\n")] = '\0';
    

    gerarData(&(*usuarios)[*contadorU].dataCadastro);
    system("cls");

    (*contadorU)++;
}

/*
 * Registra as informações bibliográficas de um novo livro,
 * atribuindo um código e definindo sua disponibilidade inicial.
 */
void cadastroLivro(livro **livros, int *contadorL, int *prefixoL, int *identificadorL){
    (*livros)[*contadorL].codigo = gerarIdentificador(prefixoL,identificadorL);
    getchar();

    printf("Digite o título do Livro:\n");
    fgets((*livros)[*contadorL].titulo, sizeof((*livros)[*contadorL].titulo),stdin);
    (*livros)[*contadorL].titulo[strcspn((*livros)[*contadorL].titulo, "\n")] = '\0';
    system("cls");

    // Valida o ano de publicação, permitindo valores negativos
    // para datas anteriores a Cristo e rejeitando o ano zero
    // e anos posteriores a 2026.
    do{
    system("cls");
    printf("Digite o ano em que %s foi publicado:\n", (*livros)[*contadorL].titulo);
    scanf("%d", &(*livros)[*contadorL].anoPublicacao);
    getchar();
    
    // Define a disponibilidade inicial do livro conforme
    // a quantidade de exemplares cadastrados.
    if ((*livros)[*contadorL].anoPublicacao == 0)
    {
        printf("\nO ano 0 não é permitido na contagem histórica tradicional.\n");
        system("pause");
    }
    if ((*livros)[*contadorL].anoPublicacao > 2026)
    {
        printf("\nO ano inserido é maior que o ano atual.\n");
        system("pause");
    }
    
    
    }while ((*livros)[*contadorL].anoPublicacao == 0 || (*livros)[*contadorL].anoPublicacao > 2026);
    system("cls");
    
    printf("Digite o nome do autor de %s:\n", (*livros)[*contadorL].titulo);
    fgets((*livros)[*contadorL].autor,sizeof((*livros)[*contadorL].autor),stdin);
    (*livros)[*contadorL].autor[strcspn((*livros)[*contadorL].autor, "\n")] = '\0';
    system("cls");

    printf("Digite o nome da editora de %s:\n", (*livros)[*contadorL].titulo);
    fgets((*livros)[*contadorL].editora,sizeof((*livros)[*contadorL].editora),stdin);
    (*livros)[*contadorL].editora[strcspn((*livros)[*contadorL].editora, "\n")] = '\0';

    do
    {
        system("cls");
        printf("\nDigite o número de exemplares de %s:\n", (*livros)[*contadorL].titulo);
        scanf("%d", &(*livros)[*contadorL].exemplaresDisponiveis);
        if( (*livros)[*contadorL].exemplaresDisponiveis < 0){
            printf("Insira uma quantia que seja maior ou igual a 0.\n");
            system("pause");
        }
    } while ((*livros)[*contadorL].exemplaresDisponiveis < 0);
    system("cls");
    
    if((*livros)[*contadorL].exemplaresDisponiveis > 0){
        (*livros)[*contadorL].disponivel = true;
    }else{
        (*livros)[*contadorL].disponivel = false;
    }

    (*contadorL)++;
}

/*
 * Inicializa um novo empréstimo, atribuindo seu código,
 * data de realização, prazo de devolução e status ativo.
 */
void registroEmprestimo(emprestimo **emprestimos,int *contadorE,int *prefixoE,int *identificadorE){
    (*emprestimos)[*contadorE].codigoEmprestimo = gerarIdentificador(prefixoE,identificadorE);

    gerarData(&(*emprestimos)[*contadorE].dataEmprestimo);
    // Determina o limite de dias do mês para calcular
    // corretamente a data prevista de devolução.
    int limiteDias;

     if((*emprestimos)[*contadorE].dataEmprestimo.meses == 2){
     if(((*emprestimos)[*contadorE].dataEmprestimo.anos % 4 == 0 && (*emprestimos)[*contadorE].dataEmprestimo.anos % 100 != 0)|| (*emprestimos)[*contadorE].dataEmprestimo.anos % 400 == 0){
            limiteDias = 29;
     }else{
            limiteDias = 28;
     }
       }else{
        if ((*emprestimos)[*contadorE].dataEmprestimo.meses == 4 ||(*emprestimos)[*contadorE].dataEmprestimo.meses == 6 ||(*emprestimos)[*contadorE].dataEmprestimo.meses == 9||(*emprestimos)[*contadorE].dataEmprestimo.meses == 11){
            limiteDias = 30;
        }else{
            limiteDias = 31;
        }
       }
    
    // Estabelece o prazo de devolução de sete dias
    // a partir da data de realização do empréstimo.
    (*emprestimos)[*contadorE].dataEntrega.anos = (*emprestimos)[*contadorE].dataEmprestimo.anos;
    (*emprestimos)[*contadorE].dataEntrega.meses = (*emprestimos)[*contadorE].dataEmprestimo.meses;
    (*emprestimos)[*contadorE].dataEntrega.dias = (*emprestimos)[*contadorE].dataEmprestimo.dias + 7;

    // Ajusta a data de devolução quando o prazo ultrapassa
    // o último dia do mês, considerando também a mudança de ano.
    if((*emprestimos)[*contadorE].dataEntrega.dias > limiteDias){
        (*emprestimos)[*contadorE].dataEntrega.dias -= limiteDias;
        (*emprestimos)[*contadorE].dataEntrega.meses++;
        if((*emprestimos)[*contadorE].dataEntrega.meses > 12){
            (*emprestimos)[*contadorE].dataEntrega.meses = 1;
            (*emprestimos)[*contadorE].dataEntrega.anos++;
        }
    }
    (*emprestimos)[*contadorE].emprestimoAtivo = true;
    (*contadorE)++;

}