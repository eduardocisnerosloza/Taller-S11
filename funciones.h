#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#define MAX_LIBROS 10
#define LONG_TITULO 100
#define LONG_AUTOR 50
#define LONG_ESTADO 15


typedef struct {
    int id;
    char titulo[LONG_TITULO];
    char autor[LONG_AUTOR];
    int anio;
    char estado[LONG_ESTADO]; 
} Libro;


void mostrarMenu();
void limpiarBuffer();
void leerCadena(char *buffer, int longitud);
int buscarIndicePorID(Libro biblioteca[], int cantidad, int id);


void registrarLibro(Libro biblioteca[], int *cantidad);
void mostrarLibros(Libro biblioteca[], int cantidad);
void buscarLibro(Libro biblioteca[], int cantidad);
void actualizarEstado(Libro biblioteca[], int cantidad);
void eliminarLibro(Libro biblioteca[], int *cantidad);

#endif