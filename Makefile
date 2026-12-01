
queens: main.c
	$(CC) -fstack-protector-strong -O2 -D_FORTIFY_SOURCE=2 main.c -o queens
