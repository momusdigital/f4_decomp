#pragma once
#include "f4_common.h"

// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};
