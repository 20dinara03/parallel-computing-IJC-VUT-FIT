// bitset.h
// Řešení IJC-DU1, příklad a), 23.3.2024
// Autor: Dinara Garipova, FIT
// Přeloženo: gcc 11.4


#ifndef BITSET_H
#define BITSET_H

#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <limits.h>
#include "error.h"

// Definice datovych typu
typedef unsigned long *bitset_t;
typedef unsigned long bitset_index_t;

#define UNLG_SIZE sizeof(unsigned long)
#define UNLG_BIT_SIZE UNLG_SIZE * CHAR_BIT

// Definice maker

// Definuje a _nuluje_ proměnnou jmeno_pole
#define bitset_create(jmeno_pole, velikost) \
    static_assert(velikost > 0, "The array is badly initialized"); \
    unsigned long (jmeno_pole)[1 + (((velikost) / UNLG_BIT_SIZE) + (((velikost) % UNLG_BIT_SIZE) == 0 ? 0 : 1)) ] = {(velikost), 0, }

// Definuje proměnnou jmeno_pole tak, aby byla kompatibilní s polem vytvořeným pomocí bitset_create, ale pole bude alokováno dynamicky
#define bitset_alloc(jmeno_pole, velikost) \
    assert(velikost > 0); \
    bitset_t (jmeno_pole) = calloc(1 + (((velikost) / UNLG_BIT_SIZE) + (((velikost) % UNLG_BIT_SIZE) == 0 ? 0 : 1)), UNLG_SIZE); \
    if(jmeno_pole == NULL) { \
        error_exit("bitset_alloc: Chyba alokace paměti\n"); \
    } \
    jmeno_pole[0] = (velikost);

#ifdef USE_INLINE

// Definice inline funkcí

//Uvolní paměť dynamicky (pomocí bitset_alloc) alokovaného pole
static inline void bitset_free(bitset_t jmeno_pole)
{
    if (jmeno_pole == NULL)
        return;
    free(jmeno_pole);
}

//Vrátí deklarovanou velikost pole v bitech (uloženou v poli)
static inline bitset_index_t bitset_size(bitset_t jmeno_pole)
{
    return jmeno_pole[0];
}

//Vynuluje(false) nebo nastaví na 1(true) celý obsah pole
static inline void bitset_fill(bitset_t jmeno_pole, bool bool_vyraz) {
    bitset_index_t num_elements = 1 + ((bitset_size(jmeno_pole) / UNLG_BIT_SIZE) + ((bitset_size(jmeno_pole) % UNLG_BIT_SIZE) != 0));
    
    for (bitset_index_t i = 1; i < num_elements; ++i) {
        jmeno_pole[i] = bool_vyraz ? ~0UL : 0; 
    }
}

//Nastaví zadaný bit v poli na hodnotu zadanou výrazem (nulový výraz == false == bit 0, jinak bit 1)
static inline void bitset_setbit(bitset_t jmeno_pole, bitset_index_t index, bool vyraz) {
    if (index >= bitset_size(jmeno_pole)) {
        error_exit("bitset_setbit: Index %lu mimo rozsah 0..%lu",index, bitset_size(jmeno_pole), 0);
    }

    if (vyraz) {
        jmeno_pole[(index) / (UNLG_BIT_SIZE) + 1] |= (1UL << ((index) % (UNLG_BIT_SIZE)));
    } else {
        jmeno_pole[(index) / (UNLG_BIT_SIZE) + 1] &= ~(1UL << ((index) % (UNLG_BIT_SIZE)));
    }
}

//Získá hodnotu zadaného bitu, vrací hodnotu 0 nebo 1
static inline int bitset_getbit(bitset_t jmeno_pole,bitset_index_t index)
{
    if (index >= bitset_size(jmeno_pole)) {
        error_exit("bitset_getbit: Index %lu mimo rozsah 0..%lu",index, bitset_size(jmeno_pole), 0);
    }

    return ((((jmeno_pole)[(index) / (UNLG_BIT_SIZE) + 1]) & (1UL << ((index) % (UNLG_BIT_SIZE)))) ? 1 : 0);
}

#else

//Uvolní paměť dynamicky (pomocí bitset_alloc) alokovaného pole
#define bitset_free(jmeno_pole) \
    do { \
        if (jmeno_pole == NULL) \
            break; \
        free(jmeno_pole); \
    } while (0)

//Vrátí deklarovanou velikost pole v bitech (uloženou v poli)
#define bitset_size(jmeno_pole) (jmeno_pole[0])

//Vynuluje(false) nebo nastaví na 1(true) celý obsah pole
#define bitset_fill(jmeno_pole, bool_vyraz) \
    do { \
        bitset_index_t num_elements = 1 + ((bitset_size(jmeno_pole) / UNLG_BIT_SIZE) + ((bitset_size(jmeno_pole) % UNLG_BIT_SIZE) != 0)); \
        for (bitset_index_t i = 1; i < num_elements; ++i) { \
            jmeno_pole[i] = bool_vyraz ? ~0UL : 0; \
        } \
    } while (0)

//Nastaví zadaný bit v poli na hodnotu zadanou výrazem (nulový výraz == false == bit 0, jinak bit 1)
#define bitset_setbit(jmeno_pole, index, vyraz) \
     ((index >= bitset_size(jmeno_pole)) ? \
     ((error_exit("bitset_setbit: Index %lu mimo rozsah 0..%lu",index, bitset_size(jmeno_pole))), 0) : \
     ((vyraz) ? \
     (jmeno_pole[(index) / (UNLG_BIT_SIZE) + 1] |= (1UL << ((index) % (UNLG_BIT_SIZE)))) : \
     (jmeno_pole[(index) / (UNLG_BIT_SIZE) + 1] &= ~(1UL << ((index) % (UNLG_BIT_SIZE))))))

//Získá hodnotu zadaného bitu, vrací hodnotu 0 nebo 1
#define bitset_getbit(jmeno_pole, index) \
     ((index >= bitset_size(jmeno_pole)) ? \
     ((error_exit("bitset_getbit: Index %lu mimo rozsah 0..%lu",index, bitset_size(jmeno_pole))), 0) : \
     ((((jmeno_pole)[(index) / (UNLG_BIT_SIZE) + 1]) >> ((index % (UNLG_BIT_SIZE)))) & 1))

#endif //USE_INLINE

#endif // BITSET_H