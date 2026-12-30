// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSPathingLocation.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include <new>
#include "TESObjectREFR.h"
#include "Setting.h"
#include <float.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include <xmmintrin.h>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTIteratorBase.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/CombatTarget.h"
#include "AIProcess.h"
#include "ActorState.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIterator.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "TESFileContainer.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatMember.h"
#include "types/CombatSearchDoor.h"
#include "types/BGSWorldLocation.h"
#include "types/DetectionListener.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/ScrapHeap.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BSAnimationGraphEvent.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/TESFaction.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/CombatBlackboard.h"
#include "types/TESObjectCELL.h"
#include "types/CombatGroupDetectionListener.h"

// @f4 0x141024020  game/ai/combat/CombatGroup.cpp:230
namespace ns_CombatActor_SaveGame {
// src: PC_PDB_2019 0x141024020 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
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

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0; SaveSimpleData<float> 0x1400086d0; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};


class CombatGroup;

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x10)
class CombatActor
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup*) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
};

// Saves the actor the handle names (none when the handle is stale), its weighted damage per second, its combat
// strength and its flags. The group parameter is unnamed in the PDB and unused. The metadata argument is unused by
// these writes and the game's code shows no value for it: written 0.
void CombatActor::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup*) const
{
    apSaveGameBuffer->SaveFormID(hActor, 0);
    apSaveGameBuffer->SaveData(&fWeightedDPS, sizeof(fWeightedDPS), 0);
    apSaveGameBuffer->SaveData(&fCombatStrength, sizeof(fCombatStrength), 0);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatActor_SaveGame

// @f4 0x141024c40  game/ai/combat/CombatGroup.cpp:491
namespace ns_CombatSearchLocation_SaveGame {
// src: PC_PDB_2019 0x141024c40 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases, layouts, the save helpers'
// layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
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

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0; SaveSimpleData<float> 0x1400086d0; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};


// src: PDB 1.10.155 (SaveGame; the size, 0x18, 8-byte aligned as its pointer member makes it)
class BGSWorldLocation
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint64_t unknown000[0x3];
};

// src: PDB 1.10.155 (SaveGame; the size, 0x4)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (members, the enumeration's name, SaveGame; the size, 0x30)
class CombatSearchLocation
{
public:
    enum TYPE
    {
    };

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BGSWorldLocation WorldLoc;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    TYPE eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int> Flags;
};

// Saves the actor the handle names (none when the handle is stale), then the searched place, when, its kind, its
// radius and its flags. The kind, an enumeration, goes through SaveDataEndian with its own size, as the game's code
// calls it. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatSearchLocation::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hActor, 0);
    WorldLoc.SaveGame(apSaveGameBuffer);
    fTimeStamp.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eType, sizeof(eType), sizeof(eType), 0);
    apSaveGameBuffer->SaveData(&fRadius, sizeof(fRadius), 0);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatSearchLocation_SaveGame

// @f4 0x141024fc0  game/ai/combat/CombatGroup.cpp:544
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatCluster_Update {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

float NiPoint3_GetZAngleFromVector(const NiPoint3* apPoint) throw();   // NiPoint3::GetZAngleFromVector

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern const float fCombatClusterBoundingBoxOffset_uValue_str;      // the half size of a cluster's box in the other axes

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        InitialReserve(kAllocator, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 (CombatMathUtilities::Box)
    class Box
    {
    public:
        char cData[0x60];
    };

    void CreateBoundingBox(const BSScrapArray<NiPoint3>& arPoints, float afHeading, const NiPoint3& arExtents, Box& arBox) throw();
}
class CombatClusterMember;

// The members' lambda of Update: sums the weighted positions and collects the points.
struct ClusterGatherFunctor
{
    NiPoint3& rClusterHeading;
    NiPoint3& rActorHeading;
    BSScrapArray<NiPoint3>& rPoints;
    float& rftotalWeight;
};

// The lambda's wrapper as the member loop takes it.
struct ClusterGatherVisitor
{
    ClusterGatherFunctor* pFunctor;
};

void BSTArray_ForEach_lambda_71bcb00b(void* apMembers, ClusterGatherVisitor* apVisitor) throw();

// src: PC_PDB_2019 (CombatCluster: the member count at 0x20, the box at 0x30, the angle at 0x90)
class CombatCluster
{
public:
    void Update();

    char cData00[0x10];
    char MemberArray[0x10];               // 0x10
    unsigned int uiMemberCount;        // 0x20 (the member array's size)
    char cData24[0x0c];
    CombatMathUtilities::Box Box;     // 0x30
    float fHeading;                      // 0x90
};

// Recomputes the cluster's center, facing and bounding box from its members.
// src: PC_PDB_2019 0x141024fc0
void CombatCluster::Update()
{
    NiPoint3 actorHeadingVector(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
    NiPoint3 clusterHeadingVector(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
    float ftotalWeight = 0.0f;
    BSScrapArray<NiPoint3> locationArray(uiMemberCount);
    {
        ClusterGatherFunctor kFunctor = { clusterHeadingVector, actorHeadingVector, locationArray, ftotalWeight };
        ClusterGatherVisitor kVisitor = { &kFunctor };
        BSTArray_ForEach_lambda_71bcb00b(MemberArray, &kVisitor);
    }
    const float fScale = 1.0f / ftotalWeight;
    clusterHeadingVector.x *= fScale;
    clusterHeadingVector.y *= fScale;
    clusterHeadingVector.z *= fScale;
    fHeading = NiPoint3_GetZAngleFromVector(&clusterHeadingVector);
    CombatMathUtilities::CreateBoundingBox(locationArray, fHeading, NiPoint3(fCombatClusterBoundingBoxOffset_uValue_str, fCombatClusterBoundingBoxOffset_uValue_str, fCombatClusterBoundingBoxOffset_uValue_str), Box);
}
}   // namespace ns_CombatCluster_Update
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141025150  game/ai/combat/CombatGroup.cpp:575
namespace ns_CombatCluster_Clone {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};


// The engine heap.
class MemoryManager
{
public:
    static MemoryManager& Instance();

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& arDest) const;
};


class CombatObject
{
public:
    virtual ~CombatObject();

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apBlock);

    unsigned int uiRefCount;
};

namespace CombatMathUtilities
{
    template <class SHAPE>
    class ShapeT
    {
    public:
        unsigned int uiShapeType;
    };

    class Box : public ShapeT<Box>
    {
    public:
        NiMatrix3 Orientation;
        NiPoint3 Center;
        NiPoint3 HalfExtents;
    };
}

class CombatCluster : public CombatObject
{
public:
    CombatCluster();

    CombatCluster* Clone() const;

    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MemberArray;
    CombatMathUtilities::Box Box;
    float fHeading;
};

// src: PC_PDB_2019 0x141025150
CombatCluster* CombatCluster::Clone() const
{
    CombatCluster* pClone = new CombatCluster;
    MemberArray.CopyTo(pClone->MemberArray);
    pClone->Box = Box;
    pClone->fHeading = fHeading;
    return pClone;
}
}   // namespace ns_CombatCluster_Clone

// @f4 0x141025460  game/ai/combat/CombatGroup.cpp:624
namespace ns_CombatCluster_SaveGame {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadBuffer {
public:
    uint8_t* GetData() { return data; }

private:
    uint8_t* data;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveVariableSizedValue(uint32_t value);
    void SaveFormID(const TESForm* form, uint32_t flags);

    void SaveData(float value)
    {
        const uint32_t endPosition = iBufferPosition + sizeof(value);
        if (endPosition > iBufferSize)
            ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(Buffer.GetData() + iBufferPosition) = value;
        iBufferPosition = endPosition;
    }

protected:
    void ExpandBuffer(uint32_t size);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

namespace CombatMathUtilities {
    class Shape {
        uint8_t shapeData[0x4];
    };

    class __declspec(align(16)) Box : public Shape {
        uint8_t boxData[0x5c];
    };

    void Save(BGSSaveGameBuffer* buffer, const Shape& shape);
}

class CombatObject;

template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

class CombatObject
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
    uint8_t objectData[8];
};

class CombatCluster : public CombatObject {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const override;

private:
    BSTArray<BSPointerHandle<Actor>> MemberArray;
    CombatMathUtilities::Box Box;
    float fHeading;
};

static_assert(sizeof(CombatCluster) == 0xa0, "CombatCluster layout");
static_assert(sizeof(BGSSaveGameBuffer) == 0x18, "BGSSaveGameBuffer layout");

// src: PC_PDB_2019 0x141025460
void CombatCluster::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObject::SaveGame(apSaveGameBuffer);

    const BSTArray<BSPointerHandle<Actor>>* members = &MemberArray;
    const uint32_t count = members ? MemberArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t index = 0; index < count; ++index) {
        __declspec(align(16)) NiPointer<Actor> member;
        BSPointerHandle<Actor> handle = (*members)[index];
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, member);
        apSaveGameBuffer->SaveFormID(member.get(), 0);
    }

    CombatMathUtilities::Save(apSaveGameBuffer, Box);
    apSaveGameBuffer->SaveData(fHeading);
}
}   // namespace ns_CombatCluster_SaveGame

// @f4 0x141025910  game/ai/combat/CombatGroup.cpp:658
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatGroup_dtor {
#define BSTARRAY_SPECIAL_MEMBERS


template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObj) {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->iRefCount)) == 0) {
            delete apObj;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        RefCount<T>::Release(pObject);
    }

    T* pObject;
};

template <uint32_t INDEX_BITS = 21, uint32_t AGE_BITS = 5>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};


template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& aOut);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& aHandle) {
        BSPointerHandle<T> handleCopy = aHandle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, spObject);
        pObject = spObject.get();
    }

    T* get() const { return pObject; }

private:
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
struct BSTArrayTrivial {
    static const bool value = false;
};

template <class T, bool Trivial = BSTArrayTrivial<T>::value>
struct BSTArrayDestructHelper {
    static void Destruct(T* apData, uint32_t aCount) {
        for (uint32_t i = 0; i < aCount; ++i) {
            apData[i].~T();
        }
    }
};

template <class T>
struct BSTArrayDestructHelper<T, true> {
    static void Destruct(T*, uint32_t) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T* pBuf = static_cast<T*>(data);
        if (pBuf) {
            BSTArrayDestructHelper<T>::Destruct(pBuf, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t aIndex) {
        return static_cast<T*>(data)[aIndex];
    }
};

template <class T>
class CombatFlagsT {
public:
    T uiFlags;
};


class CombatActor {
public:
    BSPointerHandle<Actor> hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int32_t> Flags;
};

class CombatTarget : public CombatActor {
public:
    int32_t DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor> hDetectingMember;
    uint16_t usAttackerCount;
};

class CombatObject : public NiRefObject {
};

class CombatCluster : public CombatObject {
public:
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MemberArray;
    float BoxData[24];
    float fHeading;
};

class CombatMember : public CombatActor {
public:
    NiPointer<CombatCluster> spCluster;
};

class CombatGroup;

class DetectionListener : public NiRefObject {
public:
    virtual void OnDetectionSlot2();
    virtual void OnDetectionSlot3();
    virtual void OnDetectionSlot4();
    virtual void Unregister();
};

class CombatGroupDetectionListener : public DetectionListener {
public:
    CombatGroup* pCombatGroup;
};

class CombatBlackboard {
public:
    ~CombatBlackboard();

