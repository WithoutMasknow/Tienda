#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Definimos
#define MAX_PRODUCTOS 5
#define MAX_RECURSOS 3

// Variables Globales--------------------------------------

// Principales
char Nombre_P[MAX_PRODUCTOS][50];
float Tiempo_P[MAX_PRODUCTOS];
char Nombre_R[MAX_PRODUCTOS][MAX_RECURSOS][50];
float Recursos_Kg[MAX_PRODUCTOS][MAX_RECURSOS];
int Cantidad_P = 0;
char Yes_No[50];

// Variables Globales--------------------------------------

// Funciones-----------------------------------------------
void Limpieza();

void Authentificador();

int Menu();

void Registrar_Producto();
void Edita_Producto();
void Buscar_Producto();
void Ordenar_y_Mostrar();
void Calcular_T_R();

void Seguir();
void Borrador_Letras();
void Editar_Nombre_Recurso(int Nombre_Producto, int Nombre_Recurso);
void Editar_Kg_Recurso(int Nombre_Producto, int Nombre_Recurso);
// Funciones-----------------------------------------------

int main()
{
    int Op;
    system("cls");
    Authentificador();

    do
    {
        Op = Menu();

        system("cls");
        switch (Op)
        {
        case 1:
            Registrar_Producto();
            break;
        case 2:
            Edita_Producto();
            break;
        case 3:
            Buscar_Producto();
            break;
        case 4:
            Ordenar_y_Mostrar();
            break;
        case 5:
            Calcular_T_R();
            break;
        case 6:
            printf("Muchas Gracias por usar el Sistema");
            printf("Saliendo");
            break;
        }
    } while (Op != 6);

    Limpieza();
}
// Funciones-----------------------------------------------

