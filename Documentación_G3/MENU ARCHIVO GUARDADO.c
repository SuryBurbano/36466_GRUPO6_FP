/*
 * Proyecto: Dorilocos - Registro de productos y precios
 * Asignatura: Fundamentos de Programacion
 * Carrera de Telecomunicaciones - Universidad de las Fuerzas Armadas ESPE
 * Equipo: Moposita Luis, Campo Rober, Burbano Sury, Guacho Cesar
 * Tutora: Ing. Jenny A. Ruiz R.
 *
 * Historias de usuario implementadas:
 *   REQ001 - Menu principal de Dorilocos ............ Luis Moposita
 *   REQ002 - Ingresar productos ..................... Sury Burbano
 *   REQ003 - Ver lista de productos y precios ....... Luis Moposita
 *   REQ004 - Renovacion de precios .................. Rober Campo
 *   REQ005 - Gestion de productos (agregar/eliminar)  Cesar Guacho
 *   NUEVO  - Manejo de archivos (crear, verificar, guardar, leer y cargar)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTOS 100
#define LONG_CODIGO   20
#define LONG_NOMBRE   50
#define ARCHIVO       "productos.txt"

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
void  crearArchivo(void);
int   verificarArchivo(void);
void  guardarProductos(void);
void  mostrarArchivo(void);
void  cargarProductos(void);

/* ---------- Funciones auxiliares (compartidas) ---------- */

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

/* Lee una linea de texto de forma segura (sin desbordar el arreglo) */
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

/* Lee un precio y repite la pregunta hasta que sea un numero mayor que 0 */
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
            printf("Precio invalido. Escriba solo numeros (ejemplo: 1.50).\n");
            continue;
        }

        valor = atof(buffer);
        if (valor <= 0)
            printf("El precio debe ser mayor que 0. Intente de nuevo.\n");
        else
            return (float)valor;
    }
}

/* Lee la opcion del menu; devuelve -1 si lo escrito no es un numero entero */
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

/* Compara dos textos sin importar mayusculas o minusculas */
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

/* Devuelve la posicion del producto con ese nombre, o -1 si no existe */
int buscarPorNombre(const char *nombre)
{
    int i;
    for (i = 0; i < totalProductos; i++)
        if (sonIguales(nombres[i], nombre))
            return i;
    return -1;
}

/* Devuelve la posicion del producto con ese codigo, o -1 si no existe */
int buscarPorCodigo(const char *codigo)
{
    int i;
    for (i = 0; i < totalProductos; i++)
        if (sonIguales(codigos[i], codigo))
            return i;
    return -1;
}

