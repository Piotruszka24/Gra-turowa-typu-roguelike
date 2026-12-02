#include <iostream>
#include <vector>
#include <time.h>
#include <conio.h>
#include <memory>
#include <string>
#include <cstdlib>

#define en '\n'
	
const int WYSOKOSC_ = 8;
const int SZEROKOSC_ = 22;
const int ZDROWIE_ = 20;
	
class Plansza {
private:
    int szerokosc;
    int wysokosc;
    std::vector<std::vector<char>> pola;

public:
    Plansza(int szer, int wys, char wypelnienie = char(219))
        : szerokosc(szer), wysokosc(wys), pola(wys, std::vector<char>(szer, wypelnienie)) {}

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



class Player;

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

class Przeciwnik{
	protected:
		int x;
		int y;
		int hp;
	public:
		Przeciwnik(int x_p, int y_p, int zycie) : x(x_p), y(y_p), hp(zycie) {;}
		virtual ~Przeciwnik() = default;
		virtual void zaatakuj(Player& gracz, Plansza& plansza) = 0;
		virtual bool wykonaj_ruch_przeciwnik(int x_gracz, int y_gracza, Plansza& plansza) = 0;
		virtual void pojaw_sie_na_mapie(int x_prz, int y_prz, Plansza& plansza) = 0;
		virtual void zmien_pozycje(int x_nowe, int y_nowe, int x_stare, int y_stare, Plansza& plansza) = 0;
		std::string dostan_obrazenia(int ilosc){
			hp -= ilosc;
			if(hp <= 0) return "Przeciwnik zabity\n";
			else return "Przeciwnik trafiony\n";
		}
		
		bool czy_moze_zaatakowac(Plansza& plansza){
			for(int i = this->x -1; i <= this->x +1; i++){
				for(int j = this->y - 1; j <= this-> y + 1; j++){
					if(plansza.wez_pole(i, j)  == '@') return true;
				}
			}
			return false;
		}
		
		int wez_szerokosc(){
			return x;
		}
		
		int wez_wysokosc(){
			return y;
		}
		
		void wypisz_zycie(){
			std::cout << hp << en;
		}
		
		bool czy_przeciwnik_zyje() {
			return hp > 0;
		}
		
		void usun_przeciwnika_z_planszy(Plansza& plansza){
			plansza.ustaw_pole(x, y, '.'); 
		}

};

class Zombie : public Przeciwnik {
	private:
		int ilosc_zadawanych_obrazen{5};
	public:
		Zombie(int x_p, int y_p, int zycie) : Przeciwnik(x_p, y_p, zycie){;}
		~Zombie() {
   			if (hp <= 0) {
        		std::cout << en << "Zombie zginal!" << en;
    		}
		}
		
		void zaatakuj(Player& gracz, Plansza& plansza) override;
		
		bool wykonaj_ruch_przeciwnik(int x_gracza, int y_gracza, Plansza& plansza) override{
			if(x_gracza > this->x && plansza.wez_pole(this->x + 1, this->y) == '.'){
				zmien_pozycje(this->x + 1, this->y, this->x, this->y, plansza);
				return true;
			}
			else if(x_gracza < this->x && plansza.wez_pole(this->x - 1, this->y) == '.'){
				zmien_pozycje(this->x - 1, this->y, this->x, this->y, plansza);
				return true;
			}
			else if(y_gracza > this->y && plansza.wez_pole(this->x, this->y + 1) == '.'){
				zmien_pozycje(this->x, this->y + 1, this->x, this->y, plansza);
				return true;
			}
			else if(y_gracza < this->y && plansza.wez_pole(this->x, this->y - 1) == '.'){
				zmien_pozycje(this->x, this->y - 1, this->x, this->y, plansza);
				return true;
			}
			return false;
		}
		
