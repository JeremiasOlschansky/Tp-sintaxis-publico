#include <stdio.h>
#include "scanner.h"

int main(void) {
    TOKEN t;
    while ((t = Scanner()) != TOKEN_FDT) {
        printf("%s <- %s \n", Buffer(), tipoDeToken(t)); // agregamos el tipo de token para mostrarlo por aca
    }
    printf("\n\n");
}
