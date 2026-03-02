#include <stdio.h>
#include <string.h>

#define PARCIALES 3
#define MATERIAS 4
#define MAX_ALUMNOS 40
#define APROBACION 6.0

int main()
{
    int numAlumnos;
    int opcion;

    printf("Ingrese la cantidad de alumnos (max %d): ", MAX_ALUMNOS);
    scanf("%d", &numAlumnos);

    while (numAlumnos <= 0 || numAlumnos > MAX_ALUMNOS)
    {
        printf("Cantidad invalida. Ingrese nuevamente: ");
        scanf("%d", &numAlumnos);
    }

    float calificaciones[PARCIALES][MATERIAS][MAX_ALUMNOS] = {0};
    char nombres[MAX_ALUMNOS][50] = {""};
    char materias[MATERIAS][30] = {""};
    char estatus[MAX_ALUMNOS] = {'R'};

    int p, m, a;
    int nombresCapturados = 0;
    int materiasCapturadas = 0;

    do
    {
        printf("\n========= MENU =========\n");
        printf("1. Capturar nombres de alumnos\n");
        printf("2. Capturar nombres de materias\n");
        printf("3. Capturar calificaciones\n");
        printf("4. Mostrar tabla\n");
        printf("5. Modificar calificacion\n");
        printf("6. Calcular promedios\n");
        printf("7. Maximo y minimo por parcial\n");
        printf("0. Salir\n");
        printf("Seleccione opcion: ");
        scanf("%d", &opcion);

        switch (opcion)
        {
        case 1:
            for (a = 0; a < numAlumnos; a++)
            {
                printf("Nombre del alumno %d: ", a + 1);
                scanf("%49s", nombres[a]);
            }
            nombresCapturados = 1;
            break;

        case 2:
            for (m = 0; m < MATERIAS; m++)
            {
                printf("Nombre de la materia %d: ", m + 1);
                scanf("%29s", materias[m]);
            }
            materiasCapturadas = 1;
            break;

        case 3:
            if (!nombresCapturados || !materiasCapturadas)
            {
                printf("Primero capture nombres de alumnos y materias.\n");
                break;
            }

            for (p = 0; p < PARCIALES; p++)
            {
                for (m = 0; m < MATERIAS; m++)
                {
                    for (a = 0; a < numAlumnos; a++)
                    {
                        do
                        {
                            printf("Parcial %d - %s - %s: ",
                                   p + 1, materias[m], nombres[a]);

                            scanf("%f", &calificaciones[p][m][a]);

                            if (calificaciones[p][m][a] < 0.0 ||
                                calificaciones[p][m][a] > 10.0)
                                printf("Calificacion invalida (0-10)\n");

                        } while (calificaciones[p][m][a] < 0.0 ||
                                 calificaciones[p][m][a] > 10.0);
                    }
                }
            }
            break;

        case 4:
            if (!nombresCapturados || !materiasCapturadas)
            {
                printf("No hay datos para mostrar.\n");
                break;
            }

            for (p = 0; p < PARCIALES; p++)
            {
                printf("\n====== PARCIAL %d ======\n", p + 1);

                for (m = 0; m < MATERIAS; m++)
                {
                    printf("\nMateria: %s\n", materias[m]);

                    for (a = 0; a < numAlumnos; a++)
                    {
                        printf("Alumno: %-15s Calificacion: %.2f\n",
                               nombres[a],
                               calificaciones[p][m][a]);
                    }
                }
            }
            break;

        case 5:
            if (!nombresCapturados || !materiasCapturadas)
            {
                printf("Primero capture datos.\n");
                break;
            }

            printf("Ingrese parcial (1-3): ");
            scanf("%d", &p);

            printf("Ingrese materia (1-4): ");
            scanf("%d", &m);

            printf("Ingrese alumno (1-%d): ", numAlumnos);
            scanf("%d", &a);

            if (p < 1 || p > PARCIALES ||
                m < 1 || m > MATERIAS ||
                a < 1 || a > numAlumnos)
            {
                printf("Indices fuera de rango.\n");
                break;
            }

            do
            {
                printf("Nueva calificacion: ");
                scanf("%f", &calificaciones[p - 1][m - 1][a - 1]);

                if (calificaciones[p - 1][m - 1][a - 1] < 0.0 ||
                    calificaciones[p - 1][m - 1][a - 1] > 10.0)
                    printf("Calificacion invalida (0-10)\n");

            } while (calificaciones[p - 1][m - 1][a - 1] < 0.0 ||
                     calificaciones[p - 1][m - 1][a - 1] > 10.0);

            printf("Calificacion modificada correctamente.\n");
            break;

        case 6:
        {
            if (!nombresCapturados)
            {
                printf("No hay alumnos registrados.\n");
                break;
            }

            printf("\n=== PROMEDIOS POR ALUMNO ===\n");

            for (a = 0; a < numAlumnos; a++)
            {
                float suma = 0;
                int contador = 0;

                for (p = 0; p < PARCIALES; p++)
                {
                    for (m = 0; m < MATERIAS; m++)
                    {
                        suma += calificaciones[p][m][a];
                        contador++;
                    }
                }

                float promedioAlumno = (contador > 0) ? suma / contador : 0;

                estatus[a] = (promedioAlumno >= APROBACION) ? 'A' : 'R';

                printf("Alumno: %-15s Promedio: %.2f Estatus: %c\n",
                       nombres[a], promedioAlumno, estatus[a]);
            }

            printf("\n=== PROMEDIOS POR MATERIA (POR PARCIAL) ===\n");

            for (p = 0; p < PARCIALES; p++)
            {
                for (m = 0; m < MATERIAS; m++)
                {
                    float suma = 0;

                    for (a = 0; a < numAlumnos; a++)
                        suma += calificaciones[p][m][a];

                    float promedioMateria = (numAlumnos > 0) ? suma / numAlumnos : 0;

                    printf("Parcial %d | Materia: %-10s | Promedio: %.2f\n",
                           p + 1, materias[m], promedioMateria);
                }
            }

            break;
        }

        case 7:
            if (!nombresCapturados || !materiasCapturadas)
            {
                printf("No hay datos suficientes.\n");
                break;
            }

            for (p = 0; p < PARCIALES; p++)
            {
                float max = calificaciones[p][0][0];
                float min = calificaciones[p][0][0];
                int maxM = 0, maxA = 0, minM = 0, minA = 0;

                for (m = 0; m < MATERIAS; m++)
                {
                    for (a = 0; a < numAlumnos; a++)
                    {
                        if (calificaciones[p][m][a] > max)
                        {
                            max = calificaciones[p][m][a];
                            maxM = m;
                            maxA = a;
                        }

                        if (calificaciones[p][m][a] < min)
                        {
                            min = calificaciones[p][m][a];
                            minM = m;
                            minA = a;
                        }
                    }
                }

                printf("\nParcial %d\n", p + 1);
                printf("Maximo: %.2f | Materia: %s | Alumno: %s\n",
                       max, materias[maxM], nombres[maxA]);
                printf("Minimo: %.2f | Materia: %s | Alumno: %s\n",
                       min, materias[minM], nombres[minA]);
            }
            break;

        case 0:
            printf("Saliendo del programa...\n");
            break;

        default:
            printf("Opcion invalida.\n");
        }

    } while (opcion != 0);

    return 0;
}