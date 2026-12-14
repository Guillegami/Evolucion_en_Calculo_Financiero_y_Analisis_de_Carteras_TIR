/* Equipo A02
    Alejandro Córdoba Ruiz
    Jorge Martinez Clavero
    Guillermo García de Miguel
*/
#include <iostream>
#include <cstdio>
#include <cmath>
#include <string.h>

#define MAXFONDOS 20
#define MAXOPERACIONES 100
#define MAX_CHAR 100

using namespace std;

/** Representa una fecha */
struct fecha
{
    int dia, mes, agno;
};
typedef struct fecha Fecha;


/** Representa una operación de compra o venta
    de un cierto número de participaciones del fondo
    cuyo identificador se almacena en el campo 'idFondo'. El número
    de unidades (participaciones) es positivo si la operación
    es una compra; es negativo si se trata de un venta.
    El campo 'precioUnidad' es el precio de compra/venta
    de cada participación en esta operación.
    El valor de la operación es el resultado, positivo
    o negativo, de multiplicar el número de participaciones
    por su precio.
*/
struct operacion
{
    int idFondo;
    Fecha fechaOperacion;
    double unidades, precioUnidad;
};
typedef struct operacion Operacion;


/** Representa un fondo de inversión
    cuyo identificador se almacena en el campo 'idFondo'.
    El nombre del fondo está en el campo 'nombreFondo'.
    El campo 'precio' es el precio de cada participación del fondo
    en la fecha 'fechaReferencia'
*/
struct fondo
{
    int idFondo;
    double precio;
    Fecha fechaReferencia;
    char nombreFondo[MAX_CHAR];
};
typedef struct fondo Fondo;


/** Representa una función cuya expresión analítica
    es la suma de una colección de términos de la forma
    C·z^t. El coeficiente C y el exponente t del término
    i-ésimo se almacenan en las correspondientes
    componentes de los arrays 'coeficiente' y 'exponente'.
*/
struct funcion
{
    int nTerminos;
    double coeficiente[MAXOPERACIONES+1];
    double exponente[MAXOPERACIONES+1];
};
typedef struct funcion Funcion;


/** Representa el nombre de un fondo junto
    con su TIR en una determinada fecha.
*/
struct tirFondo
{
    Fecha fecha;
    char fondo[MAX_CHAR];
    double tir;
};
typedef struct tirFondo TirFondo;


/** Determina si un año es o no bisiesto.

    Entradas: un entero (a>1700), el año (parámetro dato)
    Salidas:  true si y sólo si a representa un
        año bisiesto en el calendario gregoriano
        (resultado de la función).
*/
bool esBisiesto(int a);


/** Calcula el número de días de un año. Esto es,
    devuelve 366 si el año es bisiesto y 365 en otro caso.

    Entradas: un entero (a>1700), el año (parámetro dato)
    Salidas:  un entero, el número de días del año a
        según el calendario gregoriano (resultado de función).
*/
int diasAgno(int a);


/** Calcula el número de días de un mes en un año dado.

    Entradas: dos enteros, 1<=m<=12 (el mes) y a>1700 el año.
        (parámetros dato)
    Salidas:  un entero, el número de días del mes m en el
        año a según el calendario gregoriano (res. de función).
*/
int diasMes(int m, int a);


/** Dada una fecha, calcula la fracción de año que ha transcurrido
    desde el comienzo del año hasta las 00:00:00 horas del día
    que representa la fecha. Esto es, el número real (entre 0 y 1)
    que resulta al dividir el número de días desde el principio de
    año hasta el día de la fecha dividido por el número total de días
    del año.

    Entradas: una fecha válida (parámetro dato).
    Salidas:  un real, la fracción de año transcurrida hasta la fecha
        (resultado de función).
*/
double fraccionAgno(Fecha f);


/** Calcula el número de años transcurridos entre dos fechas.

    Entradas: dos fechas, f1 y f2, tales que f1 es anterior a f2
        (parámetros dato).
    Salidas:  un real, el número de años transcurridos entre las
        dos fechas (resultado de función).
*/
double agnosEntreDosFechas(Fecha f1, Fecha f2);


/** Dadas dos fechas, este subalgoritmo devuelve
    -1 si la primera es anterior a la segunda
    0 si las fechas son iguales y
    1 si la primera es posterior a la segunda.

    Entradas: dos fechas (parámetro dato)
    Salidas:  un entero, indicando cual es anterior (res. función).
*/
int fechaAnterior(Fecha f1, Fecha f2);


