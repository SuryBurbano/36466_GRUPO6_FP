// Rober Campo - TALLER #1 - NRC: 36466
// PROGRAMA DE REGISTRO DE ESTUDIANTES DE LA ESPE (ID, NOMBRES Y CORREO INSTITUCIONAL)
// REQUISITOS FUNCIONALES: RF01 - RF08

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define CARPETA "ESTUDIANTE_CRUD"
#define ARCHIVO "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt"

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
int validarID(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);
void registrarEstudiante(void);

int main()
{
    char continuar;

    crearCarpeta();

    do
    {
        registrarEstudiante();

        printf("\nDesea registrar otro estudiante? (S/N): ");
        scanf(" %c", &continuar);
        limpiarBuffer();

    } while (continuar == 'S' || continuar == 's');

    printf("\nFin del programa.\n");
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
    int idValido;

    printf("\n========================================\n");
    printf("      REGISTRO DE ESTUDIANTE ESPE\n");
    printf("========================================\n");

    do
    {
        printf("Ingrese ID (Ej. L00007077): ");
        fgets(idTemp, sizeof(idTemp), stdin);
        idTemp[strcspn(idTemp, "\n")] = '\0';

        idValido = validarID(idTemp);
        if (!idValido)
            printf("ERROR: Formato de ID incorrecto.\n");

    } while (!idValido);

    strcpy(e.id, idTemp);

    printf("Ingrese apellidos: ");
    fgets(e.apellidos, sizeof(e.apellidos), stdin);
    e.apellidos[strcspn(e.apellidos, "\n")] = '\0';

    printf("Ingrese nombres: ");
    fgets(e.nombres, sizeof(e.nombres), stdin);
    e.nombres[strcspn(e.nombres, "\n")] = '\0';

    do
    {
        printf("Ingrese correo institucional: ");
        fgets(e.correo, sizeof(e.correo), stdin);
        e.correo[strcspn(e.correo, "\n")] = '\0';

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

    fprintf(archivo,
            "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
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
