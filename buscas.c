#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include "buscas.h"
#include "menus.h"


/*
 * Realiza uma busca sequencial por identificadores numéricos,
 * utilizando uma função genérica para usuários, livros e empréstimos.
 */
int buscaNum(int tipo,const void *listaProcurada,int contador,int valorProcurado){
    // Determina o tipo de estrutura que será utilizado na busca.
    switch (tipo)
    {
    case 1:{
        const usuario *listaU = listaProcurada;
        for (int i = 0; i < contador; i++)
        {
            if(valorProcurado == listaU[i].matricula){
                return i;
            }
        }
        return -1;  
    }
    case 2:{
        const livro *listaL = listaProcurada;
        for (int i = 0; i < contador; i++)
        {
            if(valorProcurado == listaL[i].codigo){
                return i;
            }
        }
        return -1; 
    }
    case 3:{
        const emprestimo *listaE = listaProcurada;
        for (int i = 0; i < contador; i++)
        {
            if(valorProcurado == listaE[i].codigoEmprestimo){
                return i;
            }
        }
        return -1; 
    }
    }
    return -1;
}


/*
 * Realiza buscas textuais por correspondência parcial,
 * permitindo ao usuário confirmar o registro encontrado
 * ou continuar procurando entre os demais registros.
 */
int buscaChar(int tipo,const void *listaProcurada,int campo,int contador,const char *caracteresProcurado){
    int validador;
    switch (tipo)
    {
    case 1:{
        const usuario *listaU = listaProcurada;
        for (int i = 0; i < contador; i++)
        {
            if (strstr(listaU[i].nome,caracteresProcurado))
            {
                printf("==============================================\n");
                printf("Nome: %s\n", listaU[i].nome);
                printf("curso: %s\n", listaU[i].curso);
                printf("Matricula: %d\n", listaU[i].matricula);
                printf("Contato: %s\n", listaU[i].telefone);
                printf("Data de cadastro: %02d/%02d/%d\n",  listaU[i].dataCadastro.dias, listaU[i].dataCadastro.meses, listaU[i].dataCadastro.anos);
                printf("==============================================\n");
                printf(
                    "Esse é o usuário desejado?\n"
                    "1. Sim\n"
                    "2. Não\n"
                );
                scanf("%d", &validador);
                system("cls");
                if (validador == 1)
                {
                    return i;
                }
                
            }
            
        }
        return -1;
    }
    case 2:{
        const livro *listaL = listaProcurada;
        // Define o campo utilizado na pesquisa de livros:
        // título, autor ou editora.
        switch (campo)
        {
        case 1:
            for(int i = 0;i < contador;i++){
                if(strstr(listaL[i].titulo, caracteresProcurado)){
                printf("==============================================\n");
                printf("Título: %s\n", listaL[i].titulo);
                if(listaL[i].anoPublicacao > 0){
                    printf("Ano publicado: %d d.C.\n", listaL[i].anoPublicacao);
                }else{
                    printf("Ano publicado: %d a.C.\n", -listaL[i].anoPublicacao);
                }
                printf("Código: %d\n", listaL[i].codigo);
                printf("Autoria: %s\n", listaL[i].autor);
                printf("Editora: %s\n", listaL[i].editora);
                printf("Exemplares para empréstimo: %d\n", listaL[i].exemplaresDisponiveis);
                if(listaL[i].disponivel){
                    printf("Exemplares disponíveis para empréstimo.\n");
                }else{
                    printf("Exemplares indisponíveis para empréstimo.\n");
                }
                printf("==============================================\n");
                printf(
                    "Esse é o livro desejado?\n"
                    "1. Sim\n"
                    "2. Não\n"
                );
                scanf("%d", &validador);
                system("cls");
                if (validador == 1)
                {
                    return i;
                }
                }                
            }
            return -1;
        case 2:
            for(int i = 0;i < contador;i++){
                if(strstr(listaL[i].autor, caracteresProcurado)){
                printf("==============================================\n");
                printf("Título: %s\n", listaL[i].titulo);
                if(listaL[i].anoPublicacao > 0){
                    printf("Ano publicado: %d d.C.\n", listaL[i].anoPublicacao);
                }else{
                    printf("Ano publicado: %d a.C.\n", -listaL[i].anoPublicacao);
                }
                printf("Código: %d\n", listaL[i].codigo);
                printf("Autoria: %s\n", listaL[i].autor);
                printf("Editora: %s\n", listaL[i].editora);
                printf("Exemplares para empréstimo: %d\n", listaL[i].exemplaresDisponiveis);
                if(listaL[i].disponivel){
                    printf("Exemplares disponíveis para empréstimo.\n");
                }else{
                    printf("Exemplares indisponíveis para empréstimo.\n");
                }
                printf("==============================================\n");
                printf(
                    "Esse é o livro desejado?\n"
                    "1. Sim\n"
                    "2. Não\n"
                );
                scanf("%d", &validador);
                system("cls");
                if (validador == 1)
                {
                    return i;
                }
                }
            }
            return -1;
        case 3:
            for(int i = 0;i < contador;i++){
                if(strstr(listaL[i].editora, caracteresProcurado)){
                printf("==============================================\n");
                printf("Título: %s\n", listaL[i].titulo);
                if(listaL[i].anoPublicacao > 0){
                    printf("Ano publicado: %d d.C.\n", listaL[i].anoPublicacao);
                }else{
                    printf("Ano publicado: %d a.C.\n", -listaL[i].anoPublicacao);
                }
                printf("Código: %d\n", listaL[i].codigo);
                printf("Autoria: %s\n", listaL[i].autor);
                printf("Editora: %s\n", listaL[i].editora);
                printf("Exemplares para empréstimo: %d\n", listaL[i].exemplaresDisponiveis);
                if(listaL[i].disponivel){
                    printf("Exemplares disponíveis para empréstimo.\n");
                }else{
                    printf("Exemplares indisponíveis para empréstimo.\n");
                }
                printf("==============================================\n");
                printf(
                    "Esse é o Livro desejado?\n"
                    "1. Sim\n"
                    "2. Não\n"
                );
                scanf("%d", &validador);
                system("cls");
                if (validador == 1)
                {
                    return i;
                }
                }
            }
            return -1;
        }
        return -1;
    }
    }
    return -1;
}

