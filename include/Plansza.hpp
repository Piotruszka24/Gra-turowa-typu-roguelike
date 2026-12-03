#pragma once

#include <vector>

class Plansza {
private:
    int szerokosc;
    int wysokosc;
    std::vector<std::vector<char>> pola;

public:
    Plansza(int szer, int wys, char wypelnienie = char(219))
        : szerokosc(szer), wysokosc(wys), pola(wys, std::vector<char>(szer, wypelnienie)) {
    }

    int wez_szerokosc() const { return szerokosc; }
    int wez_wysokosc() const { return wysokosc; }

    bool czy_w_granicach(int x, int y) const {
        return x >= 0 && x < szerokosc && y >= 0 && y < wysokosc;
    }

    char wez_pole(int x, int y) const {
        return pola[y][x];
    }

    void ustaw_pole(int x, int y, char znak) {
        pola[y][x] = znak;
    }

    void przygotuj_lobby() {
        for (int y = 1; y < wysokosc - 1; y++) {
            for (int x = 1; x < szerokosc - 1; x++) {
                pola[y][x] = '.';
            }
        }
    }
};