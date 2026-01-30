#include <Arduino.h>
#include "driver/pcnt.h"

const int INPUT_PIN = 23; 
const int16_t THRESHOLD = 16000; // Trigger interrupt (16-bit register limit)
volatile bool tik = false;
volatile bool tok = false;

void IRAM_ATTR pcnt_intr_handler(void *arg) {
  tik = true;
  tok = !tok;
}

void setup() {

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.begin(115200);
  while(!Serial) { delay(100); }
  delay(1000);

  Serial.println("Begin ...");

  // Setup interrupt
  pcnt_config_t pcnt_config = {
    .pulse_gpio_num = INPUT_PIN,
    .ctrl_gpio_num = -1,          // No control pin needed
    .lctrl_mode = PCNT_MODE_KEEP,
    .hctrl_mode = PCNT_MODE_KEEP,
    .pos_mode = PCNT_COUNT_INC,   // Count up on rising edge
    .neg_mode = PCNT_COUNT_DIS,   // Ignore falling edge
    .counter_h_lim = THRESHOLD,
    .unit = PCNT_UNIT_0,
    .channel = PCNT_CHANNEL_0,
   };
  pcnt_isr_service_install(ESP_INTR_FLAG_LEVEL6);
  pcnt_unit_config(&pcnt_config);
  pcnt_event_enable(PCNT_UNIT_0, PCNT_EVT_H_LIM);
  pcnt_isr_register(pcnt_intr_handler, NULL, 0, NULL);
  pcnt_intr_enable(PCNT_UNIT_0);
  
  pcnt_counter_pause(PCNT_UNIT_0);
  pcnt_counter_clear(PCNT_UNIT_0);
  pcnt_counter_resume(PCNT_UNIT_0);
}

void loop() {

	if (tik) {
		tik = false;
		digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); 
  		pcnt_counter_pause(PCNT_UNIT_0);
  		pcnt_counter_clear(PCNT_UNIT_0);
  		// pcnt_counter_resume(PCNT_UNIT_0);
      delay(500);
      digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); 
	}
}