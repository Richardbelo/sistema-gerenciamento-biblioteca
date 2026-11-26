#include "menus.h"
#include "cadastros_registros.h"
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

int escolherOpcao(int limite){
    int opc;
    scanf("%d",&opc);
    if(opc >= 1 && opc <= limite){
        return opc;
    }else{
        printf("Escolha errada!\n");
        system("pause");
        return 0;
    }
}

void menuUsuario(int *contadorU,int *prefixoU,int *identificadorU,usuario **usuarios){
        int opc;
        do
        {
            opc = 0;
            while (opc == 0)
            {
                printf(
                    "\n1. Cadastrar Usuário"
                    "\n2. Procurar Usuário"
                    "\n3. Voltar ao menu principal"
                    "\nDigite a sua escolha:\n"
                );
                opc = escolherOpcao(3);
            }
            switch (opc)
            {
            case 1:
                realloc(*usuarios,(*contadorU + 1) * sizeof(usuario));
                cadastroUsuario(&usuarios,&contadorU,&prefixoU,&identificadorU);
                break;
            
            case 2:
                break;
            }
            
        } while (opc != 3);
        
}