// Limpieza------------------------------------------------
void Limpieza()
{
    printf("\nPresione Enter para continuar...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    system("cls");
}

// Authentificación-----------------------------------------
void Authentificador()
{
    char Usuario[20] = "1";
    char V_Identidad[20];
    int Contrasena = 1;
    int V_Contrasena;

    do
    {
        printf("Ingrese su Usuario:\n");
        printf("Profe el usuario es: 1\n");
        fgets(V_Identidad, sizeof(V_Identidad), stdin);
        V_Identidad[strcspn(V_Identidad, "\n")] = 0;
        printf("\n");

        printf("Ingrese la contrasena:\n");
        printf("Profe la contrasena es: 1\n");
        scanf("%d", &V_Contrasena);
        Borrador_Letras();

        if (strcmp(Usuario, V_Identidad) != 0 || Contrasena != V_Contrasena)
        {
            printf("\nUSUARIO O CANTRASEÑA INCORRECTOS. INTENTE DE NUEVO\n");
        }

        Limpieza();

    } while (strcmp(Usuario, V_Identidad) != 0 || Contrasena != V_Contrasena);

    printf("\n¡Acceso concedido! Bienvenido al sistema.\n");

    Limpieza();
}

// Menu----------------------------------------------------
int Menu()
{
    int Op;
    do
    {
        printf("--------Menu de opciones:--------\n");
        printf("1. Registrar Producto.\n");
        printf("2. Editar Productos.\n");
        printf("3. Buscar Producto.\n");
        printf("4. Ordenar y ver.\n");
        printf("5. Calcular Tiempo Total de Fabricacion; Cantidad de Recurso Necesarios.\n");
        printf("6.-Salir:\n");
        scanf("%d", &Op);
        Borrador_Letras();

        if (Op > 6 || Op < 1)
        {
            printf("PORFAVOR ESCRIBA UN VALOR DEL 1 AL 6\n");
            printf("Vuelva a intentarlo\n");
            Limpieza();
        }
    } while (Op > 6 || Op < 1);
    Limpieza();
    return Op;
}

// Registrar Producto-------------------------------------
void Registrar_Producto()
{
    int i;

    int C3;

    do
    {
        i = Cantidad_P;
        printf("Escriba el nombre del Producto a Registrar: ");
        fgets(Nombre_P[i], sizeof(Nombre_P[i]), stdin);
        Nombre_P[i][strcspn(Nombre_P[i], "\n")] = 0;
        printf("\n");
        printf("Escriba el tiempo necesario en MINUTOS para fabricar una Unidad o Caja (Use el punto no la coma): ");
        scanf("%f", &Tiempo_P[i]);
        Borrador_Letras();
        printf(" minutos\n");

        C3 = 0;

        do
        {
            if (C3 == 3)
            {
                printf("SOLO PUEDES INGRESAR 3 RECURSO POR PRODUCTO\n");
                Limpieza();
                break;
            }
            printf("Escriba el nombre del recurso necesario para fabricar %s: ", Nombre_P[i]);
            fgets(Nombre_R[i][C3], sizeof(Nombre_R[i][C3]), stdin);
            Nombre_R[i][C3][strcspn(Nombre_R[i][C3], "\n")] = 0;

            printf("\n");
            printf("Escriba el PESO en KG para fabricar una Unidad o Caja (Use el punto no la coma): ");
            scanf("%f", &Recursos_Kg[i][C3]);
            Borrador_Letras();
            printf("kg\n");

            C3++;

            Limpieza();
            printf("Desea seguir registrando recursos para %s (yes / no): ", Nombre_P[i]);
            Seguir();

        } while (strcmp(Yes_No, "no") != 0 && strcmp(Yes_No, "NO") != 0 &&
                 strcmp(Yes_No, "No") != 0);

        Cantidad_P++;
        printf("Desea registrar otro producto (yes / no): ");
        Seguir();
        Limpieza();

    } while (strcmp(Yes_No, "no") != 0 && strcmp(Yes_No, "NO") != 0 &&
             strcmp(Yes_No, "No") != 0);
}
// Yes o No------------------------------------------------
void Seguir()
{
    do
    {
        fgets(Yes_No, sizeof(Yes_No), stdin);
        Yes_No[strcspn(Yes_No, "\n")] = 0;

        if (strcmp(Yes_No, "yes") != 0 && strcmp(Yes_No, "no") != 0 &&
            strcmp(Yes_No, "YES") != 0 && strcmp(Yes_No, "NO") != 0 &&
            strcmp(Yes_No, "Yes") != 0 && strcmp(Yes_No, "No") != 0)
        {
            printf("\nOPCION INVALIDA. ESCRIBA 'YES' O 'NO'.\n");
        }
        else
        {
            printf("\n");
            break;
        }
    } while (1);
}

// Borrador de letras------------------------------------
void Borrador_Letras()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        /* Vaciamos el búfer */
    }
}

// Editar Producto---------------------------------------
void Listas()
{
    int Listas = 1;
    int i = 0;
    for (i = 0; i < Cantidad_P; i++)
    {
        printf("%d.- %s %.2f minutos de fabricacion: %s %.2fkg, %s %.2fkg, %s %.2fkg\n", Listas, Nombre_P[i], Tiempo_P[i], Nombre_R[i][0], Recursos_Kg[i][0], Nombre_R[i][1], Recursos_Kg[i][1], Nombre_R[i][2], Recursos_Kg[i][2]);
        Listas++;
    }
}

