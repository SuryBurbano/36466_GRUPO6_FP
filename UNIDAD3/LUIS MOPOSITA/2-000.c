//LUIS MOPOSITA - TALLER #1 - NRC: 36466
// PROGRAMA DE REGISTRO DE LOS ESTUDIANTES DE LA ESPE: ID, NOMBRES Y CORREO INSTITUCIONAL
// REQUISITOS FUNCIONALES: RF01 - RF08 (mas buscar, actualizar y eliminar)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>
#include <windows.h>

#define CARPETA "ESTUDIANTE"
#define ARCHIVO "ESTUDIANTE/ESTUDIANTE.txt"
#define TEMPORAL "ESTUDIANTE/temp.txt"
#define FORMATO_LECTURA "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]"
#define FORMATO_ESCRITURA "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n"

typedef struct
{
    char id[10];
    char apellidos[50];
    char nombres[50];
    char correo[80];
    float notaP1;
    float notaP2;
    float notaP3;
    float promedio;
    char estado[15];
} Estudiante;

void crearCarpeta(void);
void limpiarBuffer(void);
void leerTexto(char destino[], int tam);
int validarID(char id[]);
int idRepetido(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);
void registrarEstudiante(void);
void listarEstudiantes(void);
void buscarEstudiante(void);
void actualizarEstudiante(void);
void eliminarEstudiante(void);

int main()
{
    int opcion;

    crearCarpeta();

    do
    {
        printf("\n========================================\n");
        printf("         CRUD ESTUDIANTES ESPE\n");
        printf("========================================\n");
        printf("1. Registrar estudiante\n");
        printf("2. Listar estudiantes\n");
        printf("3. Buscar estudiante\n");
        printf("4. Actualizar estudiante\n");
        printf("5. Eliminar estudiante\n");
        printf("6. Salir\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1)
        {
            opcion = 0;
        }
        limpiarBuffer();

        switch (opcion)
        {
        case 1:
            registrarEstudiante();
            break;
        case 2:
            listarEstudiantes();
            break;
        case 3:
            buscarEstudiante();
            break;
        case 4:
            actualizarEstudiante();
            break;
        case 5:
            eliminarEstudiante();
            break;
        case 6:
            printf("\nFinalizando programa...\n");
            break;
        default:
            printf("\nERROR: Opcion no valida. Intente nuevamente.\n");
        }

    } while (opcion != 6);

    return 0;
}

void crearCarpeta(void)
{
    _mkdir(CARPETA);
}

void limpiarBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

// Lee una linea completa (con espacios) y quita el salto de linea
void leerTexto(char destino[], int tam)
{
    if (fgets(destino, tam, stdin) == NULL)
    {
        destino[0] = '\0';
        return;
    }
    destino[strcspn(destino, "\n")] = '\0';
}

int validarID(char id[])
{
    int i;

    if (strlen(id) != 9)
        return 0;

    if (id[0] != 'L' && id[0] != 'l')
        return 0;

    for (i = 1; i < 9; i++)
    {
        if (!isdigit((unsigned char)id[i]))
            return 0;
    }

    id[0] = 'L';
    return 1;
}

int idRepetido(char id[])
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[300];
    char idArchivo[10];

    if (archivo == NULL)
        return 0;

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (sscanf(linea, "%9[^|]", idArchivo) == 1)
        {
            if (strcmp(id, idArchivo) == 0)
            {
                fclose(archivo);
                return 1;
            }
        }
    }

    fclose(archivo);
    return 0;
}

int validarCorreo(char correo[])
{
    char dominio[] = "@espe.edu.ec";
    int lc = strlen(correo);
    int ld = strlen(dominio);

    if (lc <= ld)
        return 0;

    return strcmp(correo + lc - ld, dominio) == 0;
}

float ingresarNota(char mensaje[])
{
    float nota;

    do
    {
        printf("%s", mensaje);
        if (scanf("%f", &nota) != 1)
            nota = -1;
        limpiarBuffer();

        if (nota < 0 || nota > 20)
            printf("ERROR: La nota debe estar entre 0 y 20.\n");

    } while (nota < 0 || nota > 20);

    return nota;
}

void calcularPromedio(Estudiante *e)
{
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0;

    if (e->promedio >= 14)
        strcpy(e->estado, "APROBADO");
    else
        strcpy(e->estado, "NO APROBADO");
}

