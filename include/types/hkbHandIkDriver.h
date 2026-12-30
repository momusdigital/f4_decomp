// hkbHandIkDriver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;
class hkaPose;
class hkbContext;
class hkbHandIkDriverInfo;

class hkbHandIkDriver : public hkReferencedObject
{
public:
    virtual ~hkbHandIkDriver();
    void reset();
    void resetInternal(const hkbContext &, const hkbHandIkDriverInfo &);
    void doArmIKModelSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, const hkbHandIkDriverInfo &, hkaPose &);
    void doArmIKWorldSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, const hkQsTransformf &, const hkbHandIkDriverInfo &, hkaPose &);
    void orientHand(int, float, const hkVector4f &, const hkQsTransformf &, const hkbHandIkDriverInfo &, hkaPose &);

    __declspec(align(8)) uint8_t m_internalHandData[0x10];   // hkArray<hkbHandIkDriver::InternalHandData,hkContainerHeapAllocator>, 0x10
    hkBool m_isSetUp;   // 0x20
};   // 0x28
