#ifndef CADASTROS_REGISTROS_H
#define CADASTROS_REGISTROS_H
#include "estruturas.h"

int gerarIdentificador(int *prefixo, int *identificador);

void cadastro_usuario(usuario usuarios[], int contadorU, int *prefixoU,int *identificadorU);



#endif