all:
	gcc main.c bms.c adc.c can.c -o bms.exe

run:
	./bms.exe