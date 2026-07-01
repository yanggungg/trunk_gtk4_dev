/* test_hrt.c */
#include <time.h>
#include <stdio.h>

int main(void)
{
	struct timespec ts;
	int i;

	ts.tv_sec = 0;
	ts.tv_nsec = 500000;  /* 0.5 milliseconds */
	for (i = 0; i < 1000; i++) {
		clock_nanosleep(CLOCK_MONOTONIC, 0, &ts, NULL);
	}
}