		void zmien_pozycje(int x_nowe, int y_nowe, int x_stare, int y_stare, Plansza& plansza) override{
			this->x = x_nowe;
			this->y = y_nowe;
			plansza.ustaw_pole(x_stare, y_stare, '.');
			plansza.ustaw_pole(x_nowe, y_nowe, 'Z');
		}
		
		void pojaw_sie_na_mapie(int x_prz, int y_prz, Plansza& plansza) override{
			plansza.ustaw_pole(x_prz, y_prz, 'Z'); 		
		}
		
		int zadaj_obrazenia(){
			return ilosc_zadawanych_obrazen;
		}
		
};


class Player{
	public:
		Player(int x1, int y1){
			x = x1;
			y = y1;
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
		
		void czy_gracz_zyje(bool& gra_trwa){
			if(hp <= 0){
				gra_trwa = false;
			}
		}
		
		void narysuj_polozenie_gracza(Plansza& plansza){
			plansza.ustaw_pole(this->x, this->y, '@'); 
		}
		
		void zmiana_pozycji_gracza(int x_nowe, int y_nowe){
			this->x = x_nowe;
			this->y = y_nowe;
		}
		
		void usuwanie_starej_pozycji_gracza(int x_stare, int y_stare, Plansza& plansza){
			plansza.ustaw_pole(x_stare, y_stare, '.'); 
		}
		
		bool czy_moze_sie_przemiescic(int x_nowe, int y_nowe, Zombie& p1, Plansza& plansza){
			bool czy_moze = true;
			//sprawdzanie czy za granica mapy
			if(x_nowe > plansza.wez_szerokosc() - 2) czy_moze = false;
			if(x_nowe < 1) czy_moze = false;
			if(y_nowe > plansza.wez_wysokosc() - 2) czy_moze = false;
			if(y_nowe < 1) czy_moze = false;
			if (!czy_moze) return false;
			//sprawdzanie czy nie pzrechodzi przez sciany miedzy pokojami
			if(plansza.wez_pole(x_nowe, y_nowe)  == char(219)) czy_moze = false;
			//sprawdzenie czy nie wchodzi w przeciwnika
			//if(plansza[y_nowe][x_nowe] != '.') czy_moze = false;
			//Na razie uwzglednie tylko Zombie!
			if(plansza.wez_pole(x_nowe, y_nowe) == 'Z') {
				czy_moze = false;
				zaatakuj_przeciwnika_na_podstawie_x_y (x_nowe, y_nowe, p1);
			}
			return czy_moze;
		}
		
		void zaatakuj_przeciwnika_na_podstawie_x_y (int x_ataku, int y_ataku, Zombie& przec){
			if (ekwipunek[aktywny_slot]){	
				if(przec.wez_szerokosc() == x_ataku && przec.wez_wysokosc() == y_ataku && ekwipunek[aktywny_slot]->wez_symbol() == '/') {
					przec.dostan_obrazenia(ekwipunek[aktywny_slot]->wez_obrazenia());
				}
			}
		}
		
		int wez_szerokosc(){
			return x;
		}
		
		int wez_wysokosc(){
			return y;
		}
		
		void przyjmij_obrazenia(int ile){
			hp -=ile;
		}
		
		void usun_gracza_z_planszy(Plansza& plansza){
			plansza.ustaw_pole(this->x, this->y, '.'); 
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
		
		void zmiana_aktywnego_slotu(int nowy_slot){
			aktywny_slot = nowy_slot-1;
		}
		
		void wyswietl_hp() {
			std::cout<<"Ilosc zycia: " << hp << en;
		}
		
		void ulecz_sie(int ile_hp){
			hp += ile_hp;
		}
		
		int wez_aktywny_slot(){
			return aktywny_slot;
		}
		
		void usuwanie_z_ekwipunku(int slot){
			ekwipunek[slot].reset();
		}
		
		void uzyj_misktury(){
			if (ekwipunek[aktywny_slot]){
        		if (ekwipunek[aktywny_slot]->wez_leczenie() > 0){
        				ulecz_sie(ekwipunek[aktywny_slot]->wez_leczenie());
        				if(ekwipunek[aktywny_slot]->czy_zuzywalny()){
        					usuwanie_z_ekwipunku(aktywny_slot);
						}
					}
			}
		}
		
	private:
		int x;
		int y;
		int hp;
		int aktywny_slot;
		std::unique_ptr<Przedmiot> ekwipunek[3];
};

void Zombie::zaatakuj(Player& gracz, Plansza& plansza) {
	if (this->czy_moze_zaatakowac(plansza)) {
		gracz.przyjmij_obrazenia(ilosc_zadawanych_obrazen);
	}
}


bool tura_gracza(Player& gracz, bool& gra_trwa, Zombie& p1, Plansza& plansza){
	char klawisz = _getch(); 
	system("cls");

	bool czy_wyk_ruch = false;

	int x_nowe = gracz.wez_szerokosc();
	int y_nowe = gracz.wez_wysokosc();
	int x_stare = x_nowe;
	int y_stare = y_nowe;

	switch (klawisz) {
			
		case 'w': y_nowe--; czy_wyk_ruch = true; break; // Góra
        case 's': y_nowe++; czy_wyk_ruch = true; break; // Dół
        case 'a': x_nowe--; czy_wyk_ruch = true; break; // Lewo
        case 'd': x_nowe++; czy_wyk_ruch = true; break; // Prawo
        case '1': gracz.zmiana_aktywnego_slotu(1); break; 
        case '2': gracz.zmiana_aktywnego_slotu(2); break;
        case '3': gracz.zmiana_aktywnego_slotu(3); break;
        case 'e': gracz.uzyj_misktury(); break;
		case 'q': gra_trwa = false; break;
    }
        
    if(gracz.czy_moze_sie_przemiescic(x_nowe, y_nowe, p1, plansza)) { 
		gracz.zmiana_pozycji_gracza(x_nowe, y_nowe);
       	gracz.usuwanie_starej_pozycji_gracza(x_stare, y_stare, plansza);
       	gracz.narysuj_polozenie_gracza(plansza);
    }
    
    return czy_wyk_ruch;
}

void tura_przeciwnikow(Zombie& p1, Player& gracz, Plansza& plansza){
	if(p1.czy_moze_zaatakowac(plansza)){
		gracz.przyjmij_obrazenia(p1.zadaj_obrazenia());
		return;
	}
	else{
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

int main(){
		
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
	
	for(int i=0; i < 100; i++){
		x_prz = rand() % 20 + 1;
		y_prz = rand() % 6 + 1;
			
		if(plansza.wez_pole(x_prz, y_prz) == '.'){ // nie zakladam sytuacji, ze nie bedzie mogl sie pojawic wgl
			break;
		}
	}
	
	auto p1 = std::make_unique<Zombie>(x_prz, y_prz, 20);
	p1->pojaw_sie_na_mapie(x_prz, y_prz, plansza);
	
	//rysowanie planszy
	
	rysowanie_planszy(*gracz, plansza);
	
	//chodzenie po planszy
	
	bool gra_trwa = true;
	
	while(gra_trwa){
		bool czy_zuzyto_ruch = tura_gracza(*gracz, gra_trwa, *p1, plansza);
		if (!gra_trwa) {
			gracz->usun_gracza_z_planszy(plansza);
			gracz.reset();
			break;
		}	
		
		if(!p1->czy_przeciwnik_zyje()){
			gra_trwa = false;
			p1->usun_przeciwnika_z_planszy(plansza);
			p1.reset();
			break;
		}	
		
		if(czy_zuzyto_ruch){
			tura_przeciwnikow(*p1, *gracz, plansza);
			gracz->czy_gracz_zyje(gra_trwa);
    	}
		rysowanie_planszy(*gracz, plansza);
		//DO TESTOW
		std::cout << "HP Zombie: "; p1->wypisz_zycie();
	}
}
