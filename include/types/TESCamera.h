// TESCamera: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/BSTPoint2.h"
#include "shared/BSTPointDefaultOps.h"

class NiNode;
class TESCameraState;

class TESCamera
{
public:
    virtual ~TESCamera();
    virtual void SetCameraRoot(NiNode *);
    virtual void SetEnabled(bool);
    virtual void Update();
    bool GetCameraRoot(NiPointer<NiNode> &);
    void SetState(TESCameraState *);

    BSTPoint2<float,BSTPointDefaultOps<float> > RotationInput;   // 0x8
    __declspec(align(8)) uint8_t TranslationInput[0xc];   // BSTPoint3<float,BSTPointDefaultOps<float> >, 0x10
    float fZoomInput;   // 0x1c
    NiPointer<NiNode> spCameraRoot;   // 0x20
    __declspec(align(8)) uint8_t spCurrentState[0x8];   // BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>, 0x28
    bool bEnabled;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QEnabled() const;
};   // 0x38
