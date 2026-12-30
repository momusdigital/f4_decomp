#pragma once
#include "f4_common.h"

struct RegisteredObject { const void* dispatch; void* state; unsigned char cleanupMember; };
