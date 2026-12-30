// Functions of game/interface/MapMarker in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <new>
#include "BSSpinLock.h"
#include <memory>
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "types/TESObjectCELL.h"
#include "types/ParentSpaceNode.h"

// @f4 0x140af8790  game/interface/MapMarker.cpp:55
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_MapMarker_GetTrackingRef {
// The checkParents closure of GetTrackingRef, written out as the closure type the compiler generates: its one reference capture and its call operator.
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (enumerators, the null handle and the handle bits)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1 << INDEX_BITS) - 1,
        AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : iBits(0) {}

    bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
    unsigned int QAge() const { return iBits & AGE_MASK; }

    static const BSUntypedPointerHandle hNull;

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor and the assignment)
template <class TRefType, class THandleBase>
class BSPointerHandle : public THandleBase
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aHandle) : THandleBase(aHandle) {}
    BSPointerHandle(const THandleBase& aHandle) : THandleBase(aHandle) {}

    const BSPointerHandle& operator=(const BSPointerHandle& aHandle)
    {
        this->iBits = aHandle.iBits;
        return *this;
    }
};

class TESObjectREFR;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


// src: PDB 1.10.155 (the handle manager, with its nested Entry: IsValid, QAge, IsInUse, the entry bits and the pointer)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int uiAge) const { return IsInUse() && QAge() == uiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// The handle table of BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >, read through its placeholder.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the manager interface methods); GetSmartPointer as the header defines it, called out of line here, and CreateHandle declared only.
template <class TRefType, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TRefType, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<TRefType>& arSmartPointer)
    {
        if (ahHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = ahHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = ahHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arSmartPointer = static_cast<TRefType*>(static_cast<BSHandleRefObject*>(rentry.spPointer));
            if (!rentry.IsValid(uiEntryAge) ||
                (arSmartPointer->m_uiRefCount >> 11) != uiEntryIndex)
            {
                ahHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
    static BSPointerHandle<TRefType, BSUntypedPointerHandle<21, 5> > CreateHandle(TRefType* apObject);
    static BSPointerHandle<TRefType, BSUntypedPointerHandle<21, 5> > GetHandle(TRefType* apObject)
    {
        if (apObject && (apObject->m_uiRefCount & 0x3FF) == 0)
            return BSUntypedPointerHandle<21, 5>::hNull;
        return CreateHandle(apObject);
    }
    static bool IsValid(const BSPointerHandle<TRefType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        unsigned int uiIndex = ahHandle.iBits & BSUntypedPointerHandle<21, 5>::INDEX_MASK;
        unsigned int uiAge = ahHandle.iBits & BSUntypedPointerHandle<21, 5>::AGE_MASK;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        bool bValid = false;
        if (rEntry.IsValid(uiAge))
            bValid = (rEntry.spPointer->m_uiRefCount >> 11) == uiIndex;
        return bValid;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectHandleManager;

// src: PDB 1.10.155 (the smart pointer over the manager interface)
template <class THandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        THandleManagerInterface::GetSmartPointer(ahHandle, *this);
    }
};

class TESWorldSpace;

// src: PDB 1.10.155 (the bases up to the parent cell, and the three methods)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool GetInterior() const;
    TESObjectREFR* GetWorldLocationMarkerRef() const;
    ObjectHandle GetHandle();

    uint8_t unknown030[0xB8 - 0x30];
    TESObjectCELL* pParentCell;
};

// src: PDB 1.10.155 (the player character type, derived from the reference type)
class PlayerCharacter : public TESObjectREFR
{
};

extern NiPointer<PlayerCharacter> pPlayer;


// src: PDB 1.10.155 (the teleport link: its door reference and door teleport location)
struct TeleportLink
{
    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

// src: PDB 1.10.155 (the array over its heap allocator and base: indexing through the buffer)
template <class TArrayValue, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    const TArrayValue& operator[](unsigned int uiIndex) const { return static_cast<const TArrayValue*>(QBuffer())[uiIndex]; }
    TArrayValue& operator[](unsigned int uiIndex) { return QBuffer()[uiIndex]; }
};

// src: PDB 1.10.155 (the teleport path: its spaces and doors arrays, its endpoints and its world-map-only flag)
class TeleportPath
{
public:
    BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> Spaces;
    BSTArray<TeleportLink, BSTArrayHeapAllocator> Doors;
    NiPoint3 Start;
    NiPoint3 End;
    bool bWorldMapOnly;
};

// The player marker handle, set when the player marker is created (MapMarker::hPlayerMarkerLoc_S).
extern ObjectHandle MapMarker_hPlayerMarkerLoc_S;

// src: PDB 1.10.155 (the checkParents closure: its one reference capture, and its call operator through the placeholder)
struct CheckParentsLambda
{
    bool& matchingParents;

    void MapMarker_lambda_4960f988_operator_call(ObjectHandle ahHandle) const; // MapMarker::GetTrackingRef checkParents lambda operator()
};

// src: PDB 1.10.155 (the map marker class: its scope enumeration and its tracking-ref method)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static ObjectHandle GetTrackingRef(ObjectHandle ahTarget, const TeleportPath* apPathToRef, MARKER_SCOPE aeScope, bool abValidatePath);
};

