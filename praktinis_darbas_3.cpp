#include "praktinis_darbas_3.h"


#include <windows.h>
#include <ostream>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
const double PVM=0.21;

using namespace std;

struct menuItemType {
    string menuItem;   // patiekalo pavadinimas
    double menuPrice;    // patiekalo kaina (2 skaitmenys po kablelio)
};

void getData(vector <menuItemType>& menuList)
{
    ifstream sk("meniu.txt");
    if (sk.fail())
    {
        cout << "Nepavyko atidaryti failo meniu.txt" << endl;
        return;
    }
    string temp;
    getline(sk, temp);
    while (getline(sk, temp))
    {
        stringstream ss(temp);                // read from the line, not from the file
        menuItemType patiekalas;         // one empty card
        getline(ss, patiekalas.menuItem, ',');
        ss >> patiekalas.menuPrice;
        menuList.push_back(patiekalas);
    }

}
int ShowMenu(vector <menuItemType>& menuList, int pasirinktas_numberis[], int porciju_numeris[])
{
    int l=0;
    string y = "true";

    cout << fixed << setprecision(2);
    cout << "\n========== PUSRYČIŲ MENIU ==========" << endl;
    for (int i = 0; i < menuList.size(); i++)
        cout << setw(2) << i + 1 << ".  " << menuList[i].menuPrice << "€  " << menuList[i].menuItem << endl;
    cout << string(36, '=') << endl;
    cout << "Iveskite patiekalo numeri, tada porciju skaiciu." << endl;
    cout << "Noredami baigti uzsakyma, iveskite 0." << endl;

    do
    {
        cout << "\nPatiekalo numeris: ";
        cin >> pasirinktas_numberis[l];
        while (cin.fail() || pasirinktas_numberis[l] < 0 || pasirinktas_numberis[l] > menuList.size())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Neteisingas numeris! Iveskite skaiciu nuo 0 iki " << menuList.size() << ": ";
            cin >> pasirinktas_numberis[l];
        }

        if (pasirinktas_numberis[l] == 0)
        {
            y = "false";
        }
        else
        {
            cout << "Porciju skaicius: ";
            cin >> porciju_numeris[l];
            while (cin.fail() || porciju_numeris[l] < 1 || porciju_numeris[l] > 100)
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Neteisingas porciju skaicius! Iveskite skaiciu nuo 1 iki 100: ";
                cin >> porciju_numeris[l];
            }
            l++;
        }
    }
    while (y == "true" && l < 100);

    return l;
}


int main()
{
    SetConsoleOutputCP(CP_UTF8);
    vector<menuItemType> menuList;

    int pasirinktas_numberis[100];
    int porciju_numeris[100];
    int pab_skaic=0;
    cout<<"sveiki! ar siandien norite pietauti su mumis?"<<endl;
    cout<<"TAIP/NE"<<endl;
    string TN;
    cin>>TN;
    if(TN == "TAIP")
    {
        getData(menuList);
        ShowMenu(menuList, pasirinktas_numberis ,porciju_numeris);
    }
    if(TN=="NE")
    {
        return 0;
    }

    return 0;
}
