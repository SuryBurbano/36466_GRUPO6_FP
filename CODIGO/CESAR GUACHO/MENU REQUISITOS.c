//El programa debera recibir el dibujo de una letra en una matriz 8x8
//de unos y ceros, lo compara con las letras de una tabla y
//muestra la que mas se parece.

//Materia : Fundamentos de programacion (NRC 36466)
//Docente : Ing. Jenny Ruiz

//Integrantes:
//- Rober Campo     (RF1, RF2)
//- Luis Moposita   (RF3, RF4)
//- Sury Burbano    (RF5, RF6)
//- Cesar Guacho    (RF7, RF8)

#include <stdio.h>

/* RF1 y RF2: Cada letra es un codigo y una matriz 8x8 (Rober) */
struct letras
{
    char cod_ASCII;
    int mptos[8][8];
};

/* RF3: Recibe la matriz a identificar y la tabla (Luis) */
char busca_caracter(int mp[8][8], struct letras tab_let[27])
{
    int i, j, k;
    int contador;
    int max = -1;
    char caracter = ' ';

    /* RF4: Recorre las 27 letras y sus 64 casillas (Luis) */
    for (k = 0; k < 27; k++)
    {
        if (tab_let[k].cod_ASCII == 0)
            continue;   /* salta las posiciones sin letra cargada */

        contador = 0;   /* RF5: Cuenta las coincidencias (Sury) */
        for (i = 0; i < 8; i++)
        {
            for (j = 0; j < 8; j++)
            {
                if (mp[i][j] == tab_let[k].mptos[i][j])
                    contador++;
            }
        }

        /* RF6: Guarda la mejor coincidencia (Sury) */
        if (contador > max)
        {
            max = contador;
            caracter = tab_let[k].cod_ASCII;
        }
    }

    /* RF7: Devuelve el resultado (Cesar) */
    return caracter;
}

/* RF8: Resumen del programa (Cesar): pide la matriz, la valida,
   llama a busca_caracter y muestra la letra y su ASCII.
   Programa de prueba: solo carga 2 letras; las demas quedan en cero */
int main(void)
{
    struct letras tab_let[27] = {
        {'a', {{0,0,1,1,1,1,0,0},
               {0,1,0,0,0,0,1,0},
               {0,0,0,0,0,0,1,0},
               {0,0,1,1,1,1,0,0},
               {0,1,0,0,0,0,1,0},
               {1,0,0,0,0,0,1,0},
               {0,1,0,0,0,0,1,0},
               {0,0,1,1,1,1,0,1}}},
        {'c', {{0,0,1,1,1,1,0,0},
               {0,1,0,0,0,0,1,0},
               {1,0,0,0,0,0,0,0},
               {1,0,0,0,0,0,0,0},
               {1,0,0,0,0,0,0,0},
               {1,0,0,0,0,0,0,0},
               {0,1,0,0,0,0,1,0},
               {0,0,1,1,1,1,0,0}}}
    };
    int mp[8][8];
    int i, j;
    char resultado;

    printf("Ingrese la matriz 8x8 (64 numeros, 0 o 1):\n");
    for (i = 0; i < 8; i++)
    {
        for (j = 0; j < 8; j++)
        {
            if (scanf("%d", &mp[i][j]) != 1 || (mp[i][j] != 0 && mp[i][j] != 1))
            {
                printf("Dato no valido\n");
                return 1;
            }
        }
    }

    resultado = busca_caracter(mp, tab_let);
    printf("La letra que mas se parece es: %c (ASCII %d)\n", resultado, resultado);
    return 0;
}
