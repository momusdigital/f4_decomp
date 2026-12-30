#pragma once
#include "f4_common.h"

template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  uint16_t length;
  uint16_t capacity;
  BSStaticStringT() : data(0), length(0), capacity(0) {}
  ~BSStaticStringT() {
    if (data)
      data = 0;
  }
  const char *c_str() const { return data ? data : ""; }
};
