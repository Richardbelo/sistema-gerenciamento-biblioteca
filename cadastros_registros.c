#include <stdio.h>
#include <stdlib.h>
#include "cadastros_registros.h"

int gerarIdentificador(int *prefixo, int *identificador){
    if(*identificador == 10){
        *prefixo += 100;
        *identificador = 0;
    }

    int identificante = *prefixo + *identificador;
    (*identificador)++;

    return identificante; 
}

void cadastro_usuario(usuario usuarios[], int contadorU, int *prefixoU,int *identificadorU){
    usuarios[contadorU].matricula = gerarIdentificador(prefixoU,identificadorU);
}