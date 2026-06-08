//
// Created by tt303 on 07/06/2026.
//
#include "funciones.h"

void leerCadena(char *cadena, int n) {
    int len;
    fgets(cadena, n, stdin);
    len = strlen(cadena) - 1;
    if (cadena[len] == '\n') {
        cadena[len] = '\0';
    }
}
void limpiarBuffer() {
    while (getchar() != '\n'){}
}
int validarEnteroRango(int a, int b) {
    int n;
    int aux;
    do {
        aux = scanf("%d", &n);
        limpiarBuffer();
        if (aux != 1 || n < a || n > b) {
            printf("ERROR: Intentelo de nuevo\n");
        }
    } while (aux != 1 || n < a || n > b);
    return n;
}
void mayusculas(char *cadena) {
    for (int i = 0; cadena[i] != '\0'; ++i) {
        cadena[i] = toupper(cadena[i]);
    }
}
int ingresarLibro(libro *p, int n) {
    int idValido;
    if (n >= 10) {
        printf("ERROR: Ha excedido el numero maximo de libros permitidos (10)\n");
        return n;
    }

    printf("\n------REGISTRO DE LIBRO------\n");
    printf("Ingrese el ID del libro (5 digitos)\n");
    do {
        p[n].ID = validarEnteroRango(10000, 99999);
        idValido = 1;
        for (int i = 0; i < n; ++i) {
            if (p[n].ID == p[i].ID) {
                printf("ERROR: El ID de libro ingresado ya existe en el inventario. Ingrese uno nuevo:\n");
                idValido = 0;
                break;
            }
        }
    } while (idValido == 0);
    printf("Ingrese el titulo del libro\n");
    leerCadena(p[n].titulo, 100);
    mayusculas(p[n].titulo);

    printf("Ingrese el nombre del autor del titulo\n");
    leerCadena(p[n].autor,50);
    mayusculas(p[n].autor);

    printf("Ingrese el año de publicacion del libro\n");
    p[n].anio = validarEnteroRango(1000,2026);
    p[n].estado = 1; //Libro Disponible

    return n + 1;
}
void buscarLibro(libro *p, int n) {
    int opcionBusqueda;
    int idAux = 0;
    char tituloAux[100];
    char opc;
    int encontrado = 0;

    if (n == 0) {
        printf("No hay libros disponibles\n");
        return;
    }

    printf("\n----- BUSQUEDA DE LIBRO -----\n");
    printf("¿Como desea buscar el libro?\n");
    printf("1. Por ID\n");
    printf("2. Por Titulo\n");
    printf("Seleccione una opcion: ");
    opcionBusqueda = validarEnteroRango(1, 2);

    if (opcionBusqueda == 1) {
        printf("Ingrese el ID del libro que desea buscar (5 digitos):\n");
        idAux = validarEnteroRango(10000, 99999);
    } else {
        printf("Ingrese el titulo del libro que desea buscar:\n");
        leerCadena(tituloAux, 100);
        mayusculas(tituloAux);
    }

    for (int i = 0; i < n; ++i) {
        int coincide = 0;

        if (opcionBusqueda == 1 && p[i].ID == idAux) {
            coincide = 1;
        } else if (opcionBusqueda == 2 && strcmp(p[i].titulo, tituloAux) == 0) {
            coincide = 1;
        }

        if (coincide == 1) {
            encontrado = 1;
            printf("Se ha encontrado el libro (%s)\n", p[i].titulo);
            printf("Autor: %s \n"
                   "Año de publicacion: %d \n", p[i].autor, p[i].anio);

            if (p[i].estado == 1) {
                do {
                    printf("¿Se va a prestar este libro? Escriba (s) para si o (n) para no\n");
                    scanf(" %c", &opc);
                    limpiarBuffer();
                    opc = toupper(opc);
                    if (opc == 'S') {
                        printf("El libro ha salido del inventario\n");
                        p[i].estado = 0;
                    } else if (opc == 'N') {
                        printf("El libro se mantiene en el inventario\n");
                    } else {
                        printf("Ingrese una opcion correcta\n");
                    }
                } while (opc != 'S' && opc != 'N');
            } else {
                do {
                    printf("¿Se va a devolver este libro? Escriba (s) para si o (n) para no\n");
                    scanf(" %c", &opc);
                    limpiarBuffer();
                    opc = toupper(opc);
                    if (opc == 'S') {
                        printf("El libro ha ingresado al inventario\n");
                        p[i].estado = 1;
                    } else if (opc == 'N') {
                        printf("El libro se mantiene fuera del inventario\n");
                    } else {
                        printf("Ingrese una opcion correcta\n");
                    }
                } while (opc != 'S' && opc != 'N');
            }
            break;
        }
    }

    if (encontrado == 0) {
        printf("No se ha encontrado ningun libro con los criterios especificados\n");
    }
}
void mostrarLibros(libro *p, int n) {
    if (n == 0) {
        printf("No hay libros disponibles\n");
        return;
    }
    printf("\n--------INVENTARIO DE LIBROS--------\n"
           "ID Libro \t Titulo del libro \t\t Autor del libro \t Año de publicacion \t Estado del libro\n");
    for (int i = 0; i < n; ++i) {
        if (p[i].estado == 1) {
            printf("%d \t\t %s \t\t\t %s \t\t %d \t\t Disponible \n", p[i].ID, p[i].titulo, p[i].autor, p[i].anio);
        } else {
            printf("%d \t\t %s \t\t\t %s \t\t %d \t\t Prestado \n", p[i].ID, p[i].titulo, p[i].autor, p[i].anio);
        }
    }
}
int eliminarLibro(libro *p, int n) {
    int idAux = 0;
    int encontrado = 0;
    if (n == 0) {
        printf("No hay libros disponibles para eliminar\n");
        return n;
    }
    printf("\n-----ELIMINACION DE LIBROS-----\n");
    printf("Ingrese el ID del libro a eliminar\n");
    idAux = validarEnteroRango(10000,99999);
    for (int i = 0; i < n; ++i) {
        if (p[i].ID == idAux) {
            encontrado = 1;
            printf("Se ha encontrado el libro %s \n", p[i].titulo);
            if (p[i].estado == 0) {
                printf("No se puede eliminar este libro debido a que esta fuera de la biblioteca\n");
                return n;
            }
            if (p[i].estado == 1) {
                for (int j = i; j < n - 1; ++j) {
                    p[j] = p[j + 1];
                }
                printf("El libro ha sido eliminado exitosamente del inventario.\n");
                return n - 1;
            }
            break;
        }
    }
    if (encontrado == 0) {
        printf("No se ha encontrado un libro con ese ID\n");
    }
    return n;
}