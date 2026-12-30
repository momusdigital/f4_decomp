#pragma once
#include "f4_common.h"
#include "shared/FuncBase.h"
#include "shared/SmallBufGuard.h"

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};
