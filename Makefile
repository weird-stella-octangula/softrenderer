all: main.c
	cc -o main main.c
run: main.c
	./main && feh new.ppm
