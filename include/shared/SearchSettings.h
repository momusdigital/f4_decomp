#pragma once
#include "f4_common.h"

struct CoverSet;

struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
