// BSAttachRefController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "shared/NiTFlags.h"
#include "types/NiTimeController.h"

class NiAVObject;
class NiRTTI;
class NiTransform;
class NiUpdateData;

class TESObjectREFR;
class BSAttachRefController : public NiTimeController
{
public:
    virtual ~BSAttachRefController();
    virtual const NiRTTI *GetRTTI() const;
    virtual void Update(NiUpdateData &);
    void ComputeWorldTransform(NiAVObject *, NiTransform &);

    NiTFlags<unsigned short,BSAttachRefController> m_uFlags;   // 0x48
    NiTransform Offset;   // 0x50
    NiPointer<TESObjectREFR> spParentRef;   // 0x90
    NiPointer<NiAVObject> spParentNode;   // 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetParent(TESObjectREFR &, NiAVObject *);
    void SetOffset(const NiTransform &);
    NiAVObject *QParentNode() const;
};   // 0xa0
