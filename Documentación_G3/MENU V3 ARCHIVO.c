/*
 * Proyecto: Dorilocos - Registro de productos y precios
 * Fundamentos de Programacion - Telecomunicaciones - ESPE
 * Equipo: Moposita Luis, Campo Rober, Burbano Sury, Guacho Cesar
 * Tutora: Ing. Jenny A. Ruiz R.
 *
 * REQ001 Menu principal ........ Luis Moposita
 * REQ002 Registrar producto .... Sury Burbano
 * REQ003 Ver lista ............. Luis Moposita
 * REQ004 Modificar precio ...... Rober Campo
 * REQ005 Gestion de productos .. Cesar Guacho
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTOS 100
#define LONG_CODIGO   20
#define LONG_NOMBRE   50
#define ARCHIVO       "productos.txt"

/* Arreglos paralelos: la posicion i es el mismo producto */
char  codigos[MAX_PRODUCTOS][LONG_CODIGO];
char  nombres[MAX_PRODUCTOS][LONG_NOMBRE];
float precios[MAX_PRODUCTOS];
int   totalProductos = 0;

/* ===== FUNCIONES COMPARTIDAS ===== */

/* Quita espacios al inicio y al final */
void recortarEspacios(char *t) {
    int i = 0, n;
    while (t[i] && isspace((unsigned char)t[i])) i++;
    memmove(t, t + i, strlen(t + i) + 1);
    n = (int)strlen(t);
    while (n > 0 && isspace((unsigned char)t[n - 1])) t[--n] = '\0';
}

/* Lee una linea de forma segura (sin desbordar el arreglo) */
void leerTexto(const char *msg, char *dest, int tam) {
    int len, c;
    printf("%s", msg);
    if (fgets(dest, tam, stdin) == NULL) {
        printf("\nEntrada finalizada.\n");
        exit(0);
    }
    len = (int)strlen(dest);
    if (len > 0 && dest[len - 1] == '\n') dest[len - 1] = '\0';
    else while ((c = getchar()) != '\n' && c != EOF);   /* descarta el exceso */
    recortarEspacios(dest);
}

/* Pide un precio hasta que sea un numero mayor que 0 */
float leerPrecio(const char *msg) {
    char b[30];
    int i, puntos, valido;
    double v;
    while (1) {
        leerTexto(msg, b, sizeof(b));
        valido = (b[0] != '\0');
        puntos = 0;
        for (i = 0; b[i]; i++) {
            if (b[i] == ',') b[i] = '.';
            if (b[i] == '.') puntos++;
            else if (!isdigit((unsigned char)b[i])) valido = 0;
        }
        if (puntos > 1) valido = 0;
        if (!valido) { printf("Precio invalido. Escriba solo numeros (ejemplo: 1.50).\n"); continue; }
        v = atof(b);
        if (v <= 0) printf("El precio debe ser mayor que 0. Intente de nuevo.\n");
        else return (float)v;
    }
}

/* Lee una opcion; devuelve -1 si no es un numero entero */
int leerOpcion(const char *msg) {
    char b[10];
    int i;
    leerTexto(msg, b, sizeof(b));
    if (b[0] == '\0') return -1;
    for (i = 0; b[i]; i++)
        if (!isdigit((unsigned char)b[i])) return -1;
    return atoi(b);
}

