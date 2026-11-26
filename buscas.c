#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "buscas.h"

int buscaNum(int tipo,const void *listaProcurada,int contador,int valorProcurado){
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
}