/** Dada una operación de compra/venta de unidades de un fondo,
    calcula el valor de la operación, que será
    positivo si se trata de una compra y negativo si es una venta.

    Entradas: una operación (parámetro dato)
    Salidas:  un real, el precio total de la operación (res. función).
*/
double calculaCapital(Operacion o);


/** Evalúa una función, representada por un dato de tipo Función,
    en un punto x.

    Entradas: una función, f, y un real x (parámetros dato)
    Salidas:  el real f(x)  (resultado de función).
*/
double evaluaFuncion(double x, Funcion f);


/** Dado un dato de tipo Funcion, calcula una de sus raíces en el
    intervalo [0,3].

    Entradas: un dato, f, de tipo Funcion (parámetro dato)
    Salidas:  un real en el intervalo [0,3] que es raíz de f
        (resultado de función).
*/
double calculaTIR(Funcion f);

/** Dado un puntero f a una estructura de tipo FILE que apunta a un fichero
    de texto tipo fFondo abierto para lectura, lee la información necesaria
    para construir un dato de tipo Fondo.

    Entradas: un puntero f (parámetro dato), una variable de tipo fondo
    donde se guardará los datos del fichero (parámetro resultado).
    Salidas:una variable de tipo fondo (resultado de la función).
*/
void leeFondo(FILE *f,Fondo &fon);

/** Dado un array de registros de tipo TirFondo así
    como su número de componentes, devuelve ese mismo
    array ordenado en orden creciente de fecha

    Entradas: un array de tipo TirFondo, un entero con el número de componentes (parámetro dato)
    Salidas: El anterior array ordenado de menor a mayor (dato-resultado)
*/
void ordenaCrecientePorFecha(TirFondo t[], int na);



int main()
{
    char nombreFich1[MAX_CHAR], nombreFich2[MAX_CHAR],nombreFich3[MAX_CHAR];
    int leer,j=0;
    double totalpart;
    Funcion aplicacion[MAXFONDOS];
    Fondo fondos;
    Operacion operaciones;
    TirFondo tirfondos[MAXFONDOS];
    FILE *fFondo, *fOperacion, *fSalida;


    printf("Introduzca el nombre del primer fichero de fondos: ");
    gets(nombreFich1);
    fFondo=fopen(nombreFich1,"r");
    if(fFondo==NULL){
        printf("Error al abrir el fichero \n");
        return 1;
    }
    else{
        printf("Introduzca el nombre del fichero de operaciones: ");
        gets(nombreFich2);
        fOperacion=fopen(nombreFich2,"rb");
        if(fOperacion==NULL){
            printf("Error al abrir el fichero \n");
            fclose(fFondo);
            return 1;
        }else{
            printf("Introduzca el nombre del fichero de salida: ");
            gets(nombreFich3);
            fSalida=fopen(nombreFich3,"w");
            leer=fread(&operaciones ,sizeof(Operacion),1,fOperacion);
            leeFondo(fFondo,fondos);
            while(j<MAXFONDOS && !feof(fFondo)){
                    totalpart=0;
                for(int i=0; fondos.idFondo==operaciones.idFondo && leer==1 && i<=MAXOPERACIONES; i++){
                    aplicacion[j].coeficiente[i]=calculaCapital(operaciones);
                    aplicacion[j].exponente[i]=agnosEntreDosFechas(operaciones.fechaOperacion,fondos.fechaReferencia);
                    aplicacion[j].nTerminos=i+1;
                    totalpart+=operaciones.unidades;
                    leer=fread(&operaciones ,sizeof(Operacion),1,fOperacion);
                }
                aplicacion[j].coeficiente[aplicacion[j].nTerminos]=-(totalpart*fondos.precio);
                aplicacion[j].exponente[aplicacion[j].nTerminos]=0;
                aplicacion[j].nTerminos++;
                tirfondos[j].tir=calculaTIR(aplicacion[j]);
                strcpy(tirfondos[j].fondo,fondos.nombreFondo);
                tirfondos[j].fecha=fondos.fechaReferencia;
                leeFondo(fFondo,fondos);
                j++;
            }
            ordenaCrecientePorFecha(tirfondos, j);
                if(fSalida==NULL){
                    printf("Error al abrir el fichero \n");
                    fclose(fFondo);
                    fclose(fOperacion);
                    return 1;
                }
                else{
                    for(int i=0; i<j; i++){
                        fprintf(fSalida, "%d/%d/%d %+.4f %s", tirfondos[i].fecha.dia,
                            tirfondos[i].fecha.mes,tirfondos[i].fecha.agno, tirfondos[i].tir, tirfondos[i].fondo);
                    }
                    fclose(fFondo);
                    fclose(fOperacion);
                    fclose(fSalida);
                }
        }
    }
return 0;
}