    static void operator delete(void* apPtr) {
        MemoryManager::Instance().Deallocate(apPtr, false);
    }

    uint64_t aMapData[6];
    uint64_t aStackData[2];
    BSReadWriteLock Lock;
    uint32_t uiFlags;
};


class CombatSearchLocation {
public:
    BGSWorldLocation WorldLoc;
    BSPointerHandle<Actor> hActor;
    int32_t eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int32_t> Flags;
};


template <> struct BSTArrayTrivial<CombatTarget> { static const bool value = true; };
template <> struct BSTArrayTrivial<CombatSearchLocation> { static const bool value = true; };
template <> struct BSTArrayTrivial<CombatSearchDoor> { static const bool value = true; };

class CombatManager {
public:
    void NotifyCombatGroupRemovedMember(CombatGroup* apGroup, Actor* apMember);
};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void CombatManager_NotifyCombatGroupRemovedTarget(CombatManager* apMgr, CombatGroup* apGroup, Actor* apTarget);

class CombatGroup {
public:
    ~CombatGroup();

    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    uint32_t uiSearchCount;
    BSTSmartPointer<BSPathingLOSGridMap> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor> hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    uint32_t uiInitializedMemberCount;
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141025910
CombatGroup::~CombatGroup() {
    for (uint32_t i = 0, uiCount = TargetArray.size; i < uiCount; ++i) {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].hActor);
        if (Actor* pTarget = sptarget.get()) {
            CombatManager_NotifyCombatGroupRemovedTarget(BSTSingletonSDMBase_pinstanceS_CombatManager, this, pTarget);
        }
    }
    for (uint32_t i = 0, uiCount = MemberArray.size; i < uiCount; ++i) {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (Actor* pMember = spmember.get()) {
            BSTSingletonSDMBase_pinstanceS_CombatManager->NotifyCombatGroupRemovedMember(this, pMember);
        }
    }
    delete pCombatBlackboard;
    spDetectionListener->Unregister();
}
}   // namespace ns_CombatGroup_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141025e60  game/ai/combat/CombatGroup.cpp:779
namespace ns_CombatGroup_CopyTarget {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& memberHandle)
    {
        BSPointerHandle<T> handleCopy = memberHandle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    __declspec(align(16)) NiPointer<T> smartPointer;
    T* object;
};

class CombatTarget {
public:
    BSPointerHandle<Actor> hTarget;

    void Merge(const CombatTarget& arCombatTarget);
};

class CombatGroup {
public:
    bool CopyTarget(const CombatTarget& arCombatTarget);
    bool AddTarget(Actor* apActor);
    CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> aActorHandle);
};

// src: PC_PDB_2019 0x141025e60
bool CombatGroup::CopyTarget(const CombatTarget& arCombatTarget)
{
    bool bResult = false;
    CombatHandlePtr<Actor> sptarget(arCombatTarget.hTarget);

    if (Actor* pActor = sptarget.get()) {
        if (AddTarget(pActor)) {
            CombatTarget* pTarget = GetCombatTargetForActor(pActor->GetActorHandle());
            if (pTarget)
                pTarget->Merge(arCombatTarget);

            bResult = true;
        }
    }

    return bResult;
}
}   // namespace ns_CombatGroup_CopyTarget

// @f4 0x141025f90  game/ai/combat/CombatGroup.cpp:830
namespace ns_CombatGroup_IsTarget {
class Actor;
struct CombatGroup {
    uint8_t unk000[0x120];
    uint8_t lock[8];
    bool IsTarget(void* object);
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void* Actor_GetActorHandle(void* object, uint32_t* key);
void* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(void* owner, void* value);

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

bool CombatGroup::IsTarget(void* apActor)
{
    ReadGuard guard(lock);
    void* result = 0;
    if (apActor != 0) {
        uint32_t key;
        void* value = Actor_GetActorHandle(apActor, &key);
        result = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(this, value);
    } else {
        result = 0;
    }
    return result != 0;
}
}   // namespace ns_CombatGroup_IsTarget

// @f4 0x1410260c0  game/ai/combat/CombatGroup.cpp:917
namespace ns_CombatGroup_CanAddTarget {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
public:
    bool CanAttackActor(Actor* apTarget);
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& memberHandle)
    {
        BSPointerHandle<T> handleCopy = memberHandle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    __declspec(align(16)) NiPointer<T> smartPointer;
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatMember {
public:
    BSPointerHandle<Actor> hMember;

private:
    uint8_t memberData[0x14];
};


class CombatGroup {
public:
    bool CanAddTarget(Actor* apActor) const;

private:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
};

// src: PC_PDB_2019 0x1410260c0
bool CombatGroup::CanAddTarget(Actor* apActor) const
{
    const uint32_t count = MemberArray.size;
    for (uint32_t index = 0; index < count; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].hMember);
        Actor* member = spmember.get();
        if (member && !member->CanAttackActor(apActor))
            return false;
    }
    return true;
}
}   // namespace ns_CombatGroup_CanAddTarget

// @f4 0x1410261a0  game/ai/combat/CombatGroup.cpp:935
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatGroup_CheckSplitGroupForTarget {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class CombatGroup;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject) throw();
};

template <class T>
struct CombatHandlePtr {
    NiPointer<T> sp;
    T* pPtr;
    CombatHandlePtr(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle) : sp(0)
    {
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > h(ahHandle);
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, sp);
        pPtr = sp;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
};

class CombatMember {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    uint32_t uiUnknown04;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
};


class BSAutoReadAndWriteLock {
public:
    BSAutoReadAndWriteLock(BSReadWriteLock& arLock) throw();
    ~BSAutoReadAndWriteLock() throw();

    BSReadWriteLock* pLock;
};

extern "C" void BSReadWriteLock_StartWriteLock(BSReadWriteLock* apLock) throw();


template <class A, class B>
struct BSTTuple {
    BSTTuple(A aFirst, B aSecond) : First(aFirst), Second(aSecond) {}
    A First;
    B Second;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[N];
        Page* pNext;
    };

public:
    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() throw();

    void AllocatePage()
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = static_cast<Page*>(this->Allocate(sizeof(Page)));

        if (page) {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
            pCurr = page;
        } else {
            pCurr = 0;
        }
    }

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->items + N)) {
            AllocatePage();
            pCurrAddPos = reinterpret_cast<char*>(pCurr);
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        char* slot = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        ++Size;
        return slot;
    }

    template <class A, class B>
    unsigned int Add(A a, B b)
    {
        struct H { B s; } h = { b };
        new (Reserve()) T(a, h.s);
        return Size - 1;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<BSTTuple<Actor*, CombatMember*>, BSTObjectArenaScrapAlloc, 32> SplitMemberArena;

struct lambda_22b9f7265fb9ea6b6276507ee0e33a30 {
    Actor& arTarget;
};

extern "C" int CombatGroup_ForEachMemberT_lambda_22b9f726(CombatGroup* apGroup, const lambda_22b9f7265fb9ea6b6276507ee0e33a30& arFunctor, Actor* apExclude) throw();

class CombatGroup {
public:
    bool CheckSplitGroupForTarget(Actor& arTarget);
    CombatGroup* SplitGroup(const SplitMemberArena& arMembers) throw();

    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    uint64_t pad[29];
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410261a0
bool CombatGroup::CheckSplitGroupForTarget(Actor& arTarget)
{
    BSAutoReadAndWriteLock readAndWriteLock(Lock);
    uint32_t uiCount = MemberArray.size;
    Actor* pSplitActor = 0;
    int iSplitIndex = -1;
    for (uint32_t i = 0; i < uiCount; ++i) {
        if (pSplitActor)
            break;
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (spmember && !spmember->CanAttackActor(&arTarget))
            pSplitActor = spmember;
        else
            pSplitActor = 0;
        iSplitIndex = pSplitActor ? i : -1;
    }

    if (pSplitActor && uiCount > 1) {
        lambda_22b9f7265fb9ea6b6276507ee0e33a30 kCanAttack = { arTarget };
        if (CombatGroup_ForEachMemberT_lambda_22b9f726(this, kCanAttack, 0) == 0) {
            SplitMemberArena splitCombatMemberArena;
            splitCombatMemberArena.Add(pSplitActor, &MemberArray[iSplitIndex]);
            for (uint32_t i = iSplitIndex + 1; i < uiCount; ++i) {
                CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
                if (spmember && !spmember->CanAttackActor(&arTarget))
                    splitCombatMemberArena.Add(spmember.sp, &MemberArray[i]);
            }
            if (splitCombatMemberArena.Size < uiCount) {
                BSReadWriteLock_StartWriteLock(readAndWriteLock.pLock);
                SplitGroup(splitCombatMemberArena);
                return true;
            }
            return false;
        }
    }
    return iSplitIndex == -1;
}
}   // namespace ns_CombatGroup_CheckSplitGroupForTarget
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141026550  game/ai/combat/CombatGroup.cpp:1000
namespace ns_CombatGroup_AddMember {
extern "C" unsigned BSUntypedPointerHandle_21_5_hNull;           // hNull.iBits // src: PDB 1.10.155
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatManager;    // CombatManager instance // src: PDB 1.10.155


extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // LockForRead
extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);  // LockForWrite
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // UnlockRead
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);  // UnlockWrite

// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>  // src: PDB 1.10.155
struct BSAutoReadLock
{
    BSReadWriteLock* pLock;
    BSAutoReadLock(BSReadWriteLock& lock) : pLock(&lock)
    {
        BSReadWriteLock_LockForRead(pLock);
    }
    ~BSAutoReadLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
};

// BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>  // src: PDB 1.10.155
struct BSAutoWriteLock
{
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock& lock) : pLock(&lock)
    {
        BSReadWriteLock_LockForWrite(pLock);
    }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }
};


// BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >  // src: PDB 1.10.155
struct BSPointerHandle
{
    uint32_t bits;
};

// CombatCluster  // src: PDB 1.10.155
struct CombatCluster
{
    virtual void UnusedVirtual() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;  // +8
};

struct CombatMemberFlags
{
    uint32_t Flags;
};

// CombatMember  // src: PDB 1.10.155
struct CombatMember
{
    BSPointerHandle hActor;    // +0
    float fWeightedDPS;        // +4
    float fCombatStrength;     // +8
    CombatMemberFlags Flags;   // +0xc
    CombatCluster* spCluster;  // +0x10
};

// BSTArray<CombatMember,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct CombatMemberArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// CombatGroup  // src: PDB 1.10.155
struct CombatGroup
{
    unsigned int uiGroupID;                    // 0
    unsigned int uiGroupNum;                   // 4
    char pad08[0x18];                          // 8
    CombatMemberArray MemberArray;             // 0x20
    char pad20[0x20];                          // 0x38
    AITimer CombatStrengthTimer;               // 0x58
    char pad60[0xc0];                          // 0x60
    BSReadWriteLock Lock;                      // 0x120

    bool AddMember(Actor* apActor);
};


extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(BSPointerHandle* out, Actor* actor);  // CreateHandle
extern "C" bool CombatGroup_IsTarget(CombatGroup* group, Actor* actor);    // IsTarget
extern "C" bool CombatGroup_CanAddMember(CombatGroup* group, Actor* actor);    // CanAddMember
extern "C" void CombatGroup_AddDetectionListenerForMember(CombatGroup* group, Actor* actor);    // AddDetectionListenerForMember
extern "C" CombatMember* CombatGroup_GetCombatMemberForActor_2(CombatGroup* group, Actor* actor);  // GetCombatMemberForActor
extern "C" void BSTArray_CombatMember_BSTArrayHeapAllocator_Add(CombatMemberArray* array, CombatMember& value);  // BSTArray::Add
extern "C" void CombatManager_NotifyCombatGroupAddedMember(unsigned __int64 manager, CombatGroup* group, Actor* actor);  // NotifyCombatGroupAddedMember

bool CombatGroup::AddMember(Actor* apActor)  // src: PC_PDB_2019 0x141026550
{
    if (apActor == nullptr)
        return false;

    bool bMemberExists;
    {
        BSAutoReadLock readLock(this->Lock);
        bMemberExists = CombatGroup_GetCombatMemberForActor_2(this, apActor) != nullptr;
    }
    if (bMemberExists)
        return true;

    if (!CombatGroup_CanAddMember(this, apActor))
        return false;
    if (CombatGroup_IsTarget(this, apActor))
        return false;

    BSAutoWriteLock writeLock(this->Lock);

    bool bNoHandle = (apActor->m_uiRefCount & 0x3FF) == 0;

    CombatMember amValue;
    amValue.Flags.Flags = 0;
    amValue.fWeightedDPS = -1.0f;
    amValue.fCombatStrength = -1.0f;

    BSPointerHandle actorHandle;
    uint32_t handleBits;
    if (bNoHandle)
    {
        handleBits = BSUntypedPointerHandle_21_5_hNull;
        actorHandle.bits = handleBits;
    }
    else
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&actorHandle, apActor);
        handleBits = actorHandle.bits;
    }
    amValue.hActor.bits = handleBits;
    amValue.spCluster = nullptr;

    BSTArray_CombatMember_BSTArrayHeapAllocator_Add(&this->MemberArray, amValue);

    if (amValue.spCluster != nullptr &&
        _InterlockedDecrement(&amValue.spCluster->m_uiRefCount) == 0)
    {
        amValue.spCluster->DeleteThis();
    }

    CombatManager_NotifyCombatGroupAddedMember(BSTSingletonSDMBase_pinstanceS_CombatManager, this, apActor);
    CombatGroup_AddDetectionListenerForMember(this, apActor);
    this->CombatStrengthTimer.fTargetTime = -1.0f;
    return true;
}
}   // namespace ns_CombatGroup_AddMember

// @f4 0x1410267e0  game/ai/combat/CombatGroup.cpp:1109
namespace ns_CombatGroup_IsMember {
class Actor;
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void* CombatGroup_GetCombatMemberForActor_2(void* self, void* key);

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct CombatGroup {
    uint8_t unk00[0x120];
    uint8_t lock[8];
    bool IsMember(Actor* key);
};

bool CombatGroup::IsMember(Actor* apActor)
{
    ReadGuard guard(lock);
    return CombatGroup_GetCombatMemberForActor_2(this, apActor) != 0;
}
}   // namespace ns_CombatGroup_IsMember

// @f4 0x1410268e0  game/ai/combat/CombatGroup.cpp:1127
namespace ns_CombatGroup_CanAddMember {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
public:
    bool CanAttackActor(Actor* target);
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    NiPointer<T> smartPointer;
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatTarget {
public:
    BSPointerHandle<Actor> handle;
    uint8_t targetData[0xcc];
};


template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class CombatGroup {
public:
    bool CanAddMember(Actor* apActor) const;

private:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    uint8_t groupData[0x100];
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410268e0
bool CombatGroup::CanAddMember(Actor* apActor) const
{
    BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> readLock(Lock);
    const uint32_t targetCount = TargetArray.size;
    for (uint32_t index = 0; index < targetCount; ++index) {
        CombatHandlePtr<Actor> sptarget(TargetArray[index].handle);
        if (sptarget.get() && !apActor->CanAttackActor(sptarget.get()))
            return false;
    }
    return true;
}
}   // namespace ns_CombatGroup_CanAddMember

// @f4 0x141028db0  game/ai/combat/CombatGroup.cpp:2298
namespace ns_CombatGroup_IsTargetLocationSuspected {
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float fCombatDetectionSuspectedAttackTimeLimit_uValue_str;
extern "C" float fCombatDetectionSuspectedDistanceLimit_uValue_str;


class BGSWorldLocation
{
public:
    BGSWorldLocation()
    {
        pCell = 0;
        kPos.x = NiPoint3_ZERO.x;
        kPos.y = NiPoint3_ZERO.y;
        kPos.z = NiPoint3_ZERO.z;
    }

    NiPoint3 kPos;
    uint32_t uiPad0C;
    TESForm* pCell;
};

template <uint32_t T_BITS, uint32_t T_AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class THandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther)
    {
        this->uiHandle = arOther.uiHandle;
    }
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class CombatTarget
{
public:
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
    uint32_t uiFlags;

    bool IsLocationSuspected() const
    {
        return ((uiFlags >> 21) & 1) != 0;
    }
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const BGSWorldLocation& arLocation);
};

class CombatGroup
{
public:
    bool IsTargetLocationSuspected(Actor& arTarget) const;
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget) const;
    bool GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;

    const CombatTarget* GetTarget(Actor* apTarget) const
    {
        if (apTarget)
            return GetCombatTargetForActor(apTarget->GetActorHandle());
        return 0;
    }

    uint8_t m_kData[0x120];
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141028db0
bool CombatGroup::IsTargetLocationSuspected(Actor& arTarget) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(Lock);
    bool bSuspected = false;
    BGSWorldLocation lastSuspectedLocation;
    const CombatTarget* pTarget = GetTarget(&arTarget);
    const bool bHasSuspected = pTarget ? pTarget->IsLocationSuspected() : false;
    if (bHasSuspected)
    {
        if (GetTargetLastSuspectedLocation(&arTarget, lastSuspectedLocation, fCombatDetectionSuspectedAttackTimeLimit_uValue_str))
        {
            const float fMaxDist = fCombatDetectionSuspectedDistanceLimit_uValue_str;
            bSuspected = CombatUtilities::CalculateDistanceSquared(&arTarget, lastSuspectedLocation) < (fMaxDist * fMaxDist);
        }
    }
    return bSuspected;
}
}   // namespace ns_CombatGroup_IsTargetLocationSuspected

// @f4 0x141028eb0  game/ai/combat/CombatGroup.cpp:2316
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatGroup_BuildTargetLastSeenLocationArray {
#define BSTARRAY_SPECIAL_MEMBERS


class Actor;


// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data)
            this->size = 0;
    }
    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiAllocSize, sizeof(T));
    }
    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& rhs) { uiHandle = rhs.uiHandle; return *this; }

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;   // the value of an invalid handle

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // An object whose reference count (low 10 bits) is zero gets the invalid handle; otherwise one is made.
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && !(apObject->uiRefCount & 0x3ff)) {
            BSPointerHandle<T> hNone;
            hNone.uiHandle = BSUntypedPointerHandle_21_5_hNull;
            return hNone;
        }
        return CreateHandle(apObject);
    }
};

extern float AITimer_fTimer;          // the current AI time

// Only the size (0x20) matters here: Actor reaches its handle count through the second base.
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles; // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;      // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;   // 0x1A
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    long uiRefCount;   // 0x08; the low 10 bits are the reference count
};

class BSHandleRefObject : public NiRefObject
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

// One target of a combat group (size 0xD0); only the fields this function reads are named.
struct CombatTarget
{
    BSPointerHandle<Actor> hTarget;   // 0x00 (name is a guess)
    unsigned int uiUnknown04;         // meaning unknown
    uint64_t uiUnknown08;             // meaning unknown
    uint64_t uiUnknown10;             // meaning unknown
    uint64_t uiUnknown18;             // meaning unknown
    uint64_t uiUnknown20;             // meaning unknown
    uint64_t uiUnknown28;             // meaning unknown
    uint64_t uiUnknown30;             // meaning unknown
    uint64_t uiUnknown38;             // meaning unknown
    uint64_t uiUnknown40;             // meaning unknown
    NiPoint3 LastSeenLocation;        // 0x48 (name is a guess)
    unsigned int uiUnknown54;         // meaning unknown
    uint64_t uiUnknown58;             // meaning unknown
    uint64_t uiUnknown60;             // meaning unknown
    uint64_t uiUnknown68;             // meaning unknown
    uint64_t uiUnknown70;             // meaning unknown
    uint64_t uiUnknown78;             // meaning unknown
    uint64_t uiUnknown80;             // meaning unknown
    uint64_t uiUnknown88;             // meaning unknown
    uint64_t uiUnknown90;             // meaning unknown
    uint64_t uiUnknown98;             // meaning unknown
    uint64_t uiUnknownA0;             // meaning unknown
    float fLastSeenTimeStamp;         // 0xA8 (name is a guess)
    unsigned int uiUnknownAC;         // meaning unknown
    uint64_t uiUnknownB0;             // meaning unknown
    uint64_t uiUnknownB8;             // meaning unknown
    uint64_t uiUnknownC0;             // meaning unknown
    uint64_t uiUnknownC8;             // meaning unknown
};

// src: PC_PDB_2019 (class layout; only the fields up to TargetArray)
class CombatGroup
{
public:
    void BuildTargetLastSeenLocationArray(BSTArray<NiPoint3, BSTArrayHeapAllocator>& arLastSeenLocationArray,
                                          float afMaxTime, Actor* apIgnoreActor) const;

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
};

// src: PC_PDB_2019 0x141028eb0
void CombatGroup::BuildTargetLastSeenLocationArray(BSTArray<NiPoint3, BSTArrayHeapAllocator>& arLastSeenLocationArray,
                                                   float afMaxTime, Actor* apIgnoreActor) const
{
    arLastSeenLocationArray.Clear();
    arLastSeenLocationArray.SetAllocSize(TargetArray.size);

    BSPointerHandle<Actor> hignoreActor;
    hignoreActor = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apIgnoreActor);
    for (unsigned int i = 0; i < TargetArray.size; ++i) {
        const CombatTarget& kTarget = TargetArray[i];
        if (AITimer_fTimer - kTarget.fLastSeenTimeStamp >= afMaxTime || kTarget.hTarget.uiHandle == hignoreActor.uiHandle)
            continue;
        arLastSeenLocationArray.Add(kTarget.LastSeenLocation);
    }
}
}   // namespace ns_CombatGroup_BuildTargetLastSeenLocationArray
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14102b110  game/ai/combat/CombatGroup.cpp:2952
namespace ns_CombatGroup_ComputeMemberHealthPercentage {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};


class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
    virtual float GetBaseActorValue(const ActorValueInfo& value) const;
};

