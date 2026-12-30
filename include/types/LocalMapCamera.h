// LocalMapCamera: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/TESCamera.h"

class NiCamera;
class NiPoint3;

class LocalMapCamera : public TESCamera
{
public:
    virtual ~LocalMapCamera();
    void Reset();
    void SetInitialPosition(const NiPoint3 &);
    void SetZRotation(float);
    void SetExtents(const NiPoint3 &, const NiPoint3 &);
    void SetMinFrustum(float, float);

    NiPoint3 MaxExtent;   // 0x38
    NiPoint3 MinExtent;   // 0x44
    __declspec(align(8)) uint8_t spDefaultState[0x8];   // BSTSmartPointer<LocalMapCamera::DefaultState,BSTSmartPointerIntrusiveRefCount>, 0x50
    NiPointer<NiCamera> spCamera;   // 0x58
    float fZRotation;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FocusOnPosition(const NiPoint3);
    void SetZoom(float);
};   // 0x68