/* Compara dos textos sin importar mayusculas */
int sonIguales(const char *a, const char *b) {
    int i = 0;
    while (a[i] && b[i]) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

/* Devuelven la posicion del producto, o -1 si no existe */
int buscarPorNombre(const char *nombre) {
    int i;
    for (i = 0; i < totalProductos; i++)
        if (sonIguales(nombres[i], nombre)) return i;
    return -1;
}

int buscarPorCodigo(const char *codigo) {
    int i;
    for (i = 0; i < totalProductos; i++)
        if (sonIguales(codigos[i], codigo)) return i;
    return -1;
}

/* ===== REQ001 - MENU (Luis Moposita) ===== */
void mostrarMenu(void) {
    printf("\n=====================================\n");
    printf("          MENU DE DORILOCOS\n");
    printf("=====================================\n");
    printf(" 1. Registrar producto\n");
    printf(" 2. Ver lista de productos\n");
    printf(" 3. Modificar precio\n");
    printf(" 4. Gestion de productos\n");
    printf(" 5. Guardar productos en archivo\n");
    printf(" 6. Ver contenido del archivo\n");
    printf(" 7. Salir\n");
    printf("=====================================\n");
}

/* ===== REQ002 - REGISTRAR PRODUCTO (Sury Burbano) ===== */
void registrarProducto(void) {
    char codigo[LONG_CODIGO], nombre[LONG_NOMBRE];
    float precio;

    printf("\n--- REGISTRAR PRODUCTO ---\n");
    if (totalProductos >= MAX_PRODUCTOS) {
        printf("No hay espacio: maximo %d productos.\n", MAX_PRODUCTOS);
        return;
    }
    while (1) {   /* codigo: ni vacio ni repetido */
        leerTexto("Codigo del producto: ", codigo, sizeof(codigo));
        if (codigo[0] == '\0') printf("El codigo no puede estar vacio.\n");
        else if (buscarPorCodigo(codigo) != -1) printf("Ese codigo ya esta registrado.\n");
        else break;
    }
    while (1) {   /* nombre: ni vacio ni repetido */
        leerTexto("Nombre del producto: ", nombre, sizeof(nombre));
        if (nombre[0] == '\0') printf("El nombre no puede estar vacio.\n");
        else if (buscarPorNombre(nombre) != -1) printf("Ese producto ya esta registrado.\n");
        else break;
    }
    precio = leerPrecio("Precio del producto (USD): ");

    strcpy(codigos[totalProductos], codigo);
    strcpy(nombres[totalProductos], nombre);
    precios[totalProductos] = precio;
    totalProductos++;
    printf("Producto \"%s\" registrado con un precio de $%.2f.\n", nombre, precio);
}

/* ===== REQ003 - VER LISTA (Luis Moposita) ===== */
void verLista(void) {
    int i;
    printf("\n--- LISTA DE PRODUCTOS ---\n");
    if (totalProductos == 0) {
        printf("Todavia no hay productos registrados.\n");
        return;
    }
    printf("%-4s %-30s %10s\n", "No", "NOMBRE", "PRECIO");
    printf("---------------------------------------------\n");
    for (i = 0; i < totalProductos; i++)
        printf("%-4d %-30s %10.2f\n", i + 1, nombres[i], precios[i]);
    printf("---------------------------------------------\n");
    printf("Total de productos registrados: %d\n", totalProductos);
}

/* ===== REQ004 - MODIFICAR PRECIO (Rober Campo) ===== */
void modificarPrecio(void) {
    char nombre[LONG_NOMBRE];
    int pos;

    printf("\n--- MODIFICAR PRECIO ---\n");
    if (totalProductos == 0) {
        printf("No hay productos registrados.\n");
        return;
    }
    leerTexto("Nombre del producto a modificar: ", nombre, sizeof(nombre));
    pos = buscarPorNombre(nombre);
    if (pos == -1) {
        printf("El producto \"%s\" no existe.\n", nombre);
        return;
    }
    printf("Precio actual de \"%s\": $%.2f\n", nombres[pos], precios[pos]);
    precios[pos] = leerPrecio("Nuevo precio (USD): ");
    printf("Precio de \"%s\" actualizado a $%.2f.\n", nombres[pos], precios[pos]);
}

/* ===== REQ005 - GESTION DE PRODUCTOS (Cesar Guacho) ===== */
/* Reescribe el archivo con los productos actuales (sirve aunque no quede ninguno) */
void actualizarArchivo(void) {
    FILE *f = fopen(ARCHIVO, "w");
    int i;
    if (f == NULL) { printf("Error: no se pudo actualizar el archivo.\n"); return; }
    for (i = 0; i < totalProductos; i++)
        fprintf(f, "%s;%s;%.2f\n", codigos[i], nombres[i], precios[i]);
    fclose(f);
}

void eliminarProducto(void) {
    char nombre[LONG_NOMBRE];
    int pos, i;

    printf("\n--- ELIMINAR PRODUCTO ---\n");
    if (totalProductos == 0) {
        printf("No hay productos registrados para eliminar.\n");
        return;
    }
    leerTexto("Nombre del producto que ya no se vende: ", nombre, sizeof(nombre));
    pos = buscarPorNombre(nombre);
    if (pos == -1) {
        printf("El producto \"%s\" no existe.\n", nombre);
        return;
    }
    printf("Producto \"%s\" eliminado correctamente.\n", nombres[pos]);
    for (i = pos; i < totalProductos - 1; i++) {   /* corre los datos para tapar el hueco */
        strcpy(codigos[i], codigos[i + 1]);
        strcpy(nombres[i], nombres[i + 1]);
        precios[i] = precios[i + 1];
    }
    totalProductos--;
    actualizarArchivo();   /* tambien lo quita del archivo */
    printf("Archivo actualizado.\n");
}

void gestionProductos(void) {
    int opcion;
    printf("\n--- GESTION DE PRODUCTOS ---\n");
    printf(" 1. Agregar un producto nuevo\n");
    printf(" 2. Eliminar un producto que ya no se ofrece\n");
    opcion = leerOpcion("Elija una opcion: ");
    if (opcion == 1) registrarProducto();      /* reutiliza la funcion de Sury */
    else if (opcion == 2) eliminarProducto();
    else printf("Opcion invalida. Regresando al menu.\n");
}

/* ===== MANEJO DE ARCHIVOS ===== */

/* 1. Crea el archivo (si ya existe, lo deja vacio) */
void crearArchivo(void) {
    FILE *f = fopen(ARCHIVO, "w");
    if (f == NULL) { printf("Error: no se pudo crear el archivo.\n"); return; }
    fclose(f);
    printf("Archivo \"%s\" creado.\n", ARCHIVO);
}

/* 2. Verifica que exista: devuelve 1 si existe, 0 si no */
int verificarArchivo(void) {
    FILE *f = fopen(ARCHIVO, "r");
    if (f == NULL) { printf("El archivo \"%s\" NO existe.\n", ARCHIVO); return 0; }
    fclose(f);
    printf("El archivo \"%s\" existe.\n", ARCHIVO);
    return 1;
}

/* 3. Guarda todos los productos en el archivo */
void guardarProductos(void) {
    FILE *f;
    int i;

    printf("\n--- GUARDAR PRODUCTOS EN ARCHIVO ---\n");
    if (totalProductos == 0) {
        printf("No hay productos para guardar.\n");
        return;
    }
    crearArchivo();
    if (!verificarArchivo()) return;
    f = fopen(ARCHIVO, "w");
    if (f == NULL) { printf("Error: no se pudo abrir el archivo.\n"); return; }
    for (i = 0; i < totalProductos; i++)
        fprintf(f, "%s;%s;%.2f\n", codigos[i], nombres[i], precios[i]);
    fclose(f);
    printf("Se guardaron %d productos en \"%s\".\n", totalProductos, ARCHIVO);
}

/* 4. Abre el archivo y muestra lo guardado */
void mostrarArchivo(void) {
    FILE *f = fopen(ARCHIVO, "r");
    char linea[100];

    printf("\n--- CONTENIDO DEL ARCHIVO ---\n");
    if (f == NULL) {
        printf("El archivo no existe todavia. Primero guarde los productos.\n");
        return;
    }
    while (fgets(linea, sizeof(linea), f) != NULL) printf("%s", linea);
    fclose(f);
}

/* 5. Carga los productos guardados (se usa al iniciar) */
void cargarProductos(void) {
    FILE *f = fopen(ARCHIVO, "r");
    char linea[150], *codigo, *nombre, *precioTxt;
    float precio;

    if (f == NULL) return;   /* primera vez: no hay archivo */
    while (totalProductos < MAX_PRODUCTOS && fgets(linea, sizeof(linea), f) != NULL) {
        linea[strcspn(linea, "\r\n")] = '\0';
        codigo    = strtok(linea, ";");
        nombre    = strtok(NULL, ";");
        precioTxt = strtok(NULL, ";");
        if (codigo == NULL || nombre == NULL || precioTxt == NULL) continue;
        if (strlen(codigo) >= LONG_CODIGO || strlen(nombre) >= LONG_NOMBRE) continue;
        precio = (float)atof(precioTxt);
        if (precio <= 0) continue;
        strcpy(codigos[totalProductos], codigo);
        strcpy(nombres[totalProductos], nombre);
        precios[totalProductos] = precio;
        totalProductos++;
    }
    fclose(f);
    if (totalProductos > 0)
        printf("Se cargaron %d productos desde \"%s\".\n", totalProductos, ARCHIVO);
}

/* ===== PROGRAMA PRINCIPAL (Luis Moposita) ===== */
int main(void) {
    int opcion;

    printf("Bienvenida a Dorilocos - Sistema de productos y precios\n");
    cargarProductos();

    do {
        mostrarMenu();
        opcion = leerOpcion("Escriba el numero de la opcion que desea: ");
        switch (opcion) {
            case 1: registrarProducto(); break;   /* Sury  */
            case 2: verLista();          break;   /* Luis  */
            case 3: modificarPrecio();   break;   /* Rober */
            case 4: gestionProductos();  break;   /* Cesar */
            case 5: guardarProductos();  break;
            case 6: mostrarArchivo();    break;
            case 7: printf("\nGracias por usar Dorilocos. Hasta pronto!\n"); break;
            default: printf("Opcion invalida. Elija un numero del 1 al 7.\n");
        }
    } while (opcion != 7);

    return 0;
}
