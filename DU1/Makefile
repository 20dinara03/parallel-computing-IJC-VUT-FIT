CC = gcc
CFLAGS = -O2 -g -std=c11 -pedantic -Wall -Wextra 

all: primes primes-i 

run: primes primes-i no-comment
	ulimit -s 5203500 && ./primes
	ulimit -s 5203500 && ./primes-i
	./no-comment no-comment.c
	./no-comment no-comment.c >no-comment-result

error.o: error.c error.h
eratosthenes.o: eratosthenes.c eratosthenes.h bitset.h error.h
primes.o: primes.c eratosthenes.h bitset.h error.h
no-comment.o: no-comment.c error.h

no-comment: no-comment.o error.o
	$(CC) $(CFLAGS) -o $@ -lm $^

primes: primes.o eratosthenes.o error.o
	$(CC) $(CFLAGS) $^ -o $@ -lm

eratosthenes-i.o: eratosthenes.c eratosthenes.h bitset.h error.h
	$(CC) $(CFLAGS) -DUSE_INLINE -c $< -o $@

primes-i.o: primes.c bitset.h eratosthenes.h error.h
	$(CC) $(CFLAGS) -DUSE_INLINE -c $< -o $@



primes-i: primes-i.o eratosthenes-i.o error.o
	$(CC) $(CFLAGS) -DUSE_INLINE $^ -o $@ -lm

zip:
	zip xgarip00 *.c *.h Makefile

clean:
	rm -f *.o primes primes-i no-comment