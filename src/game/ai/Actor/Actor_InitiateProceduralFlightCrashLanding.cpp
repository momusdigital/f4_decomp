#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include "AIProcess.h"
#include "NiAVObject.h"
#include "types/TESObjectCELL.h"
#include "types/ActorMover.h"
#include "enums/COL_LAYER.h"
#include "enums/PTYPE.h"

inline void* __cdecl operator new(size_t, void* p) { return p; }
inline void __cdecl operator delete(void*, void*) {}

class TES;
class TESPackage;
class bhkWorld;
class bhkCharacterController;
class BSPathingRequest;

struct Pathing {};
struct bhkWorld {
    uint8_t pad00[0x60];
    bhkCharacterController* spWorldNP;
};
struct AIProcess_Access {
    uint8_t pad00[0xdf];
    uint8_t processLevel;
};
struct TESPackage_Access {
    uint8_t pad00[0x20];
    uint32_t flags1;
    uint8_t pad24[6];
    struct { uint16_t f2_0:11; uint16_t f2_11:3; uint16_t f2_14:1; uint16_t f2_15:1; };
    uint8_t pad2C[0x94];
    uint32_t unkC0;
};
struct TESPackage {
    uint8_t pad00[0x2a];
    uint16_t PackData_iPackageSpecificFlags;
};

class MovementParameters {
public:
    virtual ~MovementParameters() {}
    long refCount; // 0x08
    uint32_t pad0C;
    NiPoint3 rotSpeed; // 0x10..0x18
    float fMaxSpeed; // 0x1C = 2.0f
    float fAcceleration; // 0x20
    float fDeceleration; // 0x24
    float fAngleAcceleration; // 0x28

    __forceinline MovementParameters(const NiPoint3& rot, float f1C, float f20, float f24, float f28)
        : refCount(0), rotSpeed(rot), fMaxSpeed(f1C), fAcceleration(f20), fDeceleration(f24), fAngleAcceleration(f28) {}
    __forceinline void IncRef() { _InterlockedIncrement(&refCount); }
    __forceinline void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
};

template <class T>
struct SmartPtrRef {
    T* pPtr;
    __forceinline SmartPtrRef() : pPtr(0) {}
    __forceinline SmartPtrRef(T* p) : pPtr(p) { if (pPtr) pPtr->IncRef(); }
    __forceinline SmartPtrRef(const SmartPtrRef& o) : pPtr(o.pPtr) { if (pPtr) pPtr->IncRef(); }
    __forceinline ~SmartPtrRef() { if (pPtr) pPtr->DecRef(); }
    __forceinline SmartPtrRef& operator=(T* p) {
        T* cur = pPtr;
        if (p != cur) {
            if (p) p->IncRef();
            pPtr = p;
            if (cur) cur->DecRef();
        }
        return *this;
    }
    __forceinline SmartPtrRef& operator=(const SmartPtrRef& o) {
        return (*this = o.pPtr);
    }
};

class BSPathingRequest {
public:
    virtual void Release(int flags);
    virtual uint32_t GetKind();
    long refCount; // 0x08
    uint32_t pad0C;
    BSPathingLocation locStart; // 0x10..0x40
    uint8_t unk40[0x18];
    BSPathingLocation locDest; // 0x58..0x88
    uint8_t unk88[4];
    float fSpeed; // 0x8C
    float fUnk90; // 0x90
    uint8_t unk94[0x2c];
    float fFlightRadius; // 0xC0
    float fHeight; // 0xC4
    uint8_t unkC8[0x38];
    SmartPtrRef<MovementParameters> spMovementParams; // 0x100

    __forceinline void IncRef() { _InterlockedIncrement(&refCount); }
    __forceinline void DecRef() {
        if (_InterlockedExchangeAdd(&refCount, -1) - 1 == 0)
            Release(1);
    }
    __forceinline void SetMovementParameters(SmartPtrRef<MovementParameters> sp) {
        spMovementParams = sp;
    }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTArray<class BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > virtualNodes; // 0x08..0x88
    uint8_t padNodes[8]; // aligns nodes to 0x90
    BSTArray<class BSPathingNode, BSTArrayHeapAllocator> nodes; // 0x90..0xA8
    uint8_t padA8[8];

