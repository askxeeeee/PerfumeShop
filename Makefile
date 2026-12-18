all: app

app: main.o perfume.o
	gcc -o app main.o perfume.o

main.o: main.c perfume.h
	gcc -c main.c

perfume.o: perfume.c perfume.h
	gcc -c perfume.c

run: app
	./app

clean:
	rm -f main.o perfume.o app
