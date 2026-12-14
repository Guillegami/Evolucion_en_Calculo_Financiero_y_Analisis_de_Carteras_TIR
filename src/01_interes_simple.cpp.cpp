/* Equipo A02
Alejandro Córdoba Ruiz
Guillermo García de Miguel
Jorge Martínez Clavero
*/
#include <iostream>
using namespace std;

int main()
{
    float capital,dolar,euro,yenes,francos,r,t, interes;
    char periodicidad,moneda,tiempo;

        cout<<"Introduce el capital:" <<endl;
        cin>>capital;
        cout<<"Introduce la tasa de interes y la periodicidad de la tasa de interes:" <<endl;
        cin>>r>>periodicidad;

        if(capital<0&&r<0){
            cout<<"Los datos son incorrectos" <<endl;
        }else{
            if(periodicidad!='d'&&periodicidad!='m'&&periodicidad!='a'){
                cout<<"Los datos son incorrectos"<<endl;
                }
            else{
                switch(periodicidad){
                    case'd':
                        r=r;
                        break;
                    case'm':
                        r=r/30;
                        break;
                    case'a':
                        r=r/360;
                        break;
                    }
                cout<<"Introduce el tiempo de inversion del capital y sus unidades:"<<endl;
                cin>>t>>tiempo;

                if(tiempo!='d'&&tiempo!='m'&&tiempo!='a'){
                    cout<<"Los datos son incorrectos"<<endl;
                }
                else{
                    switch(tiempo){
                        case'd':
                            t=t;
                            break;
                        case'm':
                            t=t*30;
                            break;
                        case'a':
                            t=t*360;
                            break;
                        }
                    interes=(capital*r*t)/100;
                    cout<<"Introduce la moneda del interes producido:"<<endl;
                    cin>>moneda;

                    if(moneda!='d'&&moneda!='f'&&moneda!='y'&&moneda!='e'){
                        cout<<"Los datos son incorrectos"<<endl;
                    }
                    else{
                        switch(moneda){
                            case'd':
                                interes=interes*1.2;
                                break;
                            case'f':
                                interes=interes*1.11;
                                break;
                            case'y':
                                interes=interes*129.74;
                                break;
                            case'e':
                                interes=interes;
                                break;
                            }
                        cout<<"El interes es: "<<interes<<" "<<moneda;
                        }
                    }
             }
        }
}
