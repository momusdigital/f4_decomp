#pragma once
#include "f4_common.h"

template <class Base>
class BGSNamedPackageData : public Base {
protected:
    uint64_t nameAndFlags;
};
