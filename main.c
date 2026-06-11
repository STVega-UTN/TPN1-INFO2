#include <stdio.h>
#include "funciones.h"

int main(void) {
    articulo_t productos[CANT_ARTICULOS];
    int cargados = 0; // Lleva la cuenta de cuántos elementos únicos se crearon
    int opcion = 0;

    // Iniciamos los productos en 0
    inicio_articulos(productos, CANT_ARTICULOS);

    printf("Bienvenido al TP1 de Info II\n");

    do {
        printf("\n=============================");
        printf("\n            MENU             ");
        printf("\n=============================");
        printf("\n1. Cargar fichas de articulos");
        printf("\n2. Mostrar listado ordenado");
        printf("\n3. Salir");
        printf("\nSeleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                cargar_fichas(productos, &cargados);
                break;
            case 2:
                if (cargados > 0) {
                    ordenar(productos, cargados);
                    printf("\n###################################");
                    printf("\n############## LISTADO ############");
                    printf("\n###################################");
                    listar(productos, cargados);
                } else {
                    printf("\nNo hay datos cargados para listar.\n");
                }
                break;
            case 3:
                break;
            default:
                printf("\nOpcion no valida.\n");
                break;
        }
    } while (opcion != 3);

    return 0;
}