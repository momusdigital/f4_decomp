// BSAnimationGraphVariableCache: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/hkbVariableValue.h"

struct AnimVariableCacheInfo;
class BSFixedString;

class BSAnimationGraphVariableCache
{
public:
    bool GetGraphVariable(unsigned int, float &);
    bool GetGraphVariable(unsigned int, int &);
    bool GetGraphVariable(unsigned int, bool &);
    bool GetGraphVariable(const BSFixedString &, float &);
    bool GetGraphVariable(const BSFixedString &, int &);
    bool GetGraphVariable(const BSFixedString &, bool &);

    BSTArray<AnimVariableCacheInfo,BSTArrayHeapAllocator> VariableCacheA;   // 0x0
    BSTArray<hkbVariableValue *,BSTArrayHeapAllocator> VariableQuickLookupA;   // 0x18
    __declspec(align(8)) uint8_t rLock[0x8];   // BSSpinLock &, 0x30
    __declspec(align(8)) uint8_t spGraphToCacheFor[0x8];   // BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>, 0x38
};   // 0x40
