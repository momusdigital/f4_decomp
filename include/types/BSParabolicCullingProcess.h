// BSParabolicCullingProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiBound.h"
#include "NiPointer.h"
#include "types/BSCullingProcess.h"
#include "types/NiPlane.h"

class BSMultiBound;
class BSOcclusionPlane;
class NiAVObject;
class NiAccumulator;
class NiBound;
class NiCamera;
class NiVisibleArray;

class BSParabolicCullingProcess : public BSCullingProcess
{
public:
    virtual ~BSParabolicCullingProcess();
    virtual void Process(const NiCamera *, NiAVObject *, NiVisibleArray *);
    virtual void Process(NiAVObject *);
    void SetCamera(NiCamera *, float, bool);
    void SetBackAccumulator(NiAccumulator *);
    virtual bool TestBaseVisibility(BSMultiBound &);
    virtual bool TestBaseVisibility(BSOcclusionPlane &);
    virtual bool TestBaseVisibility(const NiBound &) const;
    unsigned int TestParabolicCulling(const NiBound &);

    float fCameraRadius;   // 0x1a0
    NiPointer<NiAccumulator> spBackAccumulator;   // 0x1a8
    NiPlane kCameraPlane;   // 0x1b0
    NiBound kCameraBound;   // 0x1c0
    unsigned int uiAppendState;   // 0x1d0
    NiPointer<NiCamera> spOwnedCamera;   // 0x1d8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DoParabolicCulling(NiAVObject *);
};   // 0x1e0
