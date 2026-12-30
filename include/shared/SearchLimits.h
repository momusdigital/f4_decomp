#pragma once
#include "f4_common.h"
#include "shared/PathPoint.h"

struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
