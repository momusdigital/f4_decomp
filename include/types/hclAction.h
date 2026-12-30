// hclAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hclSimClothInstance;
class hkBool;
class hkVector4f;

class hclAction : public hkReferencedObject
{
public:
    virtual ~hclAction();
    virtual void apply(hclSimClothInstance *, float, hkVector4f *) const;
    virtual int getSpuDispatchId() const;
    virtual hkBool isActive() const;
};   // 0x10
