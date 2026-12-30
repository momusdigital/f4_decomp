#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/ChildData.h"

// The bounds of a child: lower and upper corner.
struct ChildBounds
{
    ChildData lower;
    ChildData upper;
};
