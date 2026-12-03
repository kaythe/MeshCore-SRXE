#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <XiaoNrf52Board.h>
#include <helpers/radiolib/CustomSX1262Wrapper.h>
#include <helpers/AutoDiscoverRTCClock.h>
#include <helpers/ArduinoHelpers.h>
#ifdef XIAO_NRF52_NO_I2C
  #include <helpers/SensorManager.h>
#else
  #include <helpers/sensors/EnvironmentSensorManager.h>
#endif

#ifdef DISPLAY_CLASS
  #include <helpers/ui/NullDisplayDriver.h>
  #include <helpers/ui/MomentaryButton.h>
  extern DISPLAY_CLASS display;
  extern MomentaryButton user_btn;
#endif

extern XiaoNrf52Board board;
extern WRAPPER_CLASS radio_driver;
extern AutoDiscoverRTCClock rtc_clock;
#ifdef XIAO_NRF52_NO_I2C
extern SensorManager sensors;   // no I2C bus: no environment sensors
#else
extern EnvironmentSensorManager sensors;
#endif

bool radio_init();
mesh::LocalIdentity radio_new_identity();

