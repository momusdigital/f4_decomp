// hknpWorldSnapshot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hknpWorldCinfo.h"

struct hkResult;
class hknpWorld;
struct hknpWorldCinfo;

class hknpWorldSnapshot : public hkReferencedObject
{
public:
    virtual ~hknpWorldSnapshot();
    hkResult save(const char *) const;
    hknpWorld *createWorld(const hknpWorldCinfo &) const;

    hknpWorldCinfo m_worldCinfo;   // 0x10
    __declspec(align(8)) uint8_t m_bodies[0x10];   // hkArray<hknpBody,hkContainerHeapAllocator>, 0x110
    __declspec(align(8)) uint8_t m_bodyNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x120
    __declspec(align(8)) uint8_t m_motions[0x10];   // hkArray<hknpMotion,hkContainerHeapAllocator>, 0x130
    __declspec(align(8)) uint8_t m_constraints[0x10];   // hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>, 0x140
};   // 0x150
