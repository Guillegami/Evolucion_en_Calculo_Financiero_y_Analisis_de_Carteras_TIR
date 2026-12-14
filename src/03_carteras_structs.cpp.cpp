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

/** Representa una fecha
*/

struct fecha
{
    int dia, mes, agno;
};
typedef struct fecha Fecha;

/** Representa una operación de compra o venta
    de un cierto número de participaciones del fondo
    cuyo nombre se almacena en el campo 'fondo'. El número
    de unidades (participaciones)es positivo si la operación
    es una compra; es negativo si se trata de un venta.
    El campo 'precioUnidad' es el precio de compra/venta
    de cada participación en esta operación.
    El valor de la operación es el resultado, positivo
    o negativo, de multiplicar el número de participaciones
    por su precio.
*/

struct operacion
{
    char fondo[MAX_CHAR];
    Fecha fechaOperacion;
    double unidades, precioUnidad;
};
typedef struct operacion Operacion;

/** Representa una cartera de inversión. Esto es,
    las operaciones realizadas sobre una
    colección de fondos, que pueden ser distintos.
*/

struct cartera
{
    int nOperaciones;
    Operacion operacion[MAXOPERACIONES];
};
typedef struct cartera Cartera;

/** Representa una función cuya expresión analítica
    es la suma de una colección de términos de la forma
    C·z^t. El coeficiente C y el exponente t del término
    i-ésimo se almacenan en las correspondientes
    componentes de los arrays 'coeficientes' y 'exponente'.
*/

struct funcion
{
    int nTerminos;
    double coeficiente[MAXOPERACIONES+1];
    double exponente[MAXOPERACIONES+1];
};
typedef struct funcion Funcion;

/** Almacena el nombre de un fondo junto con su TIR.
*/

struct tirFondo
{
    char fondo[MAX_CHAR];
    double tir;
};
typedef struct tirFondo TirFondo;

//Funciones de fechas
/** Determina si un año es o no bisiesto.

    Entradas: un entero (a>1700), el año (parámetro dato)
    Salidas:  true si y sólo si a representa un
    año bisiesto en el calendario gregoriano
    (resultado de la función).
*/

bool esBisiesto(int a)
{
    return (a%400==0) || (a%4==0 && a%100!=0);
}
/** Calcula el número de días de una año. Esto es,
    devuelve 366 si el año es bisiesto y 365 en otro caso.

    Entradas: un entero (a>1700), el año (parámetro dato)
    Salidas:  un entero, el número de días del año a
    según el calendario gregoriano (resultado de función).
*/

int diasAgno(int a)
{
    if(esBisiesto(a))return 366;
    else return 365;
}
/** Calcula el número de días de un mes en un año dado.

    Entradas: dos enteros, 1<=m<=12 (el mes) y a>1700 el año.
    (parámetros dato)
    Salidas:  un entero, el número de días del mes m en el
    año a según el calendario gregoriano (res. de función).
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
    desde el comienzo del año hasta las 00:00:00 horas del día
    que representa la fecha. Esto es, el número real (entre 0 y 1)
    que resulta al dividir el número de días desde el principio de
    año hasta el día de la fecha dividido por el número total de días
    del año.

    Entradas: una fecha válida (parámetro dato).
    Salidas:  un real, la fracción de año transcurrida hasta la fecha
    (resultado de función).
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

/** Calcula el número de años transcurridos entre dos fechas. Se supone
    que la primera fecha es anterior a la segunda.
       Por ejemplo, los años transcurridos entre el 30/06/2001 y el
    30/06/2003 es exactamente 2.0 años. Sin embargo, entre el 30/07/2000
    y el 30/06/2003 han transcurrido 2,998615 años aproximadamente
    (la razón es que 2000 fue un año bisiesto). Y entre el 10/01/2001 y
    el 25/09/2003 transcurrieron 2,796849 años.

    Entradas: dos datos tipo fechas válidos. parámetros dato.
    Salidas: un número real que representa los años de distancia
    entre las dos fechas (resultado de la función).
*/

double agnosEntreDosFechas(Fecha f1, Fecha f2)
{
    return (f2.agno-f1.agno)+(fraccionAgno(f2)-fraccionAgno(f1));
}

