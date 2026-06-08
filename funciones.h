//
// Created by tt303 on 07/06/2026.
//

#ifndef EJERCICIOS9_FUNCIONES_H
#define EJERCICIOS9_FUNCIONES_H

#endif //EJERCICIOS9_FUNCIONES_H

typedef  struct {
    int ID;
    char titulo[100];
    char autor[50];
    int anio;
    int estado;
}libro;
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#define MAXLIBROS 10

void limpiarBuffer();
void leerCadena(char *cadena, int n);
int validarEnteroRango(int a, int b);
void mayusculas(char *cadena);
int ingresarLibro(libro *p, int n);
void mostrarLibros(libro *p, int n);
void buscarLibro(libro *p, int n);
int eliminarLibro(libro *p, int n);