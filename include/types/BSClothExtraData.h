// BSClothExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class BSFixedString;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTransform;
class hclBSWorld;
class hkQsTransformf;

class BSClothExtraData : public NiExtraData
{
public:
    virtual ~BSClothExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSClothExtraData *, NiCloningProcess &);
    static const BSFixedString &QExtraDataStr();
    bool CreateInstance(NiAVObject &, const NiTransform &, NiAVObject *);
    void SetWorld(hclBSWorld *);
    void Teleport(const hkQsTransformf &);
    void TeleportToMatchBoneTransform(const BSFixedString &);
    float GetTimingData() const;
    void SetTargetLODLevel(unsigned int);

    __declspec(align(8)) uint8_t ClothDataA[0x18];   // BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t SkeletonSet[0x30];   // BSTSet<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy>, 0x30
    __declspec(align(8)) uint8_t ClothInstanceA[0x18];   // BSTArray<hkRefPtr<hclClothInstance>,BSTArrayHeapAllocator>, 0x60
    __declspec(align(8)) uint8_t spClothWorld[0x8];   // hkRefPtr<hclBSWorld>, 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool ReleaseInstances();
    bool HasWorld() const;
    void SetSettleOnTransitionToSim(bool);
};   // 0x80
