#include "funciones.h"

int main() {
    Libro biblioteca[MAX_LIBROS];
    int cantidadLibros = 0; 
    int opcion;

    do {
        mostrarMenu();
        if (scanf("%d", &opcion) != 1) {
            printf("\n[ERROR] Entrada invalida. Por favor ingrese un numero.\n");
            limpiarBuffer();
            opcion = 0; 
            continue;
        }
        limpiarBuffer(); 

        switch (opcion) {
            case 1:
                registrarLibro(biblioteca, &cantidadLibros);
                break;
            case 2:
                mostrarLibros(biblioteca, cantidadLibros);
                break;
            case 3:
                buscarLibro(biblioteca, cantidadLibros);
                break;
            case 4:
                actualizarEstado(biblioteca, cantidadLibros);
                break;
            case 5:
                eliminarLibro(biblioteca, &cantidadLibros);
                break;
            case 6:
                printf("\nSaliendo del sistema...\n");
                break;
            default:
                printf("\n[ERROR] Opcion no valida. Intente de nuevo.\n");
        }
    } while (opcion != 6);

    return 0;
}
