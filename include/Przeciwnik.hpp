#pragma once

#include <iostream> 
#include <string> 
#include "Plansza.hpp"

#define en '\n'

class Player;

class Przeciwnik {
protected:
	int x;
	int y;
	int hp;
public:
	Przeciwnik(int x_p, int y_p, int zycie) : x(x_p), y(y_p), hp(zycie) { ; }
	virtual ~Przeciwnik() = default;
	virtual void zaatakuj(Player& gracz, Plansza& plansza) = 0;
	virtual bool wykonaj_ruch_przeciwnik(int x_gracz, int y_gracza, Plansza& plansza) = 0;
	virtual void pojaw_sie_na_mapie(int x_prz, int y_prz, Plansza& plansza) = 0;
	virtual void zmien_pozycje(int x_nowe, int y_nowe, int x_stare, int y_stare, Plansza& plansza) = 0;
	std::string dostan_obrazenia(int ilosc) {
		hp -= ilosc;
		if (hp <= 0) return "Przeciwnik zabity\n";
		else return "Przeciwnik trafiony\n";
	}

	bool czy_moze_zaatakowac(Plansza& plansza) {
		for (int i = this->x - 1; i <= this->x + 1; i++) {
			for (int j = this->y - 1; j <= this->y + 1; j++) {
				if (plansza.wez_pole(i, j) == '@') return true;
			}
		}
		return false;
	}

	int wez_szerokosc() {
		return x;
	}

	int wez_wysokosc() {
		return y;
	}

	void wypisz_zycie() {
		std::cout << hp << en;
	}

	bool czy_przeciwnik_zyje() {
		return hp > 0;
	}

	void usun_przeciwnika_z_planszy(Plansza& plansza) {
		plansza.ustaw_pole(x, y, '.');
	}

};

class Zombie : public Przeciwnik {
private:
	int ilosc_zadawanych_obrazen{ 5 };
public:
	Zombie(int x_p, int y_p, int zycie) : Przeciwnik(x_p, y_p, zycie) { ; }
	~Zombie() {
		if (hp <= 0) {
			std::cout << en << "Zombie zginal!" << en;
		}
	}

	void zaatakuj(Player& gracz, Plansza& plansza) override;

	bool wykonaj_ruch_przeciwnik(int x_gracza, int y_gracza, Plansza& plansza) override {
		if (x_gracza > this->x && plansza.wez_pole(this->x + 1, this->y) == '.') {
			zmien_pozycje(this->x + 1, this->y, this->x, this->y, plansza);
			return true;
		}
		else if (x_gracza < this->x && plansza.wez_pole(this->x - 1, this->y) == '.') {
			zmien_pozycje(this->x - 1, this->y, this->x, this->y, plansza);
			return true;
		}
		else if (y_gracza > this->y && plansza.wez_pole(this->x, this->y + 1) == '.') {
			zmien_pozycje(this->x, this->y + 1, this->x, this->y, plansza);
			return true;
		}
		else if (y_gracza < this->y && plansza.wez_pole(this->x, this->y - 1) == '.') {
			zmien_pozycje(this->x, this->y - 1, this->x, this->y, plansza);
			return true;
		}
		return false;
	}

	void zmien_pozycje(int x_nowe, int y_nowe, int x_stare, int y_stare, Plansza& plansza) override {
		this->x = x_nowe;
		this->y = y_nowe;
		plansza.ustaw_pole(x_stare, y_stare, '.');
		plansza.ustaw_pole(x_nowe, y_nowe, 'Z');
	}

	void pojaw_sie_na_mapie(int x_prz, int y_prz, Plansza& plansza) override {
		plansza.ustaw_pole(x_prz, y_prz, 'Z');
	}

	int zadaj_obrazenia() {
		return ilosc_zadawanych_obrazen;
	}

};