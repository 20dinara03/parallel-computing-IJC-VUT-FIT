// primes.c
// Řešení IJC-DU1, příklad a), 23.3.2024
// Autor: Dinara Garipova, FIT
// Přeloženo: gcc 11.4

#include <time.h>
#include "eratosthenes.h"

#define N 666000000 // maximální velikost pole bitů
#define CNT 10 // počet potřebných prvočísel

int main() {
    clock_t start = clock(); // Časový údaj pro měření času běhu programu
    bitset_create(jmeno_pole, N); // Vytvoření bitového pole
    bitset_fill(jmeno_pole, 1); // Nastavení všech bitů v poli na 1
    Eratosthenes(jmeno_pole); // Volání funkce Eratosthenes pro nalezení prvočísel
    
    unsigned long primes_to_print[10] = {0,}; // Pole pro uložení prvních deseti prvočísel
    int counter = CNT - 1; // Počítadlo pro indexaci prvočísel v poli

	// Procházení bitového pole zpětně od největšího čísla
	for (unsigned i = N - 1; counter >= 0; i-=2) {

		if(bitset_getbit(jmeno_pole, i)) { // Pokud je bit nastaven na 1, znamená to prvočíslo
			primes_to_print[counter] = i; // Uložení prvočísla do pole
			counter--; // Snížení počítadla
		}
	}

	// Tisk prvních deseti nalezených prvočísel
	for (int k = 0; k < CNT; k++) {
		printf("%lu\n", primes_to_print[k]);
	}

	// Výpis času trvání programu
    fprintf(stderr, "Time=%.3g\n", (double) (clock() - start) / CLOCKS_PER_SEC);
    return 0;
}
