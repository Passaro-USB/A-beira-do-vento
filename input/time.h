#ifndef TIME_H
#define TIME_H

#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

#define MAX_TIMERS 256

enum TimerType {
	COUNT_UP,
	COUNT_DOWN,
	CYCLING_UP,
	CYCLING_DOWN,
};

struct Timer {
	double value;
	double max;
	enum TimerType type;
};

typedef struct Time {
	double global_timer;
	double delta;
	uint32_t timer_count;
	struct Timer timers[MAX_TIMERS];
} Time;

uint32_t create_timer(Time* time, enum TimerType type, double max);
double read_timer(Time* time, uint32_t id);
void reset_timer(Time* time, uint32_t id);
void set_timer_max(Time* time, uint32_t id);
void update_timers(Time* time);

#endif
