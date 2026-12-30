#pragma once
#include "f4_common.h"
#include "shared/hkPtrAndInt.h"

struct hkSlot
{
    virtual ~hkSlot();   // the vptr at 0 (declared only)
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;   // 0x8
    void* m_object;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void unsubscribe();
    unsigned int hasNoSubscription() const;
    hkSlot *getNext() const;
};
