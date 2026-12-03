#pragma once
#include <string>

class Przedmiot {
protected:
    std::string nazwa;
    char symbol;

public:
    Przedmiot(std::string n, char s) : nazwa(n), symbol(s) {}
    virtual ~Przedmiot() = default;

    std::string wez_nazwe() const { return nazwa; }
    char wez_symbol() const { return symbol; }
    virtual int wez_obrazenia() const { return 0; }
    virtual int wez_zasieg() const { return 0; }
    virtual int wez_leczenie() const { return 0; }
    virtual bool czy_zuzywalny() const { return false; }
};

class Miecz : public Przedmiot {
private:
    int obrazenia;

public:
    Miecz(std::string n = "Miecz", int dmg = 10) : Przedmiot(n, '/'), obrazenia(dmg) {}
    int wez_obrazenia() const override { return obrazenia; }
    int wez_zasieg() const override { return 1; }
};

class Luk : public Przedmiot {
private:
    int obrazenia;
    int zasieg;

public:
    Luk(std::string n = "Luk", int dmg = 7, int zas = 5) : Przedmiot(n, ')'), obrazenia(dmg), zasieg(zas) {}
    int wez_obrazenia() const override { return obrazenia; }
    int wez_zasieg() const override { return zasieg; }
};

class MiksturaZdrowia : public Przedmiot {
private:
    int ilosc_leczenia;

public:
    MiksturaZdrowia(std::string n = "Mikstura Zdrowia", int leczenie = 10) : Przedmiot(n, '!'), ilosc_leczenia(leczenie) {}
    int wez_leczenie() const override { return ilosc_leczenia; }
    bool czy_zuzywalny() const override { return true; }
};