struct ReferenceInterfaces {
    virtual ~ReferenceInterfaces();
    // Accounts for the intervening base subobjects before ActorValueOwner.
    uint8_t interfaceData[0x20];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public ReferenceInterfaces, public ActorValueOwner {};

class Actor : public TESObjectREFR {};


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    uint8_t precedingValues[0xd8];
    ActorValueInfo* health;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& memberHandle)
    {
        BSPointerHandle<T> handleCopy = memberHandle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    __declspec(align(16)) NiPointer<T> smartPointer;
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatMember {
public:
    BSPointerHandle<Actor> handle;
    uint8_t memberData[0x14];
};

class CombatGroup {
public:
    float ComputeMemberHealthPercentage() const;

private:
    uint8_t precedingMembers[0x20];
    BSTArray<CombatMember> MemberArray;
};

// src: PC_PDB_2019 0x14102b110
float CombatGroup::ComputeMemberHealthPercentage() const
{
    float total = 0.0f;
    uint32_t count = 0;
    for (uint32_t index = 0; index < MemberArray.size; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].handle);
        if (Actor* member = spmember.get()) {
            const ActorValueOwner& values = *member;
            const ActorValueInfo& baseHealthValue = *ActorValue::QInstance().health;
            const ActorValueInfo& currentHealthValue = *ActorValue::QInstance().health;
            const float currentHealth = values.GetActorValue(currentHealthValue);
            const float baseHealth = values.GetBaseActorValue(baseHealthValue);
            total += currentHealth / baseHealth;
            ++count;
        }
    }
    return total / static_cast<float>(count);
}
}   // namespace ns_CombatGroup_ComputeMemberHealthPercentage

// @f4 0x14102b400  game/ai/combat/CombatGroup.cpp:2900
namespace ns_CombatGroup_IsInCombatWithGuard {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};


class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0x2A0];
    unsigned int m_uFlags;

    bool IsGuard() const { return (m_uFlags & 0x40000000u) != 0; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(BSPointerHandle<T> ahObject)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, pair.spObject);
        pair.pObject = pair.spObject.m_pObject;
        return pair;
    }

    CombatHandlePtr(const BSPointerHandle<T>& arHandle)
        : m_pair(Resolve(arHandle))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    operator T*() const { return m_pair.spObject.m_pObject; }
    T* operator->() const { return m_pair.pObject; }
};

struct CombatTarget
{
    BSPointerHandle<Actor> hTarget;
    unsigned char pad04[0xCC];
};

class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget> TargetArray;

    Actor* IsInCombatWithGuard() const;
};

// src: PC_PDB_2019 0x14102b400
Actor* CombatGroup::IsInCombatWithGuard() const
{
    const unsigned int uiCount = TargetArray.size;
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].hTarget);
        if (sptarget && sptarget->IsGuard())
            return sptarget;
    }
    return 0;
}
}   // namespace ns_CombatGroup_IsInCombatWithGuard

// @f4 0x14102d020  game/ai/combat/CombatGroup.cpp:3361
namespace ns_CombatGroup_BuildSearchTeleportDoorArray {
class CombatCluster;
struct BSTSmartPointerIntrusiveRefCount;


template <class T, class RefCountPolicy> class BSTSmartPointer
{
public:
	T* pObject;
};


template <class T> class BSPointerHandle
{
public:
	uint32_t uiHandle;
};

class BGSWorldLocation
{
public:
	NiPoint3 Location;  // +0x00
	TESForm* pSpace;    // +0x10
};


template <class T, class Alloc, unsigned int PAGE_SIZE> class BSTObjectArena : public Alloc
{
public:
	struct Page
	{
		T Elements[PAGE_SIZE];
		Page* pNext;
	};

	struct Iterator
	{
		Iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}

		T* pCurrent;
		Page* pPage;

		T& operator*() const { return *pCurrent; }
		bool operator!=(const Iterator& arRHS) const { return pCurrent != arRHS.pCurrent; }
		Iterator& operator++()
		{
			++pCurrent;
			if (pCurrent >= (T*)&pPage->pNext)
			{
				pPage = pPage->pNext;
				if (pPage)
					pCurrent = pPage->Elements;
			}
			return *this;
		}
	};

	BSTObjectArena() :
		pHead(0),
		ppTail(&pHead),
		pTail(0),
		pFreePage(0),
		pEnd(0),
		pBegin(0),
		uiSize(0)
	{
	}
	~BSTObjectArena();

	T* GetEnd() const
	{
		T* pResult = pEnd;
		if (pTail && pResult >= (T*)&pTail->pNext && pTail->pNext)
			pResult = pTail->pNext->Elements;
		return pResult;
	}

	Iterator begin() const
	{
		return pBegin == pEnd ? end() : Iterator(pHead ? pBegin : 0, pHead);
	}

	Iterator end() const
	{
		return Iterator(GetEnd(), 0);
	}

	Page* pHead;       // +0x08
	Page** ppTail;     // +0x10
	Page* pTail;       // +0x18
	Page* pFreePage;   // +0x20
	T* pEnd;           // +0x28
	T* pBegin;         // +0x30
	unsigned int uiSize;  // +0x38
};

class Pathing
{
public:
	unsigned int FindTeleportDoorsForLocation(TESForm* apSpace, const NiPoint3& arLocation, float afRadius,
		BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& arRetDoors);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;  // Pathing::pinstanceS

class CombatGroup
{
public:
	void BuildSearchTeleportDoorArray();
	void AddSearchDoor(TESObjectREFR* apDoor);

	uint32_t uiGroupID;                                                 // +0x00
	uint32_t uiGroupNum;                                                // +0x04
	BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;         // +0x08
	BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;         // +0x20
	NiPointer<CombatGroupDetectionListener> spDetectionListener;        // +0x38
	BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;  // +0x40
	AITimer CombatStrengthTimer;                                        // +0x58
	AITimer UpdateTimer;                                                // +0x60
	AITimer CombatMusicUpdateTimer;                                     // +0x68
	AITimer StealthPointUpdateTimer;                                    // +0x70
	CombatBlackboard* pCombatBlackboard;                                // +0x78
	float fMemberTotalHealth;                                           // +0x80
	float fMemberWeightedDPS;                                           // +0x84
	float fMemberCombatStrength;                                        // +0x88
	float fTargetTotalHealth;                                           // +0x8c
	float fTargetWeightedDPS;                                           // +0x90
	float fTargetCombatStrength;                                        // +0x94
	uint32_t uiSearchCount;                                             // +0x98
	BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spPathingLOSGridMap;  // +0xa0
	AITimer SearchUpdateTimer;                                          // +0xa8
	AITimer SearchAreaUpdateTimer;                                      // +0xb0
	AITimeStamp fSearchStartedTimeStamp;                                // +0xb8
	BSPointerHandle<Actor> hSearchingMember;                            // +0xbc
	BGSWorldLocation SearchCenter;  // +0xc0
	float fSearchRadius;            // +0xd8
};

// src: PC_PDB_2019 0x14102d020
void CombatGroup::BuildSearchTeleportDoorArray()
{
	BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> doorArray;
	BSTSingletonSDMBase_pinstanceS_Pathing->FindTeleportDoorsForLocation(SearchCenter.pSpace, SearchCenter.Location, fSearchRadius, doorArray);
	for (BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>::Iterator it = doorArray.begin(), itEnd = doorArray.end(); it != itEnd; ++it)
		AddSearchDoor(*it);
}
}   // namespace ns_CombatGroup_BuildSearchTeleportDoorArray

// @f4 0x14102d720  game/ai/combat/CombatGroup.cpp:3487
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatGroup_AddSearchLocation {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;


// The engine's actor handle, with its user copy constructor.  src: reasoned
template <>
class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5> {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class Actor {
public:
    ActorHandle GetActorHandle();
};

// src: reasoned (layout from the stores of this function)
class CombatSearchLocation {
public:
    enum TYPE {
    };

    BGSWorldLocation Location;    // 0x00
    ActorHandle hActor;           // 0x18
    TYPE eType;                   // 0x1c
    AITimeStamp Time;             // 0x20
    float fRadius;                // 0x24
    unsigned int uiState;         // 0x28
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    unsigned int Add(const T& aItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockWrite


// src: PC_PDB_2019 (layout, from offset 0xd8)
class CombatGroup {
public:
    void AddSearchLocation(Actor* apActor, const BGSWorldLocation& arLocation, CombatSearchLocation::TYPE aeType, float afRadius, float afTime);

    char cGroupData[0xd8];                                                   // 0x00, fields not used here
    float fSearchRadius;                                                     // 0xd8
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;   // 0xe0
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;   // 0xf8
    unsigned int uiInitializedMemberCount;                                   // 0x110
    unsigned int uiFleeingMemberCount;                                       // 0x114
    unsigned int uiNonFleeingMemberCount;                                    // 0x118
    char cCombatMusicState;                                                  // 0x11c
    BSReadWriteLock Lock;                                                    // 0x120
};

extern Setting* pCombatSearchLocationScoreArray[];   // pCombatSearchLocationScoreArray
extern float AITimer_fTimer;        // current AI time
extern const float real_7f7fffff;  // FLT_MAX
extern const float fCombatSearchLocationRadiusStandard_uValue_str;  // 64.0, default search radius
extern const float fCombatSearchLocationDuplicateDistance_uValue_str;  // 128.0, distance at which two search locations count as one

// src: PC_PDB_2019 0x14102d720
void CombatGroup::AddSearchLocation(Actor* apActor, const BGSWorldLocation& arLocation, CombatSearchLocation::TYPE aeType, float afRadius, float afTime)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);
    ActorHandle hactor = apActor->GetActorHandle();
    if (!(afRadius > 0.0f))
        afRadius = fCombatSearchLocationRadiusStandard_uValue_str;
    BSScrapArray<unsigned int> removeLocationArray;
    for (unsigned int i = 0; i < SearchLocations.size; ++i) {
        CombatSearchLocation& rLocation = SearchLocations[i];
        if (!(rLocation.Time.fTimeStamp > -FLT_MAX) || rLocation.Time.fTimeStamp >= real_7f7fffff)
            continue;
        if (rLocation.eType == aeType && rLocation.hActor.iBits == hactor.iBits) {
            removeLocationArray.Add(i);
        } else {
            const float fMaxDistance = fCombatSearchLocationDuplicateDistance_uValue_str;
            if (rLocation.Location.GetModifiedDistanceSquared(arLocation, NiPoint3(1.0f, 1.0f, 0.25f)) >= fMaxDistance * fMaxDistance)
                continue;
            float fScore;
            if (!(rLocation.Time.fTimeStamp > -FLT_MAX) || rLocation.Time.fTimeStamp >= real_7f7fffff)
                fScore = -1.0f;
            else
                fScore = pCombatSearchLocationScoreArray[rLocation.eType]->uValue.f - (AITimer_fTimer - rLocation.Time.fTimeStamp);
            if (fScore >= pCombatSearchLocationScoreArray[aeType]->uValue.f)
                return;
            removeLocationArray.Add(i);
        }
    }
    AITimeStamp kTime;
    if (afTime > -FLT_MAX)
        kTime.fTimeStamp = afTime;
    else
        kTime.fTimeStamp = AITimer_fTimer;
    CombatSearchLocation kLocation;
    kLocation.hActor = apActor->GetActorHandle();
    kLocation.Location = arLocation;
    kLocation.Time = kTime;
    kLocation.fRadius = afRadius;
    kLocation.eType = aeType;
    kLocation.uiState = 0;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>& rLocations = SearchLocations;
    unsigned int uiIndex = rLocations.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&rLocations), rLocations.capacity, sizeof(CombatSearchLocation));
    new (&rLocations[uiIndex]) CombatSearchLocation(kLocation);
    for (unsigned int i = 0; i < removeLocationArray.size; ++i) {
        AITimeStamp kInvalid;
        kInvalid.fTimeStamp = -FLT_MAX;
        SearchLocations[removeLocationArray[i]].Time = kInvalid;
    }
}
}   // namespace ns_CombatGroup_AddSearchLocation
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14102dfe0  game/ai/combat/CombatGroup.cpp:3677
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_CombatGroup_UpdateClusters {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// The handle is copied by value before both resolution and insertion.
class ActorHandle
    : public BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> {
public:
  ActorHandle() {}
  ActorHandle(const ActorHandle &other) { iBits = other.iBits; }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Resolution can invalidate the local handle and writes the owning pointer.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

template <class T> class CombatHandlePtr {
public:
  NiPointer<T> reference;
  T *actor;
  CombatHandlePtr(ActorHandle aHandle) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(aHandle, reference);
    actor = reference;
  }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() {}
  explicit BSScrapArray(unsigned auiReserve) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, auiReserve, sizeof(T));
  }
  template <class A, class B, class C>
  __forceinline void construct(unsigned i, A a, B b, C c) {
    new (static_cast<T *>(data) + i) T(a, b, c);
  }
  template <class A, class B, class C> void emplace(A a, B b, C c) {
    unsigned i =
        AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                         capacity, sizeof(T));

    if (i != ~0u)
      construct(i, a, b, c);
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};

