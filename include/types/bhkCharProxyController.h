// bhkCharProxyController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "types/bhkCharacterController.h"
#include "types/hkVector4f.h"
#include "types/hknpCharacterProxyListener.h"

class bhkCharProxyControllerCinfo;
class bhkCharacterControllerCinfo;
class bhkNPCollisionObject;
class hkContactPoint;
class hkTransformf;
class hkVector4f;
struct hknpBodyId;
class hknpCharacterProxy;

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
public:
    virtual ~bhkCharProxyController();
    virtual void characterInteractionCallback(hknpCharacterProxy *, hknpCharacterProxy *, const hkContactPoint &);
    virtual void triggerVolumeInteractionCallback(const hknpCharacterProxy *, hknpBodyId, unsigned int, int);
    void BeforeWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator> *);
    void BeforeWholePhysicsUpdate_UpdateTriggersSeen();
    void AfterWholePhysicsUpdate();
    void ClearOverlappingTriggers();
    void Init(bhkCharProxyControllerCinfo &);
    void SyncProxy();
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo &);
    virtual void GetPredictedPositionImpl(hkVector4f &, bool) const;
    virtual void SetTransformImpl(const hkTransformf &);
    virtual void GetLinearVelocityImpl(hkVector4f &) const;
    virtual bool IntegrateStepImpl(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator> *);
    virtual bool CheckPenetrationImpl();
    virtual bool RemovePhysicsStepSubscriptionsImpl();

    hkVector4f CachedPredictedPosition;   // 0x460
    __declspec(align(8)) uint8_t Proxy[0x440];   // bhkCharacterProxy, 0x470
    unsigned int NoSupportShapeKey;   // 0x8b0
    bool bNoStairFixup;   // 0x8b4
    void *pDeferredCommands;   // bhkCharProxyManager::ThreadLocalCharRBDeferredCmds *, 0x8b8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void BeforeWholePhysicsUpdate_Finish(void *);
};   // 0x8c0
