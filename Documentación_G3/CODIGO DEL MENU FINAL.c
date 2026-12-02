// Proyecto: Dorilocos - Registro de productos y precios
//Asignatura: Fundamentos de Programación
//Carrera de Telecomunicaciones - Universidad de las Fuerzas Armadas ESPE
//Equipo: Moposita Luis, Campo Rober, Burbano Sury, Guacho Cesar
//Tutora: Ing. Jenny A. Ruiz R.

//Historias de usuario implementadas:
//REQ001 - Menú principal de Dorilocos
//REQ002 - Ingresar productos (código, nombre y precio)
//REQ003 - Ver lista de productos y precios
//REQ004 - Renovación de precios
//REQ005 - Gestión de productos (agregar y eliminar)


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_PRODUCTOS 100
#define LONG_CODIGO   20
#define LONG_NOMBRE   50

/* Arreglos paralelos donde se guardan los productos */
char  codigos[MAX_PRODUCTOS][LONG_CODIGO];
char  nombres[MAX_PRODUCTOS][LONG_NOMBRE];
float precios[MAX_PRODUCTOS];
int   totalProductos = 0;

/* ---------- Prototipos ---------- */
void  recortarEspacios(char *texto);
void  leerTexto(const char *mensaje, char *destino, int tam);
float leerPrecio(const char *mensaje);
int   leerOpcion(const char *mensaje);
int   sonIguales(const char *a, const char *b);
int   buscarPorNombre(const char *nombre);
int   buscarPorCodigo(const char *codigo);
void  mostrarMenu(void);
void  registrarProducto(void);
void  verLista(void);
void  modificarPrecio(void);
void  gestionProductos(void);
void  eliminarProducto(void);

/* ---------- Funciones auxiliares ---------- */

/* Quita los espacios al inicio y al final de un texto */
void recortarEspacios(char *texto)
{
    int inicio = 0, fin, i;

    while (texto[inicio] != '\0' && isspace((unsigned char)texto[inicio]))
        inicio++;

    if (inicio > 0)
    {
        for (i = 0; texto[inicio + i] != '\0'; i++)
            texto[i] = texto[inicio + i];
        texto[i] = '\0';
    }

    fin = (int)strlen(texto) - 1;
    while (fin >= 0 && isspace((unsigned char)texto[fin]))
    {
        texto[fin] = '\0';
        fin--;
    }
}

/* Lee una línea de texto de forma segura (sin desbordar el arreglo) */
void leerTexto(const char *mensaje, char *destino, int tam)
{
    int len, c;

    printf("%s", mensaje);
    if (fgets(destino, tam, stdin) == NULL)
    {
        printf("\nEntrada finalizada. Cerrando el programa.\n");
        exit(0);
    }

    len = (int)strlen(destino);
    if (len > 0 && destino[len - 1] == '\n')
        destino[len - 1] = '\0';
    else
        while ((c = getchar()) != '\n' && c != EOF); /* descarta el exceso */

    recortarEspacios(destino);
}

/* Lee un precio y repite la pregunta hasta que sea un número mayor que 0 */
float leerPrecio(const char *mensaje)
{
    char buffer[30];
    int i, puntos, valido;
    double valor;

    while (1)
    {
        leerTexto(mensaje, buffer, sizeof(buffer));

        valido = (buffer[0] != '\0');
        puntos = 0;
        for (i = 0; buffer[i] != '\0'; i++)
        {
            if (buffer[i] == ',')
                buffer[i] = '.';
            if (buffer[i] == '.')
                puntos++;
            else if (!isdigit((unsigned char)buffer[i]))
                valido = 0;
        }
        if (puntos > 1)
            valido = 0;

        if (!valido)
        {
            printf("Precio inválido. Escriba solo números (ejemplo: 1.50).\n");
            continue;
        }

        valor = atof(buffer);
        if (valor <= 0)
            printf("El precio debe ser mayor que 0. Intente de nuevo.\n");
        else
            return (float)valor;
    }
}

/* Lee la opción del menú; devuelve -1 si lo escrito no es un número entero */
int leerOpcion(const char *mensaje)
{
    char buffer[10];
    int i;

    leerTexto(mensaje, buffer, sizeof(buffer));
    if (buffer[0] == '\0')
        return -1;
    for (i = 0; buffer[i] != '\0'; i++)
        if (!isdigit((unsigned char)buffer[i]))
            return -1;
    return atoi(buffer);
}

