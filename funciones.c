#include <stdio.h>
#include <string.h>
#include "funciones.h"

// Inicializa en 0
void inicio_articulos(articulo_t *productos, int t) {
    int i, j;
    for (i = 0; i < t; i++) {
        (*(productos + i)).descripcion[0] = 0;
        (*(productos + i)).total = 0;
        for (j = 0; j < CANT_SUCURSALES; j++) {
            (*(productos + i)).cantidad[j] = 0;
        }
    }
}


// Busca si la descripción ya existe. Si la encuentra, devuelve su posición.
// Si no existe, la agrega al final usando la cantidad actual como índice.
int buscar_o_agregar_descrp(articulo_t *productos, int *cant_actual, const char *descripcion) {
    int i;
    
    // Recorremos los artículos que ya fueron cargados hasta ahora
    for (i = 0; i < *cant_actual; i++) {
        if (strcmp((*(productos + i)).descripcion, descripcion) == 0) {
            // Si coincide, encontramos el artículo. Devolvemos su posición.
            return i; // Esta función se me dificultó bastante, siempre tenía algun error así que me ayudé con Gemini.
        }
    }

    // Si el bucle terminó y no lo encontró, significa que es un artículo nuevo.
    // Lo guardamos en el casillero disponible (que coincide con el valor de *cant_actual)
    int nueva_posicion = *cant_actual;
    strcpy((*(productos + nueva_posicion)).descripcion, descripcion);
    
    *cant_actual = *cant_actual + 1;  // Incrementamos el contador de artículos únicos cargados
    
    return nueva_posicion;
}

// Controla el bucle de carga de datos solicitando sucursal y cantidad
void cargar_fichas(articulo_t *productos, int *cant_actual) {
    int opc = 0;
    char desc_aux[90];
    int nro_sucursal, cant_ingresada, id;
    int j;

    do {
        printf("\nIngrese la descripcion del articulo: ");
        scanf("%s", desc_aux);

        // Obtenemos el id donde se debe operar (sea nuevo o existente)
        id = buscar_o_agregar_descrp(productos, cant_actual, desc_aux);

        printf("Para que sucursal va a realizar la carga? (1, 2 o 3): ");
        scanf("%d", &nro_sucursal);

        if (nro_sucursal >= 1 && nro_sucursal <= 3) {
            printf("Ingrese la cantidad del articulo para la sucursal %d: ", nro_sucursal);
            scanf("%d", &cant_ingresada);

            // Se resta 1 porque el usuario ingresa 1, 2 o 3, pero los índices del array van de 0 a 2
            (*(productos + id)).cantidad[nro_sucursal - 1] += cant_ingresada;
            
            // Calcula el total acumulado para este artículo
            (*(productos + id)).total = 0;
            for (j = 0; j < CANT_SUCURSALES; j++) {
                (*(productos + id)).total += (*(productos + id)).cantidad[j];
            }
            
            printf("Registrado con exito.\n");
        } else {
            printf("\nNumero de sucursal incorrecto. No se registro la cantidad.\n");
        }

        printf("\nDesea ingresar otra ficha? (1-Si, 2-No): ");
        scanf("%d", &opc);
        
    } while (opc == 1);
}

// Ordenamiento burbuja por total de mayor a menor
void ordenar(articulo_t *productos, int cant_actual) {
    int i, j;
    articulo_t aux; 

    for (i = 1; i < cant_actual; i++) {
        for (j = 0; j < cant_actual - 1; j++) {
            if ((*(productos + j)).total < (*(productos + j + 1)).total) {
                aux = *(productos + j);
                *(productos + j) = *(productos + j + 1);
                *(productos + j + 1) = aux;
            }
        }
    }
}

// Imprime en pantalla la tabla
void listar(const articulo_t *productos, int cant_actual) {
    int i;
    
    printf("\nArticulo             \tSucursal 1\tSucursal 2\tSucursal 3\tTotal\n");
    printf("--------------------------------------------------------------------------------\n");
    
    for (i = 0; i < cant_actual; i++) {
        printf("%-20s \t%d        \t%d        \t%d        \t%d\n", 
               (*(productos + i)).descripcion, 
               (*(productos + i)).cantidad[0], 
               (*(productos + i)).cantidad[1], 
               (*(productos + i)).cantidad[2], 
               (*(productos + i)).total);
    }
    printf("\n");
}