template <class T>
class CombatArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  void ConstructItems(unsigned i, unsigned count, T item) {
    T *p = static_cast<T *>(data) + i;
    for (unsigned j = 0; j < count; ++j, ++p)
      new (p) T(item);
  }
  void Add(T item) {
    unsigned i =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(T));

    if (i != ~0u)
      ConstructItems(i, 1, item);
  }
  bool empty() const { return size == 0; }
  struct iterator {
    T *ptr;
    explicit iterator(T *p) : ptr(p) {}
    T &operator*() const { return *ptr; }
    iterator &operator++() {
      ++ptr;
      return *this;
    }
    bool operator!=(const iterator &other) const { return ptr != other.ptr; }
  };
  iterator begin() const {
    return iterator(empty() ? 0 : static_cast<T *>(data));
  }
  iterator end() const {
    return iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
};

class CombatCluster : public NiRefObject {
public:
  CombatArray<ActorHandle> MemberArray;
  char clusterData[0x90 - 0x28];
  float distance;
  char timing[12];
  CombatCluster();
  static void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  template <class Member> void AddMember(Member *member, bool active) {
    if (active)
      MemberArray.Add(member->hActor);
  }
  void Update();
};

class CombatMember {
public:
  ActorHandle hActor;
  float fWeightedDPS, fCombatStrength;
  unsigned uiFlags;
  NiPointer<CombatCluster> spCluster;
  const CombatCluster *QActiveCluster() const;
  static void SetFlag(unsigned &flags, unsigned mask, const bool &enabled) {
    if (enabled)
      flags |= mask;
    else
      flags &= ~mask;
  }
  void SetActive(const bool &flag) { SetFlag(uiFlags, 0x10000, flag); }
  void SetCluster(CombatCluster *p, bool active) {
    spCluster = p;
    SetActive(spCluster && active);
  }
};

// Appending a position copies all four lanes before extracting the three
// coordinates.
struct ClusterPosition {
  __m128 position;
  ClusterPosition(const NiPoint3A &p) { position = _mm_load_ps(&p.x); }
  ClusterPosition(const ClusterPosition &p) { position = p.position; }
};

struct ClusterMember {
  CombatMember *member;
  const CombatCluster *cluster;
  NiPoint3 position;
  ClusterMember(CombatMember *m, const CombatCluster *c,
                const ClusterPosition &p)
      : member(m), cluster(c) {
    position.x = p.position.m128_f32[0];
    position.y = p.position.m128_f32[1];
    position.z = p.position.m128_f32[2];
  }
};

struct ClusterDistance {
  ClusterDistance() {}
};
extern unsigned CombatMathUtilities_FindClusters(BSScrapArray<ClusterMember> &,
                              const ClusterDistance &, float,
                              BSScrapArray<unsigned> &, float);
extern float fCombatClusterDistanceMin_uValue_str, fCombatClusterDistanceMax_uValue_str;
// The resize call takes the cluster array as its receiver and the new size.
extern bool BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_SetSize(CombatArray<NiPointer<CombatCluster>> *, unsigned);
// The cell check takes only the reference as its receiver.
extern bool TESObjectREFR_IsCellAttached(const TESObjectREFR *);
class CombatGroup {
public:
  unsigned uiGroupID, uiGroupNum;
  CombatArray<CombatTarget> TargetArray;
  CombatArray<CombatMember> MemberArray;
  NiPointer<class CombatGroupDetectionListener> spDetectionListener;
  CombatArray<NiPointer<CombatCluster>> ClusterArray;
  void UpdateClusters();
};

// src: PC_PDB_2019 0x14102dfe0
void CombatGroup::UpdateClusters() {
  BSScrapArray<ClusterMember> clusterMemberArray(MemberArray.size);
  for (CombatMember &member : MemberArray) {
    CombatHandlePtr<Actor> spmember(member.hActor);
    Actor *actor = spmember.actor;
    if (actor && TESObjectREFR_IsCellAttached(actor))
      clusterMemberArray.emplace(&member, member.QActiveCluster(),
                                 ClusterPosition(actor->data.Location));
    member.SetCluster(0, true);
  }
  BSScrapArray<unsigned> clusterIndexArray;
  unsigned count = CombatMathUtilities_FindClusters(
      clusterMemberArray, ClusterDistance(), fCombatClusterDistanceMin_uValue_str * fCombatClusterDistanceMin_uValue_str,
      clusterIndexArray, fCombatClusterDistanceMax_uValue_str * fCombatClusterDistanceMax_uValue_str);
  for (auto &p : ClusterArray) {
    CombatCluster *cluster = p;
    if (cluster->MemberArray.data)
      cluster->MemberArray.size = 0;
    cluster->distance = 3.402823466e38F;
  }
  unsigned previous = ClusterArray.size;
  BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_SetSize(&ClusterArray, count);
  for (unsigned i = previous; i < count; ++i)
    ClusterArray[i] = new CombatCluster;
  for (unsigned i = 0; i < clusterMemberArray.size; ++i) {
    // Indices in the second range identify inactive members of the same clusters.
    unsigned index = clusterIndexArray[i];
    CombatCluster *cluster =
        index < ~0u ? ClusterArray[index < count ? index : index - count]
                    : NiPointer<CombatCluster>();
    const unsigned memberIndex = i;
    clusterMemberArray[memberIndex].member->SetCluster(cluster, index < count);
    if (cluster)
      cluster->AddMember(clusterMemberArray[memberIndex].member, index < count);
  }
  for (auto &p : ClusterArray)
    p->Update();
}
}   // namespace ns_CombatGroup_UpdateClusters
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x14102fc80  game/ai/combat/CombatGroup.cpp:4144
namespace ns_CombatGroup_FinishLoadGame {
class TESPackage;
class CombatController;
class CombatController;
class Actor;
int Actor_GetProcessLevel(const Actor*);

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_COMBAT = 3  // name guessed
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name guessed: frees the object when the count reaches zero

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
class TESFileArray;


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;  // +B8
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
};


class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class MovementControllerNPC;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    int GetProcessLevel() const;
    bool AddDetectionListener(Actor* apTarget, DetectionListener* apListener, DETECTION_PRIORITY aePriority);

    unsigned int m_uFlags;                        // +2D0 NiTFlags<unsigned int, Actor>
    float fUpdateTargetTimer;                     // +2D4
    NiPoint3 EditorLocCoord;                      // +2D8
    NiPoint3 EditorLocRot;                        // +2E4
    TESForm* pEditorLocForm;                      // +2F0
    BGSLocation* pEditorLocation;                 // +2F8
    AIProcess* pCurrentProcess;                   // +300
    ActorMover* pActorMover;                      // +308
    BGSKeyword* pSpeakingAnimArchType;            // +310
    MovementControllerNPC* spMovementController;  // +318 BSTSmartPointer
    TESPackage* pInitialPackage;                  // +320
    CombatController* pCombatController;          // +328
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aspObject)
    {
        T* pObject = aspObject.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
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
    enum  // names guessed
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int uiHandle;  // name guessed
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // the invalid handle

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // No handle for an object that is not handle-counted (same body as the game's copy at 0x1400234e0).
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && !(apObject->uiRefCount & 0x3ff))
            return BSUntypedPointerHandle_21_5_hNull;
        return CreateHandle(apObject);
    }

    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (aspObject->uiRefCount >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// Holds a reference to the object a handle names while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& ahHandle)
    {
        BSPointerHandle<T> h(ahHandle);
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};


class CombatCluster : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement((long*)&uiRefCount);
        if (!uiCount)
            DeleteSelf();
        return uiCount;
    }
};

class CombatGroup;

class CombatController
{
public:
    uint64_t uiUnknown00;        // meaning unknown
    uint64_t uiUnknown08;        // meaning unknown
    uint64_t uiUnknown10;        // meaning unknown
    uint64_t uiUnknown18;        // meaning unknown
    uint64_t uiUnknown20;        // meaning unknown
    uint64_t uiUnknown28;        // meaning unknown
    uint64_t uiUnknown30;        // meaning unknown
    uint64_t uiUnknown38;        // meaning unknown
    CombatGroup* pCombatGroup;   // +40
};

class CombatManager
{
public:
    void TargetLocalActor(Actor* apActor, CombatGroup* apGroup);
};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;      // the combat manager
extern Actor* pPlayer_2;              // the player

struct CombatFlags
{
    uint32_t uiFlags;  // name guessed
};

struct CombatActor
{
    BSPointerHandle<Actor> hActor;  // +00
    float fWeightedDPS;             // +04
    float fCombatStrength;          // +08
    CombatFlags Flags;              // +0C
};

class CombatTarget : public CombatActor
{
public:
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
};

struct CombatMember : public CombatActor
{
    NiPointer<CombatCluster> spCluster;  // +10
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return ((T*)data)[auiIndex]; }
    void RemoveFast2(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiRemain = size - auiIndex - 1;
        if (uiRemain < auiCount)
            auiCount = uiRemain;
        ((T*)data)[auiIndex].~T();
        if (auiCount == size) MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        else MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        --size;
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiRemain = size - auiIndex - 1;
        if (uiRemain < auiCount)
            auiCount = uiRemain;
        ((T*)data)[auiIndex].~T();
        MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        --size;
    }
};


class CombatGroup
{
public:
    void FinishLoadGame(BGSLoadGameBuffer*);

private:
    void UpdateCounts();
    void UpdateAttackerCounts();
    void RemoveMember(unsigned int auiIndex);

public:
    unsigned int uiGroupID;                                      // +00
    unsigned int uiGroupNum;                                     // +04
    BSTArray<CombatTarget> TargetArray;                          // +08
    BSTArray<CombatMember> MemberArray;                          // +20
    NiPointer<CombatGroupDetectionListener> spDetectionListener; // +38
};

