// eratosthenes.h
// Řešení IJC-DU1, příklad a), 23.3.2024
// Autor: Dinara Garipova, FIT
// Přeloženo: gcc 11.4

#ifndef ERATOSTHENES_H
#define ERATOSTHENES_H

#include "bitset.h" // Vkládáme vlastní hlavičkový soubor pro implementaci bitového pole.
#include <math.h> // Vkládáme hlavičkový soubor pro matematické funkce (pro sqrt()).

// Deklarace funkce Eratosthenes s parametrem jmeno_pole typu bitset_t.
void Eratosthenes (bitset_t jmeno_pole);

#endif //ERATOSTHENES_H