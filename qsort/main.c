#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../common/perf.h"

extern unsigned char data_bin[];
extern unsigned int data_bin_len;

uint64_t *data = (uint64_t *) &data_bin[0];

void sort(uint64_t *p, size_t len) {
	if (len < 2)
		return;

	uint64_t pivot = p[len-1];
	uint64_t temp;
	size_t i, j;

	i = 0;
	for (j = 0; j < len-1; ++j) {
		if (p[j] <= pivot) {
			temp = p[i];
			p[i] = p[j];
			p[j] = temp;
			i = i + 1;
		}
	}

	sort(p, i);
	p[len-1] = p[i];
	p[i] = pivot;
	sort(p+i+1, len-i-1);
}

int main(void) {
	size_t i;
	size_t len = data_bin_len/8;

	perf_init();

	perf_start();
	sort(data, len);
	perf_finish();

	for (i = 1; i < len; ++i) {
		if (data[i-1] > data[i]) {
			printf("sort incorrect at %zu", i);
			exit(1);
		}
	}

	perf_summary();
}
