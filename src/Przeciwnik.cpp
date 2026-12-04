#include "Przeciwnik.hpp"
#include "Player.hpp"
#include "Ruch.hpp"
#include "Plansza.hpp"

void Zombie::zaatakuj(Player& gracz, Plansza& plansza) {
    if (this->czy_moze_zaatakowac(plansza)) {
        gracz.przyjmij_obrazenia(ilosc_zadawanych_obrazen);
    }
}

bool Zombie::wykonaj_ruch_przeciwnik(int x_gracza, int y_gracza, Plansza& plansza, Player& gracz) {
	Punkt nastepny_ruch = znajdzNastepnyKrok(plansza, polozenie, gracz.wez_polozenie());
    if (nastepny_ruch == polozenie || nastepny_ruch == gracz.wez_polozenie()) {
        return false;
    }
	zmien_pozycje(nastepny_ruch.x, nastepny_ruch.y, polozenie.x, polozenie.y, plansza);
	return true;

}