/** Dada una operación de compra/venta de unidades de un fondo,
    calcula el valor de la operación, que será
    positivo si se trata de una compra y negativo si es una venta.

    Entradas: una operacion parámetro dato.
    Salidas: un real que representa el valor de una compra/venta (resultado función).
*/

double calculaCapital(Operacion o)
{
    return o.unidades*o.precioUnidad;
}

/** Evalúa una función, representada por un dato de tipo Función,
    en un punto x.

    Entradas:un real que representa z y una función (parámetros dato).
    Salidas:un real (resultado función).
*/

double evaluaFuncion(double x, const Funcion &z)
{
    double suma=0;
    for(int i=0; i<z.nTerminos; i++)
    {
        suma=z.coeficiente[i]*pow(x,z.exponente[i])+suma;
    }

    return suma;
}

/** Dado una cartera de inversión que contiene las operaciones de
    compra/venta de unidades de un ÚNICO fondo, así
    como el valor de la inversión en el fondo en una fecha de referencia,
    calcula los coeficientes y exponentes de la función F(z)
    necesaria para determinar el TIR del producto. Se supone que la
    fecha de referencia es posterior a la fecha de todas las operaciones.

    Entradas: la cartera, la fecha de referencia más un real
    que es el valor de referencia (Parámetros dato).
    Salidas: un dato de tipo Función (parámetro resultado).

*/
void encuentraFuncionTIR(const Cartera &c, Fecha f, double valor, Funcion &x)
{
    x.nTerminos=c.nOperaciones;
    for(int i=0; i<x.nTerminos; i++)
    {
        x.coeficiente[i]=calculaCapital(c.operacion[i]);
        x.exponente[i]=agnosEntreDosFechas(c.operacion[i].fechaOperacion, f);
    }
    x.coeficiente[x.nTerminos]=-valor;
    x.exponente[x.nTerminos]=0;
    x.nTerminos++;
}

/** Dado un dato de tipo Funcion, calcula una de sus raíces en el
    intervalo x\in[0,3].

    Entradas: La funcion de donde queremos calcular el Tir (parámetro dato).
    Salidas: El resultado para que la función de cero (resultado de la función).
*/

double calculaTIR(const Funcion &z)
{
    double a=0, b=3, n;
    double fx= evaluaFuncion(1.5,z);
    do
    {
        n=(b+a)/2;
        fx = evaluaFuncion(n,z);
        if(fx>0)
            b=n;
        else if(fx<0)
            a=n;
    }
    while((b-a)>1.0e-9);
    return (n-1)*100;

}

/** Dado un dato de tipo Cartera, que contiene las operaciones
    realizadas sobre posiblemente varios fondos, crea otro
    dato de tipo Cartera que sólo contiene las operaciones sobre
    un fondo dado.

    Entradas:La cartera de donde sacaremos los fondos que queremos y
    el nombre del fondo que queremos seleccionar (parámetros dato).
    Salidas:Una cartera con los fondos que queremos (resultado función).
*/

Cartera creaCarteraFondo( Cartera c, const char fondo[])
{
    Cartera cart;
    cart.nOperaciones=0;
    for(int i=0; i<c.nOperaciones; i++)
    {

        if(strcmp(c.operacion[i].fondo,fondo)==0)
        {
            cart.operacion[cart.nOperaciones]=c.operacion[i];
            cart.nOperaciones=cart.nOperaciones+1;
        }
    }
    return cart;
}

/** Muestra en pantalla los nombres de los fondos y su TIR contenidos
    en las primeras componentes de un array.

    Entradas:El array de TirFondo que queremos decir y el tamaño en naturales
    del array introducido(parámetros dato).
    Salidas:por pantalla que indica el fondo con su TIR.
*/

void muestraFondosyTIR(const TirFondo x[], int n)
{
    for(int i=0; i<n; i++)
    {
        cout<<"El tir del fondo "<<x[i].fondo<<" es "<<x[i].tir<<" por ciento"<<endl;
    }
}

/** Dado un array cuyas componentes son de tipo TirFondo, encuentra
    la que contiene el valor máximo en el campo tir.

    Entradas: un array TirFondo y un entero de su tamaño (parámetros dato) .
    Salidas:un entero que indica el índice del mejor fondo (resultado función).
*/

