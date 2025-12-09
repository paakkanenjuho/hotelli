// Juho Paakkanen
// Harjoitustyö: Hotellin varausjärjestelmä
// Tavoitearvosana: 4-5
// Toteutettu: Dynaaminen huoneiden luonti, haku nimellä/ID:llä, satunnaiset alennukset, syötteen tarkistus.

#include <iostream>
#include <vector>
#include <string>
#include <ctime>   // Satunnaislukuja varten (time)
#include <cstdlib> // rand() ja srand()
#include <limits>  // Syötteen puhdistukseen

using namespace std;

// --- VAKIOT ---
// Ohjeen mukaan hinnat vakioina
const int hinta1hh = 100;
const int hinta2hh = 150;

// --- TIETORAKENNE ---
struct huone {
    int numero;
    int tyyppi;      // 1 = 1hh, 2 = 2hh
    bool onvarattu;  // Tila: onko huone vapaa vai ei
    string varaaja;  // Asiakkaan nimi
    int varausid;    // Satunnainen 5-numeroinen tunnus
};

// --- FUNKTIOIDEN ESITTELYT ---
// Esitellään funktiot tässä, jotta Main pysyy siistinä alussa.
int kysyluku(int min, int max);
void alustahuoneet(vector<huone>& huoneet);
bool tarkistavaraus(const vector<huone>& huoneet, int huonenro); // Vaadittu bool-funktio
int arvoalennus();
void teevaraus(vector<huone>& huoneet);
void etsivaraus(const vector<huone>& huoneet);
void tulostahuoneet(const vector<huone>& huoneet);

// --- PÄÄOHJELMA ---

int main() {
    setlocale(LC_ALL, "FI_fi"); // Ääkköset toimimaan
    srand(time(0));             // Alustetaan satunnaislukugeneraattori

    vector<huone> huoneet; 

    cout << "Käynnistetään hotellijärjestelmää..." << endl;
    alustahuoneet(huoneet);

    int valinta = -1;

    while (valinta != 0) {
        cout << endl << "=== HOTELLI PAALU ===" << endl;
        cout << "1. Tee uusi varaus" << endl;
        cout << "2. Etsi varausta (Nimi / ID)" << endl;
        cout << "3. Näytä huonekartta" << endl;
        cout << "0. Lopeta" << endl;
        cout << "Valitse toiminto > ";

        valinta = kysyluku(0, 3);

        switch(valinta) {
            case 1:
                teevaraus(huoneet);
                break;
            case 2:
                etsivaraus(huoneet);
                break;
            case 3:
                tulostahuoneet(huoneet);
                break;
            case 0:
                cout << "Kiitos ja näkemiin!" << endl;
                break;
        }
    }

    return 0;
}

// --- ALIOHJELMAT ---

// Tämä hoitaa sen, ettei ohjelma kaadu jos käyttäjä syöttää kirjaimia numeron sijaan.
// Vaatimus: "Ohjelma ei kaadu virheellisiin syötteisiin"
int kysyluku(int min, int max) {
    int luku;
    while (true) {
        cin >> luku;
        
        // Tarkistetaan menikö syöte rikki (esim. kirjaimia)
        if (cin.fail()) {
            cin.clear(); // Nollataan virhetila
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Tyhjennetään puskuri
            cout << "Virheellinen syöte. Anna numero: ";
        } 
        else if (luku < min || luku > max) {
            cout << "Anna luku väliltä " << min << "-" << max << ": ";
        } 
        else {
            // Kaikki ok. Putsataan puskuri lopuksi ettei enter-painallus jää sinne kummittelemaan.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return luku;
        }
    }
}

// Vaatimus: Huoneita 40-300 (parillinen määrä), puolet 1hh, puolet 2hh.
void alustahuoneet(vector<huone>& huoneet) {
    // Arvotaan luku väliltä 20-150 ja kerrotaan kahdella -> saadaan aina parillinen luku 40-300.
    int puolet = 20 + rand() % 131; 
    int kokonaismaara = puolet * 2;

    for (int i = 0; i < kokonaismaara; i++) {
        huone uusihuone;
        uusihuone.numero = i + 1;
        uusihuone.onvarattu = false;
        uusihuone.varausid = 0;
        uusihuone.varaaja = "";

        // Ensimmäinen puolisko on 1hh, loput 2hh
        if (i < puolet) {
            uusihuone.tyyppi = 1;
        } else {
            uusihuone.tyyppi = 2;
        }
        
        huoneet.push_back(uusihuone);
    }
    cout << "Huoneet alustettu! Yhteensä " << kokonaismaara << " huonetta." << endl;
}

// Vaatimus: "Tarkista ensin kyseisen huoneen varaus boolean tyyppisellä aliohjelmalla"
bool tarkistavaraus(const vector<huone>& huoneet, int huonenro) {
    // Etsitään oikea huone vektorista (indeksi on numero - 1)
    if (huonenro < 1 || huonenro > (int)huoneet.size()) {
        return false; // Huonetta ei ole
    }
    
    // Palauttaa totta (true), jos huone on varattu
    return huoneet[huonenro - 1].onvarattu;
}

// Vaatimus: Arvotaan alennus 0%, 10% tai 20%
int arvoalennus() {
    int r = rand() % 100;
    if (r < 50) return 0;       // 50% todennäköisyys ei alennusta
    else if (r < 80) return 10; // 30% todennäköisyys 10% ale
    else return 20;             // 20% todennäköisyys 20% ale
}

