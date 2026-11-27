/*
 * Sistema de Optimización y Control de Producción de Componentes Electrónicos
 * ISWZ1102 - Programación 1
 *
 * Alternativa seleccionada: arreglos paralelos + programación modular,
 * con paso de arreglos a las funciones mediante punteros.
 * Restricciones: sin struct, sin archivos, búsqueda propia (sin strcmp/qsort).
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROD 5      /* Cantidad máxima de productos */
#define LONG_NOMBRE 30  /* Largo máximo del nombre      */

/* ---------- Utilidades de texto (lógica propia) ---------- */
void Limpieza()
{
    printf("\nPresione Enter para continuar...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    system("cls");
}

/* Convierte una letra a minúscula */
char minuscula(char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

/* Compara dos textos sin distinguir mayúsculas. Devuelve 1 si son iguales */
int sonIguales(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (minuscula(*a) != minuscula(*b)) return 0;
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

/* Copia el texto origen en destino */
void copiarTexto(char *destino, const char *origen) {
    while (*origen != '\0') {
        *destino = *origen;
        destino++;
        origen++;
    }
    *destino = '\0';
}

/* ---------- Lectura segura de datos ---------- */

/* Lee una línea de texto (no vacía) */
void leerTexto(const char *mensaje, char *destino, int largo) {
    int i, ok;
    do {
        printf("%s", mensaje);
        ok = 0;
        if (fgets(destino, largo, stdin) != NULL) {
            for (i = 0; destino[i] != '\0'; i++) {
                if (destino[i] == '\n') {
                    destino[i] = '\0';
                    break;
                }
            }
            if (destino[0] != '\0') ok = 1;
        }
        if (!ok) printf("  Error: el texto no puede estar vacio.\n");
    } while (!ok);
}

/* Lee un número entero >= minimo */
int leerEntero(const char *mensaje, int minimo) {
    char linea[50];
    int valor, ok;
    do {
        printf("%s", mensaje);
        ok = 0;
        if (fgets(linea, sizeof(linea), stdin) != NULL &&
            sscanf(linea, "%d", &valor) == 1 && valor >= minimo) {
            ok = 1;
        } else {
            printf("  Error: ingrese un entero mayor o igual a %d.\n", minimo);
        }
    } while (!ok);
    return valor;
}

/* Lee un número real > 0 */
float leerReal(const char *mensaje) {
    char linea[50];
    float valor;
    int ok;
    do {
        printf("%s", mensaje);
        ok = 0;
        if (fgets(linea, sizeof(linea), stdin) != NULL &&
            sscanf(linea, "%f", &valor) == 1 && valor > 0) {
            ok = 1;
        } else {
            printf("  Error: ingrese un numero mayor que 0.\n");
        }
    } while (!ok);
    return valor;
}

/* ---------- Búsqueda secuencial propia ---------- */

/* Devuelve la posición del producto o -1 si no existe */
int buscarProducto(char (*nombres)[LONG_NOMBRE], int total, const char *buscado) {
    int i;
    Limpieza();
    for (i = 0; i < total; i++) {
        if (sonIguales(*(nombres + i), buscado)) return i;
    }
    return -1;
}

/* ---------- Operaciones del sistema ---------- */

void ingresarProducto(char (*nombres)[LONG_NOMBRE], int *cantidades,
                      float *tiempos, float *recursos, int *total) {
    char nombre[LONG_NOMBRE];
    Limpieza();
    if (*total >= MAX_PROD) {
        printf("\n  Ya se registraron los %d productos. Elimine uno para agregar otro.\n", MAX_PROD);
        return;
    }
    leerTexto("\nNombre del producto: ", nombre, LONG_NOMBRE);
    if (buscarProducto(nombres, *total, nombre) != -1) {
        printf("  Error: ese producto ya existe.\n");
        return;
    }
    copiarTexto(*(nombres + *total), nombre);
    *(cantidades + *total) = leerEntero("Cantidad demandada (unidades): ", 1);
    *(tiempos + *total)    = leerReal("Tiempo de fabricacion por unidad (horas): ");
    *(recursos + *total)   = leerReal("Recursos por unidad: ");
    (*total)++;
    printf("  Producto registrado correctamente.\n");
}

void mostrarProductos(char (*nombres)[LONG_NOMBRE], int *cantidades,
                      float *tiempos, float *recursos, int total) {
    int i;
    Limpieza();
    if (total == 0) {
        printf("\n  No hay productos registrados.\n");
        return;
    }
    printf("\n%-4s %-20s %-10s %-14s %-12s\n", "N", "Producto", "Demanda", "Horas/unidad", "Recurso/u.");
    printf("---------------------------------------------------------------\n");
    for (i = 0; i < total; i++) {
        printf("%-4d %-20s %-10d %-14.2f %-12.2f\n", i + 1, *(nombres + i),
               *(cantidades + i), *(tiempos + i), *(recursos + i));
    }
}

void editarProducto(char (*nombres)[LONG_NOMBRE], int *cantidades,
                    float *tiempos, float *recursos, int total) {
    char buscado[LONG_NOMBRE], nuevo[LONG_NOMBRE];
    int pos, opcion;
    Limpieza();
    if (total == 0) {
        printf("\n  No hay productos para editar.\n");
        return;
    }
    leerTexto("\nNombre del producto a editar: ", buscado, LONG_NOMBRE);
    pos = buscarProducto(nombres, total, buscado);
    if (pos == -1) {
        printf("  Producto no encontrado.\n");
        return;
    }
    printf("  Que desea editar de '%s'?\n", *(nombres + pos));
    printf("  1. Nombre\n  2. Cantidad demandada\n  3. Tiempo por unidad\n  4. Recursos por unidad\n");
    opcion = leerEntero("  Opcion: ", 1);
    switch (opcion) {
        case 1:
            leerTexto("  Nuevo nombre: ", nuevo, LONG_NOMBRE);
            if (buscarProducto(nombres, total, nuevo) != -1 &&
                buscarProducto(nombres, total, nuevo) != pos) {
                printf("  Error: ya existe un producto con ese nombre.\n");
                return;
            }
            copiarTexto(*(nombres + pos), nuevo);
            break;
        case 2: *(cantidades + pos) = leerEntero("  Nueva cantidad: ", 1); break;
        case 3: *(tiempos + pos) = leerReal("  Nuevo tiempo por unidad: "); break;
        case 4: *(recursos + pos) = leerReal("  Nuevos recursos por unidad: "); break;
        default:
            printf("  Opcion invalida.\n");
            return;
    }
    printf("  Producto actualizado.\n");
}

void eliminarProducto(char (*nombres)[LONG_NOMBRE], int *cantidades,
                      float *tiempos, float *recursos, int *total) {
    char buscado[LONG_NOMBRE];
    int pos, i;
    Limpieza();
    if (*total == 0) {
        printf("\n  No hay productos para eliminar.\n");
        return;
    }
    leerTexto("\nNombre del producto a eliminar: ", buscado, LONG_NOMBRE);
    pos = buscarProducto(nombres, *total, buscado);
    if (pos == -1) {
        printf("  Producto no encontrado.\n");
        return;
    }
    /* Se desplazan los elementos una posición a la izquierda */
    for (i = pos; i < *total - 1; i++) {
        copiarTexto(*(nombres + i), *(nombres + i + 1));
        *(cantidades + i) = *(cantidades + i + 1);
        *(tiempos + i)    = *(tiempos + i + 1);
        *(recursos + i)   = *(recursos + i + 1);
    }
    (*total)--;
    printf("  Producto eliminado.\n");
}

void definirDisponibilidad(float *tiempoDisp, float *recursosDisp) {
    Limpieza();
    printf("\n--- Disponibilidad de la fabrica ---\n");
    *tiempoDisp   = leerReal("Tiempo de produccion disponible (horas): ");
    *recursosDisp = leerReal("Recursos totales disponibles: ");
    printf("  Disponibilidad registrada.\n");
}

void calcularProduccion(int *cantidades, float *tiempos, float *recursos,
                        int total, float tiempoDisp, float recursosDisp) {
    int i;
    float tiempoTotal = 0, recursosTotal = 0;
    Limpieza();

    if (total == 0) {
        printf("\n  Primero registre productos.\n");
        return;
    }
    if (tiempoDisp <= 0 || recursosDisp <= 0) {
        printf("\n  Primero defina la disponibilidad (opcion 5).\n");
        return;
    }
    for (i = 0; i < total; i++) {
        tiempoTotal   += *(cantidades + i) * *(tiempos + i);
        recursosTotal += *(cantidades + i) * *(recursos + i);
    }
    printf("\n========== RESULTADOS ==========\n");
    printf("Tiempo total requerido : %.2f h  (disponible: %.2f h)\n", tiempoTotal, tiempoDisp);
    printf("Recursos requeridos    : %.2f    (disponibles: %.2f)\n", recursosTotal, recursosDisp);

    if (tiempoTotal <= tiempoDisp && recursosTotal <= recursosDisp) {
        printf("\n>> SI se puede cumplir la demanda.\n");
        printf("   Sobrante de tiempo  : %.2f h\n", tiempoDisp - tiempoTotal);
        printf("   Sobrante de recursos: %.2f\n", recursosDisp - recursosTotal);
    } else {
        printf("\n>> NO se puede cumplir la demanda.\n");
        if (tiempoTotal > tiempoDisp)
            printf("   Falta de tiempo  : %.2f h\n", tiempoTotal - tiempoDisp);
        if (recursosTotal > recursosDisp)
            printf("   Falta de recursos: %.2f\n", recursosTotal - recursosDisp);
    }
}

/* ---------- Programa principal ---------- */

int main(void) {
    char nombres[MAX_PROD][LONG_NOMBRE];
    int cantidades[MAX_PROD];
    float tiempos[MAX_PROD];
    float recursos[MAX_PROD];
    int total = 0, opcion;
    float tiempoDisp = 0, recursosDisp = 0;

    do {
        Limpieza();
        printf("\n===== PRODUCCION DE COMPONENTES ELECTRONICOS =====\n");
        printf("1. Ingresar producto\n");
        printf("2. Mostrar productos\n");
        printf("3. Editar producto\n");
        printf("4. Eliminar producto\n");
        printf("5. Definir tiempo y recursos disponibles\n");
        printf("6. Calcular y verificar si se cumple la demanda\n");
        printf("0. Salir\n");
        opcion = leerEntero("Seleccione una opcion: ", 0);

        switch (opcion) {
            case 1: ingresarProducto(nombres, cantidades, tiempos, recursos, &total); break;
            case 2: mostrarProductos(nombres, cantidades, tiempos, recursos, total); break;
            case 3: editarProducto(nombres, cantidades, tiempos, recursos, total); break;
            case 4: eliminarProducto(nombres, cantidades, tiempos, recursos, &total); break;
            case 5: definirDisponibilidad(&tiempoDisp, &recursosDisp); break;
            case 6: calcularProduccion(cantidades, tiempos, recursos, total, tiempoDisp, recursosDisp); break;
            case 0: printf("\nSaliendo del sistema...\n"); break;
            default: printf("  Opcion invalida.\n");
        }
    } while (opcion != 0);

    return 0;
}
