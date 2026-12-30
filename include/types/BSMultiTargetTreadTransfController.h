// BSMultiTargetTreadTransfController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiInterpController.h"

class BSBlendTreadTransfInterpolator;
class NiAVObject;
class NiObject;
class NiRTTI;
class NiUpdateData;

class BSMultiTargetTreadTransfController : public NiInterpController
{
public:
    virtual ~BSMultiTargetTreadTransfController();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();
    void SetInterpolatorTarget(unsigned short, NiAVObject *);
    void SetInterpolatorTarget(unsigned short, NiAVObject *, unsigned short, void *);
    unsigned short GetInterpolatorTargetIndex(NiAVObject *);
    unsigned short AddInterpolatorTarget(NiAVObject *, unsigned short, void *);
    virtual void Update(NiUpdateData &);
    void ReAllocateStorage(unsigned short, unsigned short);
    void AllocateStorage(unsigned short, unsigned short);

    BSBlendTreadTransfInterpolator *BlendInterpsA;   // 0x48
    unsigned short usNumInterps;   // 0x50
    void **pLinksA;   // 0x58
    unsigned short usNumLinks;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BSBlendTreadTransfInterpolator *GetBlendInterpolator(unsigned short);
    NiAVObject *GetInterpolatorTarget(unsigned short);
};   // 0x68
