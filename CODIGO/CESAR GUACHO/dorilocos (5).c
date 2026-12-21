/*
 * Proyecto: Dorilocos - Registro de productos y precios
 * Asignatura: Fundamentos de Programacion
 * Carrera de Telecomunicaciones - Universidad de las Fuerzas Armadas ESPE
 * Equipo: Moposita Luis, Campo Rober, Burbano Sury, Guacho Cesar
 * Tutora: Ing. Jenny A. Ruiz R.
 *
 * Historias de usuario implementadas:
 *   REQ001 - Menu principal de Dorilocos
 *   REQ002 - Ingresar productos (codigo, nombre y precio)
 *   REQ003 - Ver lista de productos y precios
 *   REQ004 - Renovacion de precios
 *   REQ005 - Gestion de productos (agregar y eliminar)
 *   Extra  - Fichero de productos y aviso de caducidad
 *   Extra  - Pantalla de presentacion del proyecto
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>                 /* _mkdir en Windows */
#define CREAR_CARPETA(n) _mkdir(n)
#else
#include <sys/stat.h>               /* mkdir en Linux */
#define CREAR_CARPETA(n) mkdir(n, 0777)
#endif

#define MAX_PRODUCTOS 100
#define LONG_CODIGO   20
#define LONG_NOMBRE   50
#define CARPETA       "Productos dorilocos"
#define ARCHIVO       CARPETA "/productos.txt"          /* datos del programa */
#define REPORTE       CARPETA "/Lista de productos.txt" /* version ordenada para leer */

/* Arreglos paralelos donde se guardan los productos */
char  codigos[MAX_PRODUCTOS][LONG_CODIGO];
char  nombres[MAX_PRODUCTOS][LONG_NOMBRE];
float precios[MAX_PRODUCTOS];
int   categorias[MAX_PRODUCTOS];   /* 1 fruta/vegetal, 2 bebida, 3 otro */
int   dias[MAX_PRODUCTOS];
int   meses[MAX_PRODUCTOS];
int   anios[MAX_PRODUCTOS];
int   totalProductos = 0;

/* ---------- Prototipos ---------- */
void  recortarEspacios(char *texto);
void  leerTexto(const char *mensaje, char *destino, int tam);
float leerPrecio(const char *mensaje);
int   leerOpcion(const char *mensaje);
int   sonIguales(const char *a, const char *b);
int   buscarPorNombre(const char *nombre);
int   buscarPorCodigo(const char *codigo);
int   buscarProducto(void);
int   leerCategoria(void);
int   fechaValida(int d, int m, int a);
void  leerFecha(int *d, int *m, int *a);
int   diasRestantes(int pos);
void  avisoCaducidad(int pos);
void  guardarArchivo(void);
void  guardarReporte(void);
void  cargarArchivo(void);
void  mostrarPresentacion(void);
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

/* Pide solo el codigo; devuelve la posicion del producto, o -1 si no existe */
int buscarProducto(void)
{
    char codigo[LONG_CODIGO];
    int pos;

    leerTexto("Codigo del producto: ", codigo, sizeof(codigo));
    pos = buscarPorCodigo(codigo);

    if (pos == -1)
        printf("No existe un producto con el codigo \"%s\".\n", codigo);

    return pos;
}

/* ---------- Categoria y caducidad ---------- */
int leerCategoria(void)
{
    int opcion;

    while (1)
    {
        printf("Categoria: 1. Fruta/Vegetal  2. Bebida  3. Otro\n");
        opcion = leerOpcion("Elija la categoria: ");
        if (opcion >= 1 && opcion <= 3)
            return opcion;
        printf("Categoria invalida.\n");
    }
}

/* Devuelve 1 si la fecha existe en el calendario */
int fechaValida(int d, int m, int a)
{
    int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (a < 2000 || a > 2100 || m < 1 || m > 12)
        return 0;
    if ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0)
        diasMes[1] = 29;
    return d >= 1 && d <= diasMes[m - 1];
}

