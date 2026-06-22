tests: test.o
	g++ test.o -o tests -L/usr/local/lib -lgtest -lgtest_main -pthread

program: main.o
	g++ main.o -o program

main.o: main.cpp sequence.hpp generator.hpp fibonaccigenerator.hpp exceptions.hpp dynamicarray.hpp circularbuffer.hpp functiongenerator.hpp lazysequence.hpp appendgenerator.hpp concatgenerator.hpp ordinal.hpp
	g++ -std=c++17 -stdlib=libc++ main.cpp -c

test.o: test.cpp sequence.hpp generator.hpp fibonaccigenerator.hpp exceptions.hpp dynamicarray.hpp circularbuffer.hpp functiongenerator.hpp lazysequence.hpp appendgenerator.hpp concatgenerator.hpp ordinal.hpp
	g++ -std=c++17 -stdlib=libc++ -I/usr/local/include test.cpp -c

clean:
	rm -f tests program *.o

run:
	./program

test:
	./tests