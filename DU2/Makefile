# Řešení IJC-DU2, příklad b), 24.04.2024
# Autor: Dinara Garipova, FIT
CC = gcc
CXX = g++

CFLAGS = -std=c11 -pedantic -Wall -Wextra -O2
CXXFLAGS = -std=c++17 -pedantic -Wall -Wextra -O2
LDFLAGS = -fPIC


all: tail wordcount wordcount-dynamic wordcount-statistics libhtab.a libhtab.so wordcount-cc

wordcount-cc: wordcount.cc 
	$(CXX) $(CXXFLAGS) wordcount.cc -g -o wordcount-cpp

tail: tail.o io.o
	$(CC) $(CFLAGS) -o $@ $^

wordcount-statistics: wordcount-stat.o io.o libhtab.a
	$(CC) $(CFLAGS) -o $@ $^ 

wordcount: wordcount.o io.o libhtab.a
	$(CC) $(CFLAGS) -o $@ $^ 

wordcount-dynamic: wordcount.o io.o libhtab.so
	$(CC) $(CFLAGS) $^ -o $@

io.o: io.c io.h
	$(CC) $(CFLAGS) -c $< -o $@

tail.o: tail.c
	$(CC) $(CFLAGS) -c $< -o $@

wordcount.o: wordcount.c 
	$(CC) $(CFLAGS) -c $< -o $@

wordcount-stat.o: wordcount.c
	$(CC) -DSTATISTICS $(CFLAGS) -c $< -o $@

libhtab.a: htab_bucket_count.o htab_clear.o htab_erase.o htab_find.o htab_for_each.o htab_free.o htab_hash_function.o htab_init.o htab_lookup_add.o  htab_size.o htab_statistics.o
	ar rcs libhtab.a $^

libhtab.so: htab_bucket_count.o htab_clear.o htab_erase.o htab_find.o htab_for_each.o htab_free.o htab_hash_function.o htab_init.o htab_lookup_add.o  htab_size.o htab_statistics.o
	$(CC) $(CFLAGS) -fPIC -shared $^ -o $@


%.o: %.c htab.h htab_structures.h
	$(CC) $(CFLAGS) -fPIC -c $<


run: wordcount wordcount-statistics wordcount-dynamic tail wordcount-cc
	seq 1000000 2000000|shuf -n 100 > test.txt
	
	./wordcount < test.txt
	./wordcount-statistics < test.txt
	LD_LIBRARY_PATH="." ./wordcount-dynamic < test.txt
	./wordcount-cpp < test.txt
	rm test.txt

clean:
	rm -f *.o *.so *.a tail wordcount wordcount-dynamic wordcount-statistics wordcount-cpp xgarip00.zip

zip:
	zip xgarip00.zip *.c *.cc *.h makefile