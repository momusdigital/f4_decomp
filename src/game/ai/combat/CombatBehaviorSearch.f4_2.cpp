// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "types/BSNavmesh.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "NiPointer.h"

// @f4 0x141196db0  game/ai/combat/CombatBehaviorSearch.cpp:593
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorSearchWander_Enter {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;
class TESWorldSpace;


class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class TESRace;
class Actor;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;

class Actor : public TESObjectREFR
{
public:
	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
	uint8_t pad030[0x418 - 0x30];
	TESRace* pRace;   // +418
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	NiPointer(const NiPointer& a) : m_pObject(a.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& a) { return operator=(a.m_pObject); }
	NiPointer& operator=(T* apObject)
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1u << IndexBits) - 1,
		AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
		IN_USE_BIT = 1u << (IndexBits + AgeBits)
	};

	BSUntypedPointerHandle() : iHandle(0) {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;
template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
	unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
	BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
	{
		typedef BSUntypedPointerHandle<21, 5> Handle;
		unsigned int iHandle = ahHandle.iHandle;
		if (iHandle)
		{
			unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
			unsigned int uiAge = iHandle & Handle::AGE_MASK;
			HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arspObject = static_cast<T*>(rEntry.pObject);
			// The handle index is kept in the upper bits of the object's reference count.
			if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
				|| (arspObject->m_uiRefCount >> 11) != uiIndex)
				arspObject = 0;
		}
		else
		{
			arspObject = 0;
		}
		return arspObject != 0;
	}
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

	T* pPointer;                 // +00
	BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used.
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hHandle.iHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
		{
			pPointer = arProxy.pPointer;
		}
	}

	NiPointer<T> spPointer;  // +00
	T* pPointer;             // +08
};

class TESRace
{
public:
	uint8_t pad000[0x1a0];
	unsigned int uiFlags;   // +1A0 race data flags; bit 20 meaning not known
};

class CombatState;

class CombatController
{
public:
	uint8_t pad00[0x40];
	CombatState* pState;   // +40 name is a guess
	uint8_t pad48[0x68 - 0x48];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
	CombatController* GetCombatController() const { return pTree->pController; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
	static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
	static void Release(T* apPtr)
	{
		if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
			delete apPtr;
	}
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(T* apPtr) : pPtr(apPtr)
	{
		if (pPtr)
			RefManager<T>::Acquire(pPtr);
	}
	BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
	{
		if (pPtr)
			RefManager<T>::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		T* pObject = pPtr;
		if (pObject)
			RefManager<T>::Release(pObject);
	}
	T* pPtr;
};

class BSPathingLOSGridMap
{
public:
	virtual void* DeleteThis(unsigned int);
	uint8_t pad08[0x80 - 0x08];
	long uiRefCount;   // +80
};

class BSPathingLOSMap
{
public:
	~BSPathingLOSMap();
	void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
	uint8_t pad00[0x70];
	long uiRefCount;   // +70
};

template <> __forceinline BSTSmartPointer<BSPathingLOSMap>::~BSTSmartPointer()
{
	if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
	{
		BSPathingLOSMap* p = pPtr;
		p->~BSPathingLOSMap();
		BSPathingLOSMap::operator delete(p);
	}
}
template <> __forceinline BSTSmartPointer<BSPathingLOSGridMap>::~BSTSmartPointer()
{
	if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
		pPtr->DeleteThis(1);
}

class CombatState
{
public:
	uint8_t pad00[0xa0];
	BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;   // +A0 name is a guess
};

class BSPathingLockData
{
public:
	virtual ~BSPathingLockData();
	long uiRefCount;   // +08
};

class PathingLockData : public BSPathingLockData
{
public:
	PathingLockData(const unsigned int* apActorHandle, bool abFlag);
	void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
	uint8_t pad10[0x48 - 0x10];
};

class CombatSearchLockData : public PathingLockData
{
public:
	CombatSearchLockData(BSPointerHandle<Actor> ahActor) : PathingLockData(&ahActor.iHandle, true) {}
};

class BSPathingRequest
{
public:
	void SetActorLockData(const BSTSmartPointer<BSPathingLockData>& arspLockData);
	uint8_t pad00[0xba];
	unsigned short usFlags;   // +BA
};

class CombatObject : public NiRefObject
{
public:
	virtual int GetObjectType() const;
	virtual void SaveGame(void*) const;
	virtual void LoadGame(void*);
	virtual void Update();
	virtual void Queue();
};

class CombatPath : public CombatObject
{
public:
	virtual void Start();                                      // slot 7
	virtual void vf08(); virtual void vf09(); virtual void GetPathDistance(); virtual void CheckFinalPathSegment();
	virtual void CalculatePathLocation(); virtual void vf13(); virtual void vf14(); virtual void SetAccelerationDecelerationMult(); virtual void GetPathRequest();
	virtual BSPathingRequest* GetPathingRequest();             // slot 17
	enum SPEED {};
};

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT(T aFlags) : Flags(aFlags) {}
	T Flags;
};

class CombatNavmeshSearch;
class CombatPathingGoalPolicy
{
public:
	CombatPathingGoalPolicy() : pRequest(0) {}
	CombatNavmeshSearch* pRequest;
};

class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
	CombatPathingGoalPolicySearchWander(BSPointerHandle<Actor> ahActor, const BSTSmartPointer<BSPathingLOSGridMap>& arspLOSGridMap)
		: hActor(ahActor), spLOSGridMap(arspLOSGridMap) {}
	BSPointerHandle<Actor> hActor;                     // +08
	BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap; // +10
	NiPoint3 WanderLocation;                           // +18
	BSTSmartPointer<BSPathingLOSMap> spLOSMap;         // +28
};

