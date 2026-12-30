// bhkCharacterControllerShapeManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

class NiPoint3;
class NiPoint3A;
class hknpCapsuleShape;
class hknpConvexShape;

class bhkCharacterControllerShapeManager : public BSTSingletonSDM<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    hknpConvexShape *GetPencilShape(const NiPoint3A &, const NiPoint3A &, float, float, bool);
    hknpCapsuleShape *GetCapsuleShape(const NiPoint3 &, const NiPoint3 &, float);
    hknpConvexShape *CreatePencilShape(const NiPoint3A &, const NiPoint3A &, float, float, bool);

    __declspec(align(4)) uint8_t ConvexShapeIndicesA[0x168];   // bhkCharacterControllerShapeManager::ConvexKey[360], 0x4
    __declspec(align(8)) uint8_t ConvexShapesA[0x50];   // hkRefPtr<hknpConvexShape>[80], 0x170
    unsigned int uiCurrentConvexSlot;   // 0x1c0
    __declspec(align(4)) uint8_t CapsuleShapeIndicesA[0x118];   // bhkCharacterControllerShapeManager::CapsuleKey[280], 0x1c4
    __declspec(align(8)) uint8_t CapsuleShapesA[0x50];   // hkRefPtr<hknpCapsuleShape>[80], 0x2e0
    unsigned int uiCurrentCapsuleSlot;   // 0x330
    BSReadWriteLock Lock;   // 0x334
};   // 0x340