/* ---------- REQ001: Menu principal (Luis) ---------- */
void mostrarMenu(void)
{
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

/* ---------- REQ002: Registrar producto (Sury) ---------- */
void registrarProducto(void)
{
    char codigo[LONG_CODIGO];
    char nombre[LONG_NOMBRE];
    float precio;

    printf("\n--- REGISTRAR PRODUCTO ---\n");

    if (totalProductos >= MAX_PRODUCTOS)
    {
        printf("No hay espacio: se alcanzo el maximo de %d productos.\n", MAX_PRODUCTOS);
        return;
    }

    /* Codigo: no puede estar vacio ni repetido */
    while (1)
    {
        leerTexto("Codigo del producto: ", codigo, sizeof(codigo));
        if (codigo[0] == '\0')
            printf("El codigo no puede estar vacio. Intente de nuevo.\n");
        else if (buscarPorCodigo(codigo) != -1)
            printf("Ese codigo ya esta registrado. Intente con otro.\n");
        else
            break;
    }

    /* Nombre: no puede estar vacio ni repetido */
    while (1)
    {
        leerTexto("Nombre del producto: ", nombre, sizeof(nombre));
        if (nombre[0] == '\0')
            printf("El nombre no puede estar vacio. Intente de nuevo.\n");
        else if (buscarPorNombre(nombre) != -1)
            printf("Ese producto ya esta registrado. Intente con otro nombre.\n");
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

/* ---------- REQ003: Ver lista de productos (Luis) ---------- */
void verLista(void)
{
    int i;

    printf("\n--- LISTA DE PRODUCTOS ---\n");

    if (totalProductos == 0)
    {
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

/* ---------- REQ004: Modificar precio (Rober) ---------- */
void modificarPrecio(void)
{
    char nombre[LONG_NOMBRE];
    int pos;
    float nuevoPrecio;

    printf("\n--- MODIFICAR PRECIO ---\n");

    if (totalProductos == 0)
    {
        printf("No hay productos registrados. Regresando al menu.\n");
        return;
    }

    leerTexto("Nombre del producto a modificar: ", nombre, sizeof(nombre));
    pos = buscarPorNombre(nombre);

    if (pos == -1)
    {
        printf("El producto \"%s\" no existe. Regresando al menu.\n", nombre);
        return;
    }

    printf("Precio actual de \"%s\": $%.2f\n", nombres[pos], precios[pos]);
    nuevoPrecio = leerPrecio("Nuevo precio (USD): ");
    precios[pos] = nuevoPrecio;

    printf("Precio de \"%s\" actualizado a $%.2f.\n", nombres[pos], nuevoPrecio);
}

/* ---------- REQ005: Gestion de productos (Cesar) ---------- */
void gestionProductos(void)
{
    int opcion;

    printf("\n--- GESTION DE PRODUCTOS ---\n");
    printf(" 1. Agregar un producto nuevo\n");
    printf(" 2. Eliminar un producto que ya no se ofrece\n");
    opcion = leerOpcion("Elija una opcion: ");

    if (opcion == 1)
        registrarProducto();
    else if (opcion == 2)
        eliminarProducto();
    else
        printf("Opcion invalida. Regresando al menu.\n");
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

/* ---------- MANEJO DE ARCHIVOS ---------- */

/* 1. Crea el archivo (si ya existe, lo deja vacio) */
void crearArchivo(void)
{
    FILE *f = fopen(ARCHIVO, "w");

    if (f == NULL)
    {
        printf("Error: no se pudo crear el archivo.\n");
        return;
    }
    fclose(f);
    printf("Archivo \"%s\" creado.\n", ARCHIVO);
}

/* 2. Verifica que el archivo exista: devuelve 1 si existe, 0 si no */
int verificarArchivo(void)
{
    FILE *f = fopen(ARCHIVO, "r");

    if (f == NULL)
    {
        printf("El archivo \"%s\" NO existe.\n", ARCHIVO);
        return 0;
    }
    fclose(f);
    printf("El archivo \"%s\" existe.\n", ARCHIVO);
    return 1;
}

/* 3. Guarda todos los productos en el archivo */
void guardarProductos(void)
{
    FILE *f;
    int i;

    printf("\n--- GUARDAR PRODUCTOS EN ARCHIVO ---\n");

    if (totalProductos == 0)
    {
        printf("No hay productos para guardar.\n");
        return;
    }

    crearArchivo();
    if (!verificarArchivo())
        return;

    f = fopen(ARCHIVO, "w");
    if (f == NULL)
    {
        printf("Error: no se pudo abrir el archivo para escribir.\n");
        return;
    }

    for (i = 0; i < totalProductos; i++)
        fprintf(f, "%s;%s;%.2f\n", codigos[i], nombres[i], precios[i]);

    fclose(f);
    printf("Se guardaron %d productos en \"%s\".\n", totalProductos, ARCHIVO);
}

/* 4. Abre el archivo y muestra lo que se guardo */
void mostrarArchivo(void)
{
    FILE *f = fopen(ARCHIVO, "r");
    char linea[100];

    printf("\n--- CONTENIDO DEL ARCHIVO ---\n");

    if (f == NULL)
    {
        printf("El archivo no existe todavia. Primero guarde los productos.\n");
        return;
    }

    while (fgets(linea, sizeof(linea), f) != NULL)
        printf("%s", linea);

    fclose(f);
}

/* 5. Carga los productos guardados en el archivo (se usa al iniciar) */
void cargarProductos(void)
{
    FILE *f = fopen(ARCHIVO, "r");
    char linea[150];
    char *codigo, *nombre, *precioTxt;
    float precio;

    if (f == NULL)
        return;   /* primera vez: el archivo todavia no existe */

    while (totalProductos < MAX_PRODUCTOS && fgets(linea, sizeof(linea), f) != NULL)
    {
        linea[strcspn(linea, "\r\n")] = '\0';

        codigo    = strtok(linea, ";");
        nombre    = strtok(NULL, ";");
        precioTxt = strtok(NULL, ";");

        /* si la linea esta incompleta o es muy larga, se ignora */
        if (codigo == NULL || nombre == NULL || precioTxt == NULL)
            continue;
        if (strlen(codigo) >= LONG_CODIGO || strlen(nombre) >= LONG_NOMBRE)
            continue;

        precio = (float)atof(precioTxt);
        if (precio <= 0)
            continue;

        strcpy(codigos[totalProductos], codigo);
        strcpy(nombres[totalProductos], nombre);
        precios[totalProductos] = precio;
        totalProductos++;
    }

    fclose(f);
    if (totalProductos > 0)
        printf("Se cargaron %d productos desde \"%s\".\n", totalProductos, ARCHIVO);
}

/* ---------- Programa principal (Luis) ---------- */
int main(void)
{
    int opcion;

    printf("Bienvenida a Dorilocos - Sistema de productos y precios\n");
    cargarProductos();   /* recupera lo guardado en la sesion anterior */

    do
    {
        mostrarMenu();
        opcion = leerOpcion("Escriba el numero de la opcion que desea: ");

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
                guardarProductos();
                break;
            case 6:
                mostrarArchivo();
                break;
            case 7:
                printf("\nGracias por usar Dorilocos. !Hasta pronto!\n");
                break;
            default:
                printf("Opcion invalida. Elija un numero del 1 al 7.\n");
        }
    } while (opcion != 7);

    return 0;
}
