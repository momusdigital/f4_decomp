#pragma once
#include "f4_common.h"

class FormEntryArray;

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};
