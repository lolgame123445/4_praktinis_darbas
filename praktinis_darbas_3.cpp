#include "praktinis_darbas_3.h"


#include <cmath>
#include <ostream>
#include <iostream>
#include <fstream>
#include <string>
const double PVM=0.21;

using namespace std;

struct menuItemType {
    string menuItem[100];     // patiekalo pavadinimas
    double menuPrice[100];    // patiekalo kaina (2 skaitmenys po kablelio)
};

int meniu(struct menuItemType, int pasirinktas_numeris=0)
{
    ifstream sk("meniu.txt");
    string temp;
    int num=0;
    cout<<"pasirinkite savo pietus!"<<endl;
    while (getline(sk, temp))
    {
        cout<<num<<"    "<<temp<<endl;
        num++;
    }
    cin>>pasirinktas_numeris;
    return pasirinktas_numeris;


}

int main()
{
    int pasirinktas_numberis=0;
    int pab_skaic=0;
    cout<<"sveiki! ar siandien norite pietauti su mumis?"<<endl;
    cout<<"TAIP/NE"<<endl;
    string TN;
    cin>>TN;
    if(TN=="TAIP")
    {
        int meniu();
    }


    return 0;
}
