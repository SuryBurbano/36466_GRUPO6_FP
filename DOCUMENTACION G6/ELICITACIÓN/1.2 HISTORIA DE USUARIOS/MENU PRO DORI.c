//Proyecto: Dorilocos - Registro de productos y precios
//Asignatura: Fundamentos de Programacion
//Carrera de Telecomunicaciones - Universidad de las Fuerzas Armadas ESPE
//Equipo: Moposita Luis, Campo Rober, Burbano Sury, Guacho Cesar
//Tutora: Ing. Jenny A. Ruiz R.
//Historias de usuario implementadas:
//REQ001 - Menu principal de Dorilocos
//REQ002 - Ingresar productos (codigo, nombre y precio)
//REQ003 - Ver lista de productos y precios
//REQ004 - Renovacion de precios
//REQ005 - Gestion de productos (agregar y eliminar
//Guardado en archivo:
//Los productos se guardan en la carpeta DORILOCOS_DATOS, dentro del
//archivo PRODUCTOS.txt (una linea por producto: codigo|nombre|precio).
//Al abrir el programa se cargan los productos guardados anteriormente.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Crear carpetas: Windows usa <direct.h>, otros sistemas usan <sys/stat.h> */
#ifdef _WIN32
    #include <direct.h>
    #define CREAR_CARPETA(ruta) _mkdir(ruta)
#else
    #include <sys/stat.h>
    #define CREAR_CARPETA(ruta) mkdir(ruta, 0777)
#endif

#define MAX_PRODUCTOS 100
#define LONG_CODIGO   20
#define LONG_NOMBRE   50

/* Carpeta y archivo donde se guardan los productos */
#define CARPETA "DORILOCOS_DATOS"
#define ARCHIVO "DORILOCOS_DATOS/PRODUCTOS.txt"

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
int   buscarProducto(void);
void  crearCarpeta(void);
void  cargarProductos(void);
void  guardarProductos(void);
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

/* ---------- Guardado en archivo ---------- */

/* Crea la carpeta de datos (si ya existe, no pasa nada) */
void crearCarpeta(void)
{
    CREAR_CARPETA(CARPETA);
}

/* Lee PRODUCTOS.txt y llena los arreglos al iniciar el programa */
void cargarProductos(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[200];
    char codigo[LONG_CODIGO];
    char nombre[LONG_NOMBRE];
    float precio;

    if (archivo == NULL)
        return; /* Aun no existe el archivo: se empieza sin productos */

    while (totalProductos < MAX_PRODUCTOS && fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (sscanf(linea, "%19[^|]|%49[^|]|%f", codigo, nombre, &precio) == 3)
        {
            strcpy(codigos[totalProductos], codigo);
            strcpy(nombres[totalProductos], nombre);
            precios[totalProductos] = precio;
            totalProductos++;
        }
    }

    fclose(archivo);

    if (totalProductos > 0)
        printf("Se cargaron %d producto(s) guardado(s) anteriormente.\n", totalProductos);
}

/* Escribe todos los productos en PRODUCTOS.txt (reemplaza el contenido anterior) */
void guardarProductos(void)
{
    FILE *archivo = fopen(ARCHIVO, "w");
    int i;

    if (archivo == NULL)
    {
        printf("ERROR: No se pudo guardar el archivo %s.\n", ARCHIVO);
        return;
    }

    for (i = 0; i < totalProductos; i++)
        fprintf(archivo, "%s|%s|%.2f\n", codigos[i], nombres[i], precios[i]);

    fclose(archivo);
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

    printf("\n--- REGISTRAR PRODUCTO ---\n");

    if (totalProductos >= MAX_PRODUCTOS)
    {
        printf("No hay espacio: se alcanzo el maximo de %d productos.\n", MAX_PRODUCTOS);
        return;
    }

    /* Codigo: no puede estar vacio, repetido ni llevar el simbolo | */
    while (1)
    {
        leerTexto("Codigo del producto: ", codigo, sizeof(codigo));
        if (codigo[0] == '\0')
            printf("El codigo no puede estar vacio. Intente de nuevo.\n");
        else if (strchr(codigo, '|') != NULL)
            printf("El codigo no puede llevar el simbolo |. Intente de nuevo.\n");
        else if (buscarPorCodigo(codigo) != -1)
            printf("Ese codigo ya esta registrado. Intente con otro.\n");
        else
            break;
    }

    /* Nombre: no puede estar vacio, repetido ni llevar el simbolo | */
    while (1)
    {
        leerTexto("Nombre del producto: ", nombre, sizeof(nombre));
        if (nombre[0] == '\0')
            printf("El nombre no puede estar vacio. Intente de nuevo.\n");
        else if (strchr(nombre, '|') != NULL)
            printf("El nombre no puede llevar el simbolo |. Intente de nuevo.\n");
        else if (buscarPorNombre(nombre) != -1)
            printf("Ese producto ya esta registrado. Intente con otro nombre.\n");
        else
            break;
    }

    /* Precio: debe ser mayor que 0 */
    precio = leerPrecio("Precio del producto (USD): ");

    /* Guardado en memoria */
    strcpy(codigos[totalProductos], codigo);
    strcpy(nombres[totalProductos], nombre);
    precios[totalProductos] = precio;
    totalProductos++;

    /* Guardado en el archivo */
    guardarProductos();

    printf("Producto \"%s\" registrado correctamente con un precio de $%.2f.\n", nombre, precio);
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
        printf("%-4d %-12s %-30s %10.2f\n", i + 1, codigos[i], nombres[i], precios[i]);
    printf("-----------------------------------------------------------\n");
    printf("Total de productos registrados: %d\n", totalProductos);
}

/* ---------- REQ004: Modificar precio (solo con el codigo) ---------- */
void modificarPrecio(void)
{
    int pos;
    float nuevoPrecio;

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
    nuevoPrecio = leerPrecio("Nuevo precio (USD): ");
    precios[pos] = nuevoPrecio;

    /* Guardado en el archivo */
    guardarProductos();

    printf("Precio de \"%s\" actualizado a $%.2f.\n", nombres[pos], nuevoPrecio);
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

    /* Reorganiza los datos: corre los elementos para tapar el hueco */
    for (i = pos; i < totalProductos - 1; i++)
    {
        strcpy(codigos[i], codigos[i + 1]);
        strcpy(nombres[i], nombres[i + 1]);
        precios[i] = precios[i + 1];
    }
    totalProductos--;

    /* Guardado en el archivo */
    guardarProductos();
}

/* ---------- Programa principal ---------- */
int main(void)
{
    int opcion;

    crearCarpeta();
    printf("Bienvenida a Dorilocos - Sistema de productos y precios\n");
    cargarProductos();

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
