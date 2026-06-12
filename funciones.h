#ifndef FUNCIONES_H
#define FUNCIONES_H

#define CANT_ARTICULOS 60
#define CANT_SUCURSALES 3

// Estructura para cada artículo.
typedef struct {
    char descripcion[90];
    int cantidad[CANT_SUCURSALES]; // Índice 0 = Sucursal 1, Índice 1 = Sucursal 2, etc.
    int total;
} articulo_t;

// Prototipos (utilizando punteros)
void inicio_articulos(articulo_t *productos, int tam);
int buscar_o_agregar_descrp(articulo_t *productos, int *cant_actual, const char *descripcion);
void cargar_fichas(articulo_t *productos, int *cant_actual);
void ordenar(articulo_t *productos, int cant_actual);
void listar(const articulo_t *productos, int cant_actual);

#endif // FUNCIONES_H