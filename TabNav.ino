#include "USB.h"
#include "USBHIDKeyboard.h"

const int sw = 9;
const int dt = 8;
const int clk = 7;

const uint32_t clk_debounce_delay = 1;
const uint32_t sw_debounce_delay = 10;

enum Actions {
  WAIT,
  LEFT,
  RIGHT,
  CLOSE,
  QUIT
};

volatile int action = WAIT;

volatile hw_timer_t * clk_timer;

volatile hw_timer_t * sw_timer;
volatile bool sw_waiting = false;
volatile bool sw_hold = false;

//Encoder rotation logic
void clk_isr(){
  timerWrite((hw_timer_t *)clk_timer, 0);
  timerAlarm((hw_timer_t *)clk_timer, clk_debounce_delay * 10, false, 0);
  timerStart((hw_timer_t *)clk_timer);
}
void clk_delayed(){
if (!digitalRead(clk)) return;
  if (!digitalRead(dt)) { 
    action = RIGHT;
  } else {
    action = LEFT;
  }
}


//Button logic
void sw_isr(){
  bool state = !digitalRead(sw);

  static volatile uint32_t last_interrupt = 0;
  if (millis() - last_interrupt < sw_debounce_delay){
    return;
  }
  last_interrupt = millis();

  if (state && !sw_waiting){
    sw_waiting = true;
    sw_hold = true;
    timerWrite((hw_timer_t *)sw_timer, 0);
    timerAlarm((hw_timer_t *)sw_timer, 7500, false, 0);
    timerStart((hw_timer_t *)sw_timer);
  } else if (!state && sw_waiting) { //Simple Button Press
    sw_hold = false;
    action = CLOSE;
  }
}
void sw_delayed(){
  if (sw_hold) {  //Press and Hold
    action = QUIT;
  }
  sw_waiting = false;
  sw_hold = false;
}

USBHIDKeyboard Keyboard;

void setup(){
  pinMode(sw, INPUT);
  pinMode(clk, INPUT);
  pinMode(dt, INPUT);

  attachInterrupt(digitalPinToInterrupt(sw), sw_isr, CHANGE);
  attachInterrupt(digitalPinToInterrupt(clk), clk_isr, CHANGE);
  
  sw_timer = timerBegin(10000);
  timerAttachInterrupt((hw_timer_t *)sw_timer, &sw_delayed);
  clk_timer = timerBegin(10000);
  timerAttachInterrupt((hw_timer_t *)clk_timer, &clk_delayed);

  Keyboard.begin();
  USB.begin();
}

void loop(){
  switch (action) {
    case WAIT:
      delay(10);
      break;
    case LEFT:
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press(KEY_PAGE_UP);
      delay(10);
      Keyboard.releaseAll();
      action = WAIT;
      break;
    case RIGHT:
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press(KEY_PAGE_DOWN);
      delay(10);
      Keyboard.releaseAll();
      action = WAIT;
      break;
    case CLOSE:
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press('w');
      delay(10);
      Keyboard.releaseAll();
      action = WAIT;
      break;
    case QUIT:
      Keyboard.press(KEY_LEFT_ALT);
      Keyboard.press('f');
      delay(200);
      Keyboard.releaseAll();
      Keyboard.press('x');
      delay(10);
      Keyboard.releaseAll();
      action = WAIT;
      break;
  }
}