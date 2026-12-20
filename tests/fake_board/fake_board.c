/* A pretend STM32 board: a virtual clock, a DHT22 that answers bit by bit, two analog sensors and three LEDs.
 *
 * It reads one line per firmware loop from stdin:  temp_tenths hum_tenths air_adc light_adc fault
 *   fault: 0 = fine, 1 = one flipped bit in the DHT22 answer, 2 = DHT22 unplugged
 * and prints, for each loop:  LED_temp LED_air LED_light displayed_temp displayed_humidity
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"

GPIO_TypeDef PORT_A, PORT_B, PORT_C, PORT_F;
static uint64_t now_ns, timer_start, released_at;
static int temp, hum, air, light, fault, led[16], loops, pulled_low, answering;
static uint8_t frame[5];
static int shown_temp, shown_hum;

static void tick(void) { now_ns += 1000; } /* one HAL call and its loop, about 1 us */

static void load_row(void)
{
	if (scanf("%d %d %d %d %d", &temp, &hum, &air, &light, &fault) != 5) { fflush(stdout); exit(0); }
	int t = temp < 0 ? (-temp | 0x8000) : temp;
	frame[0] = hum >> 8; frame[1] = hum; frame[2] = t >> 8; frame[3] = t;
	frame[4] = frame[0] + frame[1] + frame[2] + frame[3];
	if (fault == 1) frame[(loops / 7) % 4] ^= 1 << (loops % 8);
}

void HAL_Init(void) {}
void HAL_Delay(uint32_t ms) { now_ns += (uint64_t)ms * 1000000; }
void timer_reset(void) { tick(); timer_start = now_ns; }
uint32_t timer_us(void) { tick(); return (now_ns - timer_start) / 1000; }

void HAL_ADC_Start(ADC_HandleTypeDef *h)
{
	tick();
	if (h->Instance != ADC1) return; /* ADC1 starts first, so it marks a new loop */
	if (loops++) printf("%d %d %d %d %d\n", led[8], led[10], led[9], shown_temp, shown_hum);
	load_row();
}
uint32_t HAL_ADC_GetValue(ADC_HandleTypeDef *h) { tick(); return h->Instance == ADC1 ? air : light; }

void HAL_GPIO_WritePin(GPIO_TypeDef *port, uint16_t pin, GPIO_PinState s)
{
	tick();
	if (port != GPIOA) return;
	for (int i = 0; i < 16; i++) if (pin & (1 << i)) led[i] = s;
	if (pin != GPIO_PIN_4) return;
	if (!s) { pulled_low = 1; answering = 0; }
	else if (pulled_low) { pulled_low = 0; answering = fault != 2; released_at = now_ns; }
}
void HAL_GPIO_Init(GPIO_TypeDef *p, GPIO_InitTypeDef *i) { (void)p; (void)i; tick(); }

/* Datasheet timing: 30 us wait, 80 low, 80 high, then for each bit 50 low and 26 (0) or 70 (1) high. */
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *port, uint16_t pin)
{
	(void)port; (void)pin; tick();
	if (!answering) return GPIO_PIN_SET; /* the pull-up holds a silent line high */
	int64_t t = (now_ns - released_at) / 1000 - 30;
	if (t < 0) return GPIO_PIN_SET;
	if (t < 80) return GPIO_PIN_RESET;
	if (t < 160) return GPIO_PIN_SET;
	t -= 160;
	for (int i = 0; i < 40; i++) {
		int high = frame[i / 8] >> (7 - i % 8) & 1 ? 70 : 26;
		if (t < 50) return GPIO_PIN_RESET;
		if (t < 50 + high) return GPIO_PIN_SET;
		t -= 50 + high;
	}
	return t < 50 ? GPIO_PIN_RESET : GPIO_PIN_SET;
}

void HAL_UART_Transmit(UART_HandleTypeDef *h, uint8_t *b, uint16_t n, uint32_t t) { (void)h; (void)b; (void)n; (void)t; }
int firmware_printf(const char *f, ...) { (void)f; return 0; } /* serial log is not needed here */
void LCD16X2_Init(uint8_t i) { (void)i; }
void LCD16X2_Clear(uint8_t i) { (void)i; }
void LCD16X2_Set_Cursor(uint8_t i, unsigned char r, unsigned char c) { (void)i; (void)r; (void)c; }
void LCD16X2_Write_String(uint8_t i, char *s) { (void)i; sscanf(s, "Temp: %d", &shown_temp); sscanf(s, "Hum: %d", &shown_hum); }

int firmware_main(void);
int main(void) { return firmware_main(); }
