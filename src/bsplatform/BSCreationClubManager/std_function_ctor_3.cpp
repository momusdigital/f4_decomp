#include "f4_common.h"
#include "BSTArray.h"
#include <functional>

template <class T, class Allocator>
class BSTArray;

namespace BSPlatform
{
    enum BNetResult { BNetResult_Dummy };
    class BSCreation;
}

typedef std::function<void (BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>&)> BSCreationCallback;

// src: PC_PDB_2019 0x1425d3130
template BSCreationCallback::function(const BSCreationCallback&);
