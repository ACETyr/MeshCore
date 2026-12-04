#pragma once
// Test-only stand-in for a board's target.h. Since 1.18, src/helpers/CommonRadioPrefs.cpp
// (which NodePrefs::RadioPrefs derives from) includes <target.h> for the global radio_driver.
// test_node_prefs_fem only exercises serialisation, so the radio calls are inert here.
#include <cstdint>
#include <cstdio>    // a real target.h arrives via Arduino.h, which brings these in
#include <cstdlib>
#include <cstring>

#ifndef constrain   // Arduino core provides this; test/mocks/Arduino.h does not
template <typename T, typename L, typename H>
inline T constrain(T v, L lo, H hi) { return v < (T)lo ? (T)lo : (v > (T)hi ? (T)hi : v); }
#endif

struct StubRadioDriver {
  bool setRxBoostedGainMode(bool) { return true; }
  void setTxPower(int8_t) {}
};
inline StubRadioDriver radio_driver;
