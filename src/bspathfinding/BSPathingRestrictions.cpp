// Functions of bspathfinding/BSPathingRestrictions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingAvoidNode.h"

// @f4 0x142562240  bspathfinding/BSPathingRestrictions.cpp:24


// src: PDB 1.10.155
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t m_uiRefCount;
};

// src: PDB 1.10.155
struct BSPathingStreamWrite {
    virtual bool DoWrite(const BSFixedString* value) = 0;
    virtual bool DoWrite_2(float value) = 0;
    virtual bool DoWrite_3(uint64_t value) = 0;
    virtual bool DoWrite_4(int64_t value) = 0;
    virtual bool DoWrite_5(uint32_t value) = 0;
};


// src: PDB 1.10.155
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
    void Write(BSPathingStreamWrite& arStream);
};

extern void BSPathingAvoidNode_Write(BSPathingAvoidNode* node, BSPathingStreamWrite* arStream);
extern void BSPathingSearchAreaRestrictions_Write(BSPathingSearchAreaRestrictions* area, BSPathingStreamWrite* arStream);

// BSPathingRestrictions::Write  // src: PDB 1.10.155
void BSPathingRestrictions::Write(BSPathingStreamWrite& arStream)
{
    __int64 byteOffset = 0;
    uint32_t count;

    if (spAvoidNodeArray != nullptr)
        count = spAvoidNodeArray->size;
    else
        count = 0;

    arStream.DoWrite_5(count);

    if (count != 0) {
        size_t remaining = count;
        do {
            BSPathingAvoidNode* node = (BSPathingAvoidNode*)((char*)spAvoidNodeArray->data + byteOffset);
            BSPathingAvoidNode_Write(node, &arStream);
            byteOffset += 36;
            --remaining;
        } while (remaining != 0);
    }

    BSPathingSearchAreaRestrictions_Write(&AreaRestrictions, &arStream);
}

// @f4 0x1425623e0  gamebryo/corelibs/nimain/nismartpointer.h:155
struct Counted {
    char unused0[0x18];
    volatile long refCount;
};

void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(Counted* object);  // drops one reference

// Assigns a reference-counted pointer to the holder: takes a reference on the new object and drops the old one;
// returns the holder.
Counted** NiPointer_BSPathingAvoidNodeArray_operator_assign_BSPathingRestrictions(Counted** holder, Counted* apObject)
{
    Counted* old = *holder;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        *holder = apObject;
        if (old) {
            BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(old);
        }
    }
    return holder;
}
