// hknpArrayAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpAction.h"

struct hknpBodyId;

class hkClass;
class hknpArrayAction : public hknpAction
{
public:
    virtual ~hknpArrayAction();
    virtual void getBodies(const hknpBodyId *&, int &) const;
    virtual void removeBody(hknpBodyId);

    __declspec(align(8)) uint8_t m_bodyIds[0x10];   // hkArray<hknpBodyId,hkContainerHeapAllocator>, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x28
