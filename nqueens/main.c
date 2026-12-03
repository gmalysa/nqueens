#define QUEENS 9

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "../common/perf.h"

#define ARRAY_SIZE(x) (sizeof(x) / sizeof(x[0]))

int q[QUEENS];

void print_n(size_t n, char p, char c) {
	while (n > 0) {
		printf("%c%c", p, c);
		n = n - 1;
	}
}

void print_space(size_t n) {
	print_n(n, '|', ' ');
}

void print_line(void) {
	print_n(QUEENS, '+', '-');
	printf("+\n");
}

void print(void) {
	size_t i, j;

	for (i = 0; i < ARRAY_SIZE(q); ++i) {
		print_line();
		for (j = 0; j < ARRAY_SIZE(q); ++j) {
			if (q[j] == i) {
				print_space(j);
				printf("|x");
				print_space(QUEENS-j-1);
				printf("|\n");
			}
		}
	}
	print_line();
}

size_t place(int row) {
	int i, j;
	size_t ret = 0;

	if (row >= QUEENS) {
		return 1;
	}

	for (j = 0; j < QUEENS; ++j) {
		if (q[j] >= 0)
			continue;

		for (i = 0; i < j; ++i) {
			if (q[i] >= 0 && row - q[i] == j-i)
				goto next_loop;
		}

		for (i = j+1; i < QUEENS; ++i) {
			if (q[i] >= 0 && row - q[i] == i-j)
				goto next_loop;
		}

		q[j] = row;
		ret += place(row+1);
		q[j] = -1;
	next_loop:
	}

	return ret;
}

int main(void) {
	size_t i, j;
	size_t solutions = 0;
	ssize_t count;
	struct perf_read_format perf_inst[2];
	struct perf_read_format perf_cycles[2];
	struct perf_event_attr attr;
	int perf_fd[2];

	perf_start();

	for (j = 0; j < QUEENS; ++j) {
		for (i = 0; i < QUEENS; ++i) {
			q[i] = -1;
		}

		q[j] = 0;
		solutions += place(1);
	}

	perf_finish();
	printf("found %zu solutions\n", solutions);
	perf_summary();
}
