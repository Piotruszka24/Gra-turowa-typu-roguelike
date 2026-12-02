	#include <iostream>
	#include <vector>
	#include <time.h>
	
	#define en '\n'
	
	const int WYSOKOSC_ = 20;
	const int SZEROKOSC_ = 75;
	
	char plansza[WYSOKOSC_][SZEROKOSC_]; //PLANSZA[Y][X]
	
	class Pokoj{
		public:
			Pokoj(int x1, int y1, int szer1, int wys1){
				x = x1;
				y = y1;
				szerokosc = szer1;
				wysokosc = wys1;
				srodek_x = (x + x + szerokosc) / 2;
				srodek_y = (y + y + wysokosc) / 2;
			}
			
			bool czy_sie_styka(const Pokoj& drugi){
				bool czy_styka = true;
				if(this->x + this->szerokosc + 1 < drugi.x ||
				   this-> x > drugi.x + drugi.szerokosc + 1 ||
				   this->y + this->wysokosc + 1 < drugi.y  ||
				   this->y > drugi.y + drugi.wysokosc + 1) czy_styka = false;
				return czy_styka;
			}
			
			void rysowanie_pokoju(){
				for(int i=this->y; i < this->y + this->wysokosc; i++){
					for(int j = this->x; j < this->x + this->szerokosc; j++){
						plansza[i][j] = '.';
					}
				}
			}
			
			bool czy_za_mapa(){
    			if(this->x >= 1 && this->y >= 1 && this->x + this->szerokosc < SZEROKOSC_ && this->y + this->wysokosc < WYSOKOSC_) return true;
    			return false;
			}
			
			void rysowanie_korytarza(const Pokoj& drugi){
				int x_podm = this->srodek_x;
				int y_podm = this->srodek_y;
				while(x_podm != drugi.srodek_x){
					plansza[y_podm][x_podm] = '.';
					if(x_podm > drugi.srodek_x) x_podm--;
					else x_podm++;
				}
				while(y_podm != drugi.srodek_y){
					plansza[y_podm][x_podm] = '.';
					if(y_podm > drugi.srodek_y) y_podm--;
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
	
	
	int main(){
		
		srand(time(0));
		
		//Rysowanie pustej planszy zapełnionej scianami
		
		for(int i=0; i<WYSOKOSC_; i++){
			for(int j=0; j<SZEROKOSC_; j++) plansza[i][j]= char(219);//char(178);'-';
		}
		
		for(int i=0; i<WYSOKOSC_; i++){
			for(int j=0; j<SZEROKOSC_; j++) std::cout << plansza[i][j];
			std::cout << en;
		}
		
			std::cout<< en;
		
		//tworzenie pokoi - losowej ilosci
		
		std::vector<Pokoj> lista_pokoi;
		int liczba_pokoi = rand() % 4 + 4;
		
		
		for(int i=0; i < liczba_pokoi; i++){
			int ilosc_prob = 0;
			for(; ilosc_prob < 100; ilosc_prob++){
				int x = rand() % (SZEROKOSC_ - 2) + 1;
				int y = rand() % (WYSOKOSC_ - 2) + 1;
				int szer = rand() % 10 + 6;
				int wys = rand() % 6 + 4;
				Pokoj nowy(x, y, szer, wys);
				
				bool czy_pokoj_moze_powstac = true;
				if(nowy.czy_za_mapa() == false) czy_pokoj_moze_powstac = false;	
				
				if(lista_pokoi.empty()){
					if(czy_pokoj_moze_powstac == true){
						lista_pokoi.push_back(nowy);
						nowy.rysowanie_pokoju();
						break;
					}
				}
				
				else{
					for(size_t m = 0; m < lista_pokoi.size(); m++) {
						if(lista_pokoi[m].czy_sie_styka(nowy) == true){
						czy_pokoj_moze_powstac = false;
						break;	
						} 	
					}
					if(czy_pokoj_moze_powstac == true){
						lista_pokoi.push_back(nowy);
						nowy.rysowanie_pokoju();
						break;
					}
				}
			}
		}
		
		//rysowanie z pokoojami
		
		for(int i=0; i<WYSOKOSC_; i++){
			for(int j=0; j<SZEROKOSC_; j++) std::cout << plansza[i][j];
			std::cout << en;
		}
		
		std::cout << en;
		
		//rysowanie z pokoojami i korytarzami
		
		for(size_t m = 0; m < lista_pokoi.size() - 1; m++) {
			lista_pokoi[m].rysowanie_korytarza(lista_pokoi[m+1]);
		}
		
		for(int i=0; i<WYSOKOSC_; i++){
			for(int j=0; j<SZEROKOSC_; j++) std::cout << plansza[i][j];
			std::cout << en;
		}
		
		
	}
