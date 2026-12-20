/* Unit tests of ProjectFiles/greenhouse.c. Run with: make test */
#include <stdio.h>
#include "../ProjectFiles/greenhouse.h"

static int failed, checked;
#define CHECK(x) do { checked++; if (!(x)) { failed++; printf("FAILED line %d: %s\n", __LINE__, #x); } } while (0)

static bool decode(int hum, int temp, dht22_reading_t *r)
{
	int t = temp < 0 ? (-temp | 0x8000) : temp;
	uint8_t raw[5] = { hum >> 8, hum, t >> 8, t, 0 };
	raw[4] = raw[0] + raw[1] + raw[2] + raw[3];
	return dht22_decode(raw, r);
}

int main(void)
{
	dht22_reading_t r = { 1, 2 };
	int wrong = 0;
	for (int h = 1; h <= 1000; h++)
		for (int t = -400; t <= 800; t++)
			if (!decode(h, t, &r) || r.hum_tenths != h || r.temp_tenths != t) wrong++;
	CHECK(wrong == 0); /* every reading the sensor can send */

	uint8_t datasheet[5] = { 0x02, 0x8C, 0x01, 0x5F, 0xEE }; /* 65.2 %, 35.1 C */
	CHECK(dht22_decode(datasheet, &r) && r.hum_tenths == 652 && r.temp_tenths == 351);
	datasheet[1] ^= 4;
	CHECK(!dht22_decode(datasheet, &r) && r.hum_tenths == 652); /* a flipped bit is refused, last value kept */
	uint8_t silent[5] = { 0 };
	CHECK(!dht22_decode(silent, &r));

	filter_t f = { 0 };
	CHECK(filter_add(&f, 100) == 100);
	for (int i = 0; i < 4; i++) filter_add(&f, 100);
	CHECK(filter_add(&f, 4095) == 100); /* one spike does nothing */
	filter_add(&f, 4095);
	CHECK(filter_add(&f, 4095) == 4095); /* a lasting change gets through on the third sample */

	alert_t a = { false };
	CHECK(!alert_update(&a, 300, 300, 10));
	CHECK(alert_update(&a, 301, 300, 10));
	CHECK(alert_update(&a, 290, 300, 10)); /* stays on inside the margin */
	CHECK(!alert_update(&a, 289, 300, 10));
	CHECK(!alert_update(&a, 300, 300, 10));

	printf("%d of %d checks passed\n", checked - failed, checked);
	return failed != 0;
}
