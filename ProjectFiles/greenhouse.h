/* Decisions of the greenhouse controller, with no hardware calls, so they can be tested on a PC. */
#ifndef GREENHOUSE_H_
#define GREENHOUSE_H_

#include <stdbool.h>
#include <stdint.h>

/* How far a value must fall below its threshold before the alert switches off again. */
#define TEMP_MARGIN 10   /* tenths of a degree */
#define AIR_MARGIN 100   /* ADC counts */
#define LIGHT_MARGIN 100 /* ADC counts */

#define DHT_MAX_FAILURES 3
#define FILTER_SIZE 5

typedef struct { int temp_tenths; int hum_tenths; } dht22_reading_t;
typedef struct { int values[FILTER_SIZE]; int count; int next; } filter_t;
typedef struct { bool on; } alert_t;

/* Checks the checksum and converts the 5 bytes. Leaves *out unchanged and returns false if they are wrong. */
bool dht22_decode(const uint8_t raw[5], dht22_reading_t *out);

/* Adds a sample and returns the median of the last few, which removes single spikes. */
int filter_add(filter_t *f, int value);

/* On above `threshold`, off below `threshold - margin`, unchanged in between. */
bool alert_update(alert_t *a, int value, int threshold, int margin);

#endif
