// BSFaceGenPendingHeadData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/QueuedFile.h"

class BSFaceGenNiNode;
class TESNPC;
class TESObjectREFR;

class BSFaceGenPendingHeadData : public QueuedFile
{
public:
    virtual ~BSFaceGenPendingHeadData();
    virtual bool GetDescription(char *, unsigned int) const;
    void Attach(TESObjectREFR *);
    void Attach();
    void SetCustomizationPending(bool);
    virtual void PostProcess();
    bool UpdateLoadState();
    virtual bool TryCompleteTask();
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();

    TESNPC *pNPC;   // 0x60
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x68
    __declspec(align(8)) uint8_t hFaceGenGeom[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x70
    NiPointer<BSFaceGenNiNode> spFaceNode;   // 0x78
    bool bChargen;   // 0x80
    bool bPrepareForShaders;   // 0x81
    bool bCreated;   // 0x82
    bool bCustomizationPending;   // 0x83
    bool bForceBake;   // 0x84
    bool bUpdateBodyTint;   // 0x85
};   // 0x88
