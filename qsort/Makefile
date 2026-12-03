
qsort: main.c ../common/perf.c data.c
	$(CC) -fstack-protector-strong -O2 -D_FORTIFY_SOURCE=2 main.c ../common/perf.c data.c -o qsort

data.c: data.bin
	xxd -i data.bin > data.c

data.bin:
	dd if=/dev/urandom of=data.bin bs=2048 count=8

