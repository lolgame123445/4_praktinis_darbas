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
        stringstream ss(temp);
        menuItemType patiekalas;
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
        while (cin.fail() || cin.peek() != '\n' || pasirinktas_numberis[l] < 0 || pasirinktas_numberis[l] > menuList.size())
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
            while (cin.fail() || cin.peek() != '\n' || porciju_numeris[l] < 1 || porciju_numeris[l] > 100)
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
void printCheck(vector <menuItemType>& menuList, int pasirinktas_numberis[], int porciju_numeris[], int kiekis)
{
    stringstream saskaita;
    saskaita << fixed << setprecision(2);
    double tarpine_suma = 0;

    saskaita << "\n============= SĄSKAITA =============" << endl;
    for (int i = 0; i < kiekis; i++)
    {
        int nr = pasirinktas_numberis[i] - 1;
        double eilutes_suma = porciju_numeris[i] * menuList[nr].menuPrice;
        tarpine_suma = tarpine_suma + eilutes_suma;
        saskaita << setw(3) << porciju_numeris[i] << " x " << setw(7) << eilutes_suma << "€   " << menuList[nr].menuItem << endl;
    }

    double mokesciai = tarpine_suma * PVM;
    double galutine_suma = tarpine_suma + mokesciai;

    saskaita << string(36, '-') << endl;
    saskaita << "Tarpinė suma      " << setw(7) << tarpine_suma << "€" << endl;
    saskaita << "Mokesčiai (21%)   " << setw(7) << mokesciai << "€" << endl;
    saskaita << "Galutinė suma     " << setw(7) << galutine_suma << "€" << endl;

    cout << saskaita.str();

    ofstream rasymas("receipt.txt");
    if (rasymas.fail())
    {
        cout << "Nepavyko sukurti failo receipt.txt" << endl;
        return;
    }
    rasymas << saskaita.str();
    rasymas.close();
    cout << "\nSaskaita issaugota faile receipt.txt" << endl;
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
        pab_skaic = ShowMenu(menuList, pasirinktas_numberis ,porciju_numeris);
        if (pab_skaic > 0)
            printCheck(menuList, pasirinktas_numberis, porciju_numeris, pab_skaic);
        else
            cout << "Nieko neuzsisakete." << endl;
    }
    if(TN=="NE")
    {
        return 0;
    }

    return 0;
}
