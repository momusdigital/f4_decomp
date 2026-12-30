#pragma once
#include "f4_common.h"

struct Page
{
    unsigned char data[0x100];
    Page* next;
};
