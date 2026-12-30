#pragma once
#include "f4_common.h"

// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};
