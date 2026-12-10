#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// 1. Patiekalui priskiriamas pavadinimas ir kaina
struct meniuPatiekalas {
    string patiekaloPavadinimas;
    double patiekaloKaina;
};
void getData(vector<meniuPatiekalas>& meniuSarasas);
void showMenu(const vector<meniuPatiekalas>& meniuSarasas); //const apsaugo nuo netyčinio pakeitimo
//spausdinti čekį
void printCheck(const vector<meniuPatiekalas>& meniuSarasas, const vector<int>& patiekaloKiekis);
void spausdintiKrepseli(const vector<meniuPatiekalas>& meniuSarasas, const vector<int>& patiekaloKiekis);

//*********************   MAIN FUNKCIJA   ****************************

int main() {
//Pagrindinis vektorius
vector<meniuPatiekalas> meniuSarasas;

    getData(meniuSarasas);
    //Apsaugo, kad meniu nebūtų rašomas jeigu neatsidarė failas
    if (meniuSarasas.empty()) {
        return 1;
    }
        vector<int> patiekaloKiekis(meniuSarasas.size(), 0);

        int pasirinkimas, kiekis;

    while (true) {
        //vis atspausdina meniu
        cout << "\n Patiekalu kiekis: " << meniuSarasas.size() << endl;
        showMenu(meniuSarasas);
        spausdintiKrepseli(meniuSarasas, patiekaloKiekis);

        cout << "\n Pasirinkite patiekala nuo 1 iki " << meniuSarasas.size() << ": " << endl;
        cout << " Ivesti cia -----> ";
        cin >> pasirinkimas;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Tokio patiekalo nera, pasirinkite patiekala nuo 1 iki " << meniuSarasas.size() << endl;
            continue;
        }

        if (pasirinkimas < 0 || pasirinkimas > meniuSarasas.size()) {
            cout << "Tokio patiekalo nera, pasirinkite patiekala nuo 1 iki " << meniuSarasas.size() << endl;
            continue;
        }
        if (pasirinkimas == 0) {
            cout << "Geros dienos! \n" << endl;
            break;
        }
        int idx = pasirinkimas - 1;
        cout << "Iveskite norima porciju kieki patiekalui " << meniuSarasas[idx].patiekaloPavadinimas
             << ". \n Dabartinis sios prekes kiekis krepselyje: " << patiekaloKiekis[idx]
             << "\n Paspaudus 0 galima isimti preke is krepselio."
             << "\n Ivesti cia -----> ";
        cin >> kiekis;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Prasome ivesti teigiama sveikaji skaiciu porciju" << endl;
            continue;
        }
        if (kiekis < 0) {
            cout << "Prasome ivesti teigiama sveikaji skaiciu porciju" << endl;
            continue;
        }


        //jei įvestis ir realus kiekis krepšelyje lygus 0 ismetamas pranesimas, kad nepridejo prekes.
        if (kiekis == 0 && patiekaloKiekis[idx] == 0) {
            cout << "Preke: " << meniuSarasas[idx].patiekaloPavadinimas
                 << " nebuvo ideta i krepseli, nes ivedete 0. "
                 << "Norint prideti sia preke, irasykite teigiama sveikaji skaiciu." << endl;
            continue;
        }
        else if (kiekis == 0 && patiekaloKiekis[idx] > 0) {
            cout << "Preke " << meniuSarasas[idx].patiekaloPavadinimas
         << " isimta is krepselio.\n";
            patiekaloKiekis[idx] = 0;
        }
        else {
            //kad kompiuteris suprastų vartotojo įvestą skaičių pvz. 1 patiekalas guli vietoje 0 (todėl 1 - 1 = 0)
            patiekaloKiekis[idx] = kiekis;
        }
    }
printCheck(meniuSarasas, patiekaloKiekis);
    return 0;
}
//*********************   DUOMENŲ NUSKAITYMAS IŠ FAILO   ****************************

void getData(vector<meniuPatiekalas>& meniuSarasas) {
    //Nuskaito duomenis iš failo
    ifstream failas("meniu.txt");
    if (!failas.is_open()) {
        cout << "failo meniu.txt nepavyko atidaryti" << endl;
        return;
    }
        meniuPatiekalas vienasPatiekalas;//du kintamojo tipai apibrėžti struct meniuPatiekalas
        string vienoPatiekaloKaina;//getline skaito tik string elementus, po to su stod paverčiam į double

            //nuskaito ir išmeta pirmą eilutę, kuri nereikalinga
       string antraste;
       getline(failas, antraste);
            //Įdedam į PAVADINIMŲ skyrelį
        while (getline(failas, vienasPatiekalas.patiekaloPavadinimas, ',') && getline(failas, vienoPatiekaloKaina)) {
            //Įdedam į KAINŲ skyrelį
            vienasPatiekalas.patiekaloKaina = stod(vienoPatiekaloKaina);

            //Sudeda ką tik nuskaitytą eilutę į vektorių meniuSarasas
            meniuSarasas.push_back(vienasPatiekalas);
        }
        failas.close();
        }


