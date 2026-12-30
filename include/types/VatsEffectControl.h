// VatsEffectControl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class NiAVObject;
class NiCamera;
class VatsEffectTarget;

class VatsEffectControl
{
public:
    static void InitSDM();
    static void Enable(bool, bool);
    static void Disable(bool);
    static void Update();
    static void ClearTargets();
    static void AddEffectOccluder(const NiPointer<NiAVObject> &);
    static void SetCustomCamera(NiCamera *);
    static void RenderQueriesAndMask(NiCamera *);
    static void RenderMask(NiCamera *);
    static void RenderDebugMask(NiCamera *);
    static unsigned int SetupVatsFlags(VatsEffectTarget &, bool);
    static unsigned int EnableVatsSegments(VatsEffectTarget &, NiAVObject &);
    static unsigned int RestoreOriginalSegments(VatsEffectTarget &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void KillSDM();
    static void FindAvailableParts(BSTArray<unsigned int,BSTArrayHeapAllocator> &, NiAVObject *);
};   // 0x1
