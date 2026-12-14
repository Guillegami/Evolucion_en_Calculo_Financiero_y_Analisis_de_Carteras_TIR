/*Equipo A2
Trabajo hecho por:
Jorge Martinez Clavero
Alejandro Córdoba Ruiz
Guillermo Gracía de Miguel.*/

/*Datos de entrada: Un real (cIndependencia) que pide el capital de independencia y un entero (t) para saber el número de años*/
/*Datos de salida: Por cada año transcurrido mostramos por pantalla el interés producido (interes, de tipo real) en ese periodo
y el capital final (cFinal, de tipo real) del propio año. Además también indicamos el año que se consigue la independencia financiera
(posindependencia, de tipo entero) y por último el TIR (r, de tipo real).*/
#include <iostream>
#include <math.h>

using namespace std;

int main()
{
    //La sentencia siguiente interpreta correctamente las eñes y las vocales
    //con tilde que escribimos en las cadenas que escribimos en nuestro código.
    setlocale(LC_CTYPE, "spanish");

    //La sentencia siguiente establece que cout escriba los números con 8
    //dígitos significativos (si no se indica nada se escriben con 6 dígitos).
    cout.precision(8);

    //Juego de pruebas 1.
    //9% de rentabilidad anual todos los años
    //El primer año se aportaron 10.000 euros.
    //El resto de los años, 4.000 euros cada año
    /*    const int MAX_A=30;
        double c[MAX_A] = {10000, 4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000,
                           4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000,
                           4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000
                          };
        double tasaInteres[MAX_A] = {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
                                     9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9
                                    };
    */
    //Juego de pruebas 2. Rentabilidades del índice MSCI World con reinversión de
    //dividendos. Desde el 31/12/1969 al 31/12/2019
    const int MAX_A=50;
    double c[MAX_A]= {250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250,
                      250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250,
                      250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250,
                      250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250
                     };
    double tasaInteres[MAX_A]=
    {
        -1.98,  19.56,  23.55, -14.51, -24.48,  34.50,  14.71,   2.00,  18.22,
            12.67,  27.72,  -3.3,   11.27,  23.28,   5.77,  41.77,  42.80,  16.76,
            23.95,  17.19, -16.52,  18.97,  -4.66,  23.13,   5.58,  21.32,  14.00,
            16.23,  24.80,  25.34, -12.92, -16.52, -19.54,  33.76,  15.25,  10.02,
            20.65,   9.57, -40.33,  30.79,  12.34,  -5.02,  16.54,  27.37,   5.5,
            -0.32,   8.15,  23.07,  -8.20,  28.4
        };

    // Juego de pruebas 3
    /*   const int MAX_A=2;
       double c[MAX_A]= {200,200}, tasaInteres[MAX_A]={-50, -50};
    */

    //Escribe el programa a partir de este punto

    int t, posindependencia;
    double cIndependencia, cFinal=0,interes=0, c0Final=0, b, Maximo=tasaInteres[0], Minimo=tasaInteres[0], r;
    bool k=true;
    /*Se comprueban la validez de los datos*/
    cout<<"Escriba el capital de independencia:"<<endl;
    cin>>cIndependencia;
    while(cIndependencia<=0)
    {
        cout<<"Introduzca un valor positivo:"<<endl;
        cin>>cIndependencia;
    }

    cout<<"Escriba el tiempo de inversión:"<<endl;
    cin>>t;

    while(t<=0||t>MAX_A)
    {
        cout<<"Introduzca un valor positivo, y menor que "<<MAX_A<<" :"<<endl;
        cin>>t;
    }
    /*Calculamos el capital final y, a la vez, indicamos el interés de cada año*/
    for (int i=1; i<=t; i++)
    {
        cFinal=(c[i-1]+cFinal)*(1+(tasaInteres[i-1]/100));
        interes=cFinal-c0Final-c[i-1];
        c0Final=cFinal;
        /*Calculamos en que año se consigue la independencia financiera*/
        if(cFinal>=cIndependencia&&k)
        {
            k=false;
            posindependencia=i;
        }
        cout<<"Al final del año "<<i<<"    "<<interes<<"    "<<cFinal<<endl;
    }
    if(k)
        cout<<"NO ha logrado la independencia financiera"<<endl;
    else
        cout<<"La independencia financiera se alcanza al final del año "<<posindependencia<<endl;
    /*Encontramos la mayor y menor tasa de interés para poder aplicar Bolzano*/
    for(int i=1; i<t; i++)
    {
        if(tasaInteres[i]>Maximo)
            Maximo=tasaInteres[i];
        if(tasaInteres[i]<Minimo)
            Minimo=tasaInteres[i];
    }
    /*Sabemos que la función evaluada con r = Maximo inicial es >=0 y con r = Mínimo inicial es <=0.
    Si r = Maximo inicial o r = Minimo inicial la función solo podrá ser igual a 0 en el caso (como en juego de pruebas 1)
    en el que las tasas de interes anuales se mantienen constantes (Maximo inicial = Minimo inicial).
    Si esto ocurre, b tomará el valor de 0 y terminará el bucle, siendo r el tir.
    Si no, la función tendrá una raiz en el intervalo [1+(Minimo/100),1+(Maximo/100)] y comenzaremos el metodo de bisección
    evaluando directamente en el punto medio.*/

    do
    {
        r=(Maximo+Minimo)/2;
        b=c[0];
        for(int i=1; i<=t; i++)
        {
            if(i!=t)
                b=c[i]+b*(1+(r/100));
            if(i==t)
                b=-cFinal+b*(1+(r/100));
        }
        if(b>0)
            Maximo=r;
        if(b<0)
            Minimo=r;
    }

    while(abs(b)>10e-9);

    cout<<"El TIR es: "<<r<<endl;

    return 0;
}
