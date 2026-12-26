// src/f4staging/f4blk_140eb0000_b_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140ebb890
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140ebb890 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline BSScrapArray(uint32_t auiInitialSize) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunc(this);
        InitialReserve(kFunc, auiInitialSize, sizeof(T));
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline T& operator[](uint32_t auiIdx) { return static_cast<T*>(data)[auiIdx]; }
};

struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* apSink);
    void UnregisterSink(BSTEventSink<T>* apSink);
};

class BSAnimationGraphManager;

template <class T>
class BSTSmartPointer {
public:
    __forceinline BSTSmartPointer() : pObj(0) {}
    __forceinline ~BSTSmartPointer() {
        T* p = pObj;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0) {
            delete p;
        }
    }
    __forceinline T* operator->() const { return pObj; }
    __forceinline operator bool() const { return pObj != 0; }

    T* pObj;
};

namespace {
struct SetIsFirstPersonActiveVarFunctor {
    __forceinline SetIsFirstPersonActiveVarFunctor(bool abActive) : bActive(abActive) {}
    bool bActive;
};
} // namespace

namespace AnimationSystemUtils {

template <class T>
struct GetEventSourcePointersFunctor {
    __forceinline GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<T>*>* apSources, bool abUnk)
        : pSources(apSources), bUnk(abUnk) {}
    BSScrapArray<BSTEventSource<T>*>* pSources;
    bool bUnk;
};

template <class T>
struct VisithkbGraphFunctor {
    __forceinline VisithkbGraphFunctor(T& arFunc) : pFunc(&arFunc) {}
    T* pFunc;
};

} // namespace AnimationSystemUtils

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    bool SetActiveGraph(uint32_t auiGraph);  // 0x141608880

    long iRefCount;           // +0x08
    uint8_t pad0C[0x44];      // +0x0C
    uint32_t uiGraphCount;    // +0x50 (spGraphA.size)
    uint8_t pad54[0x84];      // +0x54
    uint32_t uiActiveGraph;   // +0xD8
};

void FUN_14041d820(BSAnimationGraphManager* apMgr, AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent>& arFunc);
void FUN_140ecea50(BSAnimationGraphManager* apMgr, AnimationSystemUtils::GetEventSourcePointersFunctor<BSMovementDataChangedEvent>& arFunc);
void FUN_140eceb50(BSAnimationGraphManager* apMgr, AnimationSystemUtils::GetEventSourcePointersFunctor<BSTransformDeltaEvent>& arFunc);
void FUN_140ecec50(BSAnimationGraphManager* apMgr, AnimationSystemUtils::VisithkbGraphFunctor<SetIsFirstPersonActiveVarFunctor>& arFunc);

void FUN_1404338f0(BSTEventSource<BSAnimationGraphEvent>* apSrc, BSTEventSink<BSAnimationGraphEvent>* apSink);
void FUN_140433d30(BSTEventSource<BSAnimationGraphEvent>* apSrc, BSTEventSink<BSAnimationGraphEvent>* apSink);
void FUN_140df0630(BSTEventSource<BSMovementDataChangedEvent>* apSrc, BSTEventSink<BSMovementDataChangedEvent>* apSink);
void FUN_140df4150(BSTEventSource<BSMovementDataChangedEvent>* apSrc, BSTEventSink<BSMovementDataChangedEvent>* apSink);
void FUN_14081a910(BSTEventSource<BSTransformDeltaEvent>* apSrc, BSTEventSink<BSTransformDeltaEvent>* apSink);
void FUN_14081bd00(BSTEventSource<BSTransformDeltaEvent>* apSrc, BSTEventSink<BSTransformDeltaEvent>* apSink);

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraph(const BSFixedString& arEventName);  // +0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arOut) const;  // +0x20
};

class Actor {
public:
    virtual ~Actor();
    void ForceUpdateCachedMovementType();  // 0x140db7dd0

    uint8_t pad08[0x40];
    IAnimationGraphManagerHolder kGraphHolder;  // +0x48
    uint8_t pad50[0xE8];
    BSTEventSink<BSMovementDataChangedEvent> kMoveSink;  // +0x138
    BSTEventSink<BSTransformDeltaEvent> kDeltaSink;      // +0x140
};

class AnimationFileManagerSingleton;
void FUN_1416a6890(AnimationFileManagerSingleton* apThis, const BSTSmartPointer<BSAnimationGraphManager>& arMgr);

class BGSSynchronizedAnimationManager {
public:
    bool PlayerSwitchedBehaviorGraphs(Actor& arActor);  // 0x140811920
};

namespace BGSAnimationSystemUtils {
bool InitializeActorInstant(Actor& arActor, bool abForce);  // 0x140f925f0
}

class PlayerCamera {
    friend class PlayerCharacter;
    bool QCameraEquals(uint32_t auiState) const;  // 0x14124e7f0
};

struct UnknownGlobal145a73360 {
    uint8_t pad00[0x360];
    uint32_t uiFlags;
    __forceinline bool IsX() const { return ((uiFlags >> 1) & 1) != 0; }
};

extern AnimationFileManagerSingleton* DAT_1459db6a8;
extern BSTEventSink<BSAnimationGraphEvent>* DAT_145aa4710;
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
extern UnknownGlobal145a73360* DAT_145a73360;
extern PlayerCamera* DAT_1458ceb28;
extern const BSFixedString DAT_1458d5498;