/*
 * Gerencia a pesquisa de empréstimos por código,
 * apresentando os dados e o status do registro encontrado.
 */
void buscaEmprestimo(
    const emprestimo *emprestimos,int contadorE,
    const usuario *usuarios, int contadorU,
    const livro *livros, int contadorL){
    int opc,indiceE,indiceL,indiceU,codigoProcurado;
    do
    {
        do
        {
            printf(
                "1. Procurar código de empréstimo"
                "\n2. voltar ao menu de Empréstimos"
                "\nDigite sua escolha:\n"
            );
            opc = escolherOpcao(2);
            system("cls");
        } while (opc == 0);

        if(opc == 1){
            printf("Digite o código do empréstimo procurado:\n");
            scanf("%d", &codigoProcurado);
            indiceE = buscaNum(3,emprestimos,contadorE,codigoProcurado);
            system("cls");
            // Recupera os dados do usuário e do livro vinculados
            // ao empréstimo por meio de seus respectivos identificadores.
            if (indiceE != -1){
                 printf("==============================================\n");
                 printf("Código do Empréstimo: %d\n", emprestimos[indiceE].codigoEmprestimo);
                 indiceU = buscaNum(1,usuarios,contadorU,emprestimos[indiceE].matriculaUsuario);
                 printf("Nome do Usuário: %s\n", usuarios[indiceU].nome);
                 printf("Matricula do Usuário: %d\n", emprestimos[indiceE].matriculaUsuario);
                 indiceL = buscaNum(2,livros,contadorL,emprestimos[indiceE].codigoLivro);
                 printf("Título do Livro: %s\n", livros[indiceL].titulo);
                 printf("Código do Livro: %d\n", emprestimos[indiceE].codigoLivro);
                 printf("Data do pedido: %02d/%02d/%d\n", emprestimos[indiceE].dataEmprestimo.dias, emprestimos[indiceE].dataEmprestimo.meses, emprestimos[indiceE].dataEmprestimo.anos);
                 printf("Data de entrega: %02d/%02d/%d\n", emprestimos[indiceE].dataEntrega.dias, emprestimos[indiceE].dataEntrega.meses, emprestimos[indiceE].dataEntrega.anos);
                if(emprestimos[indiceE].emprestimoAtivo){
                    printf("Ainda está ativo\n");
                }else{
                    printf("Livro Devolvido\n");
                }
                 printf("==============================================\n");
                 system("pause");
            }else{
                printf("Não foi possível encontrar o Empréstimo que possua esse código.\n");
                system("pause");
            }
            system("cls");
        }
        
    } while (opc != 2);
    
}


/*
 * Gerencia o menu de pesquisa de livros, permitindo
 * consultas por código, título, autor ou editora.
 */
