// bhkCharacterControllerCinfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/CFilter.h"
#include "types/hkVector4f.h"

class NiAVObject;
class NiPoint3;
class NiPoint3A;
class bhkWorld;
class hkQuaternionf;
class hkVector4f;
class hknpCharacterStateManager;

class NiQuaternion;
class bhkCharacterControllerCinfo
{
public:
    virtual ~bhkCharacterControllerCinfo();
    virtual void SetPositionImpl(const hkVector4f &);
    virtual void SetOrientationImpl(const hkQuaternionf &);
    virtual float GetKeepDistanceImpl() const;
    virtual float GetContactAngleSensitivityImpl() const;
    virtual void SetContactAngleSensitivityImpl(float);
    virtual float GetStepHeightMultiplier() const;
    void Init();
    void SetPosition(const NiPoint3 &);
    void SetPosition(const NiPoint3A &);
    void SetManager(hknpCharacterStateManager *);
    static void ReleaseDefaultManager();
    unsigned int GetFlag(unsigned int) const;
    void SetFlag(unsigned int, bool);

    NiAVObject *pObject;   // 0x8
    CFilter iColFilter;   // 0x10
    bhkWorld *pWorld;   // 0x18
    float fAcrobatics;   // 0x20
    float fGravity;   // 0x24
    int eStartState;   // 0x28
    NiPointer<NiAVObject> spNiShape;   // 0x30
    __declspec(align(8)) uint8_t spManager[0x8];   // hkRefPtr<hknpCharacterStateManager>, 0x38
    float fStepHeight;   // 0x40
    float fScale;   // 0x44
    int eShapeType;   // 0x48
    unsigned int iPriority;   // 0x4c
    float fCenter;   // 0x50
    float fHeight;   // 0x54
    float fRadius;   // 0x58
    float fDestRadius;   // 0x5c
    float fActorHeight;   // 0x60
    unsigned int uiFlags;   // 0x64
    hkVector4f RotCenter;   // 0x70
    __declspec(align(8)) uint8_t spShapes[0x10];   // hkRefPtr<hknpShape>[16], 0x80
    bool bInit;   // 0x90
    bool bCollisionBox;   // 0x91
    bool bUseDefaultShape;   // 0x92
    bool bHasBumper;   // 0x93
    bool bKeepScaledCharacterStep;   // 0x94
    bool bAllowCustomControllerShapes;   // 0x95
    bool bShrinkConvex;   // 0x96
    bool bCalculateRotationCenter;   // 0x97
    bool bImmobile;   // 0x98
    bool ScaleCustomShape;   // 0x99

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetOrientation(const NiQuaternion &);
    void SetAcrobatics(float);
    float QAcrobatics() const;
    void SetWorld(bhkWorld *);
    void SetKeepScaledCharacterStep(bool);
    const NiAVObject *QAVObject() const;
    void MarkFlag(unsigned int);
    float QCenter() const;
    float QActorHeight() const;
    bool QCalculateRotationCenter() const;
    void SetImmobile(bool);
};   // 0xa0
