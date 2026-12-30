#pragma once
#include "f4_common.h"
#include "shared/Size.h"

struct Rect {
    int32_t v[4];
    __forceinline Rect() {}
    __forceinline Rect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect(const Size& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect(const Rect& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};
