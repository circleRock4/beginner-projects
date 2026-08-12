comp = clang++
flags = -std=c++17 -Wall -g

main: main.o
	$(comp) main.o -o main

main.o: main.cpp myVector.h
	$(comp) $(flags) -c main.cpp -o main.o

run: main
	./main

clean:
	rm -f *.o main

valgrind:
	valgrind --leak-check=full --show-leak-kinds=all ./main