//*********************   PATIEKALŲ SPAUSDINIMAS   ****************************
void showMenu(const vector<meniuPatiekalas>& meniuSarasas) {
    cout << "\n ========= Sveiki atvyke i restorana \"Darbininko Pietus\" =========" << endl << endl;
    cout << fixed << setprecision(2);

    for (int i = 0; i < meniuSarasas.size(); i++) {
        cout << right << setw(3) << i + 1 << ". " << left << setw(48) << meniuSarasas[i].patiekaloPavadinimas <<
        right << setw(10) << meniuSarasas[i].patiekaloKaina << "EUR" << endl;
    }
    cout << "\n Noredami baigti uzsakyma paspauskite: 0" << endl;
}

//*********************   SĄSKAITOS SPAUSDINIMAS   ****************************
void printCheck(const vector<meniuPatiekalas>& meniuSarasas, const vector<int>& patiekaloKiekis) {
    ofstream cekis("cekis.txt");
    //Be PVM
    double tarpineSuma = 0.0;

    cout << fixed << setprecision(2);
    cekis << fixed << setprecision(2);

    cout << "Aciu, kad apsipirkote musu restorane \"Darbininko Pietus\" \n" << endl;
    cekis << "Aciu, kad apsipirkote musu restorane \"Darbininko Pietus\" \n" << endl;

    for (int i = 0; i < meniuSarasas.size(); i++) {
        if (patiekaloKiekis[i] > 0) {
            double eilutesSuma = patiekaloKiekis[i] * meniuSarasas[i].patiekaloKaina;
            tarpineSuma += eilutesSuma;

            cout << left << setw(3) << patiekaloKiekis[i] << " " << left << setw(48) << meniuSarasas[i].patiekaloPavadinimas << right << setw(7) << eilutesSuma << " EUR " << endl;
            cekis << left << setw(3) << patiekaloKiekis[i] << " " << left << setw(48) << meniuSarasas[i].patiekaloPavadinimas << right << setw(7) << eilutesSuma << " EUR " << endl;
        }
    }
    double PVM = tarpineSuma * 0.21;
    double galutineSuma = tarpineSuma + PVM;

    cout << endl
             << left << setw(52) << "Tarpine suma" << right << setw(7) << tarpineSuma << " EUR" << endl
             << left << setw(52) << "Mokesciai (21%)" << right << setw(7) << PVM << " EUR" << endl
             << left << setw(52) << "Galutine suma" << right << setw(7) << galutineSuma << " EUR" << endl;

    cekis << endl
          << left << setw(52) << "Tarpine suma" << right << setw(7) << tarpineSuma << " EUR" << endl
          << left << setw(52) << "Mokesciai (21%)" << right << setw(7) << PVM << " EUR" << endl
          << left << setw(52) << "Galutine suma" << right << setw(7) << galutineSuma << " EUR" << endl;

    cekis.close();
}
//*********************   KREPŠELIO SPAUSDINIMAS   ****************************
void spausdintiKrepseli(const vector<meniuPatiekalas>& meniuSarasas, const vector<int>& patiekaloKiekis) {
    double suma = 0.0;

    cout << "\n ----------------- Jusu krepselis -----------------" << endl;

    for (int i = 0; i < meniuSarasas.size(); i++) {
        if (patiekaloKiekis[i] > 0) {
            double eilutesSuma = patiekaloKiekis[i] * meniuSarasas[i].patiekaloKaina;
            suma += eilutesSuma;

            cout << left << setw(3) << patiekaloKiekis[i] << " " << setw(48) << meniuSarasas[i].patiekaloPavadinimas
                 << right << setw(7) << eilutesSuma << " EUR" << endl;
        }
    }

    if (suma == 0) {
        cout << " Krepselis tuscias" << endl;
    }
    else {
        double PVM = suma * 0.21;

        cout << endl
             << left << setw(52) << " Suma be PVM" << right << setw(7) << suma << " EUR" << endl
             << left << setw(52) << " Mokesciai (21%)" << right << setw(7) << PVM << " EUR" << endl
             << left << setw(52) << " Galutine suma" << right << setw(7) << suma + PVM << " EUR" << endl;
    }
}