void registrarEstudiante(void)
{
    FILE *archivo;
    Estudiante e;
    char idTemp[40];
    int valido = 0;

    printf("\n========================================\n");
    printf("       REGISTRAR ESTUDIANTE ESPE\n");
    printf("========================================\n");

    do
    {
        printf("Ingrese ID Ej. L00007077: ");
        leerTexto(idTemp, sizeof(idTemp));

        if (!validarID(idTemp))
        {
            printf("ERROR: Formato de ID incorrecto.\n");
        }
        else if (idRepetido(idTemp))
        {
            printf("\n----------------------------------------\n");
            printf("|    ALERTA: EL CODIGO YA EXISTE       |\n");
            printf("| El ID %s ya fue registrado.     |\n", idTemp);
            printf("----------------------------------------\n\n");
            MessageBoxA(NULL,
                        "El codigo (ID) ingresado ya se encuentra registrado en el archivo.",
                        "Codigo Repetido",
                        MB_OK | MB_ICONWARNING);
        }
        else
        {
            valido = 1;
        }

    } while (!valido);

    strcpy(e.id, idTemp);

    printf("Ingrese apellidos: ");
    leerTexto(e.apellidos, sizeof(e.apellidos));

    printf("Ingrese nombres: ");
    leerTexto(e.nombres, sizeof(e.nombres));

    do
    {
        printf("Ingrese correo institucional: ");
        leerTexto(e.correo, sizeof(e.correo));

        if (!validarCorreo(e.correo))
            printf("ERROR: El correo debe terminar en @espe.edu.ec\n");

    } while (!validarCorreo(e.correo));

    e.notaP1 = ingresarNota("Ingrese Nota P1: ");
    e.notaP2 = ingresarNota("Ingrese Nota P2: ");
    e.notaP3 = ingresarNota("Ingrese Nota P3: ");

    calcularPromedio(&e);

    printf("\nPromedio: %.2f\n", e.promedio);
    printf("Estado  : %s\n", e.estado);

    archivo = fopen(ARCHIVO, "a");

    if (archivo == NULL)
    {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo, FORMATO_ESCRITURA,
            e.id,
            e.apellidos,
            e.nombres,
            e.correo,
            e.notaP1,
            e.notaP2,
            e.notaP3,
            e.promedio,
            e.estado);

    fclose(archivo);

    printf("Registro guardado correctamente.\n");
}

void listarEstudiantes(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[300];
    Estudiante e;
    int contador = 0;

    printf("\n========================================\n");
    printf("         LISTADO DE ESTUDIANTES\n");
    printf("========================================\n");

    if (archivo == NULL)
    {
        printf("No hay registros disponibles.\n");
        return;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        linea[strcspn(linea, "\n")] = '\0';

        if (sscanf(linea, FORMATO_LECTURA,
                   e.id, e.apellidos, e.nombres, e.correo,
                   &e.notaP1, &e.notaP2, &e.notaP3, &e.promedio, e.estado) == 9)
        {
            contador++;
            printf("%d. [%s] %s %s | Correo: %s | Prom: %.2f (%s)\n",
                   contador, e.id, e.apellidos, e.nombres, e.correo, e.promedio, e.estado);
        }
    }

    if (contador == 0)
        printf("El archivo esta vacio.\n");

    fclose(archivo);
}

void buscarEstudiante(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[300], idBuscar[40];
    Estudiante e;
    int encontrado = 0;

    printf("\n========================================\n");
    printf("           BUSCAR ESTUDIANTE\n");
    printf("========================================\n");

    if (archivo == NULL)
    {
        printf("No hay registros disponibles.\n");
        return;
    }

    printf("Ingrese ID a buscar (Ej. L00007077): ");
    leerTexto(idBuscar, sizeof(idBuscar));
    if (idBuscar[0] == 'l')
        idBuscar[0] = 'L';

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        linea[strcspn(linea, "\n")] = '\0';

        if (sscanf(linea, FORMATO_LECTURA,
                   e.id, e.apellidos, e.nombres, e.correo,
                   &e.notaP1, &e.notaP2, &e.notaP3, &e.promedio, e.estado) == 9)
        {
            if (strcmp(e.id, idBuscar) == 0)
            {
                printf("\nEstudiante encontrado:\n");
                printf("ID       : %s\n", e.id);
                printf("Apellidos: %s\n", e.apellidos);
                printf("Nombres  : %s\n", e.nombres);
                printf("Correo   : %s\n", e.correo);
                printf("Notas    : P1=%.2f | P2=%.2f | P3=%.2f\n", e.notaP1, e.notaP2, e.notaP3);
                printf("Promedio : %.2f (%s)\n", e.promedio, e.estado);
                encontrado = 1;
                break;
            }
        }
    }

    if (!encontrado)
        printf("No se encontro ningun estudiante con el ID %s.\n", idBuscar);

    fclose(archivo);
}

