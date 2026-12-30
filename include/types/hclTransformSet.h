// hclTransformSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hclTransformSetUsage;
class hkBitField;
class hkQsTransformf;
struct hkResult;

class hclTransformSet : public hkReferencedObject
{
public:
    virtual ~hclTransformSet();
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage &);
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf &) const;
    void updateInverseTransposesOrthonormal(hkBitField &);
    void updateInverseTransposesOrthonormal();
    void updateInverseTransposesGeneric(hkBitField &);
    void updateInverseTransposesGeneric();

    __declspec(align(8)) uint8_t m_transforms[0x10];   // hkArray<hkMatrix4f,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_inverseTransposes[0x10];   // hkArray<hkMatrix4f,hkContainerHeapAllocator>, 0x20
};   // 0x30