class CombatPathUtilities
{
public:
	template <class G>
	static CombatPath* CreateGenericPath(Actor* apActor, const G& arGoalPolicy, CombatFlagsT<__int64> aParameters);
};

namespace
{
	CombatPath::SPEED CalculateSearchMovementSpeed();
}

extern float fCombatSearchWanderFindPartnerDistance_uValue_str;   // search wander value kept in the top 16 flag bits

class CombatBehaviorSearchWander
{
public:
	void Enter();

	NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x141196db0
void CombatBehaviorSearchWander::Enter()
{
	CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->GetCombatController()->GetAttacker());
	CombatState* pState = CombatBehaviorController_pCurrentThread->GetCombatController()->pState;
	CombatPathingGoalPolicySearchWander goalPolicy(spattacker.pPointer->GetActorHandle(), pState->spLOSGridMap);
	__int64 iFlags = CalculateSearchMovementSpeed() | 0x9800;
	iFlags = (iFlags & 0xFFFFFFFFFFFFll) | ((__int64)(unsigned int)fCombatSearchWanderFindPartnerDistance_uValue_str << 48);
	spPath = CombatPathUtilities::CreateGenericPath(spattacker.pPointer, goalPolicy, CombatFlagsT<__int64>(iFlags));
	bool bCantOpenDoors = (spattacker.pPointer->pRace->uiFlags >> 20) & 1;
	spPath->GetPathingRequest()->SetActorLockData(!bCantOpenDoors
		? BSTSmartPointer<BSPathingLockData>(new CombatSearchLockData(CombatBehaviorController_pCurrentThread->GetCombatController()->hAttacker))
		: BSTSmartPointer<BSPathingLockData>());
	spPath->GetPathingRequest()->usFlags |= 1;
	spPath->Start();
}
}   // namespace ns_CombatBehaviorSearchWander_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14119b640  game/ai/combat/CombatBehaviorSearch.cpp:288
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatPathingGoalPolicySearch_Setup {
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;
class CombatController;
class CombatGroup;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (the handle index the object was registered under, kept above the count)
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;                  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: reasoned layout (the members from 30 are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unk30[0xe0];    // 30
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, its combat controller at 328)
// src: reasoned layout (the members from 110 to 320 are not used here)
class Actor : public TESObjectREFR
{
public:
    uint8_t unk110[0x218];  // 110
    CombatController* pCombatController;    // 328
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;              // 00
    BSHandleRefObject* m_pObject;   // 08
};

extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arHandle.m_handle.m_handle = 0;
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtr
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer holds one reference)
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: the pointer only)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // src: PC_PDB_2019 0x140797470 (BSPathingLOSGridMap)
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    // src: PC_PDB_2019 0x14078bc40 (BSPathingLOSMap)
    const BSTSmartPointer& operator=(T* apObject);

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

class BSPathingLOSMap;


// src: PC_PDB_2019 (BSPathingLOSGridMap)
// src: reasoned layout (its center at 40, its radius at 70)
class BSPathingLOSGridMap
{
public:
    // src: PC_PDB_2019 0x14251b6d0
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& arspLOSMap);

    uint8_t unk00[0x40];    // 00
    BSPathingLocation Center;   // 40
    float GetRadius() const { return fRadius; }

    float fRadius;              // 70
};

// src: PC_PDB_2019 (BSPathingLOSMap; 0x78 bytes)
class BSPathingLOSMap
{
public:
    // src: PC_PDB_2019 0x14251f740
    BSPathingLOSMap(NiPoint3 aCenter, float afRadius);

    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint8_t unk00[0x78];    // 00
};

// src: PC_PDB_2019 (CombatGroup)
// src: reasoned layout (its line-of-sight grid map at a0)
class CombatGroup
{
public:
    uint8_t unk00[0xa0];    // 00
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;  // a0
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (its combat group at 40)
class CombatController
{
public:
    uint8_t unk00[0x40];    // 00
    CombatGroup* pCombatGroup;          // 40
};

// src: PC_PDB_2019 (CombatNavmeshSearch; 0x1d0 bytes)
class CombatNavmeshSearch
{
public:
    enum STATE
    {
        FINISHED = 1,
        BUILT = 2
    };

    uint8_t unk00[0x1c8];   // 00
    STATE eState;                       // 1c8
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;       // 00
};

// src: PC_PDB_2019 (CombatPathingGoalPolicySearch; 0x50 bytes)
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy
{
public:
    void Setup(CombatNavmeshSearch* apSearch);

    BSPointerHandle<Actor> hActor;                      // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;  // 10
    uint64_t IgnoreLocationArray[3];                    // 18
    NiPoint3 SearchLocation;                            // 30
    NiPoint3 GoalLocation;                              // 3c
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;          // 48
};

// src: PC_PDB_2019 0x14119b640
void CombatPathingGoalPolicySearch::Setup(CombatNavmeshSearch* apSearch)
{
    pSearch = apSearch;
    if (!spLOSGridMap) {
        CombatHandlePtr<Actor> spactor(hActor);
        if (spactor) {
            CombatController* pCombatController = spactor->pCombatController;
            if (pCombatController) {
                CombatGroup* pCombatGroup = pCombatController->pCombatGroup;
                if (pCombatGroup)
                    spLOSGridMap = pCombatGroup->spLOSGridMap;
            }
        }
    }
    if (spLOSGridMap) {
        spLOSMap = new BSPathingLOSMap(spLOSGridMap->Center.Location, spLOSGridMap->GetRadius());
        spLOSGridMap->SetLOSMapFromSeenTriangles(spLOSMap);
    } else {
        pSearch->eState = CombatNavmeshSearch::BUILT;
    }
}
}   // namespace ns_CombatPathingGoalPolicySearch_Setup
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
