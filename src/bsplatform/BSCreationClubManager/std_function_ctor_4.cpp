// The game's _Func_class carries ten _Nil placeholders; the shipped default is five.
#define _VARIADIC_MAX 10

#include "f4_common.h"

#include <functional>

// src: PC_PDB_2019 0x1425d3180
// std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSCreation const&)>::function(function&&),
// 37 bytes. Moving a std::function hands the stored callable to the base, which either adopts its small-object
// buffer or steals the heap block and leaves the source empty. The move constructor is the function under test,
// so the unit emits the instantiation rather than a call site.

namespace BSPlatform
{
    enum BNetResult
    {
        kBNetResultUnknown
    };

    class BSCreation;
}

typedef std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSCreation const&)> NetCallback;

template class std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSCreation const&)>;