// Editar Producto---------------------------------------
void Edita_Producto()
{
    int Posicion = 0;
    int Encontrado = 0;
    int Num = 0;
    int i = 0;
    int Op2 = 0;
    int Op3 = 0;

    do
    {
        Encontrado = 0;
        if (Cantidad_P > 0)
        {
            Listas();
            printf("Escriba el Numero del Producto a editar: ");
            scanf("%d", &Num);
            Borrador_Letras();
            printf("\n");

            for (i = 0; i < Cantidad_P; i++)
            {
                if (i == Num - 1)
                {
                    printf("Producto Encontrado\n");

                    Posicion = i;
                    Encontrado = 1;

                    Limpieza();
                }
            }
            if (Encontrado == 1)
            {

                printf("----Menu de opciones:----\n");
                printf("1. Editar Nombre.\n");
                printf("2. Editar Tiempo.\n");
                printf("3. Editar Recursos.\n");
                printf("4. Borrar.\n");
                printf("5. Mostrar.\n");
                printf("6. Salir.\n");
                scanf("%d", &Op2);
                Borrador_Letras();

                system("cls");

                switch (Op2)
                {
                case 1:
                    printf("Escriba el Nuevo Nombre de %s: ", Nombre_P[Posicion]);
                    fgets(Nombre_P[Posicion], sizeof(Nombre_P[Posicion]), stdin);
                    Nombre_P[Posicion][strcspn(Nombre_P[Posicion], "\n")] = 0;
                    printf("Se cambio correctamente el nombre a %s\n", Nombre_P[Posicion]);

                    Limpieza();

                    break;

                case 2:
                    printf("Escriba el Nuevo Tiempo de %s: ", Nombre_P[Posicion]);
                    scanf("%f", &Tiempo_P[Posicion]);
                    Borrador_Letras();
                    printf("El nuevo tiempo de %s es: %.2f minutos\n", Nombre_P[Posicion], Tiempo_P[Posicion]);

                    Limpieza();

                    break;

                case 3:
                    do
                    {
                        printf("---- Menu de Edicion de Recursos ----\n");
                        printf("1. Editar Nombre del Recurso 1.\n");
                        printf("2. Editar Nombre del Recurso 2.\n");
                        printf("3. Editar Nombre del Recurso 3.\n");
                        printf("4. Editar kg del Recurso 1.\n");
                        printf("5. Editar kg del Recurso 2.\n");
                        printf("6. Editar kg del Recurso 3.\n");
                        printf("7. Borrar Recurso.\n");
                        printf("8. Salir al menu principal de edicion.\n");
                        scanf("%d", &Op3);
                        Borrador_Letras();
                        system("cls");

                        switch (Op3)
                        {
                        case 1:
                            Editar_Nombre_Recurso(Posicion, 0); // Recurso 1
                            break;

                        case 2:
                            Editar_Nombre_Recurso(Posicion, 1); // Recurso 2
                            break;

                        case 3:
                            Editar_Nombre_Recurso(Posicion, 2); // Recurso 3
                            break;

                        case 4:
                            Editar_Kg_Recurso(Posicion, 0); // Recurso 1
                            break;

                        case 5:
                            Editar_Kg_Recurso(Posicion, 1); // Recurso 2
                            break;

                        case 6:
                            Editar_Kg_Recurso(Posicion, 2); // Recurso 3
                            break;

                        case 7:
                        {
                            {
                                int Lista = 1;
                                int j = 0;
                                int Num_Rec = 0;
                                for (j = 0; j < 3; j++)
                                {
                                    printf("%d.- Recurso: %s Peso: %.2fkg\n", Lista, Nombre_R[Posicion][j], Recursos_Kg[Posicion][j]);
                                    Lista++;
                                }
                                printf("Escriba el Numero del Recurso a borrar: ");
                                scanf("%d", &Num_Rec);

                                // ERROR: Estaba mal escrito el nombre de la función (decía Borrar_Letras en lugar de Borrador_Letras)
                                // Borrar_Letras();
                                Borrador_Letras();

                                if (Num_Rec >= 1 && Num_Rec <= 3)
                                {
                                    // ERROR: 'Nombre_R[Posicion][Num - 1] = 0;' daba error de compilación porque es un arreglo de char (cadena). Se usa strcpy para vaciarlo.
                                    // Nombre_R[Posicion][Num - 1] = 0;
                                    strcpy(Nombre_R[Posicion][Num_Rec - 1], "");
                                    Recursos_Kg[Posicion][Num_Rec - 1] = 0;

                                    // ERROR: El bucle for estaba desplazando los PRODUCTOS (i = Posicion) en lugar de desplazar los RECURSOS del mismo producto, y usaba 'Num + 1' en vez de 'j + 1'
                                    // for (i = Posicion; i < 2; i++) {
                                    //     strcpy(Nombre_R[i][Num - 1], Nombre_R[i][Num + 1]);
                                    //     Recursos_Kg[i][Num - 1] = Recursos_Kg[i][Num + 1];
                                    // }
                                    for (j = Num_Rec - 1; j < 2; j++)
                                    {
                                        strcpy(Nombre_R[Posicion][j], Nombre_R[Posicion][j + 1]);
                                        Recursos_Kg[Posicion][j] = Recursos_Kg[Posicion][j + 1];
                                    }
                                    // Limpiamos el último espacio que quedó duplicado al recorrer
                                    strcpy(Nombre_R[Posicion][2], "");
                                    Recursos_Kg[Posicion][2] = 0;

                                    printf("Recurso borrado correctamente\n");
                                    Limpieza();
                                }
                                else
                                {
                                    printf("OPCION INVALIDA. ELIJA UN NUMERO ENTRE EL 1 AL 3.\n");
                                    Limpieza();
                                }
                                break;
                            }
                        }

                        case 8:
                            printf("Saliendo de la edicion de recursos...\n");
                            Limpieza();
                            break;

                        default:
                            printf("Opcion invalida. Elija un numero entre el 1 y el 7.\n");
                            Limpieza();
                            break;
                        }
                    } while (Op3 != 8);
                    break;

                case 4:
                    for (i = Posicion; i < Cantidad_P - 1; i++)
                    {
                        strcpy(Nombre_P[i], Nombre_P[i + 1]);
                        Tiempo_P[i] = Tiempo_P[i + 1];
                        for (int r = 0; r < MAX_RECURSOS; r++)
                        {
                            strcpy(Nombre_R[i][r], Nombre_R[i + 1][r]);
                            Recursos_Kg[i][r] = Recursos_Kg[i + 1][r];
                        }
                    }
                    Cantidad_P--;
                    printf("Producto eliminado correctamente.\n");
                    Limpieza();
                    break;

                case 6:
                    break;

                default:
                    printf("Solo puede presionar un numero entre el 1 y 6.\n");
                    printf("Vuelva a intentarlo.\n");
                    Limpieza();
                    break;
                }
            }
            else
            {
                printf("No se Encontro el Producto\n");
                Limpieza();
            }
        }
        else
        {
            printf("No hay Productos registrados todavia\n");
            Limpieza();
        }

        printf("Quieres seguir editando productos: ");
        Seguir();
        if (strcmp(Yes_No, "Yes") == 0 || strcmp(Yes_No, "YES") == 0 ||
            strcmp(Yes_No, "yes") == 0)
        {
            Op2 = 1;
        }
    } while (Op2 != 6);
    printf("Saliendo de la edicion de productos...\n");
    Limpieza();

    Limpieza();
}