// src: PC_PDB_2019 0x140af8790
ObjectHandle MapMarker::GetTrackingRef(ObjectHandle ahTarget, const TeleportPath* apPathToRef, MARKER_SCOPE aeScope, bool abValidatePath)
{
    BSPointerHandleSmartPointer<ObjectHandleManager> sptargetRef(ahTarget);
    ObjectHandle hTrackingRef;
    bool matchingParents;
    CheckParentsLambda checkParents = { matchingParents };

    matchingParents = false;
    checkParents.MapMarker_lambda_4960f988_operator_call(ahTarget);

    if (MS_WORLD == aeScope)
    {
        if (apPathToRef && (apPathToRef->Spaces.size != 0 || apPathToRef->Doors.size != 0))
        {
            if (sptargetRef && sptargetRef->GetInterior())
            {
                bool success = false;
                TESObjectREFR* pWorldLocationMarkerRef = sptargetRef->GetWorldLocationMarkerRef();
                if (pWorldLocationMarkerRef && !pWorldLocationMarkerRef->GetInterior())
                {
                    checkParents.MapMarker_lambda_4960f988_operator_call(pWorldLocationMarkerRef->GetHandle());
                    if (matchingParents)
                    {
                        hTrackingRef = ObjectHandleManager::GetHandle(pWorldLocationMarkerRef);
                        success = true;
                    }
                }

                for (int i = (int)apPathToRef->Spaces.size - 1; !success && i >= 0; --i) // stop as soon as a tracking ref is found
                {
                    if (!apPathToRef->Spaces[i].bWorldSpace)
                        continue;
                    if ((unsigned int)i >= apPathToRef->Doors.size)
                        continue;

                    checkParents.MapMarker_lambda_4960f988_operator_call(ObjectHandleManager::GetHandle(apPathToRef->Doors[i].pDoor));
                    if (matchingParents)
                    {
                        hTrackingRef = ObjectHandleManager::GetHandle(apPathToRef->Doors[i].pDoor);
                        success = true;
                    }
                }

                if (success)
                {
                    BSPointerHandleSmartPointer<ObjectHandleManager> sptrackingRef(hTrackingRef);
                    if (!matchingParents)
                        hTrackingRef = BSUntypedPointerHandle<21, 5>::hNull;
                }
                else
                {
                    hTrackingRef = MapMarker_hPlayerMarkerLoc_S;
                }
            }
            else
            {
                if (!matchingParents) // no match yet: scan the doors backwards
                {
                    for (int i = (int)apPathToRef->Spaces.size - 1; i >= 0; --i)
                    {
                        if (!apPathToRef->Spaces[i].bWorldSpace)
                            continue;
                        if ((unsigned int)i >= apPathToRef->Doors.size)
                            continue;

                        checkParents.MapMarker_lambda_4960f988_operator_call(ObjectHandleManager::GetHandle(apPathToRef->Doors[i].pDoor));
                        if (matchingParents)
                            hTrackingRef = ObjectHandleManager::GetHandle(apPathToRef->Doors[i].pDoor);
                    }

                    if (!matchingParents)
                        hTrackingRef = BSUntypedPointerHandle<21, 5>::hNull;
                }
                else
                {
                    hTrackingRef = ahTarget;
                }
            }
        }
        else
        {
            hTrackingRef = BSUntypedPointerHandle<21, 5>::hNull;
        }
    }
    else if (aeScope == MS_LOCAL)
    {
        if (apPathToRef && !apPathToRef->bWorldMapOnly)
        {
            if (apPathToRef->Doors.size > 0)
                hTrackingRef = ObjectHandleManager::GetHandle(apPathToRef->Doors[0].pDoor);
            else if (apPathToRef->Spaces.size == 1)
                hTrackingRef = ahTarget;
        }
    }

    if (sptargetRef && (!abValidatePath || (apPathToRef && (apPathToRef->Doors.size != 0 || apPathToRef->Spaces.size != 0))))
    {
        if (!ObjectHandleManager::IsValid(hTrackingRef))
        {
            if (aeScope == MS_WORLD)
            {
                if (!sptargetRef->GetInterior() && matchingParents)
                    hTrackingRef = ahTarget;
            }
            else if (aeScope == MS_LOCAL)
            {
                if (sptargetRef->pParentCell == pPlayer->pParentCell)
                    hTrackingRef = ahTarget;
            }
        }
    }

    return hTrackingRef;
}
}   // namespace ns_MapMarker_GetTrackingRef
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140af9200  game/interface/MapMarker.cpp:33
namespace ns_MapMarker_CreatePlayerMarker {
// src: PC_PDB_2019 0x140af9200

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apInitState, uint32_t* apState);
    friend void* AllocateMemory(size_t auiSize, uint32_t auiAlignment);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* AllocateMemory(size_t auiSize, uint32_t auiAlignment)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, auiAlignment, true);
}

