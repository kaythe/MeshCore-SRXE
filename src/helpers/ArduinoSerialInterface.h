#pragma once

#include "BaseSerialInterface.h"
#include <Arduino.h>

class ArduinoSerialInterface : public BaseSerialInterface {
  bool _isEnabled;
  uint8_t _state;
  uint16_t _frame_len;
  uint16_t rx_len;
  Stream* _serial;
  uint8_t rx_buf[MAX_FRAME_SIZE];
  int _wake_pin;
  uint16_t _wake_lead_ms;
  uint16_t _frame_timeout_ms;
  unsigned long _last_rx_ms;

public:
  ArduinoSerialInterface() {
    _isEnabled = false; _state = 0;
    _wake_pin = -1; _wake_lead_ms = 0;
    _frame_timeout_ms = 0; _last_rx_ms = 0;
  }

  void begin(Stream& serial) {
    _serial = &serial;
  #ifdef RAK_4631
    pinMode(WB_IO2, OUTPUT);
  #endif
  }

  // Optional open-drain, active-low wake line: pulled low `lead_ms` before each
  // push frame (code >= 0x80) and released once the frame is sent. Lets a
  // sleeping host wake up before its UART receives data.
  void setWakePin(int pin, uint16_t lead_ms) {
    _wake_pin = pin;
    _wake_lead_ms = lead_ms;
    if (_wake_pin >= 0) pinMode(_wake_pin, INPUT);   // released
  }

  // Drop a partially received frame if no byte arrives for `ms` (0 = never).
  void setFrameTimeout(uint16_t ms) { _frame_timeout_ms = ms; }

  // BaseSerialInterface methods
  void enable() override;
  void disable() override;
  bool isEnabled() const override { return _isEnabled; }

  bool isConnected() const override;

  bool isWriteBusy() const override;
  size_t writeFrame(const uint8_t src[], size_t len) override;
  size_t checkRecvFrame(uint8_t dest[]) override;
};
