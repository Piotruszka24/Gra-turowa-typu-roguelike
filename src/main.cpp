#include <iostream>
#include <memory>
#include <ctime>
#include <cstdlib>
#include <conio.h>
#include "Plansza.hpp"
#include "Player.hpp"
#include "Przeciwnik.hpp"
#include "Pokoj.hpp"

#define en '\n'

const int WYSOKOSC_ = 8;
const int SZEROKOSC_ = 22;

bool tura_gracza(Player& gracz, bool& gra_trwa, Zombie& p1, Plansza& plansza, bool& czy_grac_dalej) {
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
	case 'q': gra_trwa = false; czy_grac_dalej = false; break;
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
        p1.wykonaj_ruch_przeciwnik(gracz.wez_szerokosc(), gracz.wez_wysokosc(), plansza, gracz);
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

	std::ios::sync_with_stdio(false);
	srand(time(0));

	bool czy_grac_dalej = true;

	while (czy_grac_dalej) {


		//Tworzenie planszy

		//Plansza plansza(SZEROKOSC_, WYSOKOSC_);
		Plansza plansza(75, 20);
		//plansza.przygotuj_lobby();


		std::vector<Pokoj> lista_pokoi;
		int liczba_pokoi = rand() % 4 + 4;


		for (int i = 0; i < liczba_pokoi; i++) {
			int ilosc_prob = 0;
			for (; ilosc_prob < 100; ilosc_prob++) {
				int x = rand() % (plansza.wez_szerokosc() - 2) + 1;
				int y = rand() % (plansza.wez_wysokosc() - 2) + 1;
				int szer = rand() % 10 + 6;
				int wys = rand() % 6 + 4;
				Pokoj nowy(x, y, szer, wys);

				bool czy_pokoj_moze_powstac = true;
				if (nowy.czy_za_mapa(plansza) == false) czy_pokoj_moze_powstac = false;

				if (lista_pokoi.empty()) {
					if (czy_pokoj_moze_powstac == true) {
						lista_pokoi.push_back(nowy);
						nowy.rysowanie_pokoju(plansza);
						break;
					}
				}

				else {
					for (size_t m = 0; m < lista_pokoi.size(); m++) {
						if (lista_pokoi[m].czy_sie_styka(nowy) == true) {
							czy_pokoj_moze_powstac = false;
							break;
						}
					}
					if (czy_pokoj_moze_powstac == true) {
						lista_pokoi.push_back(nowy);
						nowy.rysowanie_pokoju(plansza);
						break;
					}
				}
			}
		}

		for (size_t m = 0; m + 1 < lista_pokoi.size(); m++) {
			lista_pokoi[m].rysowanie_korytarza(lista_pokoi[m + 1], plansza);
		}

		//polozenie gracza i pojawiwenie sie go na mapie

		int x_gr = 1, y_gr = 1;
		while (true) {
			x_gr = rand() % (plansza.wez_szerokosc() - 2) + 1;
			y_gr = rand() % (plansza.wez_wysokosc() - 2) + 1;
			if (plansza.wez_pole(x_gr, y_gr) == '.') break;
		}

		auto gracz = std::make_unique<Player>(x_gr, y_gr);
		gracz->narysuj_polozenie_gracza(plansza);

		//pojawienie sie potwora na mapie

		int x_prz;
		int y_prz;

		for (int i = 0; i < 10000; i++) {
			x_prz = rand() % (plansza.wez_szerokosc() - 2) + 1;
			y_prz = rand() % (plansza.wez_wysokosc() - 2) + 1;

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
			bool czy_zuzyto_ruch = tura_gracza(*gracz, gra_trwa, *p1, plansza, czy_grac_dalej);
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

				if (!gra_trwa) {
					gracz->usun_gracza_z_planszy(plansza);
					rysowanie_planszy(*gracz, plansza); // opcjonalnie: narysuj planszê przed usuniêciem obiektu, ¿eby by³o widaæ 0 HP
					gracz.reset();
					break;
				}
			}
			rysowanie_planszy(*gracz, plansza);
			//DO TESTOW
			std::cout << "HP Zombie: "; p1->wypisz_zycie();
		}
	
		if (czy_grac_dalej) {
			std::cout << en << "Jesli chcesz zagrac ponownie nacisnij p jesli chcesz zakonczyc nacisnij q" << en;
			char klawisz = _getch();

			switch (klawisz) {

			case 'p': czy_grac_dalej = true; break;
			case 'q': czy_grac_dalej = false; break;
			default: czy_grac_dalej = false; break;
			}
			system("cls");
		}
	}
}