void leerFecha(int *d, int *m, int *a)
{
    char buffer[20];

    while (1)
    {
        leerTexto("Fecha de caducidad (dd/mm/aaaa): ", buffer, sizeof(buffer));
        if (sscanf(buffer, "%d/%d/%d", d, m, a) == 3 && fechaValida(*d, *m, *a))
            return;
        printf("Fecha invalida. Ejemplo: 25/12/2026\n");
    }
}

/* Dias que faltan desde hoy hasta la caducidad (negativo si ya paso) */
int diasRestantes(int pos)
{
    time_t ahora = time(NULL);
    struct tm hoy = *localtime(&ahora);
    struct tm fin = {0};
    double segundos;

    fin.tm_mday = dias[pos];
    fin.tm_mon  = meses[pos] - 1;
    fin.tm_year = anios[pos] - 1900;
    fin.tm_hour = hoy.tm_hour = 12;
    hoy.tm_min = hoy.tm_sec = 0;
    hoy.tm_isdst = fin.tm_isdst = -1;

    segundos = difftime(mktime(&fin), mktime(&hoy));
    return (int)(segundos / 86400.0 + (segundos >= 0 ? 0.5 : -0.5));
}

/* Muestra el mensaje de caducidad segun la categoria */
void avisoCaducidad(int pos)
{
    int faltan = diasRestantes(pos);
    int limite = (categorias[pos] == 1) ? 3 : 15; /* dias para alertar */

    printf("  -> \"%s\" caduca el %02d/%02d/%04d. ",
           nombres[pos], dias[pos], meses[pos], anios[pos]);

    if (faltan < 0)
        printf("YA CADUCO, retirelo de la venta.\n");
    else if (faltan <= limite)
        printf("POR CADUCAR: quedan %d dias.\n", faltan);
    else
        printf("Vigente: quedan %d dias.\n", faltan);

    if (categorias[pos] == 1)
        printf("     (Fruta/vegetal: se dania rapido, revisar a diario)\n");
}

/* ---------- Fichero ---------- */

/* Reescribe el fichero con todos los productos */
void guardarArchivo(void)
{
    FILE *f = fopen(ARCHIVO, "w");
    int i;

    if (f == NULL)
    {
        printf("Error: no se pudo guardar el fichero.\n");
        return;
    }
    for (i = 0; i < totalProductos; i++)
        fprintf(f, "%s;%s;%.2f;%d;%d;%d;%d\n", codigos[i], nombres[i],
                precios[i], categorias[i], dias[i], meses[i], anios[i]);
    fclose(f);

    guardarReporte(); /* mantiene al dia la lista ordenada */
}

/* Crea "Lista de productos.txt": una tabla ordenada y facil de leer */
void guardarReporte(void)
{
    FILE *f = fopen(REPORTE, "w");
    const char *nombreCategoria[] = {"", "Fruta/Vegetal", "Bebida", "Otro"};
    const char *linea =
        "----------------------------------------------------------------------------------------------------";
    time_t ahora = time(NULL);
    struct tm *t = localtime(&ahora);
    int i, faltan, limite;
    const char *estado;

    if (f == NULL)
    {
        printf("Error: no se pudo crear la lista ordenada.\n");
        return;
    }

    fprintf(f, "====================================================================================================\n");
    fprintf(f, "                          DORILOCOS - LISTA DE PRODUCTOS Y PRECIOS\n");
    fprintf(f, "====================================================================================================\n");
    fprintf(f, "Actualizado: %02d/%02d/%04d %02d:%02d\n", t->tm_mday, t->tm_mon + 1,
            t->tm_year + 1900, t->tm_hour, t->tm_min);
    fprintf(f, "Total de productos: %d\n\n", totalProductos);

    fprintf(f, "%-4s %-12s %-30s %-14s %10s  %-10s  %s\n",
            "No.", "CODIGO", "NOMBRE", "CATEGORIA", "PRECIO USD", "CADUCIDAD", "ESTADO");
    fprintf(f, "%s\n", linea);

    if (totalProductos == 0)
        fprintf(f, "(Todavia no hay productos registrados)\n");

    for (i = 0; i < totalProductos; i++)
    {
        faltan = diasRestantes(i);
        limite = (categorias[i] == 1) ? 3 : 15;
        if (faltan < 0)
            estado = "CADUCADO";
        else if (faltan <= limite)
            estado = "POR CADUCAR";
        else
            estado = "Vigente";

        fprintf(f, "%-4d %-12s %-30s %-14s %10.2f  %02d/%02d/%04d  %s\n",
                i + 1, codigos[i], nombres[i], nombreCategoria[categorias[i]],
                precios[i], dias[i], meses[i], anios[i], estado);
    }

    fprintf(f, "%s\n", linea);
    fclose(f);
}

