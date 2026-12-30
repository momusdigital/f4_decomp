// hknpContactSolverEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpBinaryBodyEvent.h"

class hkSimdFloat32;
class hkVector4f;
struct hkcdManifold4;
struct hknpContactJacobian;
class hknpWorld;

struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
public:
    unsigned int getShapeKeyA() const;
    unsigned int getShapeKeyB() const;
    void calculateContactPointPositions(hknpWorld *, hkcdManifold4 *) const;
    void predictCurrentContactPointDistances(hknpWorld *, const hkcdManifold4 &, hkVector4f *) const;
    hkSimdFloat32 calculateToi(hknpWorld *, const hkSimdFloat32 &) const;

    const hknpContactJacobian *m_contactJacobian;   // 0x10
    unsigned char m_manifoldIndex;   // 0x18
    uint8_t m_contactSolverType[0x1];   // hkEnum<enum hknpContactSolverType::Enum,unsigned char>, 0x19
};   // 0x20
