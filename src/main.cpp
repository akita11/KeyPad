#include <M5Unified.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <FastLED.h>

#define PIN_ROW0 1
#define PIN_ROW1 3
#define PIN_ROW2 5
#define PIN_ROW3 7
#define PIN_ROW4 9
#define PIN_COL0 0
#define PIN_COL1 44
#define PIN_COL2 43
#define PIN_LED 0
#define NUM_LEDS 12

int rowPins[5] = {PIN_ROW0, PIN_ROW1, PIN_ROW2, PIN_ROW3, PIN_ROW4};
int colPins[3] = {PIN_COL0, PIN_COL1, PIN_COL2};

volatile int key0 = -1;
volatile int key = -1;

CRGB leds[NUM_LEDS];

void setLED(int ledNum, CRGB color) {
	if (ledNum == -1) {
		fill_solid(leds, NUM_LEDS, color);
	} else if (ledNum >= 0 && ledNum < NUM_LEDS) {
		leds[ledNum] = color;
	}
	FastLED.show();
}

int keypadReadRow()
{
	int row = -1;
	for (int r = 0; r < 5; r++) {
		if (digitalRead(rowPins[r]) == LOW) {
			row = r;
			break;
		}
	}
	return row;
}

void keypadTask(void *pvParameters) {
	while (true) {
		int r;
		int keyCurrent = -1;

		// COL0 = 0, others 1
		digitalWrite(colPins[0], LOW);
		digitalWrite(colPins[1], HIGH);
		digitalWrite(colPins[2], HIGH);
		vTaskDelay(1 / portTICK_PERIOD_MS); // 1ms
		r = keypadReadRow();
		if (r != -1) keyCurrent = r * 3 + 1;

		// COL1 = 0, others 1
		digitalWrite(colPins[0], HIGH);
		digitalWrite(colPins[1], LOW);
		digitalWrite(colPins[2], HIGH);
		vTaskDelay(1 / portTICK_PERIOD_MS);
		r = keypadReadRow();
		if (r != -1) keyCurrent = r * 3 + 2;

		// COL2 = 0, others 1
		digitalWrite(colPins[0], HIGH);
		digitalWrite(colPins[1], HIGH);
		digitalWrite(colPins[2], LOW);
		vTaskDelay(1 / portTICK_PERIOD_MS);
		r = keypadReadRow();
		if (r != -1) keyCurrent = r * 3 + 3;

		if (keyCurrent != -1 && key0 == -1) {
			key = keyCurrent;
		}
		else{
			key = -1;
		}
		key0 = keyCurrent;
	}
}

void setup() {
	M5.begin();
	FastLED.addLeds<WS2812B, PIN_LED, GRB>(leds, NUM_LEDS);
	for (int i = 0; i < 5; i++) {
		pinMode(rowPins[i], INPUT_PULLUP);
	}
	for (int i = 0; i < 3; i++) {
		pinMode(colPins[i], OUTPUT);
	}
	xTaskCreate(keypadTask, "keypad", 2048, NULL, 1, NULL);
}

void loop() {
	M5.update();
	if (key != -1) {
		printf("key=%d\n", key);
		setLED(key, CRGB::White);
		delay(10);
		setLED(-1, CRGB::Black);
	}
	vTaskDelay(10 / portTICK_PERIOD_MS);
}