void buscaLivro(const livro *livros, int contadorL){
    int opc,indiceL,campoEscolhido,codigoProcurado;
    char caracteresProcurado[101];
    do
    {
        do
        {
            printf(
                "1. Procurar por código de livro"
                "\n2. procurar por texto"
                "\n3. Voltar ao menu de Livros"
                "\nDigite a sua escolha:\n"
            );
            opc = escolherOpcao(3); 
            system("cls");          
        } while (opc == 0);
         switch (opc)
            {
            case 1:
                printf("Insira o código do livro que você deseja procurar:\n");
                scanf("%d", &codigoProcurado);
                indiceL = buscaNum(2,livros,contadorL,codigoProcurado);
                system("cls");
                if (indiceL != -1){
                printf("==============================================\n");
                printf("Título: %s\n", livros[indiceL].titulo);
                if(livros[indiceL].anoPublicacao > 0){
                    printf("Ano publicado: %d d.C.\n", livros[indiceL].anoPublicacao);
                }else{
                    printf("Ano publicado: %d a.C.\n", -livros[indiceL].anoPublicacao);
                }
                printf("Código: %d\n", livros[indiceL].codigo);
                printf("Autoria: %s\n", livros[indiceL].autor);
                printf("Editora: %s\n", livros[indiceL].editora);
                printf("Exemplares para empréstimo: %d\n", livros[indiceL].exemplaresDisponiveis);
                if(livros[indiceL].disponivel){
                    printf("Exemplares disponíveis para empréstimo.\n");
                }else{
                    printf("Exemplares indisponíveis para empréstimo.\n");
                }
                printf("==============================================\n");
                }else{
                    printf("Não foi possível encontrar um livro que possua esse código.\n");
                }
                system("pause");
                system("cls");
                break;
            // Disponibiliza os diferentes campos de pesquisa textual
            // e encaminha o critério selecionado para a função buscaChar.
            case 2:
            do
            {
                do{
                    printf(
                        "1. Procurar livro por Título"
                        "\n2. Procurar livro por Autor(a)"
                        "\n3. Procurar livro por Editora"
                        "\n4. Voltar ao menu de Procura de Livros"
                        "\nDigite a sua escolha:\n"
                    );
                    campoEscolhido = escolherOpcao(4);
                    system("cls");
                }while(campoEscolhido == 0);
                getchar();
                if (campoEscolhido == 1)
                {
                    printf("Digite o Título do livro procurado:\n");
                    fgets(caracteresProcurado,sizeof(caracteresProcurado),stdin);
                    caracteresProcurado[strcspn(caracteresProcurado, "\n")] = '\0';
                    indiceL = buscaChar(2,livros,campoEscolhido,contadorL,caracteresProcurado);
                    if (indiceL == -1){
                        printf("Não foi possível encontrar o livro desejado nos registros.\n");
                        system("pause");
                        
                    }
                }

                if (campoEscolhido == 2)
                {
                    printf("Digite o Autor(a) do livro procurado:\n");
                    fgets(caracteresProcurado,sizeof(caracteresProcurado),stdin);
                    caracteresProcurado[strcspn(caracteresProcurado, "\n")] = '\0';
                    indiceL = buscaChar(2,livros,campoEscolhido,contadorL,caracteresProcurado);
                    if (indiceL == -1){
                        printf("Não foi possível encontrar o livro desejado nos registros.\n");
                        system("pause");
                    }                    
                }

                if (campoEscolhido == 3)
                {
                    printf("Digite a Editora do livro procurado:\n");
                    fgets(caracteresProcurado,sizeof(caracteresProcurado),stdin);
                    caracteresProcurado[strcspn(caracteresProcurado, "\n")] = '\0';
                    indiceL = buscaChar(2,livros,campoEscolhido,contadorL,caracteresProcurado);
                    if (indiceL == -1){
                        printf("Não foi possível encontrar o livro desejado nos registros.\n");
                        system("pause");
                    }                    
                }
                system("cls");
                
                
            } while (campoEscolhido != 4);
            
        }  
    } while (opc != 3);
    
}


/*
 * Gerencia o menu de pesquisa de usuários,
 * permitindo consultas por matrícula ou nome.
 */
void buscaUsuario(const usuario *usuarios, int contadorU){
    int opc,indiceU,matriculaProcurada;
    char nomeProcurado[101];
    do
    {
        do
        {
             printf(
                "1. Procurar por Matricula do Usuário"
                "\n2. procurar por nome de Usuário"
                "\n3. Voltar ao menu de Usuários"
                "\nDigite a sua escolha:\n"
            );
            opc = escolherOpcao(3); 
            system("cls");
        } while (opc == 0);
        getchar();
        switch (opc)
        {
        case 1:
        printf("Digite o número da matricula do usuário:\n");
        scanf("%d", &matriculaProcurada);
        indiceU = buscaNum(1,usuarios,contadorU,matriculaProcurada);
        system("cls");
        if (indiceU != -1)
        {
         printf("==============================================\n");
         printf("Nome: %s\n", usuarios[indiceU].nome);
         printf("curso: %s\n", usuarios[indiceU].curso);
         printf("Matricula: %d\n", usuarios[indiceU].matricula);
         printf("Contato: %s\n", usuarios[indiceU].telefone);
         printf("Data de cadastro: %02d/%02d/%d\n",  usuarios[indiceU].dataCadastro.dias, usuarios[indiceU].dataCadastro.meses, usuarios[indiceU].dataCadastro.anos);
         printf("==============================================\n");
         system("pause");            
        }else{
            printf("Não foi possível encontrar um usuário que possua essa matrícula.\n");
            system("pause");
        }  
        system("cls");
            break;
        case 2:
        printf("Digite o nome do Usuário:\n");
        fgets(nomeProcurado,sizeof(nomeProcurado),stdin);
        // Remove a quebra de linha da entrada antes da pesquisa textual.
        nomeProcurado[strcspn(nomeProcurado, "\n")] = '\0';
        indiceU = buscaChar(1,usuarios,0,contadorU,nomeProcurado);
        if(indiceU == -1){
            printf("Não foi possível encontrar o Usuário desejado nos registros.\n");
            system("pause");
        }
        system("cls");
            break;
        }
        
    } while (opc != 3);
    
}