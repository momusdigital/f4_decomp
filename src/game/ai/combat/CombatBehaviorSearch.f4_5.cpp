// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Actor.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "shared/CombatPathDestination.h"
#include "shared/CombatPathDestinationNone.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSPathingLOSMap.h"

// @f4 0x1411a3180  game/ai/combat/CombatPath.h:252
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_22 {
// Source: disassembly of 0x1411a3180; PDB class layouts of CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicySearch,
// CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> and its bases and members; shared BSTArray.h / NiPoint3.h; RTTI vtables.
#define BSTARRAY_SPECIAL_MEMBERS

class CombatPathController;
class CombatPathingRequest;
class CombatNavmeshSearch;
class CombatObjectSaveLoadManager;

// src: PC_PDB_2019 NiRefObject (flag-only copy of NiRefObject.h, with the game's inlined constructor)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects)); }
    virtual ~NiRefObject();
protected:
    virtual void DeleteThis();
public:
    unsigned int m_uiRefCount;   // 0x8
    static unsigned int ms_uiObjects;   // src: PC_PDB_2019 NiRefObject::ms_uiObjects (map name)
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5> (flag-only copy of BSUntypedPointerHandle_21_5.h)
template<int V0, int V1> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;   // 0x0
};


template<class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount> (layout of the shared BSTSmartPointer_*.h headers)
template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    T0* pPtr;   // 0x0
};

// src: PC_PDB_2019 NiPointer<CombatPathController>
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 AITimer (flag-only copy of AITimer.h, with its constructor)
class AITimer
{
public:
    AITimer() : fStartTime(-3.402823466e+38f), fTargetTime(-3.402823466e+38f) {}
    float fStartTime;    // 0x0
    float fTargetTime;   // 0x4
};

// src: PC_PDB_2019 CombatFlagsT<int>
template<class T> class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}
    T Flags;   // 0x0
};


// src: PC_PDB_2019 CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>
template<class T0, class T1, class T2, class T3> class CombatObjectT : public NiRefObject
{
};

// src: PC_PDB_2019 CombatObject (game/ai/combat/combatobject.h:56, 16 bytes)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PC_PDB_2019 CombatPath (game/ai/combat/combatpath.h:77, 64 bytes)
class CombatPath : public CombatObject
{
public:
    enum STATE : int;   // src: PC_PDB_2019 CombatPath::STATE
    enum SPEED : int;   // src: PC_PDB_2019 CombatPath::SPEED

    virtual ~CombatPath();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;   // 0x10
    STATE eState;                                                     // 0x14
    STATE eLastState;                                                 // 0x18
    SPEED eSpeed;                                                     // 0x1c
    AITimer RetryTimer;                                               // 0x20
    AITimer WaitTimer;                                                // 0x28
    NiPointer<CombatPathController> spPathController;                 // 0x30
    CombatFlagsT<int> Flags;                                          // 0x38
};

// src: PC_PDB_2019 CombatPathRequest<R> (game/ai/combat/combatpath.h:290, 8 bytes)
template<class R> class CombatPathRequest
{
public:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x0
};

// src: PC_PDB_2019 CombatPathingRequestGeneric<G,S> (named in the request's template argument)
template<class G, class S> class CombatPathingRequestGeneric;

// src: PC_PDB_2019 CombatPathingGoalPolicy (game/ai/combat/combatpathingpolicy.h:30, 8 bytes)
class CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicy() : pSearch(0) {}
    CombatNavmeshSearch* pSearch;   // 0x0
};

// src: PC_PDB_2019 CombatPathingGoalPolicySearch (game/ai/combat/combatbehaviorsearch.cpp:217, 80 bytes)
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;                         // 0x08
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;   // 0x10
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;                         // 0x18
    NiPoint3 SearchLocation;                                                               // 0x30
    NiPoint3 GoalLocation;                                                                 // 0x3c
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;           // 0x48
};

// src: PC_PDB_2019 CombatPathingSearchPolicy (game/ai/combat/combatpathingpolicy.h:87, 8 bytes)
class CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicy() : pSearch(0) {}
    CombatNavmeshSearch* pSearch;   // 0x0
};

// src: PC_PDB_2019 CombatPathingSearchPolicyStandard (game/ai/combat/combatpathingpolicy.h:113, 24 bytes)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard() : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatPathingRequest* pRequest;   // 0x08
    bool bBackwardSearch;             // 0x10
    bool bLargeActor;                 // 0x11
    bool bCanWalk;                    // 0x12
    bool bCanSwim;                    // 0x13
    bool bCanFloat;                   // 0x14
};

// src: PC_PDB_2019 CombatPathRequestGeneric<G,S> (game/ai/combat/combatpath.h:470)
template<class G, class S> class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> >
{
public:
    G GoalData;     // 0x08
    S SearchData;   // 0x58
};



// src: PC_PDB_2019 CombatPathT<P,R,D> (game/ai/combat/combatpath.h:247)
template<class P, class R, class D> class CombatPathT : public P, public R, public D
{
public:
    CombatPathT();
    virtual ~CombatPathT();
};

template<class P, class R, class D>
CombatPathT<P, R, D>::CombatPathT()
{
}

template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_22
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
