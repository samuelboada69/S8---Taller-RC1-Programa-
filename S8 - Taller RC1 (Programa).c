#include <stdio.h>
#include <string.h>
#define MAX_PROD 50
#define MAX_NAME 30
char nombres[MAX_PROD][MAX_NAME];
int tiempoUnit[MAX_PROD];
int recursosUnit[MAX_PROD];
int cantidad[MAX_PROD];
int numProd = 0;

int tiempoDisponible = 0;
int recursosDisponibles = 0;
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}
int buscarProducto(char *nombreBuscado) {
    int i;
    for (i = 0; i < numProd; i++) {
        if (strcmp(nombres[i], nombreBuscado) == 0) {
            return i;
        }
    }
    return -1;
}

void agregarProducto() {
    if (numProd >= MAX_PROD) {
        printf("No se pueden agregar mas productos.\n");
        return;
    }

    printf("\n=== Agregar producto ===\n");
    printf("Nombre: ");
    limpiarBuffer();
    fgets(nombres[numProd], MAX_NAME, stdin);
    nombres[numProd][strcspn(nombres[numProd], "\n")] = '\0';
    printf("Cantidad demandada: ");
    scanf("%d", &cantidad[numProd]);
    printf("Tiempo de fabricacion por unidad (minutos): ");
    scanf("%d", &tiempoUnit[numProd]);
    printf("Recursos por unidad: ");
    scanf("%d", &recursosUnit[numProd]);
    numProd++;
    printf("Producto agregado con exito.\n");
}

void listarProductos() {
    if (numProd == 0) {
        printf("No hay productos registrados.\n");
        return;
    }

    int i;
    printf("\n=== Lista de productos ===\n");
    for (i = 0; i < numProd; i++) {
        printf("%d) %s | cant: %d | t/u: %d | r/u: %d\n",
               i, nombres[i], cantidad[i], tiempoUnit[i], recursosUnit[i]);
    }
}
void editarProducto() {
    char nombreBuscado[MAX_NAME];
    int pos;

    if (numProd == 0) {
        printf("No hay productos para editar.\n");
        return;
    }

    printf("\n=== Editar producto ===\n");
    printf("Ingrese el nombre del producto a editar: ");
    limpiarBuffer();
    fgets(nombreBuscado, MAX_NAME, stdin);
    nombreBuscado[strcspn(nombreBuscado, "\n")] = '\0';

    pos = buscarProducto(nombreBuscado);

    if (pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    printf("Editando %s\n", nombres[pos]);
    printf("Nuevo nombre (enter para mantener): ");
    char nuevoNombre[MAX_NAME];
    fgets(nuevoNombre, MAX_NAME, stdin);
    if (strcmp(nuevoNombre, "\n") != 0) {
        nuevoNombre[strcspn(nuevoNombre, "\n")] = '\0';
        strcpy(nombres[pos], nuevoNombre);
    }

    printf("Nueva cantidad (o -1 para mantener): ");
    int nuevaCantidad;
    scanf("%d", &nuevaCantidad);
    if (nuevaCantidad >= 0) {
        cantidad[pos] = nuevaCantidad;
    }

    printf("Nuevo tiempo por unidad (o -1 para mantener): ");
    int nuevoTiempo;
    scanf("%d", &nuevoTiempo);
    if (nuevoTiempo >= 0) {
        tiempoUnit[pos] = nuevoTiempo;
    }

    printf("Nuevos recursos por unidad (o -1 para mantener): ");
    int nuevosRecursos;
    scanf("%d", &nuevosRecursos);
    if (nuevosRecursos >= 0) {
        recursosUnit[pos] = nuevosRecursos;
    }

    printf("Producto editado.\n");
}
void eliminarProducto() {
    char nombreBuscado[MAX_NAME];
    int pos, i;

    if (numProd == 0) {
        printf("No hay productos para eliminar.\n");
        return;
    }

    printf("\n=== Eliminar producto ===\n");
    printf("Ingrese el nombre del producto a eliminar: ");
    limpiarBuffer();
    fgets(nombreBuscado, MAX_NAME, stdin);
    nombreBuscado[strcspn(nombreBuscado, "\n")] = '\0';

    pos = buscarProducto(nombreBuscado);

    if (pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    printf("Eliminando %s...\n", nombres[pos]);
    int *pCant = cantidad + pos;
    int *pTiempo = tiempoUnit + pos;
    int *pRec = recursosUnit + pos;
    char (*pNom)[MAX_NAME] = nombres + pos;

    for (i = pos; i < numProd - 1; i++) {
        *(pCant) = *(pCant + 1);
        *(pTiempo) = *(pTiempo + 1);
        *(pRec) = *(pRec + 1);
        strcpy(*pNom, *(pNom + 1));

        pCant++;
        pTiempo++;
        pRec++;
        pNom++;
    }

    numProd--;
    printf("Producto eliminado.\n");
}
void calcularTotales() {
    if (numProd == 0) {
        printf("No hay productos registrados.\n");
        return;
    }

    int i;
    long totalTiempo = 0;
    long totalRecursos = 0;

    int *pCant = cantidad;
    int *pTiempo = tiempoUnit;
    int *pRec = recursosUnit;

    for (i = 0; i < numProd; i++) {
        totalTiempo += (long)(*(pCant + i)) * (*(pTiempo + i));
        totalRecursos += (long)(*(pCant + i)) * (*(pRec + i));
    }

    printf("\n=== Totales de produccion ===\n");
    printf("Tiempo total requerido: %ld minutos\n", totalTiempo);
    printf("Recursos totales requeridos: %ld unidades\n", totalRecursos);

    if (tiempoDisponible > 0 && recursosDisponibles > 0) {
        if (totalTiempo <= tiempoDisponible && totalRecursos <= recursosDisponibles) {
            printf("La fabrica SI puede cumplir con la demanda.\n");
        } else {
            printf("La fabrica NO puede cumplir con la demanda.\n");
        }
    } else {
        printf("Aun no se ha ingresado el tiempo/recursos disponibles.\n");
    }
}

void ingresarLimites() {
    printf("\n=== Limites de produccion ===\n");
    printf("Tiempo disponible (en minutos): ");
    scanf("%d", &tiempoDisponible);
    printf("Recursos disponibles: ");
    scanf("%d", &recursosDisponibles);
}

int main() {
    int opcion;

    printf("Sistema de produccion de componentes electronicos\n");

    do {
        printf("\nMenu principal\n");
        printf("1. Ingresar limites de tiempo y recursos\n");
        printf("2. Agregar producto\n");
        printf("3. Listar productos\n");
        printf("4. Editar producto\n");
        printf("5. Eliminar producto\n");
        printf("6. Calcular tiempo y recursos totales\n");
        printf("0. Salir\n");
        printf("Opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida.\n");
            break; 
        }

        switch (opcion) {
            case 1:
                ingresarLimites();
                break;
            case 2:
                agregarProducto();
                break;
            case 3:
                listarProductos();
                break;
            case 4:
                editarProducto();
                break;
            case 5:
                eliminarProducto();
                break;
            case 6:
                calcularTotales();
                break;
            case 0:
                printf("Saliendo del programa...\n");
                break;
            default:
                printf("Opcion no valida.\n");
        }
    } while (opcion != 0);

    return 0;
}