/** Determina si un año es o no bisiesto.
*/
bool esBisiesto(int a)
{
    return (a%400==0) || (a%4==0 && a%100!=0);
}


/** Calcula el número de días de un año. Esto es,
    devuelve 366 si el año es bisiesto y 365 en otro caso.
*/
int diasAgno(int a)
{
    if(esBisiesto(a)) return 366;
    else return 365;
}


/** Calcula el número de días de un mes en un año dado.
*/
int diasMes(int m, int a)
{
    switch(m)
    {
    case 2:
        if (esBisiesto(a)) return 29;
        else return 28;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    default:
        return 31;
    }
}


/** Dada una fecha, calcula la fracción de año que ha transcurrido
    desde el comienzo del año hasta el día que representa la fecha.
    Esto es, el número real (entre 0 y 1) que resulta al dividir
    el número de días desde el principio de año hasta el día de la
    fecha dividido por el número total de días del año.
*/
double fraccionAgno(Fecha f)
{
    double dias=f.dia-1;
    for(int i=1; i<f.mes; i++)
    {
        dias=dias+diasMes(i,f.agno);
    }
    return dias/diasAgno(f.agno);
}


/** Calcula el número de años transcurridos entre dos fechas.
*/
double agnosEntreDosFechas(Fecha f1, Fecha f2)
{
    return f2.agno-f1.agno+fraccionAgno(f2)-fraccionAgno(f1);
}


/** Determina si una fecha es anterior a otra
*/
int fechaAnterior(Fecha f1, Fecha f2)
{
    double diferencia=agnosEntreDosFechas(f1,f2);
    if (diferencia>0) return -1;
    else if(diferencia==0) return 0;
    else return 1;
}


/** Dada una operación de compra/venta de unidades de un producto
    financiero, calcula el valor de la operación, que será
    positivo si se trata de una compra y negativo si es una venta.
*/
double calculaCapital(Operacion o)
{
    return o.precioUnidad*o.unidades;
}


/** Evalúa una función, representada por un dato de tipo Función,
    en un punto x.
*/
double evaluaFuncion(double x, Funcion f)
{
    double b=0;
    for(int j=0; j<f.nTerminos; j++)
         b=b+f.coeficiente[j]*pow(x,f.exponente[j]);
    return b;
}


/** Dado un dato de tipo Funcion, calcula una de sus raíces en el
    intervalo [0,3].
*/
double calculaTIR(Funcion f)
{
    double inf = 0, fin = 3;
    const double eps = 1.0e-12;
    while (fin-inf>eps)
    {
        double med = (inf+fin)/2;
        double valor = evaluaFuncion(med, f);
        if (valor<0) inf = med;
        else if (valor>0) fin = med;
        else inf = fin = med;
    }
    return ((inf+fin)/2-1)*100;
}

/** Dado un puntero f a una estructura de tipo FILE que apunta a un fichero
    de texto tipo fFondo abierto para lectura, lee la información necesaria
    para construir un dato de tipo Fondo.
*/
void leeFondo(FILE *f,Fondo &fon){
  fscanf(f,"%d%d%d%d%lf", &fon.idFondo, &fon.fechaReferencia.dia,
        &fon.fechaReferencia.mes, &fon.fechaReferencia.agno, &fon.precio);
  fgets(fon.nombreFondo, MAX_CHAR, f);
}

/** Dado un array de registros de tipo TirFondo así
    como su número de componentes, devuelve ese mismo
    array ordenado en orden creciente de fecha.
*/
void ordenaCrecientePorFecha(TirFondo t[], int na){
    for(int i=1; i<na;i++){
        TirFondo aux = t[i];
        int j=i-1;
        while(j>=0 && (fechaAnterior(t[j].fecha,aux.fecha))==1){
          t[j+1]=t[j];
          j--;
        }
        t[j+1]=aux;
    }

}