/* Carga los productos guardados al iniciar el programa */
void cargarArchivo(void)
{
    FILE *f = fopen(ARCHIVO, "r");
    char linea[150];
    int n;

    if (f == NULL)
        return; /* el fichero se crea al registrar el primer producto */

    while (totalProductos < MAX_PRODUCTOS && fgets(linea, sizeof(linea), f) != NULL)
    {
        n = totalProductos;
        if (sscanf(linea, "%19[^;];%49[^;];%f;%d;%d;%d;%d",
                   codigos[n], nombres[n], &precios[n], &categorias[n],
                   &dias[n], &meses[n], &anios[n]) == 7)
            totalProductos++;
    }
    fclose(f);
}

/* ---------- Presentacion del proyecto (antes del menu) ---------- */
void mostrarPresentacion(void)
{
    char pausa[10];

    printf("\n");
    printf("*********************************************************\n");
    printf("*                                                       *\n");
    printf("*      BIENVENIDOS A NUESTRO PROYECTO: DORILOCOS        *\n");
    printf("*                                                       *\n");
    printf("*        Sistema de registro de productos y precios     *\n");
    printf("*                                                       *\n");
    printf("*********************************************************\n");
    printf("\n");
    printf("  Universidad de las Fuerzas Armadas ESPE\n");
    printf("  Carrera de Telecomunicaciones\n");
    printf("  Asignatura: Fundamentos de Programacion\n");
    printf("  Tutora: Ing. Jenny A. Ruiz R.\n");
    printf("\n");
    printf("  Proyecto hecho por todos los integrantes del grupo:\n");
    printf("     - Moposita Luis\n");
    printf("     - Campo Rober\n");
    printf("     - Burbano Sury\n");
    printf("     - Guacho Cesar\n");
    printf("\n");
    printf("*********************************************************\n");
    leerTexto("\n  Presione ENTER para continuar al menu...", pausa, sizeof(pausa));
}

/* ---------- REQ001: Menu principal ---------- */
void mostrarMenu(void)
{
    printf("\n=====================================\n");
    printf("          MENU DE DORILOCOS\n");
    printf("=====================================\n");
    printf(" 1. Registrar producto\n");
    printf(" 2. Ver lista de productos\n");
    printf(" 3. Modificar precio\n");
    printf(" 4. Gestion de productos\n");
    printf(" 5. Salir\n");
    printf("=====================================\n");
}

/* ---------- REQ002: Registrar producto ---------- */
void registrarProducto(void)
{
    char codigo[LONG_CODIGO];
    char nombre[LONG_NOMBRE];
    float precio;
    int n;

    printf("\n--- REGISTRAR PRODUCTO ---\n");

    if (totalProductos >= MAX_PRODUCTOS)
    {
        printf("No hay espacio: se alcanzo el maximo de %d productos.\n", MAX_PRODUCTOS);
        return;
    }

    /* Codigo: no vacio, sin ';' (separa los datos del fichero) ni repetido */
    while (1)
    {
        leerTexto("Codigo del producto: ", codigo, sizeof(codigo));
        if (codigo[0] == '\0' || strchr(codigo, ';') != NULL)
            printf("El codigo no puede estar vacio ni llevar ';'.\n");
        else if (buscarPorCodigo(codigo) != -1)
            printf("Ese codigo ya esta registrado. Intente con otro.\n");
        else
            break;
    }

    while (1)
    {
        leerTexto("Nombre del producto: ", nombre, sizeof(nombre));
        if (nombre[0] == '\0' || strchr(nombre, ';') != NULL)
            printf("El nombre no puede estar vacio ni llevar ';'.\n");
        else if (buscarPorNombre(nombre) != -1)
            printf("Ese producto ya esta registrado. Intente con otro nombre.\n");
        else
            break;
    }

    precio = leerPrecio("Precio del producto (USD): ");

    n = totalProductos;
    strcpy(codigos[n], codigo);
    strcpy(nombres[n], nombre);
    precios[n] = precio;
    categorias[n] = leerCategoria();
    leerFecha(&dias[n], &meses[n], &anios[n]);
    totalProductos++;
    guardarArchivo();

    printf("Producto \"%s\" registrado correctamente con un precio de $%.2f.\n", nombre, precio);
    avisoCaducidad(n);
}