    __forceinline void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    __forceinline void DecRef();
};

extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

struct TLSBlock {
    uint8_t unk00[0x9c0];
    uint32_t allocationContext;
    uint8_t unk9C4[0xb75];
    uint8_t crashFlag;
};

struct ScopedMemContext {
    uint32_t saved;
    __forceinline ScopedMemContext(uint32_t ctx) : saved(etMemContextS) {
        etMemContextS = ctx;
    }
    __forceinline ~ScopedMemContext() {
        etMemContextS = saved;
    }
};

struct IMovementSetGoal {
    virtual void unk00();
    virtual void SetGoal();
    virtual void SetRequestRestrictions();
    virtual void SetPath(void* first, void* second);
};
struct MovementControllerAI {
    virtual void unk00();
    virtual void RegisterInterface();
    virtual void unk10();
    virtual IMovementSetGoal* GetEvent(const BSFixedString* name);
};

struct PlayerCharacterAccess {
    uint8_t pad00[0xd0];
    NiPoint3 pos;
};

extern PlayerCharacterAccess* pPlayer_2; // ?pPlayer@@3V?$NiPointer@VPlayerCharacter@@@@A
extern TES* tes_2; // ?tes@@3PEAVTES@@EA
extern int iFlyLandingPreferredSpeed_uValue_str;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing; // ?pinstanceS@
extern BSFixedString IMovementSetGoal_TypeString; // ?TypeString@IMovementSetGoal@@2VBSFixedString@@B
extern NiPoint3 DefaultRotationSpeedMultS_Actor; // DefaultRotationSpeedMultS
// tls via __declspec(thread)

TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess_Access* process);
TESObjectCELL* TES_GetCurrentCell(TES* tes);
void TESObjectCELL_GetWorldXandY(TESObjectCELL* cell, float& worldX, float& worldY);
bool TES_GetLandHeight(TES* tes, const NiPoint3& point, float& height);
void AIProcess_SetIgnoringCombat(AIProcess_Access* process, bool ignoring);
TESPackage_Access* TESPackage_CreatePackage(int type);
void TESPackage_SetMaxSpeed(TESPackage_Access* package, int value);
void AIProcess_ComputeLastTimeProcessed(AIProcess_Access* process);
ActorMover* Actor_GetCurrentActorMover(const Actor* actor);
bool ActorMover_GetCurrentRequest(ActorMover* mover, SmartPtrRef<BSPathingRequest>* request);
uint32_t PathingRequestFlyLand_GetClassType();
void Actor_ClearPath(Actor* actor);
void Actor_StopFlight(Actor* actor, bool value);
void Pathing_MakePathingLocation_Actor(Pathing* manager, BSPathingLocation* dest, const Actor* actor);
void Pathing_MakePathingLocation_NiPoint3_TESObjectCELL(Pathing* manager, BSPathingLocation* dest, const NiPoint3& start, TESObjectCELL* cell);
float Actor_GetNormalizedAngleAcceleration(const Actor* actor);
float Actor_GetNormalizedDeceleration(const Actor* actor);
float Actor_GetNormalizedAcceleration(const Actor* actor);
BSPathingRequest* BSPathingRequest_ctor(BSPathingRequest* params);
BSPathingLocation& BSPathingLocation_operator_assign(BSPathingLocation* dst, const BSPathingLocation& src);
void BSPathingLocation_dtor(BSPathingLocation* loc);
BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation* dst, const BSPathingLocation& src);
uint32_t BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(void* array, BSPathingLocation* point);
uint32_t BSTArray_Add_BSPathingNode(void* array, BSPathingLocation* point, NiPoint3 offset);
float Actor_GetFlightRadius(const Actor* actor);
float Actor_GetHeight(const Actor* actor);
float Actor_GetRadius(const Actor* actor);
BSPathingSolution* BSPathingSolution_ctor(void* memory);
void BSPathingSolution_dtor(BSPathingSolution* sol);
void BSPathingSolution_SetLoadedVirtualNodeIndices(BSPathingSolution* sol, int first, int second);
void hknpBSWorld_markForWrite(bhkCharacterController* character);
void hknpBSWorld_unmarkForRead(bhkCharacterController* character);
void hknpBSWorld_unmarkForWrite(bhkCharacterController* character);
NiAVObject* Actor_GetRoot3D(Actor* actor);
void bhkUtilFunctions_SetLayer(NiAVObject* obj, int layer);
bhkWorld* TESObjectCELL_GetbhkWorld(TESObjectCELL* cell);

