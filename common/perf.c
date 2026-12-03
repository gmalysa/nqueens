#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "perf.h"

static struct perf_read_format inst[2];
static struct perf_read_format cycles[2];
static int fd[2];

void perf_init(void) {
	struct perf_event_attr attr;

	memset(&attr, 0, sizeof(attr));
	attr.type = PERF_TYPE_HARDWARE;
	attr.config = PERF_COUNT_HW_CPU_CYCLES;
	attr.size = PERF_ATTR_SIZE_VER5;
	attr.read_format = PERF_FORMAT_TOTAL_TIME_ENABLED;
	attr.exclude_kernel = 1;
	attr.exclude_hv = 1;
	attr.disabled = 0;
	attr.inherit = 1;

	fd[0] = syscall(SYS_perf_event_open, &attr, 0, -1, -1, 0);
	if (fd[0] < 0) {
		printf("failed to create perf event for cpu cycles\n");
		exit(1);
	}

	attr.config = PERF_COUNT_HW_INSTRUCTIONS;
	fd[1] = syscall(SYS_perf_event_open, &attr, 0, -1, -1, 0);
	if (fd[1] < 0) {
		printf("failed to create perf event for instructions\n");
		exit(1);
	}
}

void perf_start(void) {
	read(fd[0], &cycles[0], sizeof(cycles[0]));
	read(fd[1], &inst[0], sizeof(inst[0]));
}

void perf_finish(void) {
	read(fd[0], &cycles[1], sizeof(cycles[1]));
	read(fd[1], &inst[1], sizeof(inst[1]));
}

void perf_summary(void) {
	printf("cycles %zu, instructions %zu\n", cycles[1].value - cycles[0].value,
		inst[1].value - inst[0].value);
}
