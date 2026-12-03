#pragma once

#include "Plansza.hpp"

class Pokoj {
public:
	Pokoj(int x1, int y1, int szer1, int wys1) {
		x = x1;
		y = y1;
		szerokosc = szer1;
		wysokosc = wys1;
		srodek_x = (x + x + szerokosc) / 2;
		srodek_y = (y + y + wysokosc) / 2;
	}

	bool czy_sie_styka(const Pokoj& drugi) {
		bool czy_styka = true;
		if (this->x + this->szerokosc + 1 < drugi.x ||
			this->x > drugi.x + drugi.szerokosc + 1 ||
			this->y + this->wysokosc + 1 < drugi.y ||
			this->y > drugi.y + drugi.wysokosc + 1) czy_styka = false;
		return czy_styka;
	}

	void rysowanie_pokoju(Plansza& plansza) {
		for (int i = this->y; i < this->y + this->wysokosc; i++) {
			for (int j = this->x; j < this->x + this->szerokosc; j++) {
				plansza.ustaw_pole(j, i, '.');
			}
		}
	}

	bool czy_za_mapa(Plansza& plansza) {
		if (this->x >= 1 && this->y >= 1 && this->x + this->szerokosc < plansza.wez_szerokosc() && this->y + this->wysokosc < plansza.wez_wysokosc()) return true;
		return false;
	}

	void rysowanie_korytarza(const Pokoj& drugi, Plansza& plansza) {
		int x_podm = this->srodek_x;
		int y_podm = this->srodek_y;
		while (x_podm != drugi.srodek_x) {
			plansza.ustaw_pole(x_podm, y_podm, '.');
			if (x_podm > drugi.srodek_x) x_podm--;
			else x_podm++;
		}
		while (y_podm != drugi.srodek_y) {
			plansza.ustaw_pole(x_podm, y_podm, '.');
			if (y_podm > drugi.srodek_y) y_podm--;
			else y_podm++;
		}
	}

private:
	int x;
	int y;
	int szerokosc;
	int wysokosc;
	int srodek_x;
	int srodek_y;
};
