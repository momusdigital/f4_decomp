#pragma once
#include "f4_common.h"

struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};
