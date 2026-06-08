#include "funciones.h"

int main(void) {
    int opc = 0;
    int cantLibros = 0;
    libro inventario[MAXLIBROS];
    do {
        printf("\n------INVENTARIO DE BIBLIOTECA------\n"
       "1. Agregar Libro\n"
       "2. Buscar Libro\n"
       "3. Mostrar todos los libros\n"
       "4. Eliminar Libro\n"
       "5. Salir del programa\n"
       ">>> ");
        opc = validarEnteroRango(1,5);
        switch (opc) {
            case 1:
                cantLibros = ingresarLibro(inventario, cantLibros);
                break;
            case 2:
                buscarLibro(inventario,cantLibros);
                break;
            case 3:
                mostrarLibros(inventario, cantLibros);
                break;
            case 4:
                cantLibros = eliminarLibro(inventario,cantLibros);
                break;
            case 5:
                printf("Gracias pro usar el programa\n");
                break;
        }
    } while (opc != 5);
}
