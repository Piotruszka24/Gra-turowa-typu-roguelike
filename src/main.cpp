#include <iostream>
#include <memory>
#include <ctime>
#include <cstdlib>
#include <conio.h>
#include "Plansza.hpp"
#include "Player.hpp"
#include "Przeciwnik.hpp"

#define en '\n'

const int WYSOKOSC_ = 8;
const int SZEROKOSC_ = 22;

bool tura_gracza(Player& gracz, bool& gra_trwa, Zombie& p1, Plansza& plansza) {
    char klawisz = _getch();
    system("cls");

    bool czy_wyk_ruch = false;

    int x_nowe = gracz.wez_szerokosc();
    int y_nowe = gracz.wez_wysokosc();
    int x_stare = x_nowe;
    int y_stare = y_nowe;

    switch (klawisz) {

    case 'w': y_nowe--; czy_wyk_ruch = true; break; // Góra
    case 's': y_nowe++; czy_wyk_ruch = true; break; // Dó³
    case 'a': x_nowe--; czy_wyk_ruch = true; break; // Lewo
    case 'd': x_nowe++; czy_wyk_ruch = true; break; // Prawo
    case '1': gracz.zmiana_aktywnego_slotu(1); break;
    case '2': gracz.zmiana_aktywnego_slotu(2); break;
    case '3': gracz.zmiana_aktywnego_slotu(3); break;
    case 'e': gracz.uzyj_misktury(); break;
    case 'q': gra_trwa = false; break;
    }

    if (gracz.czy_moze_sie_przemiescic(x_nowe, y_nowe, p1, plansza)) {
        gracz.zmiana_pozycji_gracza(x_nowe, y_nowe);
        gracz.usuwanie_starej_pozycji_gracza(x_stare, y_stare, plansza);
        gracz.narysuj_polozenie_gracza(plansza);
    }

    return czy_wyk_ruch;
}

void tura_przeciwnikow(Zombie& p1, Player& gracz, Plansza& plansza) {
    if (p1.czy_moze_zaatakowac(plansza)) {
        gracz.przyjmij_obrazenia(p1.zadaj_obrazenia());
        return;
    }
    else {
        p1.wykonaj_ruch_przeciwnik(gracz.wez_szerokosc(), gracz.wez_wysokosc(), plansza);
    }
}

void rysowanie_planszy(Player& gracz, const Plansza& plansza) {
    for (int i = 0; i < plansza.wez_wysokosc(); i++) {
        for (int j = 0; j < plansza.wez_szerokosc(); j++)
            std::cout << plansza.wez_pole(j, i);
        std::cout << en;
    }
    std::cout << en;
    gracz.wyswietl_ekwipunek();
    gracz.wyswietl_hp();
}

int main() {

	srand(time(0));

	//Tworzenie planszy

	Plansza plansza(SZEROKOSC_, WYSOKOSC_);
	plansza.przygotuj_lobby();

	//polozenie gracza i pojawiwenie sie go na mapie

	int x_gr = rand() % 20 + 1;
	int y_gr = rand() % 6 + 1;

	auto gracz = std::make_unique<Player>(x_gr, y_gr);
	gracz->narysuj_polozenie_gracza(plansza);

	//pojawienie sie potwora na mapie

	int x_prz;
	int y_prz;

	for (int i = 0; i < 100; i++) {
		x_prz = rand() % 20 + 1;
		y_prz = rand() % 6 + 1;

		if (plansza.wez_pole(x_prz, y_prz) == '.') { // nie zakladam sytuacji, ze nie bedzie mogl sie pojawic wgl
			break;
		}
	}

	auto p1 = std::make_unique<Zombie>(x_prz, y_prz, 20);
	p1->pojaw_sie_na_mapie(x_prz, y_prz, plansza);

	//rysowanie planszy

	rysowanie_planszy(*gracz, plansza);

	//chodzenie po planszy

	bool gra_trwa = true;

	while (gra_trwa) {
		bool czy_zuzyto_ruch = tura_gracza(*gracz, gra_trwa, *p1, plansza);
		if (!gra_trwa) {
			gracz->usun_gracza_z_planszy(plansza);
			gracz.reset();
			break;
		}

		if (!p1->czy_przeciwnik_zyje()) {
			gra_trwa = false;
			p1->usun_przeciwnika_z_planszy(plansza);
			p1.reset();
			break;
		}

		if (czy_zuzyto_ruch) {
			tura_przeciwnikow(*p1, *gracz, plansza);
			gracz->czy_gracz_zyje(gra_trwa);
		}
		rysowanie_planszy(*gracz, plansza);
		//DO TESTOW
		std::cout << "HP Zombie: "; p1->wypisz_zycie();
	}
}