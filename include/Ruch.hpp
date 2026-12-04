#pragma once

#include <vector>
#include <queue>
#include <string>
#include "Plansza.hpp"

struct Punkt {
    int x;
    int y;

    bool operator==(const Punkt& inny) const {
        return x == inny.x && y == inny.y;
    }

    Punkt() = default;
    Punkt(int x_n, int y_n) {
        x = x_n;
        y = y_n;
    }
};

inline Punkt znajdzNastepnyKrok(const Plansza& plansza, Punkt a, Punkt b) { //idziemy od a do b, tzn zwracam nastepny krok dla a
    if (a.x == b.x && a.y == b.y) {
        return a;
    }

    int wys = plansza.wez_wysokosc();
    int szer = plansza.wez_szerokosc();

    std::vector<std::vector<bool>> odwiedzone(wys, std::vector<bool>(szer, false));
    std::queue<Punkt> kolejka;

    kolejka.push(b);
    odwiedzone[b.y][b.x] = true;

    int dy[] = { -1, 1, 0, 0 };
    int dx[] = { 0, 0, -1, 1 };

    while (!kolejka.empty()) {
        Punkt obecny = kolejka.front();
        kolejka.pop();

        for (int i = 0; i < 4; i++) {
            int ny = obecny.y + dy[i];
            int nx = obecny.x + dx[i];

            if (ny < 0 || ny >= wys || nx < 0 || nx >= szer) continue;

            if (ny == a.y && nx == a.x) {
                return obecny;
            }

            if (plansza.wez_pole(nx, ny) != char(219) && !odwiedzone[ny][nx]) {
                odwiedzone[ny][nx] = true;
                kolejka.push({ nx, ny });
            }
        }
    }

    return a;
}