// src: PC_PDB_2019 0x14102fc80
void CombatGroup::FinishLoadGame(BGSLoadGameBuffer*)
{
    uint32_t uiTargetCount = TargetArray.size;
    for (uint32_t i = 0; i < uiTargetCount; ++i)
    {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].hActor);
        if (sptarget)
        {
            BSTSingletonSDMBase_pinstanceS_CombatManager->TargetLocalActor(sptarget, this);
        }
        else
        {
            TargetArray.RemoveFast(i, 1);
            --i;
            --uiTargetCount;
        }
    }

    uint32_t uiMemberCount = MemberArray.size;
    for (uint32_t i = 0; i < uiMemberCount; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (!spmember)
        {
            MemberArray.RemoveFast2(i, 1);
            --i;
            --uiMemberCount;
        }
    }

    UpdateCounts();
    UpdateAttackerCounts();

    for (uint32_t i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (spmember && spmember != pPlayer_2)
        {
            CombatController* pController = spmember->pCombatController;
            if (!pController || pController->pCombatGroup != this)
            {
                // Drop members that now belong to another group.
                BSPointerHandle<Actor> hMember = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(spmember);
                for (uint32_t j = 0; j < MemberArray.size; ++j)
                {
                    if (MemberArray[j].hActor.uiHandle == hMember.uiHandle)
                    {
                        RemoveMember(j);
                        break;
                    }
                }
                --i;
            }
        }
    }

    for (uint32_t i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (spmember && Actor_GetProcessLevel(spmember) == 0)
        {
            for (uint32_t j = 0; j < TargetArray.size; ++j)
            {
                CombatHandlePtr<Actor> sptarget(TargetArray[j].hActor);
                if (sptarget)
                    spmember->AddDetectionListener(sptarget, spDetectionListener.m_pObject, DETECTION_PRIORITY_COMBAT);
            }
        }
    }
}
}   // namespace ns_CombatGroup_FinishLoadGame

// @f4 0x141030610  game/ai/combat/CombatGroup.cpp:1080
namespace ns_CombatGroup_RemoveMember_uint {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle


// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// An actor looked up from its handle, kept alive while held.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatGroup;

// src: PC_PDB_2019 (CombatManager)
class CombatManager
{
public:
    __declspec(noalias) void NotifyCombatGroupRemovedMember(CombatGroup* apGroup, Actor* apActor) throw();
};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;   // the combat manager

// The member's shared combat data (reference counted).
class CombatMemberData : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first, shared data at 0x10)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    char cData04[0x0c];
    NiPointer<CombatMemberData> spData;   // 0x10
};

// src: PC_PDB_2019 (CombatTarget, 0xd0 bytes: the handle of the member attacking it at 0xc4)
struct CombatTarget
{
    char cData00[0xc4];
    BSPointerHandle<Actor> hAttackedBy;   // 0xc4
    char cDataC8[0x08];
};

// src: PC_PDB_2019 (CombatGroup: TargetArray at 0x08, MemberArray at 0x20, the target member at 0xbc)
class CombatGroup
{
public:
    void RemoveMember(Actor* apActor);

private:
    void RemoveMember(unsigned int auiIndex);

public:
    char cData00[0x08];
    BSTArray<CombatTarget> TargetArray;   // 0x08
    BSTArray<CombatMember> MemberArray;   // 0x20
    char cData38[0x84];
    BSPointerHandle<Actor> hTargetMember;   // 0xbc
};

// Removes a member: the combat manager is told, nobody keeps targeting it or counting it as an attacker, and it
// leaves the member list.
// src: PC_PDB_2019 0x141030610
void CombatGroup::RemoveMember(unsigned int auiIndex)
{
    CombatMember& rMember = MemberArray[auiIndex];
    ActorPtr spactor(rMember.hActor);
    if (spactor)
        BSTSingletonSDMBase_pinstanceS_CombatManager->NotifyCombatGroupRemovedMember(this, spactor);
    if (hTargetMember.kHandle.uiBits == rMember.hActor.kHandle.uiBits)
        hTargetMember.kHandle.uiBits = BSUntypedPointerHandle_21_5_hNull.kHandle.uiBits;
    if (MemberArray.size > 1)
    {
        for (unsigned int i = 0; i < TargetArray.size; ++i)
        {
            CombatTarget& rTarget = TargetArray[i];
            if (rTarget.hAttackedBy.kHandle.uiBits == rMember.hActor.kHandle.uiBits)
                rTarget.hAttackedBy.kHandle.uiBits = BSUntypedPointerHandle_21_5_hNull.kHandle.uiBits;
        }
    }
    MemberArray.RemoveFast(auiIndex, 1);
}
}   // namespace ns_CombatGroup_RemoveMember_uint

// @f4 0x141030850  game/ai/combat/CombatGroup.cpp:1202
namespace ns_CombatGroup_CheckRemoveCombatTarget {
class CombatGroup;
class Actor;

extern float AITimer_fTimer;
extern SettingT<GameSettingCollection> fCombatDetectionFleeingLostRemoveTime;
extern SettingT<GameSettingCollection> fCombatDetectionLostRemoveTime;
extern SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistanceTime;
extern SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistance;
extern SettingT<GameSettingCollection> fCombatStealthPointMax;

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
    Handle hHandle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount() {
        if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
            DeleteThis();
    }
};

class TESForm {
public:
    virtual void Form0(); virtual void Form1(); virtual void Form2(); virtual void Form3();
    virtual void Form4(); virtual void Form5(); virtual void Form6(); virtual void Form7();
    virtual void Form8(); virtual void Form9(); virtual void Form10(); virtual void Form11();
    virtual void Form12(); virtual void Form13(); virtual void Form14(); virtual void Form15();
    virtual void Form16(); virtual void Form17(); virtual void Form18(); virtual void Form19();
    virtual void Form20(); virtual void Form21(); virtual void Form22(); virtual void Form23();
    virtual void Form24(); virtual void Form25(); virtual void Form26(); virtual void Form27();
    virtual void Form28(); virtual void Form29(); virtual void Form30(); virtual void Form31();
    virtual void Form32(); virtual void Form33(); virtual void Form34(); virtual void Form35();
    virtual void Form36(); virtual void Form37(); virtual void Form38(); virtual void Form39();
    virtual void Form40(); virtual void Form41(); virtual void Form42(); virtual void Form43();
    virtual void Form44(); virtual void Form45(); virtual void Form46(); virtual void Form47();
    virtual void Form48(); virtual void Form49(); virtual void Form50(); virtual void Form51();
    virtual void Form52(); virtual void Form53(); virtual void Form54(); virtual void Form55();
    virtual void Form56(); virtual void Form57(); virtual void Form58(); virtual void Form59();
    virtual void Form60(); virtual void Form61(); virtual void Form62(); virtual void Form63();
    virtual void Form64(); virtual void Form65(); virtual void Form66(); virtual void Form67();
    virtual void Form68(); virtual void Form69(); virtual void Form70(); virtual void Form71();
    virtual void Form72(); virtual void Form73(); virtual void Form74(); virtual void Form75();
    virtual void Form76(); virtual void Form77(); virtual void Form78(); virtual void Form79();
    virtual void Form80(); virtual void Form81(); virtual void Form82(); virtual void Form83();
    virtual void Form84(); virtual void Form85(); virtual void Form86(); virtual void Form87();
    virtual void Form88(); virtual void Form89(); virtual void Form90(); virtual void Form91();
    virtual void Form92(); virtual void Form93(); virtual void Form94(); virtual void Form95();
    virtual void Form96(); virtual void Form97(); virtual void Form98(); virtual void Form99();
    virtual void Form100(); virtual void Form101(); virtual void Form102(); virtual void Form103();
    virtual void Form104(); virtual void Form105(); virtual void Form106(); virtual void Form107();
    virtual void Form108(); virtual void Form109(); virtual void Form110(); virtual void Form111();
    virtual void Form112(); virtual void Form113(); virtual void Form114(); virtual void Form115();
    virtual void Form116(); virtual void Form117(); virtual void Form118(); virtual void Form119();
    virtual void Form120(); virtual void Form121(); virtual void Form122(); virtual void Form123();
    virtual void Form124(); virtual void Form125(); virtual void Form126(); virtual void Form127();
    virtual void Form128(); virtual void Form129(); virtual void Form130(); virtual void Form131();
    virtual void Form132(); virtual void Form133(); virtual void Form134(); virtual void Form135();
    virtual void Form136(); virtual void Form137(); virtual void Form138(); virtual void Form139();
    virtual void Form140(); virtual void Form141(); virtual void Form142(); virtual void Form143();
    virtual void Form144(); virtual void Form145(); virtual void Form146(); virtual void Form147();
    virtual void Form148(); virtual void Form149(); virtual void Form150(); virtual void Form151();
    virtual void Form152(); virtual void Form153(); virtual void Form154(); virtual void Form155();
    virtual void Form156(); virtual void Form157(); virtual void Form158(); virtual void Form159();
    virtual void Form160(); virtual void Form161(); virtual void Form162(); virtual void Form163();
    virtual void Form164(); virtual void Form165(); virtual void Form166(); virtual void Form167();
    virtual void Form168(); virtual void Form169(); virtual void Form170(); virtual void Form171();
    virtual void Form172(); virtual void Form173(); virtual void Form174(); virtual void Form175();
    virtual void Form176(); virtual void Form177(); virtual void Form178(); virtual void Form179();
    virtual void Form180(); virtual void Form181(); virtual void Form182(); virtual void Form183();
    virtual void Form184(); virtual void Form185(); virtual void Form186(); virtual void Form187();
    virtual void Form188(); virtual void Form189(); virtual void Form190(); virtual void Form191();
    virtual bool IsDead(bool abNotEssential) const;
    char formData8[8];
    unsigned iFormFlags;
    unsigned iFormID;
    char formData18[8];
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
};
class TESObjectREFR : public TESForm {
public:
    BSHandleRefObject handleRef;
    char refData[0x110 - 0x30];
};
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void Target1();
    virtual void Target2();
    virtual void Target3();
    virtual bool Target4();
    char targetData[0x10];
};
class ActorState {
public:
    virtual void State0();
    unsigned moveMode : 14;
    unsigned flyState : 3;
    unsigned lifeState : 4;
    unsigned knockState : 4;
    unsigned meleeAttackState : 3;
    unsigned talkingToPlayer : 1;
    unsigned forceRun : 1;
    unsigned forceSneak : 1;
    unsigned headTracking : 1;
    unsigned moreState;
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    bool IsFleeing();
};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->handleRef.m_uiRefCount);
            m_pObject = apObject;
            if (pOld)
                pOld->handleRef.DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct BSHandleEntry {
    unsigned uiEntryData;
    BSHandleRefObject *pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    unsigned uiHandle = aHandle.hHandle.uiHandle;
    if (uiHandle) {
        unsigned uiIndex = uiHandle & 0x1fffff;
        unsigned uiAge = uiHandle & 0x3e00000;
        BSHandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        spSmartPointerOut = rEntry.pPointer ? (T *)(rEntry.pPointer - 0x20) : 0;
        unsigned uiEntryData = rEntry.uiEntryData;
        if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
            ((unsigned)spSmartPointerOut.m_pObject->handleRef.m_uiRefCount >> 11) != uiIndex) {
            aHandle.hHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else
        spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

template <class T> class CombatHandlePtr {
public:
    NiPointer<T> spReference;
    T *pObject;
    CombatHandlePtr(ActorHandle ahHandle) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spReference);
        pObject = spReference.m_pObject;
    }
    T *operator->() const { return pObject; }
    operator T *() const { return pObject; }
};

