all: mmc
# Cambiamos el fileName scanner.o por scanner.c
# Cambiamos el compilador cc por gcc
mmc: main.c scanner.h scanner.c
	gcc -c main.c
	gcc -o mmc main.o scanner.c

# Ajustamos el ./mmc a mmc para usarlo en el SO Windows
test: mmc
	mmc < test_ok
	mmc < test_error


# Colocamos el clean anterior para usar en sistemas unix (si profe, lo dejamos por vos)
clean:
	del /Q *.o
	del /Q mmc.exe

