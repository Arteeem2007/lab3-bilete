#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Bilet {
protected:
    string numar, start, stop;

public:
    Bilet(string n, string s, string f) {
        numar = n;
        start = s;
        stop = f;
    }

    int inMinute(string ora) {
        int h = stoi(ora.substr(0, 2));
        int m = stoi(ora.substr(3, 2));
        return h * 60 + m;
    }

    double durata() {
        return (inMinute(stop) - inMinute(start)) / 60.0;
    }

    virtual double calcCost() = 0;
    virtual string tip() = 0;

    void afisare() {
        cout << tip() << " | " << numar
             << " | Durata: " << durata()
             << " ore | Cost: " << calcCost() << " lei\n";
    }

    virtual ~Bilet() {}
};

class BiletStandard : public Bilet {
public:
    BiletStandard(string n, string s, string f) : Bilet(n, s, f) {}

    double calcCost() {
        return durata() * 2;
    }

    string tip() {
        return "BiletStandard";
    }
};

class Abonament : public Bilet {
public:
    Abonament(string n, string s, string f) : Bilet(n, s, f) {}

    double calcCost() {
        return 50;
    }

    string tip() {
        return "Abonament";
    }
};

class BiletReducere : public Bilet {
public:
    BiletReducere(string n, string s, string f) : Bilet(n, s, f) {}

    double calcCost() {
        return durata() * 1;
    }

    string tip() {
        return "BiletReducere";
    }
};

class BiletTuristic : public Bilet {
public:
    BiletTuristic(string n, string s, string f) : Bilet(n, s, f) {}

    double calcCost() {
        return 10;
    }

    string tip() {
        return "BiletTuristic";
    }
};

int main() {
    ifstream fin("bilete.txt");

    if (!fin) {
        cout << "Eroare la deschiderea fisierului!\n";
        return 1;
    }

    Bilet* bilete[100];
    int n = 0;

    string tip, numar, start, stop;

    while (fin >> tip >> numar >> start >> stop) {
        if (tip == "BiletStandard")
            bilete[n] = new BiletStandard(numar, start, stop);
        else if (tip == "Abonament")
            bilete[n] = new Abonament(numar, start, stop);
        else if (tip == "BiletReducere")
            bilete[n] = new BiletReducere(numar, start, stop);
        else if (tip == "BiletTuristic")
            bilete[n] = new BiletTuristic(numar, start, stop);

        n++;
    }

    cout << "=== LISTA BILETE ===\n";

    for (int i = 0; i < n; i++) {
        bilete[i]->afisare();
    }

    for (int i = 0; i < n; i++) {
        delete bilete[i];
    }

    fin.close();
    return 0;
}