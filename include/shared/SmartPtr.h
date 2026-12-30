#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/CallbackObj.h"

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};
