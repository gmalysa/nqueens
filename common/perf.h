#ifndef COMMON_PERF_H
#define COMMON_PERF_H

#include <stdint.h>

#include <linux/perf_event.h>
#include <sys/syscall.h>

struct perf_read_format {
	uint64_t value;
	uint64_t time_enabled;
};

void perf_init(void);
void perf_start(void);
void perf_finish(void);
void perf_summary(void);

#endif
