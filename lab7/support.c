#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <x86intrin.h>
#include "benchmark.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <sched.h>
#include <unistd.h>
#endif
#ifdef USE_ITT
#include <ittnotify.h>
static __itt_domain *measurement_domain;

void region_begin(const char *part, const char *variant, const char *data) {
	char name[128];
	snprintf(name, sizeof(name), "%s_%s_%s", part, variant, data);
	if (!measurement_domain) {
		measurement_domain = __itt_domain_create("lab7");
	}

	__itt_task_begin(measurement_domain, __itt_null, __itt_null, __itt_string_handle_create(name));
}

void region_end(void) {
	__itt_task_end(measurement_domain);
}
#else
void region_begin(const char *part, const char *variant, const char *data) {
	(void)part;
	(void)variant;
	(void)data;
}

void region_end(void) {
}
#endif

static uint32_t random_state = 123456789;

void reset_random(void) {
	random_state = 123456789;
}

uint32_t random_number(void) {
	random_state ^= random_state << 13;
	random_state ^= random_state >> 17;
	random_state ^= random_state << 5;
	return random_state;
}

double now_seconds(void) {
#ifdef _WIN32
	LARGE_INTEGER t, f;
	QueryPerformanceCounter(&t);
	QueryPerformanceFrequency(&f);
	return (double)t.QuadPart / f.QuadPart;
#else
	struct timespec t;
	clock_gettime(CLOCK_MONOTONIC, &t);
	return t.tv_sec + t.tv_nsec * 1e-9;
#endif
}

void pin_thread(void) {
#ifdef _WIN32
	DWORD_PTR p, s;
	if (!GetProcessAffinityMask(GetCurrentProcess(), &p, &s) ||
	    !SetThreadAffinityMask(GetCurrentThread(), p & (~p + 1))) {
		fprintf(stderr, "affinity failed\n");
		exit(2);
	}
#else
	cpu_set_t allowed, one;
	CPU_ZERO(&one);
	if (sched_getaffinity(0, sizeof allowed, &allowed)) {
		exit(2);
	}

	for (int i = 0; i < CPU_SETSIZE; i++) {
		if (CPU_ISSET(i, &allowed)) {
			CPU_SET(i, &one);
			break;
		}
	}

	if (sched_setaffinity(0, sizeof one, &one)) {
		exit(2);
	}
#endif
}

/* Частота TSC относительно системного таймера. */
void print_reference_frequency(void) {
	puts("run,reference_hz");
	for (int run = 0; run < 7; run++) {
		double start = now_seconds();
		_mm_lfence();
		uint64_t before = __rdtsc();
#ifdef _WIN32
		Sleep(100);
#else
		struct timespec delay = {0, 100000000};
		nanosleep(&delay, NULL);
#endif
		_mm_lfence();
		uint64_t after = __rdtsc();
		double elapsed = now_seconds() - start;
		printf("%d,%.3f\n", run, (after - before) / elapsed);
	}
}
