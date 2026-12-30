#pragma once
#include "f4_common.h"

struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