/* Compara dos textos sin importar mayúsculas o minúsculas */
int sonIguales(const char *a, const char *b)
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0')
    {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

/* Devuelve la posición del producto con ese nombre, o -1 si no existe */
int buscarPorNombre(const char *nombre)
{
    int i;
    for (i = 0; i < totalProductos; i++)
        if (sonIguales(nombres[i], nombre))
            return i;
    return -1;
}

/* Devuelve la posición del producto con ese código, o -1 si no existe */
int buscarPorCodigo(const char *codigo)
{
    int i;
    for (i = 0; i < totalProductos; i++)
        if (sonIguales(codigos[i], codigo))
            return i;
    return -1;
}

/* ---------- REQ001: Menú principal ---------- */
void mostrarMenu(void)
{
    printf("\n=====================================\n");
    printf("          MENÚ DE DORILOCOS\n");
    printf("=====================================\n");
    printf(" 1. Registrar producto\n");
    printf(" 2. Ver lista de productos\n");
    printf(" 3. Modificar precio\n");
    printf(" 4. Gestión de productos\n");
    printf(" 5. Salir\n");
    printf("=====================================\n");
}

/* ---------- REQ002: Registrar producto ---------- */
void registrarProducto(void)
{
    char codigo[LONG_CODIGO];
    char nombre[LONG_NOMBRE];
    float precio;

    printf("\n--- REGISTRAR PRODUCTO ---\n");

    if (totalProductos >= MAX_PRODUCTOS)
    {
        printf("No hay espacio: se alcanzó el máximo de %d productos.\n", MAX_PRODUCTOS);
        return;
    }

    /* Código: no puede estar vacío ni repetido */
    while (1)
    {
        leerTexto("Código del producto: ", codigo, sizeof(codigo));
        if (codigo[0] == '\0')
            printf("El código no puede estar vacío. Intente de nuevo.\n");
        else if (buscarPorCodigo(codigo) != -1)
            printf("Ese código ya está registrado. Intente con otro.\n");
        else
            break;
    }

    /* Nombre: no puede estar vacío ni repetido */
    while (1)
    {
        leerTexto("Nombre del producto: ", nombre, sizeof(nombre));
        if (nombre[0] == '\0')
            printf("El nombre no puede estar vacío. Intente de nuevo.\n");
        else if (buscarPorNombre(nombre) != -1)
            printf("Ese producto ya está registrado. Intente con otro nombre.\n");
        else
            break;
    }

    /* Precio: debe ser mayor que 0 */
    precio = leerPrecio("Precio del producto (USD): ");

    /* Guardado */
    strcpy(codigos[totalProductos], codigo);
    strcpy(nombres[totalProductos], nombre);
    precios[totalProductos] = precio;
    totalProductos++;

    printf("Producto \"%s\" registrado correctamente con un precio de $%.2f.\n", nombre, precio);
}

/* ---------- REQ003: Ver lista de productos ---------- */
void verLista(void)
{
    int i;

    printf("\n--- LISTA DE PRODUCTOS ---\n");

    if (totalProductos == 0)
    {
        printf("Todavía no hay productos registrados.\n");
        return;
    }

    printf("%-4s %-30s %10s\n", "N°", "NOMBRE", "PRECIO");
    printf("---------------------------------------------\n");
    for (i = 0; i < totalProductos; i++)
        printf("%-4d %-30s %10.2f\n", i + 1, nombres[i], precios[i]);
    printf("---------------------------------------------\n");
    printf("Total de productos registrados: %d\n", totalProductos);
}

/* ---------- REQ004: Modificar precio ---------- */
void modificarPrecio(void)
{
    char nombre[LONG_NOMBRE];
    int pos;
    float nuevoPrecio;

    printf("\n--- MODIFICAR PRECIO ---\n");

    if (totalProductos == 0)
    {
        printf("No hay productos registrados. Regresando al menú.\n");
        return;
    }

    leerTexto("Nombre del producto a modificar: ", nombre, sizeof(nombre));
    pos = buscarPorNombre(nombre);

    if (pos == -1)
    {
        printf("El producto \"%s\" no existe. Regresando al menú.\n", nombre);
        return;
    }

    printf("Precio actual de \"%s\": $%.2f\n", nombres[pos], precios[pos]);
    nuevoPrecio = leerPrecio("Nuevo precio (USD): ");
    precios[pos] = nuevoPrecio;

    printf("Precio de \"%s\" actualizado a $%.2f.\n", nombres[pos], nuevoPrecio);
}

/* ---------- REQ005: Gestión de productos (agregar y eliminar) ---------- */
void gestionProductos(void)
{
    int opcion;

    printf("\n--- GESTIÓN DE PRODUCTOS ---\n");
    printf(" 1. Agregar un producto nuevo\n");
    printf(" 2. Eliminar un producto que ya no se ofrece\n");
    opcion = leerOpcion("Elija una opción: ");

    if (opcion == 1)
        registrarProducto();   /* pide código, nombre y precio, guarda y confirma */
    else if (opcion == 2)
        eliminarProducto();
    else
        printf("Opción inválida. Regresando al menú.\n");
}

void eliminarProducto(void)
{
    char nombre[LONG_NOMBRE];
    int pos, i;

    printf("\n--- ELIMINAR PRODUCTO ---\n");

    if (totalProductos == 0)
    {
        printf("No hay productos registrados para eliminar.\n");
        return;
    }

    leerTexto("Nombre del producto que ya no se vende: ", nombre, sizeof(nombre));
    pos = buscarPorNombre(nombre);

    if (pos == -1)
    {
        printf("El producto \"%s\" no existe.\n", nombre);
        return;
    }

    printf("Producto \"%s\" eliminado correctamente.\n", nombres[pos]);

    /* Reorganiza los datos: corre los elementos para tapar el hueco */
    for (i = pos; i < totalProductos - 1; i++)
    {
        strcpy(codigos[i], codigos[i + 1]);
        strcpy(nombres[i], nombres[i + 1]);
        precios[i] = precios[i + 1];
    }
    totalProductos--;
}

/* ---------- Programa principal ---------- */
int main(void)
{
    int opcion;

#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* para mostrar tildes y ñ en la consola */
    SetConsoleCP(65001);
#endif

    printf("Bienvenida a Dorilocos - Sistema de productos y precios\n");

    do
    {
        mostrarMenu();
        opcion = leerOpcion("Escriba el número de la opción que desea: ");

        switch (opcion)
        {
            case 1:
                registrarProducto();
                break;
            case 2:
                verLista();
                break;
            case 3:
                modificarPrecio();
                break;
            case 4:
                gestionProductos();
                break;
            case 5:
                printf("\nGracias por usar Dorilocos. ¡Hasta pronto!\n");
                break;
            default:
                printf("Opción inválida. Elija un número del 1 al 5.\n");
        }
    } while (opcion != 5);

    return 0;
}