struct AutoPathingLocation : BSPathingLocation {
    __forceinline ~AutoPathingLocation() { BSPathingLocation_dtor(this); }
};

__forceinline void BSPathingSolution::DecRef() {
    if (_InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1 == 0) {
        BSPathingSolution_dtor(this);
        MemoryManager::Instance().Deallocate(this, false);
    }
}

__forceinline bool TestFlagBit(uint16_t flags, int bit) {
    return ((flags >> bit) & 1) != 0;
}
__forceinline bool TestFlagBit32(uint32_t flags, int bit) {
    return ((flags >> bit) & 1) != 0;
}

// src: PC_PDB_2019 0x140dad3c0
bool Actor::InitiateProceduralFlightCrashLanding()
{
    bool result = false;
    AIProcess_Access* process = reinterpret_cast<AIProcess_Access*>(pCurrentProcess);
    if (process) {
        TESPackage* context = AIProcess_GetPackageThatIsRunning_2(process);
        if (process->processLevel <= 1 && context && !TestFlagBit(context->PackData_iPackageSpecificFlags, 13)) {
            result = true;

    NiPoint3 dest = pPlayer_2->pos;
    TESObjectCELL* currentCell = TES_GetCurrentCell(tes_2);
    if (currentCell)
        TESObjectCELL_GetWorldXandY(currentCell, dest.x, dest.y);
    TES_GetLandHeight(tes_2, dest, dest.z);

    typedef void (*ActorV800Fn)(Actor*);
    typedef void (*ActorV7D0Fn)(Actor*, TESPackage_Access*, bool, bool, bool);
    void** vtbl = *reinterpret_cast<void***>(this);
    reinterpret_cast<ActorV800Fn>(vtbl[0x800 / 8])(this);
    AIProcess_SetIgnoringCombat(process, true);


    ScopedMemContext memCtx(0x6d);

    AutoPathingLocation locStart;
    AutoPathingLocation locDest;
    TESObjectCELL* cell = pParentCell;
    if (cell && TestFlagBit32(cell->iFormFlags, 13)) {
        AIProcess_Access* p = reinterpret_cast<AIProcess_Access*>(pCurrentProcess);
        if (p) {
            if (p->processLevel <= 1) {
                TESPackage_Access* package = TESPackage_CreatePackage(PTYPE_LAND);
                package->f2_11 = 4; package->f2_15 = 0;
                package->flags1 |= 0x102004; package->flags1 &= 0xfffffffd;
                TESPackage_SetMaxSpeed(package, iFlyLandingPreferredSpeed_uValue_str);
                package->unkC0 = 0x2f;
                AIProcess_ComputeLastTimeProcessed(reinterpret_cast<AIProcess_Access*>(pCurrentProcess));
                reinterpret_cast<ActorV7D0Fn>((*reinterpret_cast<void***>(this))[0x7d0 / 8])(this, package, true, true, false);
                SmartPtrRef<BSPathingRequest> currReq;
                ActorMover_GetCurrentRequest(Actor_GetCurrentActorMover(this), &currReq);
                if (currReq.pPtr && currReq.pPtr->GetKind() == PathingRequestFlyLand_GetClassType())
                    Actor_ClearPath(this);
            } else {
                Actor_StopFlight(this, true);
            }
        }
    }

    etMemContextS = 0x6d;
    Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &locStart, this);
    Pathing_MakePathingLocation_NiPoint3_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_Pathing, &locDest, dest, pParentCell);

    void* mpMem = ::operator new(sizeof(MovementParameters));
    MovementParameters* mpRaw;
    if (mpMem) {
        float f28 = Actor_GetNormalizedAngleAcceleration(this);
        float f24 = Actor_GetNormalizedDeceleration(this);
        float f20 = Actor_GetNormalizedAcceleration(this);
        mpRaw = new (mpMem) MovementParameters(DefaultRotationSpeedMultS_Actor, 2.0f, f20, f24, f28);
    } else {
        mpRaw = 0;
    }
    SmartPtrRef<MovementParameters> spMoveParams(mpRaw);

    BSPathingRequest* reqMem = static_cast<BSPathingRequest*>(::operator new(0x140));
    BSPathingRequest* reqRaw = reqMem ? BSPathingRequest_ctor(reqMem) : 0;
    SmartPtrRef<BSPathingRequest> sprequest(reqRaw);

    {
        BSPathingLocation* pLoc = &sprequest.pPtr->locStart;
        uint8_t savedClient = pLoc->uiClientData;
        BSPathingLocation_operator_assign(pLoc, locStart);
        pLoc->uiClientData = savedClient;
    }
    {
        BSPathingLocation* pLoc = &sprequest.pPtr->locDest;
        uint8_t savedClient = pLoc->uiClientData;
        BSPathingLocation_operator_assign(pLoc, locDest);
        pLoc->uiClientData = savedClient;
    }

    {
        BSPathingRequest* pReq = sprequest.pPtr;
        pReq->fFlightRadius = Actor_GetFlightRadius(this);
    }
    {
        BSPathingRequest* pReq = sprequest.pPtr;
        pReq->fHeight = Actor_GetHeight(this);
    }
    {
        BSPathingRequest* pReq = sprequest.pPtr;
        float radius = Actor_GetRadius(this);
        if (radius <= 0.0f)
            radius = FLT_MAX;
        pReq->fSpeed = radius;
    }
    sprequest.pPtr->fUnk90 = 1.0f;

    sprequest.pPtr->SetMovementParameters(spMoveParams);

    BSPathingSolution* solMem = static_cast<BSPathingSolution*>(::operator new(0xb0));
    BSPathingSolution* solRaw = solMem ? BSPathingSolution_ctor(solMem) : 0;
    SmartPtrRef<BSPathingSolution> sppath(solRaw);

    BSPathingLocation tmpLoc1, tmpLoc2, tmpLoc3, tmpLoc4;
    BSPathingSolution* pSol;
    pSol = sppath.pPtr; BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(&pSol->virtualNodes, BSPathingLocation_ctor_2(&tmpLoc1, locStart));
    pSol = sppath.pPtr; BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(&pSol->virtualNodes, BSPathingLocation_ctor_2(&tmpLoc2, locDest));
    BSPathingSolution_SetLoadedVirtualNodeIndices(sppath.pPtr, 0, 1);
    pSol = sppath.pPtr; BSTArray_Add_BSPathingNode(&pSol->nodes, BSPathingLocation_ctor_2(&tmpLoc3, locStart), NiPoint3::ZERO);
    pSol = sppath.pPtr; BSTArray_Add_BSPathingNode(&pSol->nodes, BSPathingLocation_ctor_2(&tmpLoc4, locDest), NiPoint3::ZERO);

    MovementControllerAI* evSrc = reinterpret_cast<MovementControllerAI*>(spMovementController.pPtr);
    IMovementSetGoal* ev = evSrc->GetEvent(&IMovementSetGoal_TypeString);
    if (ev)
        ev->SetPath(&sppath, &sprequest);

    bhkWorld* world = pParentCell ? TESObjectCELL_GetbhkWorld(pParentCell) : 0;
    bhkCharacterController* character = 0;
    uint32_t mode = 1;
    if (bhkAutoWorldMark_UseEmptyMarks == 0) {
        if (world) {
            character = world->spWorldNP;
            if (character)
                hknpBSWorld_markForWrite(character);
        }
    } else {
        mode = 2;
    }
    bhkUtilFunctions_SetLayer(Actor_GetRoot3D(this), L_BIPED);
    if (character) {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(character);
        else
            hknpBSWorld_unmarkForWrite(character);
    }

        }
    }
    return result;
}