struct AITimeStamp {
    float fTimeStamp;
    float GetElapsedTime() const { return AITimer_fTimer - fTimeStamp; }
};

class CombatActor {
public:
    ActorHandle hActor;
    float fWeightedDPS, fCombatStrength;
    unsigned Flags;
    bool GetFlag(unsigned auiBit) const { return (Flags >> auiBit) & 1; }
};
class CombatTarget : public CombatActor {
public:
    short sVisualLevel, sSoundLevel;
    float fStealthPoints;
    char locations[0xa8 - 0x18];
    AITimeStamp fLastSeenTimeStamp, fLastDetectedTimeStamp, fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp, fLastDetectedEventTimeStamp, fSuspectedTimeStamp, fLostTimeStamp;
    unsigned hDetectingMember;
    unsigned short usAttackerCount;
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }

struct CheckMemberFunctor {};
extern int CombatGroup_ForEachMemberT_lambda_509375cc(const class CombatGroup *self, CheckMemberFunctor &arFunctor, Actor *apIgnore);

class CombatGroup {
public:
    Actor *FindMemberNearActor(Actor *apActor, float afRadius) const;

private:
    bool CheckRemoveCombatTarget(CombatTarget *apCombatTarget) const;

    char groupData[0x98];
    unsigned uiSearchCount;
    char groupData9c[0x114 - 0x9c];
    unsigned uiFleeingMemberCount;
    unsigned uiNonFleeingMemberCount;
};

// src: PC_PDB_2019 0x141030850
bool CombatGroup::CheckRemoveCombatTarget(CombatTarget *apCombatTarget) const {
    bool bRemove = false;
    CombatHandlePtr<Actor> sptarget(apCombatTarget->hActor);
    if (!sptarget)
        return true;
    if (apCombatTarget->GetFlag(17)) {
        float fTime = Min(Min(Min(apCombatTarget->fLostTimeStamp.GetElapsedTime(), apCombatTarget->fLastKnownTimeStamp.GetElapsedTime()),
                              apCombatTarget->fLastAttackTimeStamp.GetElapsedTime()),
                          apCombatTarget->fLastDetectedEventTimeStamp.GetElapsedTime());
        if (uiNonFleeingMemberCount == 0 && uiFleeingMemberCount != 0 && fTime > fCombatDetectionFleeingLostRemoveTime.uValue.f)
            bRemove = true;
        else if (fTime > fCombatDetectionLostRemoveTime.uValue.f) {
            if (apCombatTarget->usAttackerCount == 0)
                bRemove = true;
            else if (fTime > fCombatDetectionLostRemoveDistanceTime.uValue.f &&
                     !FindMemberNearActor(sptarget, fCombatDetectionLostRemoveDistance.uValue.f))
                bRemove = true;
        }
    }
    if (!bRemove) {
        if (uiSearchCount > 0 && !(fCombatStealthPointMax.uValue.f > apCombatTarget->fStealthPoints))
            bRemove = true;
        else if (sptarget->lifeState == 3 || sptarget->IsDisabled() || sptarget->IsDeleted() || sptarget->IsDead(false))
            bRemove = true;
    }
    if (!bRemove && sptarget->IsFleeing() && sptarget->Target4()) {
        CheckMemberFunctor functor;
        if (CombatGroup_ForEachMemberT_lambda_509375cc(this, functor, 0))
            bRemove = true;
    }
    return bRemove;
}
}   // namespace ns_CombatGroup_CheckRemoveCombatTarget

// @f4 0x141032b80  game/ai/combat/CombatBlackboard.inl:403
namespace ns_CombatGroup_lambda_39929875_operator_call {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The save-game writer.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID)
class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    // Saves the form ID of the handle's object.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID<T,H>)
    template <class T, class H>
    void SaveFormID(BSPointerHandle<T, H> ahHandle, unsigned int auiFlags)
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        SaveFormID(spObject, auiFlags);
    }
};

namespace CombatBlackboardUtilities {

// Saves one blackboard value.  src: f4decomp_symbols.json (CombatBlackboardUtilities::SaveObject<T>)
template <class T>
void SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, T& arObject)
{
    apSaveGameBuffer->SaveFormID(arObject, 0);
}

}

// The captures of the lambda: the save-game buffer, by reference.
struct Unknown_Lambda {
    // Saves one actor.
    BSContainer::ForEachResult CombatGroup_lambda_39929875_operator_call(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& data) const;

    BGSSaveGameBuffer*& rpBuffer;
};