extern "C" int atexit(void (*func)(void));
void FUN_141b41d40(BSFixedString* apThis, const char* apStr);
extern uint32_t DAT_145ac8b00;
extern BSFixedString DAT_145ac8af8;
void FUN_142be03b0();

class PlayerCharacter : public Actor {
protected:
    void SwitchBehaviorGraph();

    __forceinline bool GetActiveGraphEventSource(BSTEventSource<BSAnimationGraphEvent>*& arOut) {
        BSTSmartPointer<BSAnimationGraphManager> spMgr;
        kGraphHolder.GetAnimationGraphManager(spMgr);
        uint32_t uiActive = spMgr ? spMgr->uiActiveGraph : 0;
        bool bFound = false;
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> kSources(2);
        if (spMgr) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> kFunc(&kSources, false);
            FUN_14041d820(spMgr.pObj, kFunc);
        }
        if (uiActive < kSources.size) {
            arOut = kSources[uiActive];
            bFound = true;
        }
        return bFound;
    }

    __forceinline bool GetActiveGraphEventSource(BSTEventSource<BSMovementDataChangedEvent>*& arOut) {
        BSTSmartPointer<BSAnimationGraphManager> spMgr;
        kGraphHolder.GetAnimationGraphManager(spMgr);
        uint32_t uiActive = spMgr ? spMgr->uiActiveGraph : 0;
        bool bFound = false;
        BSScrapArray<BSTEventSource<BSMovementDataChangedEvent>*> kSources(2);
        if (spMgr) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSMovementDataChangedEvent> kFunc(&kSources, false);
            FUN_140ecea50(spMgr.pObj, kFunc);
        }
        if (uiActive < kSources.size) {
            arOut = kSources[uiActive];
            bFound = true;
        }
        return bFound;
    }

    __forceinline bool GetActiveGraphEventSource(BSTEventSource<BSTransformDeltaEvent>*& arOut) {
        BSTSmartPointer<BSAnimationGraphManager> spMgr;
        kGraphHolder.GetAnimationGraphManager(spMgr);
        uint32_t uiActive = spMgr ? spMgr->uiActiveGraph : 0;
        bool bFound = false;
        BSScrapArray<BSTEventSource<BSTransformDeltaEvent>*> kSources(2);
        if (spMgr) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSTransformDeltaEvent> kFunc(&kSources, false);
            FUN_140eceb50(spMgr.pObj, kFunc);
        }
        if (uiActive < kSources.size) {
            arOut = kSources[uiActive];
            bFound = true;
        }
        return bFound;
    }
};

// src: PC_PDB_2019 0x140ebb890
void PlayerCharacter::SwitchBehaviorGraph()
{
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    if (!kGraphHolder.GetAnimationGraphManager(spgraphManager) || spgraphManager->uiGraphCount != 2) {
        return;
    }

    BSTEventSource<BSAnimationGraphEvent>* pAnimSrc = 0;
    if (GetActiveGraphEventSource(pAnimSrc)) {}

    BSTEventSource<BSMovementDataChangedEvent>* pMoveSrc = 0;
    if (GetActiveGraphEventSource(pMoveSrc)) {}

    BSTEventSource<BSTransformDeltaEvent>* pDeltaSrc = 0;
    if (GetActiveGraphEventSource(pDeltaSrc)) {}

    FUN_1416a6890(DAT_1459db6a8, spgraphManager);
    spgraphManager->SetActiveGraph((spgraphManager->uiActiveGraph - 1) & 1);

    if (pAnimSrc) {
        FUN_140433d30(pAnimSrc, DAT_145aa4710);
    }
    if (pMoveSrc) {
        FUN_140df4150(pMoveSrc, &kMoveSink);
    }
    if (pDeltaSrc) {
        FUN_14081bd00(pDeltaSrc, &kDeltaSink);
    }

    SetIsFirstPersonActiveVarFunctor setVarFunctor(spgraphManager->uiActiveGraph == 1);
    AnimationSystemUtils::VisithkbGraphFunctor<SetIsFirstPersonActiveVarFunctor> visithkbGraphFunctor(setVarFunctor);
    FUN_140ecec50(spgraphManager.pObj, visithkbGraphFunctor);

    if (GetActiveGraphEventSource(pAnimSrc)) {
        FUN_1404338f0(pAnimSrc, DAT_145aa4710);
    }
    if (GetActiveGraphEventSource(pMoveSrc)) {
        FUN_140df0630(pMoveSrc, &kMoveSink);
    }

    bool bSync = DAT_1459d7608->PlayerSwitchedBehaviorGraphs(*this);
    if (!bSync) {
        if (GetActiveGraphEventSource(pDeltaSrc)) {
            FUN_14081a910(pDeltaSrc, &kDeltaSink);
        }
    }

    if ((!DAT_145a73360 || !DAT_145a73360->IsX()) && !bSync) {
        BGSAnimationSystemUtils::InitializeActorInstant(*this, true);
    }

    ForceUpdateCachedMovementType();

    if (DAT_1458ceb28->QCameraEquals(0xC)) {
        if ((DAT_145ac8b00 & 1) == 0) {
            DAT_145ac8b00 |= 1;
            FUN_141b41d40(&DAT_145ac8af8, "SnapToLookAtTarget");
            atexit(FUN_142be03b0);
        }
        kGraphHolder.NotifyAnimationGraph(DAT_145ac8af8);
    }

    kGraphHolder.NotifyAnimationGraph(DAT_1458d5498);
}
}   // namespace f4m_140ebb890
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
