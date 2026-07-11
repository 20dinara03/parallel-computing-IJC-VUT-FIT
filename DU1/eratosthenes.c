// eratosthenes.c
// Řešení IJC-DU1, příklad a), 23.3.2024
// Autor: Dinara Garipova, FIT
// Přeloženo: gcc 11.4

#include "eratosthenes.h" // Vkládáme vlastní hlavičkový soubor.

// Implementace funkce Eratosthenes pro nalezení prvočísel v bitovém poli.
void Eratosthenes(bitset_t jmeno_pole)
{
    // Nastavíme první dva bity v bitovém poli na 0, jelikož 0 a 1 nejsou prvočísla.
    bitset_setbit(jmeno_pole, 0, 0);
    bitset_setbit(jmeno_pole, 1, 0);

    // Získáme velikost bitového pole.
    bitset_index_t velikost = bitset_size(jmeno_pole);
    // Určíme horní limit pro kontrolu prvočísel, což je odmocnina z velikosti pole.
    bitset_index_t limit = sqrt(velikost);

    // Procházíme čísla od 2 do limitu.
    for(bitset_index_t i = 2; i <= limit; i++)
    {
        // Pokud je aktuální číslo prvočíslo (je nastaveno na 1 v bitovém poli).
        if(bitset_getbit(jmeno_pole, i) == 1)
        {
            // Procházíme všechna násobky aktuálního prvočísla a nastavíme je na 0 v bitovém poli.
            for(bitset_index_t j = i * i; j < velikost; j += i)
            {
                bitset_setbit(jmeno_pole, j, 0);
            }
        }
    }
}