void teevaraus(vector<huone>& huoneet) {
    cout << "--- UUSI VARAUS ---" << endl;
    cout << "Valitse huonetyyppi (1 = 1hh, 2 = 2hh): ";
    int haluttutyyppi = kysyluku(1, 2);

    // Etsitään vapaat huoneet tätä tyyppiä
    vector<int> vapaat;
    for (const auto& h : huoneet) {
        // Käytetään tässä sitä vaadittua boolean funktiota tarkistukseen käänteisesti (!tarkistavaraus)
        if (h.tyyppi == haluttutyyppi && !tarkistavaraus(huoneet, h.numero)) {
            vapaat.push_back(h.numero);
        }
    }

    if (vapaat.empty()) {
        cout << "Valitettavasti kaikki tämän tyypin huoneet ovat täynnä." << endl;
        return;
    }

    // Vaatimus: Mahdollisuus arpoa tai valita itse
    cout << "Löytyi " << vapaat.size() << " vapaata huonetta." << endl;
    cout << "Haluatko 1) Valita itse vai 2) Antaa koneen arpoa? > ";
    int valintatapa = kysyluku(1, 2);
    
    int valittuhuone = 0;

    if (valintatapa == 2) {
        // Arvotaan yksi vapaista
        int r = rand() % vapaat.size();
        valittuhuone = vapaat[r];
        cout << "Kone arpoi sinulle huoneen: " << valittuhuone << endl;
    } else {
        bool kelvollinen = false;
        while (!kelvollinen) {
            cout << "Syötä haluamasi huonenumero: ";
            valittuhuone = kysyluku(1, huoneet.size());

            // Tarkistetaan onko huone vapaa (bool-funktiolla) ja oikeaa tyyppiä
            if (tarkistavaraus(huoneet, valittuhuone)) {
                cout << "Huone on jo varattu!" << endl;
            } else if (huoneet[valittuhuone-1].tyyppi != haluttutyyppi) {
                cout << "Huone on väärää tyyppiä (se on " << huoneet[valittuhuone-1].tyyppi << "hh)." << endl;
            } else {
                kelvollinen = true;
            }
        }
    }

    // Tietojen kysyminen
    cout << "Anna varaajan nimi: ";
    string nimi;
    getline(cin, nimi); // Vaatimus: käytä getline

    cout << "Montako yötä viivytte? ";
    int yot = kysyluku(1, 365);

    // Laskut
    double hintaperyo = (haluttutyyppi == 1) ? hinta1hh : hinta2hh;
    double kokonaishinta = hintaperyo * yot;
    
    // Arvotaan alennus
    int aleprosentti = arvoalennus();
    double aleeurot = kokonaishinta * (aleprosentti / 100.0);
    double loppusumma = kokonaishinta - aleeurot;

    // Tallennus
    int indeksi = valittuhuone - 1;
    huoneet[indeksi].onvarattu = true;
    huoneet[indeksi].varaaja = nimi;
    // Vaatimus: ID välillä 10000-99999
    huoneet[indeksi].varausid = 10000 + rand() % 90000;

    // Tulostetaan tiedot
    cout << endl << "--- VARAUSVAHVISTUS ---" << endl;
    cout << "Varausnumero: " << huoneet[indeksi].varausid << endl;
    cout << "Huone: " << valittuhuone << " (" << haluttutyyppi << "hh)" << endl;
    cout << "Varaaja: " << nimi << endl;
    cout << "Yöt: " << yot << " kpl" << endl;
    
    if (aleprosentti > 0) {
        cout << "Onneksi olkoon! Sait satunnaisen alennuksen: " << aleprosentti << "%" << endl;
        cout << "Normaalihinta: " << kokonaishinta << " e" << endl;
    }
    
    cout << "LOPPUSUMMA: " << loppusumma << " euroa" << endl;
    cout << "-----------------------" << endl;
}

// Vaatimus: Haku varausnumerolla TAI nimellä
void etsivaraus(const vector<huone>& huoneet) {
    cout << "Haluatko hakea 1) Nimellä vai 2) Varausnumerolla? > ";
    int tapa = kysyluku(1, 2);
    bool loytyi = false;

    if (tapa == 1) {
        cout << "Anna etsittävä nimi: ";
        string hakunimi;
        getline(cin, hakunimi);

        for (const auto& h : huoneet) {
            // Etsitään vain varatuista ja verrataan nimiä
            if (h.onvarattu && h.varaaja == hakunimi) {
                cout << "LÖYTYI! Huone " << h.numero << ", ID: " << h.varausid << endl;
                loytyi = true;
            }
        }
    } else {
        cout << "Anna varausnumero (5 numeroa): ";
        int hakuid = kysyluku(10000, 99999);

        for (const auto& h : huoneet) {
            if (h.onvarattu && h.varausid == hakuid) {
                cout << "LÖYTYI! Huone " << h.numero << ", Varaaja: " << h.varaaja << endl;
                loytyi = true;
            }
        }
    }

    if (!loytyi) {
        cout << "Hakuehdoilla ei löytynyt yhtään varausta." << endl;
    }
}

// Vaatimus: toteutettu havainnollisesti (kartta)
void tulostahuoneet(const vector<huone>& huoneet) {
    cout << endl << "--- HUONEKARTTA ---" << endl;
    cout << "[_] = Vapaa, [X] = Varattu" << endl;

    int vapaat1 = 0, vapaat2 = 0;

    for (const auto& h : huoneet) {
        if (h.onvarattu) {
            cout << "[X]";
        } else {
            cout << "[_]";
            if (h.tyyppi == 1) vapaat1++;
            else vapaat2++;
        }

        // Rivinvaihto 10 huoneen välein siisteyden vuoksi
        if (h.numero % 10 == 0) cout << endl;
    }

    cout << endl << "Tilasto:" << endl;
    cout << "Vapaita 1hh: " << vapaat1 << endl;
    cout << "Vapaita 2hh: " << vapaat2 << endl;
    cout << "Varattuja:   " << huoneet.size() - (vapaat1 + vapaat2) << endl;
}