#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definimos una estructura para manejar mejor los datos
typedef struct {
    char nombre[50];
    int cantidad;
    float precio;
    float subtotal;
} Producto;

// Prototipos de funciones
float calcularTotalRecursivo(Producto productos[], int n);
void guardarEnArchivo(Producto productos[], int n, float total);

int main() {
    int n;
    printf("--- Sistema de Ventas de la Tienda ---\n");
    printf("¿Cuantos productos desea registrar? ");
    scanf("%d", &n);

    // Limpiar el buffer para evitar problemas con el scanf y fgets
    getchar(); 

    Producto lista[n];

    // Ciclo para capturar los datos
    for (int i = 0; i < n; i++) {
        printf("\nProducto %d:\n", i + 1);
        printf("Nombre: ");
        fgets(lista[i].nombre, 50, stdin);
        lista[i].nombre[strcspn(lista[i].nombre, "\n")] = 0; // Quitar el salto de linea

        printf("Cantidad: ");
        scanf("%d", &lista[i].cantidad);
        printf("Precio unitario: ");
        scanf("%f", &lista[i].precio);
        getchar(); // Limpiar buffer

        // Calculamos el subtotal de una vez
        lista[i].subtotal = lista[i].cantidad * lista[i].precio;
    }

    // Calculamos el total usando la funcion recursiva
    float totalVenta = calcularTotalRecursivo(lista, n);

    // Mostramos el listado en terminal
    printf("\n--- RESUMEN DE VENTA ---\n");
    printf("%-20s %-10s %-10s %-10s\n", "Producto", "Cant.", "Precio", "Subtotal");
    for (int i = 0; i < n; i++) {
        printf("%-20s %-10d %-10.2f %-10.2f\n", lista[i].nombre, lista[i].cantidad, lista[i].precio, lista[i].subtotal);
    }
    printf("----------------------------------------\n");
    printf("TOTAL A PAGAR: %.2f\n", totalVenta);

    // Guardar los datos en el txt
    guardarEnArchivo(lista, n, totalVenta);

    return 0;
}

// Implementacion de la funcion recursiva
// Va sumando el subtotal del elemento actual mas el resultado de la funcion para el resto
float calcularTotalRecursivo(Producto productos[], int n) {
    if (n <= 0) {
        return 0;
    }
    return productos[n - 1].subtotal + calcularTotalRecursivo(productos, n - 1);
}

void guardarEnArchivo(Producto productos[], int n, float total) {
    FILE *archivo = fopen("ventas.txt", "w");
    
    if (archivo == NULL) {
        printf("Error al crear el archivo.\n");
        return;
    }

    fprintf(archivo, "REPORTE DE VENTAS\n");
    fprintf(archivo, "=================\n");
    for (int i = 0; i < n; i++) {
        fprintf(archivo, "Producto: %s | Cantidad: %d | Subtotal: %.2f\n", 
                productos[i].nombre, productos[i].cantidad, productos[i].subtotal);
    }
    fprintf(archivo, "=================\n");
    fprintf(archivo, "TOTAL FINAL: %.2f", total);

    fclose(archivo);
    printf("\nLos datos se han guardado en 'ventas.txt' con exito.\n");
}