void actualizarEstudiante(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    FILE *temp;
    char linea[300], idBuscar[40];
    Estudiante e;
    int encontrado = 0;

    printf("\n========================================\n");
    printf("         ACTUALIZAR ESTUDIANTE\n");
    printf("========================================\n");

    if (archivo == NULL)
    {
        printf("No hay registros disponibles.\n");
        return;
    }

    temp = fopen(TEMPORAL, "w");
    if (temp == NULL)
    {
        fclose(archivo);
        printf("ERROR: No se pudo crear archivo temporal.\n");
        return;
    }

    printf("Ingrese ID del estudiante a actualizar: ");
    leerTexto(idBuscar, sizeof(idBuscar));
    if (idBuscar[0] == 'l')
        idBuscar[0] = 'L';

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        linea[strcspn(linea, "\n")] = '\0';

        if (sscanf(linea, FORMATO_LECTURA,
                   e.id, e.apellidos, e.nombres, e.correo,
                   &e.notaP1, &e.notaP2, &e.notaP3, &e.promedio, e.estado) == 9)
        {
            if (strcmp(e.id, idBuscar) == 0)
            {
                encontrado = 1;

                printf("Registro actual: %s %s (Prom: %.2f)\n", e.apellidos, e.nombres, e.promedio);

                printf("Ingrese nuevos apellidos: ");
                leerTexto(e.apellidos, sizeof(e.apellidos));

                printf("Ingrese nuevos nombres: ");
                leerTexto(e.nombres, sizeof(e.nombres));

                do
                {
                    printf("Ingrese nuevo correo institucional: ");
                    leerTexto(e.correo, sizeof(e.correo));

                    if (!validarCorreo(e.correo))
                        printf("ERROR: El correo debe terminar en @espe.edu.ec\n");

                } while (!validarCorreo(e.correo));

                e.notaP1 = ingresarNota("Ingrese nueva Nota P1: ");
                e.notaP2 = ingresarNota("Ingrese nueva Nota P2: ");
                e.notaP3 = ingresarNota("Ingrese nueva Nota P3: ");

                calcularPromedio(&e);
            }

            fprintf(temp, FORMATO_ESCRITURA,
                    e.id, e.apellidos, e.nombres, e.correo,
                    e.notaP1, e.notaP2, e.notaP3, e.promedio, e.estado);
        }
    }

    fclose(archivo);
    fclose(temp);

    remove(ARCHIVO);
    rename(TEMPORAL, ARCHIVO);

    if (encontrado)
        printf("Estudiante actualizado correctamente.\n");
    else
        printf("No se encontro el ID %s.\n", idBuscar);
}

void eliminarEstudiante(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    FILE *temp;
    char linea[300], idBuscar[40];
    Estudiante e;
    int encontrado = 0;

    printf("\n========================================\n");
    printf("          ELIMINAR ESTUDIANTE\n");
    printf("========================================\n");

    if (archivo == NULL)
    {
        printf("No hay registros disponibles.\n");
        return;
    }

    temp = fopen(TEMPORAL, "w");
    if (temp == NULL)
    {
        fclose(archivo);
        printf("ERROR: No se pudo crear archivo temporal.\n");
        return;
    }

    printf("Ingrese ID del estudiante a eliminar: ");
    leerTexto(idBuscar, sizeof(idBuscar));
    if (idBuscar[0] == 'l')
        idBuscar[0] = 'L';

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        linea[strcspn(linea, "\n")] = '\0';

        if (sscanf(linea, FORMATO_LECTURA,
                   e.id, e.apellidos, e.nombres, e.correo,
                   &e.notaP1, &e.notaP2, &e.notaP3, &e.promedio, e.estado) == 9)
        {
            if (strcmp(e.id, idBuscar) == 0)
            {
                encontrado = 1;
                continue; // Omite escribir este registro en el archivo temporal
            }

            fprintf(temp, FORMATO_ESCRITURA,
                    e.id, e.apellidos, e.nombres, e.correo,
                    e.notaP1, e.notaP2, e.notaP3, e.promedio, e.estado);
        }
    }

    fclose(archivo);
    fclose(temp);

    remove(ARCHIVO);
    rename(TEMPORAL, ARCHIVO);

    if (encontrado)
        printf("Estudiante eliminado correctamente.\n");
    else
        printf("No se encontro el ID %s.\n", idBuscar);
}