struct BSHandleRefObject
{
    uint64_t uiVTable;
    uint32_t uiRefCountAndHandle;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


class TESObjectREFR : public TESForm
{
public:
    TESObjectREFR();

    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern BSPointerHandle<TESObjectREFR> MapMarker_hPlayerMarkerLoc_S;

inline bool IsHandleValid(const BSUntypedPointerHandle<21, 5>& arHandle)
{
    uint32_t index = arHandle.uiHandle & 0x1fffff;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    if ((entry.uiBits & 0x4000000) && ((entry.uiBits ^ arHandle.uiHandle) & 0x3e00000) == 0)
        return (entry.pObject->uiRefCountAndHandle >> 11) == index;
    return false;
}

class MapMarker
{
public:
    static void CreatePlayerMarker();
};

void MapMarker::CreatePlayerMarker()
{
    if (!IsHandleValid(MapMarker_hPlayerMarkerLoc_S))
    {
        TESObjectREFR* marker = new (AllocateMemory(0x110, 0x10)) TESObjectREFR;
        MapMarker_hPlayerMarkerLoc_S = marker->GetHandle();
        marker->SetTemporary();
    }
}
}   // namespace ns_MapMarker_CreatePlayerMarker

// @f4 0x140af9300  game/interface/MapMarker.cpp:65
namespace ns_MapMarker_lambda_4960f988_operator_call {
class TESWorldSpace;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&iRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();

    uint8_t uiFormData[0x20];
    BSHandleRefObject kHandleRef;
};

class PlayerCharacter : public TESObjectREFR
{
public:
    uint8_t uiActorData[0x8B0 - 0x30];
    TESWorldSpace* pCachedWorldSpace;
};

extern PlayerCharacter* pPlayer_2;

class TESWorldSpace
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->kHandleRef.DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                apObject->kHandleRef.IncRefCount();
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
                pOld->kHandleRef.DecRefCount();
        }
        return *this;
    }

    T* pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// One slot of the reference handle table: the handle bits issued for it and the object's ref count block.
struct HandleTableEntry
{
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits)
        {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->kHandleRef.iRefCount) >> 11) == uiIndex)
                return true;
            arHandle.kHandle.iBits = 0;
        }
        arSmartPointer = 0;
        return false;
    }
};

// Reports whether a reference shares the player's worldspace or one of its parent worldspaces.
struct InPlayerWorldSpaceFunctor
{
    void MapMarker_lambda_4960f988_operator_call(BSPointerHandle<TESObjectREFR>& arHandle) const;

    bool& rbSameWorld;
};

void InPlayerWorldSpaceFunctor::MapMarker_lambda_4960f988_operator_call(BSPointerHandle<TESObjectREFR>& ahHandle) const
{
    NiPointer<TESObjectREFR> spcheckRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spcheckRef);
    TESWorldSpace* pPlayerWorld = pPlayer_2->GetWorldspace();
    if (!pPlayerWorld)
        pPlayerWorld = pPlayer_2->pCachedWorldSpace;
    while (spcheckRef.pObject && !rbSameWorld && pPlayerWorld)
    {
        TESWorldSpace* pRefWorld = spcheckRef.pObject->GetWorldspace();
        while (!rbSameWorld && pRefWorld)
        {
            rbSameWorld = pRefWorld == pPlayerWorld;
            pRefWorld = pRefWorld->GetParentWorldSimple();
        }
        pPlayerWorld = pPlayerWorld->GetParentWorldSimple();
    }
}
}   // namespace ns_MapMarker_lambda_4960f988_operator_call