// Editar Nombre de cualquier recurso (0, 1 o 2)
void Editar_Nombre_Recurso(int Nombre_Producto, int Nombre_Recurso)
{
    printf("Escriba el Nuevo Nombre del Recurso %s: ", Nombre_R[Nombre_Producto][Nombre_Recurso]);
    fgets(Nombre_R[Nombre_Producto][Nombre_Recurso], sizeof(Nombre_R[Nombre_Producto][Nombre_Recurso]), stdin);
    Nombre_R[Nombre_Producto][Nombre_Recurso][strcspn(Nombre_R[Nombre_Producto][Nombre_Recurso], "\n")] = 0;
    printf("\n");
    printf("Recurso actualizado a: %s\n", Nombre_R[Nombre_Producto][Nombre_Recurso]);
    Limpieza();
}

// Función para editar los kg de cualquier recurso (0, 1 o 2)
void Editar_Kg_Recurso(int Nombre_Producto, int Nombre_Recurso)
{
    printf("Escriba los nuevos KG para el Recurso %s: ", Nombre_R[Nombre_Producto][Nombre_Recurso]);
    scanf("%f", &Recursos_Kg[Nombre_Producto][Nombre_Recurso]);
    Borrador_Letras();
    printf("\n");
    printf("Nuevo peso del Recurso %s: %.2f kg\n", Nombre_R[Nombre_Producto][Nombre_Recurso], Recursos_Kg[Nombre_Producto][Nombre_Recurso]);
    Limpieza();
}
void Buscar_Producto()
{
    int i;
    int Encontrado = 0;
    char Nombre_P_Buscar[50];
    if (Cantidad_P <= 0)
    {
        printf("NO HAY PRODUCTOS REGISTRADOS TODAVIA\n");
        Limpieza();
    }
    else
    {
        printf("Escriba el nombre del Producto a buscar: ");
        fgets(Nombre_P_Buscar, sizeof(Nombre_P_Buscar), stdin);
        Nombre_P_Buscar[strcspn(Nombre_P_Buscar, "\n")] = 0;
        printf("\n");
        for (i = 0; i < Cantidad_P; i++)
        {
            if (strcmp(Nombre_P_Buscar, Nombre_P[i]) == 0)
            {
                printf("Producto Encontrado\n");
                printf("\n");
                printf("Producto: %s\n", Nombre_P[i]);
                printf("Tiempo de Fabricacion: %.2f minutos\n", Tiempo_P[i]);
                printf("Recurso 1: %s, Peso: %.2f kg\n", Nombre_R[i][0], Recursos_Kg[i][0]);
                printf("Recurso 2: %s, Peso: %.2f kg\n", Nombre_R[i][1], Recursos_Kg[i][1]);
                printf("Recurso 3: %s, Peso: %.2f kg\n", Nombre_R[i][2], Recursos_Kg[i][2]);
                Encontrado = 1;
                Limpieza();
                break;
            }
        }if (Encontrado == 0)
        {
            printf("No se encontro ningun producto con ese nombre.\n");
            Limpieza();
        }
    }
}
void Ordenar_y_Mostrar()
{
    int i, j;
    char temp_nombre[50];
    float temp_tiempo;
    char temp_nombre_r[MAX_RECURSOS][50];
    float temp_kg_r[MAX_RECURSOS];

    if (Cantidad_P <= 0)
    {
        printf("NO HAY PRODUCTOS REGISTRADOS TODAVIA\n");
    }
    else
    {
        // Método burbuja para ordenar alfabéticamente
        for (i = 0; i < Cantidad_P - 1; i++)
        {
            for (j = i + 1; j < Cantidad_P; j++)
            {
                if (strcmp(Nombre_P[i], Nombre_P[j]) > 0)
                {

                    // 1. Intercambiar Nombre del Producto
                    strcpy(temp_nombre, Nombre_P[i]);
                    strcpy(Nombre_P[i], Nombre_P[j]);
                    strcpy(Nombre_P[j], temp_nombre);

                    // 2. Intercambiar Tiempo de Fabricación
                    temp_tiempo = Tiempo_P[i];
                    Tiempo_P[i] = Tiempo_P[j];
                    Tiempo_P[j] = temp_tiempo;

                    // 3. Intercambiar los 3 recursos y sus KG para que no se mezclen
                    for (int r = 0; r < MAX_RECURSOS; r++)
                    {
                        // Nombre del recurso
                        strcpy(temp_nombre_r[r], Nombre_R[i][r]);
                        strcpy(Nombre_R[i][r], Nombre_R[j][r]);
                        strcpy(Nombre_R[j][r], temp_nombre_r[r]);

                        // Peso en KG del recurso
                        temp_kg_r[r] = Recursos_Kg[i][r];
                        Recursos_Kg[i][r] = Recursos_Kg[j][r];
                        Recursos_Kg[j][r] = temp_kg_r[r];
                    }
                }
            }
        }
        Listas();
    }
    Limpieza();
}
void Calcular_T_R()
    {
    int Num_Prod = 0;
    int index = 0;
    int demanda = 0;
    float tiempo_disp = 0;
    float tiempo_requerido = 0;
    
    // Arreglos para almacenar los recursos disponibles ingresados por el usuario
    float stock_recursos[MAX_RECURSOS] = {0};
    float requerido_recursos[MAX_RECURSOS] = {0};
    int se_cumple_todo = 1; // Bandera para saber si alcanza todo (1 = Sí, 0 = No)

    if (Cantidad_P <= 0)
    {
        printf("NO HAY PRODUCTOS REGISTRADOS TODAVIA PARA CALCULAR.\n");
        Limpieza();
        return;
    }

    // 1. Mostrar lista y seleccionar el producto
    Listas();
    printf("\nEscriba el Numero del producto que desea fabricar: ");
    scanf("%d", &Num_Prod);
    Borrador_Letras();
    printf("\n");

    index = Num_Prod - 1;

    if (index < 0 || index >= Cantidad_P)
    {
        printf("Numero de producto invalido.\n");
        Limpieza();
        return;
    }

    // 2. Pedir la cantidad de unidades (demanda) a producir
    printf("Producto seleccionado: %s\n", Nombre_P[index]);
    printf("Escriba cuantas unidades/cajas desea producir: ");
    scanf("%d", &demanda);
    Borrador_Letras();
    printf("\n");

    if (demanda <= 0)
    {
        printf("La demanda debe ser mayor a 0.\n");
        Limpieza();
        return;
    }

    // 3. Pedir el stock disponible de tiempo y de cada recurso
    printf("--- Ingrese la disponibilidad en stock ---\n");
    printf("Tiempo total disponible en minutos: ");
    scanf("%f", &tiempo_disp);
    Borrador_Letras();

    for (int r = 0; r < MAX_RECURSOS; r++)
    {
        // Si el recurso tiene nombre registrado, pedimos su stock
        if (strlen(Nombre_R[index][r]) > 0)
        {
            printf("Stock disponible de '%s' (en kg): ", Nombre_R[index][r]);
            scanf("%f", &stock_recursos[r]);
            Borrador_Letras();
        }
    }
    printf("\n");

    // 4. Calcular requerimientos totales
    tiempo_requerido = Tiempo_P[index] * demanda;

    for (int r = 0; r < MAX_RECURSOS; r++)
    {
        requerido_recursos[r] = Recursos_Kg[index][r] * demanda;
    }

    // 5. Mostrar resultados y comparar con el stock
    system("cls");
    printf("==================================================\n");
    printf("       REPORTE DE CALCULO PARA LA PRODUCCION      \n");
    printf("==================================================\n");
    printf(" Producto a fabricar : %s\n", Nombre_P[index]);
    printf(" Unidades demandadas : %d\n\n", demanda);

    // Verificación de Tiempo
    printf("[ TIEMPO DE FABRICACION ]\n");
    printf("  - Requerido : %.2f minutos\n", tiempo_requerido);
    printf("  - Disponible: %.2f minutos\n", tiempo_disp);
    if (tiempo_requerido <= tiempo_disp)
    {
        printf("  -> ESTADO: CUMPLE (Sobra: %.2f minutos)\n\n", tiempo_disp - tiempo_requerido);
    }
    else
    {
        printf("  -> ESTADO: FALTA (Déficit: %.2f minutos)\n\n", tiempo_requerido - tiempo_disp);
        se_cumple_todo = 0;
    }

    // Verificación de Recursos
    printf("[ RECURSOS NECESARIOS ]\n");
    for (int r = 0; r < MAX_RECURSOS; r++)
    {
        if (strlen(Nombre_R[index][r]) > 0)
        {
            printf("  * Recurso: %s\n", Nombre_R[index][r]);
            printf("    - Requerido : %.2f kg\n", requerido_recursos[r]);
            printf("    - Disponible: %.2f kg\n", stock_recursos[r]);

            if (requerido_recursos[r] <= stock_recursos[r])
            {
                printf("    -> ESTADO: CUMPLE (Sobra: %.2f kg)\n", stock_recursos[r] - requerido_recursos[r]);
            }
            else
            {
                printf("    -> ESTADO: FALTA (Déficit: %.2f kg)\n", requerido_recursos[r] - stock_recursos[r]);
                se_cumple_todo = 0;
            }
            printf("\n");
        }
    }

    printf("==================================================\n");
    if (se_cumple_todo == 1)
    {
        printf(" >> RESULTADO FINAL: SI SE PUEDE cumplir con la demanda.\n");
    }
    else
    {
        printf(" >> RESULTADO FINAL: NO SE PUEDE cumplir con la demanda (faltan recursos o tiempo).\n");
    }
    printf("==================================================\n");

    Limpieza();

}
// Funciones-----------------------------------------------
