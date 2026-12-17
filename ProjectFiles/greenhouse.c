#include "greenhouse.h"

bool dht22_decode(const uint8_t raw[5], dht22_reading_t *out)
{
	/* The sensor sends only the low byte of the sum. */
	if ((uint8_t)(raw[0] + raw[1] + raw[2] + raw[3]) != raw[4]) return false;

	int hum = (raw[0] << 8) | raw[1];
	int temp = ((raw[2] & 0x7F) << 8) | raw[3];
	if (raw[2] & 0x80) temp = -temp; /* the top bit is the sign */

	/* Outside what a DHT22 can measure. All zeros also lands here: a silent line has a valid checksum. */
	if (hum <= 0 || hum > 1000 || temp < -400 || temp > 800) return false;

	out->hum_tenths = hum;
	out->temp_tenths = temp;
	return true;
}

int filter_add(filter_t *f, int value)
{
	f->values[f->next] = value;
	f->next = (f->next + 1) % FILTER_SIZE;
	if (f->count < FILTER_SIZE) f->count++;

	int sorted[FILTER_SIZE];
	for (int i = 0; i < f->count; i++) {
		int j = i;
		for (; j > 0 && sorted[j - 1] > f->values[i]; j--) sorted[j] = sorted[j - 1];
		sorted[j] = f->values[i];
	}
	return sorted[f->count / 2];
}

bool alert_update(alert_t *a, int value, int threshold, int margin)
{
	if (value > threshold) a->on = true;
	else if (value < threshold - margin) a->on = false;
	return a->on;
}