// src: PC_PDB_2019 0x141032b80 (a lambda's operator())
BSContainer::ForEachResult Unknown_Lambda::CombatGroup_lambda_39929875_operator_call(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& data) const
{
    CombatBlackboardUtilities::SaveObject(rpBuffer, data);
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_CombatGroup_lambda_39929875_operator_call

// @f4 0x141033190  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_CombatSearchDoor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The first base of a reference: a form.
class Unknown_Form {
public:
    virtual ~Unknown_Form();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};


// A BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >.  src: PC_PDB_2019 (class name)
class Unknown_RefPtr {
public:
    Unknown_RefPtr(const Unknown_RefPtr& aRhs) : pObject(aRhs.pObject)
    {
        if (pObject) {
            pObject->IncRefCount();
        }
    }
    ~Unknown_RefPtr()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    operator TESObjectREFR*() const { return pObject; }

    TESObjectREFR* pObject;
};

// A door the combat search goes through.  src: PC_PDB_2019 (CombatSearchDoor, 12 bytes)
struct CombatSearchDoor {
    CombatSearchDoor(TESObjectREFR* apDoor, TESObjectREFR* apLinkedDoor);

    uint32_t hDoor;
    uint32_t hLinkedDoor;
    uint8_t ucFailedAttempts;
    bool bInvestigated;
};

// A BSTArray<CombatSearchDoor>.  src: PC_PDB_2019 0x141033190
class Unknown_Array {
public:
    // Constructs a door at the end; returns its index, -1 when the array cannot grow.
    // src: PC_PDB_2019 0x141033190 (Add)
    uint32_t BSTArray_Add_CombatSearchDoor(TESObjectREFR* aP0, Unknown_RefPtr aP1);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown_Array::BSTArray_Add_CombatSearchDoor(TESObjectREFR* aP0, Unknown_RefPtr aP1)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(CombatSearchDoor));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        Unknown_RefPtr spLinkedDoor(aP1);
        new (static_cast<CombatSearchDoor*>(allocator.data) + index) CombatSearchDoor(aP0, spLinkedDoor.pObject);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CombatSearchDoor

// @f4 0x141033e20  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_CombatStrengthActorData_CombatMember {
float TESObjectREFR_GetHealth(TESBoundObject* object);

struct InventoryItemSource
{
    TESObjectREFR* container;  // 00
    TESBoundObject* object;    // 08

    ~InventoryItemSource()
    {
        if (container)
            container->DecRefCount();
    }
};

struct WeightedItem
{
    WeightedItem(void* itemOwner, TESBoundObject* itemObject)
        : owner(itemOwner), object(itemObject), weight(TESObjectREFR_GetHealth(itemObject))
    {
    }

    void* owner;              // 00
    TESBoundObject* object;   // 08
    float weight;             // 10
};

struct WeightedItemArray
{
    void* heap;          // 00
    WeightedItem* data;  // 08

    void BSTArray_ConstructItems_CombatStrengthActorData(uint32_t index, uint32_t count, void* owner, InventoryItemSource source);
};

// Builds count entries for one item starting at index.
void WeightedItemArray::BSTArray_ConstructItems_CombatStrengthActorData(uint32_t aiStartIndex, uint32_t aiCount, void* aP0, InventoryItemSource aP1)
{
    WeightedItem* item = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (item) WeightedItem(aP0, aP1.object);
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_CombatStrengthActorData_CombatMember

// @f4 0x141033ec0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_CombatTarget {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template<class T> class CombatHandlePtr {
public:
    TESObjectREFR* reference;
    T* actor;
    ~CombatHandlePtr() {
        if (reference) {
            BSHandleRefObject* handle = reference;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
};
class CombatActor {};
class CombatTarget : public CombatActor {};
extern float TESObjectREFR_GetHealth(Actor*);
struct CombatStrengthActorData {
    CombatActor* pCombatActor;
    Actor* pActor;
    float fHealth;
    CombatStrengthActorData(CombatActor* target, Actor* actor)
        : pCombatActor(target), pActor(actor), fHealth(TESObjectREFR_GetHealth(actor)) {}
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1> void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x141033ec0
void BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, CombatTarget* aP0, CombatHandlePtr<Actor> aP1)
{
    CombatStrengthActorData* next = static_cast<CombatStrengthActorData*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatStrengthActorData(aP0, aP1.actor);
}
}   // namespace ns_BSTArray_ConstructItems_CombatTarget

// @f4 0x141034730  bscore/BSTArray.inl:166
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_CombatTarget {
#define BSTARRAY_SPECIAL_MEMBERS

class CombatTarget
{
public:
    CombatTarget& operator=(const CombatTarget& other);

private:
    unsigned char opaqueState[0xd0];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const;

    bool empty() const { return size == 0; }
    const T* begin() const { return empty() ? 0 : static_cast<const T*>(data); }
    const T* end() const { return empty() ? 0 : static_cast<const T*>(data) + size; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    bool Reserve(uint32_t newCapacity)
    {
        if (capacity < newCapacity)
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            return SetAllocSize(functor, capacity, newCapacity, sizeof(T));
        }
        return true;
    }

    void Append(const T& value)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = AddUninitialized(functor, capacity, sizeof(T));
        }
        if (index != static_cast<uint32_t>(-1))
            ConstructItems<const T&>(index, 1, value);
    }

private:
    template <class Arg> void ConstructItems(uint32_t index, uint32_t count, Arg&& value);
};

// src: PC_PDB_2019 0x141034730
template <class T, class Allocator>
template <class U, class OtherAllocator>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const
{
    if (arDestArray.size >= this->size)
    {
        struct Iterator { const T* rz_it; };
        Iterator it = { this->begin() };
        const T* last = this->end();
        uint32_t copyIndex = 0;
        for (; it.rz_it != last; ++it.rz_it)
            arDestArray[copyIndex++] = *it.rz_it;
        arDestArray.SetSize(this->size);
        return true;
    }

    if (!arDestArray.Reserve(this->size))
        return false;

    const uint32_t destSize = arDestArray.size;
    struct Iterator2 { const T* rz_it; };
    Iterator2 it2 = { this->begin() };
    const T* last2 = this->end();
    uint32_t appendIndex = 0;
    for (; it2.rz_it != last2; ++it2.rz_it)
    {
        if (appendIndex < destSize)
            arDestArray[appendIndex++] = *it2.rz_it;
        else
            arDestArray.Append(*it2.rz_it);
    }
    return true;
}

template bool BSTArray<CombatTarget, BSTArrayHeapAllocator>::
    CopyTo<CombatTarget, BSTArrayHeapAllocator>(
        BSTArray<CombatTarget, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace ns_BSTArray_CopyTo_CombatTarget
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1410356b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_71bcb00b {
template <class T0, class T1> class BSTArray;

// The engine's intrusive smart pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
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

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The inner callback this lambda hands each live actor to (compiled out of line in CombatGroup.cpp; the shared map
// names it this way).
struct Ctx;
int lambda(Ctx* apContext, const Actor* apActor);

inline bool IsLive(Actor* const& arpActor) { return arpActor != 0; }
inline Actor* Pass(Actor* const& arpActor) { return arpActor; }

// Stands for the lambda in CombatGroup.cpp: looks each handle up and hands live actors to the inner callback.
struct LookupActorFunctor
{
    BSContainer::ForEachResult operator()(ActorHandle ahActor) const
    {
        BSContainer::ForEachResult eResult;
        // Q14: the looked-up pointer and a plain copy of it share one local (the game keeps the copy in the slot
        // next to the smart pointer and never reads it back).
        struct
        {
            NiPointer<Actor> spActor;
            Actor* pActor;
        } kLookup;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, kLookup.spActor);
        kLookup.pActor = kLookup.spActor;
        if (kLookup.pActor)
            eResult = (BSContainer::ForEachResult)lambda(pContext, kLookup.pActor);
        else
            eResult = BSContainer::kContinue;
        return eResult;
    }

    Ctx* pContext;
};


template <>
class BSTArray<ActorHandle, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<ActorHandle> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : (ActorHandle*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (ActorHandle*)data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x1410356b0
// BSTArray<ActorHandle>::ForEach<lambda> (CombatGroup.cpp): hands each element to the functor until it stops.
template <class F>
BSContainer::ForEachResult BSTArray<ActorHandle, BSTArrayHeapAllocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<ActorHandle, BSTArrayHeapAllocator>::ForEach<LookupActorFunctor>(const LookupActorFunctor& functor);
}   // namespace ns_BSTArray_ForEach_lambda_71bcb00b

// @f4 0x141036440  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_39929875 {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);

template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spref);
    return spref;
}


struct lambda_7ac1b1199dc419738dd9bbac4837f23e
{
    BGSSaveGameBuffer*& rpBuffer;

    void operator()(BSPointerHandle<TESObjectREFR> ahRef) const
    {

        BGSSaveGameBuffer* pBuffer = rpBuffer;

        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
        pBuffer->SaveFormID(spref, 0);
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;

            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    void* pAllocatorPad;
    EntryType* pTable;
};

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
};

template <class Traits>
class BSTSetBase
{
public:

    template <class F>
    struct SetForEachConstShimFunctor
    {
        const F& rFunctor;

        template <class Entry>
        void operator()(const Entry& arEntry) const { rFunctor(arEntry.key); }
    };
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableBase<BSTScatterTableTraits<RefHandle, RefHandle, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<RefHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefHandle, RefHandle, BSTSetKeyValuePolicy> >, 8> > RefHandleTable;
typedef BSTSetBase<BSTSetTraits<RefHandle, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > RefHandleSet;

template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl(const F& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        aFunctor(*it);
}

typedef RefHandleSet::SetForEachConstShimFunctor<lambda_7ac1b1199dc419738dd9bbac4837f23e> SaveRefShimFunctor;

template void RefHandleTable::ForEachImpl<SaveRefShimFunctor>(const SaveRefShimFunctor& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_39929875

// @f4 0x141036d50  game/ai/combat/CombatBlackboard.inl:217
namespace ns_CombatBlackboard_HasData_Actor {
// Answers, under the blackboard's read lock, whether the actor-handle set stored under a key holds the given handle
// (false when the key has no set).
// Names from the PDB (src: PDB 1.10.155): CombatBlackboard with HasData, Get and Lock, CombatBlackboardKey, BSTSet and
// GetIsElement (in comments), the pointer handle types with iBits; the lock scope after CommonLibF4 BSLock.h
// (BSAutoReadLock), lock callees after F4SE 0.6.23 GameTypes.h. The types are private stand-ins until include/ has
// them, with offset names for the ranges this function does not touch.


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};


// src: PDB 1.10.155 (member)
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle {};   // src: PDB 1.10.155

// src: PDB 1.10.155
template <class T>
class BSTSet
{
public:
    bool BSTSetBase_GetIsElement_Actor(const T& element) const;   // GetIsElement (src: PDB 1.10.155)
};


typedef BSTSet<BSPointerHandle<Actor> > ActorHandleSet;

// src: PDB 1.10.155 (class, member and function names)
class CombatBlackboard
{
public:
    template <class T, class U>
    bool HasData(const CombatBlackboardKey<BSTSet<T> >& key, const U& data);

    // Get (src: PDB 1.10.155)
    ActorHandleSet* Get(const CombatBlackboardKey<ActorHandleSet>& key) const;

    uint8_t         unknown000[0x40];
    BSReadWriteLock Lock;   // 40
};

template <>
bool CombatBlackboard::HasData<BSPointerHandle<Actor>, BSPointerHandle<Actor> >(
    const CombatBlackboardKey<ActorHandleSet>& key, const BSPointerHandle<Actor>& data)
{
    BSAutoReadLock lock(&Lock);
    ActorHandleSet* set = Get(key);
    bool found = set && set->BSTSetBase_GetIsElement_Actor(data);
    return found;
}
}   // namespace ns_CombatBlackboard_HasData_Actor

// @f4 0x141036e30  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatActorKilledEvent {
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray_CombatDelegateBase(void* object, void* argument);

extern uint32_t CombatEventT_CombatActorKilledEvent_uiEventID;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock {
    ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~ScopedSpinLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct CombatEventSource {
    uint64_t header;
    uint32_t unk08;
    uint32_t Map_uiSize;
    uint32_t Map_uiFree;
    uint32_t Map_uiLastFree;
    HashEntry* Map_pTerminator;
    uint64_t unk20;
    HashEntry* Map_pTable;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        HashEntry* result = 0;
        if (Map_pTable) {
            HashEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
    bool IsRegistered(void* argument);
};

bool CombatEventSource::IsRegistered(void* arDelegate)
{
    ScopedSpinLock guard(&lock);
    uint32_t key = CombatEventT_CombatActorKilledEvent_uiEventID;
    bool result = false;
    void* value;
    if (GetAt(key, value)) {
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    }
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatActorKilledEvent

// @f4 0x141036f20  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatGroupMergedEvent {
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray_CombatDelegateBase(void* object, void* argument);

extern uint32_t CombatEventT_CombatGroupMergedEvent_uiEventID;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock {
    ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~ScopedSpinLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct CombatEventSource {
    uint64_t header;
    uint32_t unk08;
    uint32_t Map_uiSize;
    uint32_t Map_uiFree;
    uint32_t Map_uiLastFree;
    HashEntry* Map_pTerminator;
    uint64_t unk20;
    HashEntry* Map_pTable;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        HashEntry* result = 0;
        if (Map_pTable) {
            HashEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
    bool IsRegistered(void* argument);
};

bool CombatEventSource::IsRegistered(void* arDelegate)
{
    ScopedSpinLock guard(&lock);
    uint32_t key = CombatEventT_CombatGroupMergedEvent_uiEventID;
    bool result = false;
    void* value;
    if (GetAt(key, value)) {
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    }
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatGroupMergedEvent

// @f4 0x141037970  game/ai/combat/CombatBlackboard.inl:387
namespace ns_CombatBlackboardUtilities_SaveObject_Actor {

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};


namespace CombatBlackboardUtilities {

template <class T>
void SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, T& arObject);

// Saves the form ID of the handle's actor.
// src: PC_PDB_2019 0x141037970
template <>
void SaveObject<const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >(BGSSaveGameBuffer* apSaveGameBuffer, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arObject)
{
    apSaveGameBuffer->SaveFormID(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >(arObject), 0);
}

}
}   // namespace ns_CombatBlackboardUtilities_SaveObject_Actor

// @f4 0x1410387a0  game/ai/combat/CombatGroup.h:268
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatCluster_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


extern long NiRefObject_ms_uiObjects;          // NiRefObject::ms_uiObjects
extern volatile int CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
extern NiPoint3 NiPoint3_ZERO;
class Vector4 {
public:
    __m128 m_quad;   // 0x0
};
extern Vector4 NiMatrix3_IDENTITY;
extern __m128 NiMatrix3_IDENTITY_m_pEntry_1_v_x;
extern __m128 NiMatrix3_IDENTITY_m_pEntry_2_v_x;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;   // 0x8
};

class CombatObject : public NiRefObject {
public:
};

namespace CombatMathUtilities {
    class Box {
    public:
        Box()
        {
            cUnk02 = static_cast<char>(CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType);
            usUnk00 = 0;
            cUnk03 = 0;
            const Vector4 kTemp = NiMatrix3_IDENTITY;
            kRow0 = kTemp.m_quad;
            kRow1 = NiMatrix3_IDENTITY_m_pEntry_1_v_x;
            kRow2 = NiMatrix3_IDENTITY_m_pEntry_2_v_x;
            kCenter = NiPoint3_ZERO;
            kExtents = NiPoint3_ZERO;
        }

        unsigned short usUnk00;   // 0x0
        char cUnk02;              // 0x2
        char cUnk03;              // 0x3
        __m128 kRow0;             // 0x10
        __m128 kRow1;             // 0x20
        __m128 kRow2;             // 0x30
        NiPoint3 kCenter;         // 0x40
        NiPoint3 kExtents;        // 0x4c
    };
}

class CombatCluster : public CombatObject {
public:
    CombatCluster();
    virtual ~CombatCluster();

    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MemberArray;   // 0x10
    CombatMathUtilities::Box Box;   // 0x30
    float fHeading;                 // 0x90
};

// src: PC_PDB_2019 0x1410387a0
CombatCluster::CombatCluster()
{
    fHeading = FLT_MAX;
}
}   // namespace ns_CombatCluster_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14103bd40  game/ai/combat/CombatGroup.h:179
namespace ns_CombatMember_QActiveCluster {

// src: PC_PDB_2019 (CombatObject: a reference-counted combat object)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatCluster, 160 bytes)
class CombatCluster : public CombatObject
{
};

// src: PC_PDB_2019 (CombatActor, 16 bytes: the actor handle at 0x8, its flags at 0xe)
class CombatActor
{
public:
    void* pVTable;
    unsigned int uiActorHandle;
    unsigned short usPad0C;
    unsigned char bActive : 1;
};

// src: PC_PDB_2019 (CombatMember, 24 bytes)
class CombatMember : public CombatActor
{
public:
    const CombatCluster* QActiveCluster() const;

    NiPointer<CombatCluster> spCluster;
};

// The member's cluster while the member is active.
// src: PC_PDB_2019 0x14103bd40
const CombatCluster* CombatMember::QActiveCluster() const
{
    return bActive ? spCluster : NiPointer<CombatCluster>();
}
}   // namespace ns_CombatMember_QActiveCluster
