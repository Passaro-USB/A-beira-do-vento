#include "time.h"

uint32_t create_timer(Time* time, enum TimerType type, double max) {
	time->timers[time->timer_count].type = type;
	time->timers[time->timer_count].max = max;
	if (time->timers[time->timer_count].type == COUNT_DOWN || time->timers[time->timer_count].type == CYCLING_DOWN) {
		time->timers[time->timer_count].value = max;
	} 
	return time->timer_count ++;
}

double read_timer(Time* time, uint32_t id) {
	return time->timers[id].value;
}

void reset_timer(Time* time, uint32_t id) {
	if (time->timers[id].type == COUNT_DOWN || time->timers[id].type == CYCLING_DOWN) {
		time->timers[id].value = time->timers[id].max;
	} else {
		time->timers[id].value = 0.0;
	}
}

void set_timer_max(Time* time, uint32_t id) {
	if (time->timers[id].type == COUNT_DOWN || time->timers[id].type == CYCLING_DOWN) {
		time->timers[id].value = 0.0;
	} else {
		time->timers[id].value = time->timers[id].max;
	}
}

void update_timers(Time* time) {
	double now = glfwGetTime();
	time->delta = now - time->global_timer;
	for (int i = 0; i < MAX_TIMERS; i++) {
		switch (time->timers[i].type)  {
			case COUNT_UP:
				time->timers[i].value = fmin(time->timers[i].value + time->delta,
						time->timers[i].max);
				break;
			case COUNT_DOWN:
				time->timers[i].value = fmax(time->timers[i].value - time->delta, 0.0);
				break;
			case CYCLING_UP:
				time->timers[i].value += time->delta;
				time->timers[i].value *= time->timers[i].value >= time->timers[i].max;
				break;
			case CYCLING_DOWN:
				time->timers[i].value -= time->delta;
				time->timers[i].value *= time->timers[i].value > 0.0? 
						time->timers[i].value : time->timers[i].max;
				break;
		};
	}
	time->global_timer = now;
}