/* ---------- REQ003: Ver lista de productos ---------- */
void verLista(void)
{
    int i;

    printf("\n--- LISTA DE PRODUCTOS ---\n");

    if (totalProductos == 0)
    {
        printf("Todavia no hay productos registrados.\n");
        return;
    }

    printf("%-4s %-12s %-30s %10s\n", "No.", "CODIGO", "NOMBRE", "PRECIO");
    printf("-----------------------------------------------------------\n");
    for (i = 0; i < totalProductos; i++)
    {
        printf("%-4d %-12s %-30s %10.2f\n", i + 1, codigos[i], nombres[i], precios[i]);
        avisoCaducidad(i);
    }
    printf("-----------------------------------------------------------\n");
    printf("Total de productos registrados: %d\n", totalProductos);
}

/* ---------- REQ004: Modificar precio (solo con el codigo) ---------- */
void modificarPrecio(void)
{
    int pos;

    printf("\n--- MODIFICAR PRECIO ---\n");

    if (totalProductos == 0)
    {
        printf("No hay productos registrados. Regresando al menu.\n");
        return;
    }

    pos = buscarProducto();
    if (pos == -1)
    {
        printf("Regresando al menu.\n");
        return;
    }

    printf("Producto: \"%s\" | Precio actual: $%.2f\n", nombres[pos], precios[pos]);
    precios[pos] = leerPrecio("Nuevo precio (USD): ");
    guardarArchivo();

    printf("Precio de \"%s\" actualizado a $%.2f.\n", nombres[pos], precios[pos]);
}

/* ---------- REQ005: Gestion de productos (agregar y eliminar) ---------- */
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

/* Elimina un producto buscandolo solo por su codigo */
void eliminarProducto(void)
{
    int pos, i;

    printf("\n--- ELIMINAR PRODUCTO ---\n");

    if (totalProductos == 0)
    {
        printf("No hay productos registrados para eliminar.\n");
        return;
    }

    pos = buscarProducto();
    if (pos == -1)
    {
        printf("Regresando al menu.\n");
        return;
    }

    printf("Producto \"%s\" (codigo %s) eliminado correctamente.\n", nombres[pos], codigos[pos]);

    /* Corre los elementos para tapar el hueco */
    for (i = pos; i < totalProductos - 1; i++)
    {
        strcpy(codigos[i], codigos[i + 1]);
        strcpy(nombres[i], nombres[i + 1]);
        precios[i] = precios[i + 1];
        categorias[i] = categorias[i + 1];
        dias[i] = dias[i + 1];
        meses[i] = meses[i + 1];
        anios[i] = anios[i + 1];
    }
    totalProductos--;
    guardarArchivo();
}

/* ---------- Programa principal ---------- */
int main(void)
{
    int opcion;

    CREAR_CARPETA(CARPETA); /* si ya existe, no pasa nada */
    cargarArchivo();
    guardarReporte();       /* deja la lista ordenada al dia desde el inicio */
    mostrarPresentacion();  /* pantalla de bienvenida antes del menu */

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
                printf("\nGracias por usar Dorilocos. Hasta pronto!\n");
                break;
            default:
                printf("Opcion invalida. Elija un numero del 1 al 5.\n");
        }
    } while (opcion != 5);

    return 0;
}
