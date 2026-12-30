// BSCullingProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiCullingProcess.h"

class BSCompoundFrustum;
class BSGeometry;
class BSMultiBound;
class BSMultiBoundShape;
class BSOcclusionPlane;
class BSPortalGraphEntry;
class NiAVObject;
class NiAccumulator;
class NiBound;
class NiCamera;
class NiVisibleArray;

class BSCullingProcess : public NiCullingProcess
{
public:
    // src: PC_PDB_2019
    enum BSCPCullingType
    {
        BSCP_CULL_NORMAL,
        BSCP_CULL_ALLPASS,
        BSCP_CULL_ALLFAIL,
        BSCP_CULL_IGNOREMULTIBOUNDS,
        BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE,
    };

    virtual ~BSCullingProcess();
    virtual void AppendNonAccum(NiAVObject &);
    virtual bool TestBaseVisibility(const NiBound &) const;
    virtual bool TestBaseVisibility(BSOcclusionPlane &);
    virtual bool TestBaseVisibility(BSMultiBound &);
    void SetAccumulator(NiAccumulator *);
    void SetCullMode(int);
    virtual void Process(const NiCamera *, NiAVObject *, NiVisibleArray *);
    virtual void Process(NiAVObject *);
    void ProcessNonRecurse(const NiCamera *, NiAVObject *);
    void ProcessNonRecurse(NiAVObject *);
    virtual void AppendVirtual(BSGeometry &);
    BSPortalGraphEntry *QPortalGraphEntry() const;
    bool AddShared(NiAVObject *);
    void ClearSharedMap();
    bool TestBaseVisibility(BSMultiBoundShape &);

    __declspec(align(8)) uint8_t kRoomSharedMap[0x30];   // BSTHashMap<NiAVObject *,bool,BSTDefaultScatterTable>, 0x120
    BSPortalGraphEntry *pPortalGraphEntry;   // 0x150
    int kCullMode;   // 0x158
    int eTypeStackA[10];   // 0x15c
    unsigned int iCTStackIndex;   // 0x184
    BSCompoundFrustum *pCompoundFrustum;   // 0x188
    NiPointer<NiAccumulator> spAccumulator;   // 0x190
    bool bRecurseToGeometry;   // 0x198

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void PushCullMode(int);
    void PopCullMode();
    BSCompoundFrustum *QCompoundFrustum() const;
    void SetRecurseToGeometry(bool);
    bool QRecurseToGeometry() const;
};   // 0x1a0
