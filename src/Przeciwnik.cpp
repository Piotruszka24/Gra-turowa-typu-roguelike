#include "Przeciwnik.hpp"
#include "Player.hpp"

void Zombie::zaatakuj(Player& gracz, Plansza& plansza) {
    if (this->czy_moze_zaatakowac(plansza)) {
        gracz.przyjmij_obrazenia(ilosc_zadawanych_obrazen);
    }
}