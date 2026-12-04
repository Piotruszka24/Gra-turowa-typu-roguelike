#pragma once

#include <iostream>
#include <memory>
#include "Plansza.hpp"
#include "Przedmiot.hpp"
#include "Przeciwnik.hpp"

#define en '\n'

constexpr int ZDROWIE_ = 20;

class Player {
public:
	Player(int x1, int y1) {
		polozenie.x = x1;
		polozenie.y = y1;
		hp = ZDROWIE_;
		aktywny_slot = 0;
		ekwipunek[0] = std::make_unique<Miecz>("Zelazny Miecz", 12);
		ekwipunek[1] = std::make_unique<MiksturaZdrowia>();
	}

	~Player() {
		if (hp <= 0) {
			std::cout << en << "Zginales! Gra sie skonczyla." << en;
		}
	}

	void czy_gracz_zyje(bool& gra_trwa) {
		if (hp <= 0) {
			gra_trwa = false;
		}
	}

	void narysuj_polozenie_gracza(Plansza& plansza) {
		plansza.ustaw_pole(this->polozenie.x, this->polozenie.y, '@');
	}

	void zmiana_pozycji_gracza(int x_nowe, int y_nowe) {
		this->polozenie.x = x_nowe;
		this->polozenie.y = y_nowe;
	}

	void usuwanie_starej_pozycji_gracza(int x_stare, int y_stare, Plansza& plansza) {
		plansza.ustaw_pole(x_stare, y_stare, '.');
	}

	bool czy_moze_sie_przemiescic(int x_nowe, int y_nowe, Zombie& p1, Plansza& plansza) {
		bool czy_moze = true;
		//sprawdzanie czy za granica mapy
		if (x_nowe > plansza.wez_szerokosc() - 2) czy_moze = false;
		if (x_nowe < 1) czy_moze = false;
		if (y_nowe > plansza.wez_wysokosc() - 2) czy_moze = false;
		if (y_nowe < 1) czy_moze = false;
		if (!czy_moze) return false;
		//sprawdzanie czy nie pzrechodzi przez sciany miedzy pokojami
		if (plansza.wez_pole(x_nowe, y_nowe) == char(219)) czy_moze = false;
		//sprawdzenie czy nie wchodzi w przeciwnika
		//if(plansza[y_nowe][x_nowe] != '.') czy_moze = false;
		//Na razie uwzglednie tylko Zombie!
		if (plansza.wez_pole(x_nowe, y_nowe) == 'Z') {
			czy_moze = false;
			zaatakuj_przeciwnika_na_podstawie_x_y(x_nowe, y_nowe, p1);
		}
		return czy_moze;
	}

	void zaatakuj_przeciwnika_na_podstawie_x_y(int x_ataku, int y_ataku, Zombie& przec) {
		if (ekwipunek[aktywny_slot]) {
			if (przec.wez_szerokosc() == x_ataku && przec.wez_wysokosc() == y_ataku && ekwipunek[aktywny_slot]->wez_symbol() == '/') {
				przec.dostan_obrazenia(ekwipunek[aktywny_slot]->wez_obrazenia());
			}
		}
	}

	Punkt wez_polozenie() {
		return polozenie;
	}

	int wez_szerokosc() {
		return polozenie.x;
	}

	int wez_wysokosc() {
		return polozenie.y;
	}

	void przyjmij_obrazenia(int ile) {
		hp -= ile;
	}

	void usun_gracza_z_planszy(Plansza& plansza) {
		plansza.ustaw_pole(this->polozenie.x, this->polozenie.y, '.');
	}

	void wyswietl_ekwipunek() const {
		for (int i = 0; i < 3; i++) {
			std::cout << "[" << i + 1 << ": ";

			if (ekwipunek[i]) {
				std::cout << ekwipunek[i]->wez_nazwe();
			}

			else {
				std::cout << "Puste";
			}

			if (i == aktywny_slot) {
				std::cout << "*";
			}
			std::cout << "]  ";
		}
		std::cout << en;
	}

	void zmiana_aktywnego_slotu(int nowy_slot) {
		aktywny_slot = nowy_slot - 1;
	}

	void wyswietl_hp() {
		std::cout << "Ilosc zycia: " << hp << en;
	}

	void ulecz_sie(int ile_hp) {
		hp += ile_hp;
	}

	int wez_aktywny_slot() {
		return aktywny_slot;
	}

	void usuwanie_z_ekwipunku(int slot) {
		ekwipunek[slot].reset();
	}

	void uzyj_misktury() {
		if (ekwipunek[aktywny_slot]) {
			if (ekwipunek[aktywny_slot]->wez_leczenie() > 0) {
				ulecz_sie(ekwipunek[aktywny_slot]->wez_leczenie());
				if (ekwipunek[aktywny_slot]->czy_zuzywalny()) {
					usuwanie_z_ekwipunku(aktywny_slot);
				}
			}
		}
	}

private:
	Punkt polozenie;
	int hp;
	int aktywny_slot;
	std::unique_ptr<Przedmiot> ekwipunek[3];
};