int encuentraMejorFondo(const TirFondo x[], int n)
{
    double mayortir=x[0].tir;
    int indicemejorfondo=0;
    for(int i=1; i<n; i++)
    {
        if(mayortir<x[i].tir)
        {
            indicemejorfondo=i;
        }
    }
    return indicemejorfondo;
}

int main()
{
    //Juego de pruebas 1

    int nFondos=3;
    char fondo[MAXFONDOS][MAX_CHAR]= {"Vanguard Global Fund EUR Acc",
                                      "Vanguard Emerging Markets Fund USD Acc",
                                      "Amundi Index MSCI World AE-C"
                                     };
    double valorRef[MAXFONDOS]= {6600, 2.3, 2};
    Fecha fechaRef= {1, 1, 2021};
    Cartera cart=
    {
        8,
        {
            {"Vanguard Global Fund EUR Acc", {1,1,2018}, 100, 10},
            {"Vanguard Emerging Markets Fund USD Acc", {1,1,2018}, 1, 1},
            {"Vanguard Global Fund EUR Acc", {1,1,2019}, 100, 20},
            {"Amundi Index MSCI World AE-C", {1,1,2019}, 3, 6.1},
            {"Vanguard Emerging Markets Fund USD Acc", {1,1,2019}, 2, 1},
            {"Vanguard Global Fund EUR Acc", {1,1,2020}, 100, 30},
            {"Vanguard Emerging Markets Fund USD Acc", {1,1,2020}, -1, 1.3},
            {"Amundi Index MSCI World AE-C", {1,1,2020}, -2, 6.5}
        }
    };


    //Juego de pruebas 2
    /* int nFondos=2;
     char fondo[MAXFONDOS][MAX_CHAR]=
     {
         "Amundi Index MSCI World AE-C",
         "Amundi Index Msci Emerging Markets Ae-C"
     };
     double valorRef[MAXFONDOS]= {2144.56, 1040.76};
     Fecha fechaRef = {24, 11, 2021};
     Cartera cart=
     {
         16,
         {
             {"Amundi Index MSCI World AE-C", {8,1,2020}, 1, 195.26},
             {"Amundi Index MSCI World AE-C", {6,4,2020}, 1, 160.45},
             {"Amundi Index MSCI World AE-C", {7,7,2020}, 1, 183.74},
             {"Amundi Index MSCI World AE-C", {6,10,2020}, 1, 187.66},
             {"Amundi Index MSCI World AE-C", {7,1,2021}, 1, 207.51},
             {"Amundi Index MSCI World AE-C", {8,4,2021}, 1, 227.37},
             {"Amundi Index MSCI World AE-C", {6,7,2021}, 1, 241.05},
             {"Amundi Index MSCI World AE-C", {5,10,2021}, 1, 244.43},
             {"Amundi Index Msci Emerging Markets Ae-C", {9,1,2020}, 1, 158.35},
             {"Amundi Index Msci Emerging Markets Ae-C", {6,4,2020}, 1, 148.35},
             {"Amundi Index Msci Emerging Markets Ae-C", {6,7,2020}, -1, 142.50},
             {"Amundi Index Msci Emerging Markets Ae-C", {6,10,2020}, 1, 142.14},
             {"Amundi Index Msci Emerging Markets Ae-C", {7,1,2021}, 1, 164.45},
             {"Amundi Index Msci Emerging Markets Ae-C", {8,4,2021}, -1, 173.13},
             {"Amundi Index Msci Emerging Markets Ae-C", {6,7,2021}, 1, 175.98},
             {"Amundi Index Msci Emerging Markets Ae-C", {5,10,2021}, 1, 164.91},
         }
     };*/
    Funcion x;
    cartera c;
    TirFondo tirx[MAXFONDOS];
    for(int i=0; i<nFondos; i++)
    {
        c=creaCarteraFondo(cart,fondo[i]);
        encuentraFuncionTIR(c, fechaRef, valorRef[i],x);
        tirx[i].tir=calculaTIR(x);
        strcpy(tirx[i].fondo, fondo[i]);
    }
    muestraFondosyTIR(tirx,nFondos);
    int mejor=encuentraMejorFondo(tirx,nFondos);
    cout<<endl<<"El mejor fondo es "<<tirx[mejor].fondo<<" y su tir es "<<tirx[mejor].tir<<endl;

    return 0;
}
