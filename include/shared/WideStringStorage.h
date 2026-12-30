#pragma once
#include "f4_common.h"

struct WideStringStorage
{
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t unk18;
    wchar_t inlineBuffer[1];

    ptrdiff_t capacity() const { return limit - begin; }
};
