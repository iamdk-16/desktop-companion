/*
 * DK ANIMATIONS - Master Catalog
 * Total animations: 30 (including DK logo)
 * Auto-generated for ESP32
 */

#ifndef DK_ANIMATIONS_H
#define DK_ANIMATIONS_H

#include <Arduino.h>

// DK Startup Logo
#include "cpp_headers/dk_logo.h"

// All DK Animations
#include "cpp_headers/angry_all.h"
#include "cpp_headers/cookie_all.h"
#include "cpp_headers/crying_all.h"
#include "cpp_headers/default_all.h"
#include "cpp_headers/distracted_all.h"
#include "cpp_headers/glitch_all.h"
#include "cpp_headers/headlights_all.h"
#include "cpp_headers/laugh_all.h"
#include "cpp_headers/look_down_all.h"
#include "cpp_headers/look_left_all.h"
#include "cpp_headers/look_right_all.h"
#include "cpp_headers/love_all.h"
#include "cpp_headers/music_all.h"
#include "cpp_headers/police_all.h"
#include "cpp_headers/pong_all.h"
#include "cpp_headers/rainbow_all.h"
#include "cpp_headers/raspberry_all.h"
#include "cpp_headers/revs_all.h"
#include "cpp_headers/sakura_all.h"
#include "cpp_headers/shrink_all.h"
#include "cpp_headers/sleepy_all.h"
#include "cpp_headers/smile_all.h"
#include "cpp_headers/smirk_all.h"
#include "cpp_headers/sneeze_all.h"
#include "cpp_headers/squint_all.h"
#include "cpp_headers/stars_all.h"
#include "cpp_headers/turbo_all.h"
#include "cpp_headers/upside_down_all.h"
#include "cpp_headers/uwu_all.h"

// Animation info structure
struct DKAnimation {
  const unsigned char* const* frames;
  uint8_t frameCount;
  const char* name;
};

// Catalog of all 29 animations
const DKAnimation DK_CATALOG[] PROGMEM = {
  {angry_frames, ANGRY_FRAMES, "angry"},
  {cookie_frames, COOKIE_FRAMES, "cookie"},
  {crying_frames, CRYING_FRAMES, "crying"},
  {default_frames, DEFAULT_FRAMES, "default"},
  {distracted_frames, DISTRACTED_FRAMES, "distracted"},
  {glitch_frames, GLITCH_FRAMES, "glitch"},
  {headlights_frames, HEADLIGHTS_FRAMES, "headlights"},
  {laugh_frames, LAUGH_FRAMES, "laugh"},
  {look_down_frames, LOOK_DOWN_FRAMES, "look_down"},
  {look_left_frames, LOOK_LEFT_FRAMES, "look_left"},
  {look_right_frames, LOOK_RIGHT_FRAMES, "look_right"},
  {love_frames, LOVE_FRAMES, "love"},
  {music_frames, MUSIC_FRAMES, "music"},
  {police_frames, POLICE_FRAMES, "police"},
  {pong_frames, PONG_FRAMES, "pong"},
  {rainbow_frames, RAINBOW_FRAMES, "rainbow"},
  {raspberry_frames, RASPBERRY_FRAMES, "raspberry"},
  {revs_frames, REVS_FRAMES, "revs"},
  {sakura_frames, SAKURA_FRAMES, "sakura"},
  {shrink_frames, SHRINK_FRAMES, "shrink"},
  {sleepy_frames, SLEEPY_FRAMES, "sleepy"},
  {smile_frames, SMILE_FRAMES, "smile"},
  {smirk_frames, SMIRK_FRAMES, "smirk"},
  {sneeze_frames, SNEEZE_FRAMES, "sneeze"},
  {squint_frames, SQUINT_FRAMES, "squint"},
  {stars_frames, STARS_FRAMES, "stars"},
  {turbo_frames, TURBO_FRAMES, "turbo"},
  {upside_down_frames, UPSIDE_DOWN_FRAMES, "upside_down"},
  {uwu_frames, UWU_FRAMES, "uwu"}
};

#define DK_ANIMATION_COUNT 29
#define DK_WIDTH 128
#define DK_HEIGHT 64

#endif
