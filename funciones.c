#include "funciones.h"

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void leerCadena(char *buffer, int longitud) {
    fgets(buffer, longitud, stdin);
    buffer[strcspn(buffer, "\n")] = 0; 
}


int buscarIndicePorID(Libro biblioteca[], int cantidad, int id) {
    for (int i = 0; i < cantidad; i++) {
        if (biblioteca[i].id == id) {
            return i; 
        }
    }
    return -1; 
}

void mostrarMenu() {
    printf("\n--- GESTION DE BIBLIOTECA ---\n");
    printf("1. Registrar libro\n");
    printf("2. Mostrar lista de libros\n");
    printf("3. Buscar libro (ID o Titulo)\n");
    printf("4. Actualizar estado (Prestado/Disponible)\n");
    printf("5. Eliminar libro\n");
    printf("6. Salir\n");
    printf("Seleccione una opcion: ");
}

void registrarLibro(Libro biblioteca[], int *cantidad) {
    if (*cantidad >= MAX_LIBROS) {
        printf("\n[ERROR] La biblioteca está llena. No se pueden agregar mas libros.\n");
        return;
    }

    Libro nuevoLibro;
    int idTemp;

    printf("\n--- REGISTRAR NUEVO LIBRO ---\n");
    

    while (1) {
        printf("Ingrese ID unico del libro: ");
        if (scanf("%d", &idTemp) != 1) {
            printf("[ERROR] Ingrese un numero valido.\n");
            limpiarBuffer();
            continue;
        }
        
        if (buscarIndicePorID(biblioteca, *cantidad, idTemp) != -1) {
            printf("[ERROR] El ID %d ya existe. Intente con otro.\n", idTemp);
        } else {
            nuevoLibro.id = idTemp;
            break;
        }
    }
    limpiarBuffer();

    printf("Ingrese Titulo: ");
    leerCadena(nuevoLibro.titulo, LONG_TITULO);

    printf("Ingrese Autor: ");
    leerCadena(nuevoLibro.autor, LONG_AUTOR);

    printf("Ingrese Ano de publicacion: ");
    scanf("%d", &nuevoLibro.anio);
    limpiarBuffer();

   
    strcpy(nuevoLibro.estado, "Disponible");

    
    biblioteca[*cantidad] = nuevoLibro;
    (*cantidad)++;
    printf("\n[ÉXITO] Libro registrado correctamente.\n");
}

void mostrarLibros(Libro biblioteca[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    printf("\n%-5s %-30s %-20s %-6s %-12s\n", "ID", "TITULO", "AUTOR", "ANO", "ESTADO");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%-5d %-30s %-20s %-6d %-12s\n", 
            biblioteca[i].id, 
            biblioteca[i].titulo, 
            biblioteca[i].autor, 
            biblioteca[i].anio, 
            biblioteca[i].estado);
    }
}

void buscarLibro(Libro biblioteca[], int cantidad) {
    int opcion, idBusqueda;
    char tituloBusqueda[LONG_TITULO];
    int encontrado = 0;

    printf("\n--- BUSCAR LIBRO ---\n");
    printf("1. Por ID\n");
    printf("2. Por Titulo\n");
    printf("Opcion: ");
    scanf("%d", &opcion);
    limpiarBuffer();

    if (opcion == 1) {
        printf("Ingrese ID: ");
        scanf("%d", &idBusqueda);
        int idx = buscarIndicePorID(biblioteca, cantidad, idBusqueda);
        if (idx != -1) {
            printf("\nLibro Encontrado:\n");
            printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Estado: %s\n",
                   biblioteca[idx].id, biblioteca[idx].titulo, biblioteca[idx].autor, 
                   biblioteca[idx].anio, biblioteca[idx].estado);
        } else {
            printf("Libro con ID %d no encontrado.\n", idBusqueda);
        }
    } else if (opcion == 2) {
        printf("Ingrese Titulo (o parte del titulo): ");
        leerCadena(tituloBusqueda, LONG_TITULO);
        
        printf("\nResultados de busqueda:\n");
        for (int i = 0; i < cantidad; i++) {
            if (strstr(biblioteca[i].titulo, tituloBusqueda) != NULL) {
                printf("- %s (ID: %d) [%s]\n", biblioteca[i].titulo, biblioteca[i].id, biblioteca[i].estado);
                encontrado = 1;
            }
        }
        if (!encontrado) printf("No se encontraron coincidencias.\n");
    } else {
        printf("Opcion invalida.\n");
    }
}

void actualizarEstado(Libro biblioteca[], int cantidad) {
    int id, idx;
    printf("\n--- ACTUALIZAR ESTADO ---\n");
    printf("Ingrese el ID del libro a actualizar: ");
    scanf("%d", &id);

    idx = buscarIndicePorID(biblioteca, cantidad, id);

    if (idx != -1) {
        printf("Estado actual: %s\n", biblioteca[idx].estado);
        if (strcmp(biblioteca[idx].estado, "Disponible") == 0) {
            strcpy(biblioteca[idx].estado, "Prestado");
        } else {
            strcpy(biblioteca[idx].estado, "Disponible");
        }
        printf("[EXITO] Nuevo estado: %s\n", biblioteca[idx].estado);
    } else {
        printf("[ERROR] Libro no encontrado.\n");
    }
}

void eliminarLibro(Libro biblioteca[], int *cantidad) {
    int id, idx;
    printf("\n--- ELIMINAR LIBRO ---\n");
    printf("Ingrese el ID del libro a eliminar: ");
    scanf("%d", &id);

    idx = buscarIndicePorID(biblioteca, *cantidad, id);

    if (idx != -1) {
        for (int i = idx; i < *cantidad - 1; i++) {
            biblioteca[i] = biblioteca[i + 1];
        }
        (*cantidad)--; 
        printf("[EXITO] Libro con ID %d eliminado.\n", id);
    } else {
        printf("[ERROR] Libro no encontrado.\n");
    }
}