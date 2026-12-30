// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSPathingLocation.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BGSTypedItem.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"
#include "shared/IProcedureTreeExecState.h"
#include "BSHandleRefObject.h"
#include "Actor.h"
#include "shared/ProcessLists.h"
#include "shared/HandleManager.h"
#include "BSFixedString.h"
#include "types/BSPathingRequest.h"
#include "NiPointer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/BGSLoadedReferenceCollection.h"
#include "BSPointerHandle.h"
#include "types/BSPathingGoal.h"
#include "types/PackageTarget.h"
#include "TESObjectREFR.h"

// @f4 0x1406f3170  shared/ai/BGSProcedureSandbox.cpp:295
namespace ns_SandBoxTarget_ctor {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // TESObjectREFR::SetBypassHavokSettleOnLoad.  src: PC_PDB_2019 0x1403f4c10
    void SetTargeted(bool abVal);
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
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

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


namespace BGSSandbox {
// src: PC_PDB_2019 BGSSandbox::PROCEDURE (values not used here)
enum PROCEDURE {
};
}

// A place or object a sandboxing actor may use.  src: PC_PDB_2019 SandBoxTarget
class SandBoxTarget {
public:
    SandBoxTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahtarget, BGSSandbox::PROCEDURE aeProcedure, int aiScore, unsigned int auiFurnitureIndex);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSSandbox::PROCEDURE eProcedure;
    int iBaseScore;
    unsigned int iFurnitureIndex;
    int iCachedScore;
};

// Stores the target and tells its reference not to settle in Havok on load.
// src: PC_PDB_2019 0x1406f3170
SandBoxTarget::SandBoxTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahtarget, BGSSandbox::PROCEDURE aeProcedure, int aiScore, unsigned int auiFurnitureIndex)
    : hTarget(ahtarget), eProcedure(aeProcedure), iBaseScore(aiScore), iFurnitureIndex(auiFurnitureIndex), iCachedScore(0)
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget) {
        sptarget->SetTargeted(true);
    }
}
}   // namespace ns_SandBoxTarget_ctor

// @f4 0x1406f31f0  shared/ai/BGSProcedureSandbox.cpp:313
namespace ns_SandBoxTarget_SaveGame {
// src: PC_PDB_2019 0x1406f31f0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, layouts, the save helpers' layering)

class TESObjectREFR;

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

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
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

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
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

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overloads used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for int 0x140025db0, unsigned int 0x140043fe0; SaveSimpleData<int> 0x14001e240,
// SaveSimpleData<unsigned int> 0x140041a70; SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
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

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

namespace BGSSandbox
{
    // src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
    enum PROCEDURE
    {
    };
}

// src: PDB 1.10.155 (members, SaveGame; the size, 0x14)
class SandBoxTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSSandbox::PROCEDURE eProcedure;
    int iBaseScore;
    unsigned int iFurnitureIndex;
    int iCachedScore;
};

// Saves the sandbox procedure, the base and cached scores and the furniture index, then the target the handle names
// (none when the handle is stale). The procedure, an enumeration, goes through SaveDataEndian with its own size, as the
// game's code calls it. The metadata argument is unused by these writes and the game's code shows no value for it:
// written 0.
void SandBoxTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveDataEndian(&eProcedure, sizeof(eProcedure), sizeof(eProcedure), 0);
    apSaveGameBuffer->SaveData(&iBaseScore, sizeof(iBaseScore), 0);
    apSaveGameBuffer->SaveData(&iCachedScore, sizeof(iCachedScore), 0);
    apSaveGameBuffer->SaveData(&iFurnitureIndex, sizeof(iFurnitureIndex), 0);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
}
}   // namespace ns_SandBoxTarget_SaveGame

// @f4 0x1406f3bb0  shared/ai/BGSProcedureSandbox.cpp:2627
namespace ns_BGSProcedureSandbox_InitActorLocation {
// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: PC_PDB_2019 TESBoundObject
class TESBoundObject : public TESForm {
};
class TESObjectCELL;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown_Array<void*> actorValueSinks;
    Unknown_Array<void*> actorValuePendingRegisters;
    Unknown_Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// The actor's state interface (an Actor base at +0x128).  src: PC_PDB_2019 ActorState
class ActorState {
public:
    virtual void Unk000();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int DoGetSitSleepState() const;
};

// src: PC_PDB_2019 Actor (stand-in: only the state base is used here)
class Actor : public TESObjectREFR {
public:
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    ActorState state;  // +0x128
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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
    // The engine's handle has a user copy constructor; handles passed by value go through memory.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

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

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The body of this header template is written out here because the caller's code depends on seeing it.
// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class IAITarget;

// A place in the world the AI can reason about.  src: PC_PDB_2019 IAIWorldLocation
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual bool IsValid() const;
};

// src: PC_PDB_2019 BGSProcessParams
class BGSProcessParams {
public:
    Actor* pActor;
};

// src: PC_PDB_2019 BGSProcessContext
class BGSProcessContext {
public:
    // src: PC_PDB_2019 BGSProcessContext::SetNodeFailed
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureSandbox;

// The sandbox procedure's running state.  src: PC_PDB_2019 BGSProcedureSandboxExecState (stand-in layout)
class BGSProcedureSandboxExecState : public IProcedureTreeExecState {
    friend class BGSProcedureSandbox;

public:
    uint64_t unk8;
    uint64_t PotentialTargets_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t PotentialFurnitures_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    const IAIWorldLocation* pLocation;  // +0x40
    uint64_t pAllowedTargets;
    uint64_t spPathRequest_pPtr;
    uint64_t spPathToFurnitureQueue_pPtr;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pProcedureExecState;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t TargetWrapper_NameAndFlags;
    uint64_t TargetWrapper_Pointer;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // +0xb8
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint32_t unke0;
    bool bShouldPickNewProcedure;  // +0xe4
    bool bChair;
    bool bBed;
    bool bWanderPreferred;  // +0xe7

protected:
    // src: PC_PDB_2019 BGSProcedureSandboxExecState::PickProcedure
    unsigned int PickProcedure(BGSProcessContext& arContext, Actor& arActor, bool abFirst, unsigned int auiIndex, bool abForce);
};

// src: PC_PDB_2019 IVisitProcedures
class IVisitProcedures {
public:
    virtual ~IVisitProcedures();
};

// src: PC_PDB_2019 BGSVisitProceduresInitActorLocation
class BGSVisitProceduresInitActorLocation : public IVisitProcedures {
public:
    // src: PC_PDB_2019 BGSVisitProceduresInitActorLocation::SetInitialRef
    void SetInitialRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    // src: PC_PDB_2019 BGSVisitProceduresInitActorLocation::SetInitialLocation
    void SetInitialLocation(const IAIWorldLocation* apLocation);

    const IAIWorldLocation* pInitialLocation;
    const IAITarget* pInitialTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInitialRef;
    bool bRandomizeLocationInInterior;
    bool bRandomizeLocationAtPerimeter;
    bool bPreferredTrisOnly;
    bool bLookingForSafePos;
    bool bAllowMovingToSafePos;
    bool bLocationFound;
};

// Stand-in for the object behind BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; only the count at +0x1e0 is read.
struct Unknown_Manager {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint32_t uiCount;  // +0x1e0
};
extern Unknown_Manager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 BGSProcedureBase
class BGSProcedureBase {
public:
    virtual ~BGSProcedureBase();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext& arContext) const;
    virtual void InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation& arVisitor) const;
};

// src: PC_PDB_2019 BGSProcedureSandbox
class BGSProcedureSandbox : public BGSProcedureBase {
public:
    virtual void InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation& arVisitor) const;
};

// src: PC_PDB_2019 0x1406f3bb0
void BGSProcedureSandbox::InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation& arVisitor) const
{
    BGSProcedureSandboxExecState& rState = static_cast<BGSProcedureSandboxExecState&>(arContext.rExecState);
    if (arContext.rParams.pActor->state.DoGetSitSleepState() != 0) {
        return;
    }
    if (!rState.pLocation || !rState.pLocation->IsValid()) {
        InitExecState(arContext);
        if (!rState.pLocation || !rState.pLocation->IsValid()) {
            arContext.SetNodeFailed();
            return;
        }
    }

    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rState.hTarget, sptarget);
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiCount > 0 && (rState.bShouldPickNewProcedure || !sptarget)) {
        rState.PickProcedure(arContext, *arContext.rParams.pActor, true, 0xffffffff, false);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rState.hTarget, sptarget);
    }
    if (sptarget && sptarget->data.pObjectReference->cFormType == 0x31) {
        arVisitor.SetInitialRef(rState.hTarget);
    } else {
        arVisitor.SetInitialLocation(rState.pLocation);
        arVisitor.bRandomizeLocationInInterior = true;
        arVisitor.bPreferredTrisOnly = rState.bWanderPreferred;
    }
}
}   // namespace ns_BGSProcedureSandbox_InitActorLocation

// @f4 0x1406f41e0  shared/ai/BGSProcedureSandbox.cpp:380
namespace ns_BGSProcedureSandboxExecState_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer(T* object) : pointer(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~BSTSmartPointer();
    __forceinline BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* pointer;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct ExecArray {
    ExecArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A BSTArray with room for a few items inside it.  src: PC_PDB_2019 (class name BSTSmallArray); layout src: reasoned
struct SmallArray {
    SmallArray() : capacity(0x80000000) { BSTArrayBase_ctor(&base); }
    ~SmallArray()
    {
        if ((capacity & 0x80000000) ? local : heap) {
            DestructItems(0, *reinterpret_cast<uint32_t*>(&base));
            Deallocate();
            *reinterpret_cast<uint32_t*>(&base) = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    void DestructItems(uint32_t start, uint32_t count);   // of the messages in it: 0x14000df10
    void Deallocate();                                    // 0x141b11be0
    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[0x18];
    };
    BSTArrayBase base;
};
// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// A value that is -1 until set.  src: reasoned (the first parameter is built by its own constructor)
struct NiPoint3 {
    NiPoint3() : value(-1.0f) {}
    float value;
};
// The speeds and rotation rates an actor moves with (-1: the default).  src: PC_PDB_2019 (class name); layout src:
// reasoned
class MovementParameters : public BSIntrusiveRefCounted {
public:
    MovementParameters() : speedRun(-1.0f), speedSprint(-1.0f), speedSneak(-1.0f),
                           rotateWalk(-1.0f), rotateRun(-1.0f), rotateSprint(-1.0f) {}
    virtual ~MovementParameters();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    uint32_t padC;
    NiPoint3 speedWalk;
    float speedRun, speedSprint, speedSneak, rotateWalk, rotateRun, rotateSprint;
};
// An actor's queue of pathing messages, with its lock.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    SmallArray messages;     // +08
    BSReadWriteLock lock;    // +30
};

// The type name of package reference data.  src: PC_PDB_2019 (bound name)
extern const BSFixedString kPackageDataRef2TypeName;
class IAITarget;
class PackageTarget;
// Package data that holds a pointer to one target type.  src: PC_PDB_2019 (class name)
template <class Interface, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public IAIWorldLocationHandle, public IPackageData {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPackageDataPointerTemplate();
    virtual ~BGSPackageDataPointerTemplate();
    void* pTarget;   // +10
    uint8_t pad18[0x8];
};
// A point in AI time; -FLT_MAX when unset.  src: PC_PDB_2019 (class name); layout src: reasoned
struct AITimeStamp {
    AITimeStamp() : fTime(-3.402823466e+38f) {}
    float fTime;
};
// A handle to a reference.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct RefHandle {
    RefHandle() : iHandle(0) {}
    RefHandle& operator=(const RefHandle& other) { iHandle = other.iHandle; return *this; }
    uint32_t iHandle;
};
// The empty handle.  src: reasoned
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;
// A package value that names a reference.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class BGSPackageDataRef : public BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName> {
public:
    BGSPackageDataRef() {}
    virtual ~BGSPackageDataRef();
};

class IAIWorldLocation;
namespace BGSSandbox {
    // The sandbox's state, procedure and activity.  src: PC_PDB_2019 (enum names); values src: reasoned
    enum STATE {
        kState_1 = 1
    };
    enum PROCEDURE {
        kProcedure_None = -1
    };
    enum ACTIVITY {
        kActivity_None = -1
    };
}
// The state of a running Sandbox procedure.  src: PC_PDB_2019 (class name, bases and layout)
class BGSProcedureSandboxExecState : public IProcedureTreeExecState {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProcedureSandboxExecState();
    virtual ~BGSProcedureSandboxExecState();

    BGSSandbox::STATE eState;                                         // +08
    ExecArray PotentialTargets;                                       // +10  (of SandBoxTarget)
    ExecArray PotentialFurnitures;                                    // +28  (of SandboxFurnitureInfo)
    const IAIWorldLocation* pLocation;                                // +40
    const PackageTarget* pAllowedTargets;                             // +48
    BSTSmartPointer<BSPathingRequest> spPathRequest;                  // +50
    BSTSmartPointer<BSActorPathingMessageQueue> spPathToFurnitureQueue; // +58
    int32_t iNumPendingPathRequests;                                  // +60
    uint32_t uiBitFlag;                                               // +64
    BGSSandbox::PROCEDURE eProcedure;                                 // +68
    IProcedureTreeExecState* pProcedureExecState;                     // +70
    BGSPackageDataRef TargetWrapper;                                  // +78
    float fProcedureDuration;                                         // +98
    float fLastTimeChanged;                                           // +9C
    AITimeStamp NextTimeToChangeLocations;                            // +A0
    AITimeStamp NextTimeToScanWorld;                                  // +A4
    AITimeStamp AtLocationLongEnough;                                 // +A8
    int32_t iIdleMarkers;                                             // +AC
    float HeightUp;                                                   // +B0
    float HeightDown;                                                 // +B4
    RefHandle hCurrentTargetObject;                                   // +B8
    uint8_t cCurrentTargetMarker;                                     // +BC
    RefHandle hPrevTargetObject;                                      // +C0
    uint32_t iActivityStartDay;                                       // +C4
    float fActivityStartHour;                                         // +C8
    float fActivityDuration;                                          // +CC
    float fEnergy;                                                    // +D0
    float fMinWanderDist;                                             // +D4
    BGSSandbox::ACTIVITY eActivity;                                   // +D8
    uint8_t ucProcedureWeight[7];                                     // +DC
    bool bStarted;                                                    // +E3
    bool bShouldPickNewProcedure;                                     // +E4
    bool bChair;                                                      // +E5
    bool bBed;                                                        // +E6
    bool bWanderPreferred;                                            // +E7
    bool bMightHaveNextLocation;                                      // +E8
    bool bReservationWasStolen;                                       // +E9
    bool bUseOwnedOnly;                                               // +EA
    bool bSceneFiller;                                                // +EB
};

// Builds an idle sandbox state with no target, equal procedure weights and a new path queue.
// src: PC_PDB_2019 0x1406f41e0
BGSProcedureSandboxExecState::BGSProcedureSandboxExecState()
    : pLocation(0), pAllowedTargets(0)
{
    uiBitFlag = 0;
    eProcedure = BGSSandbox::kProcedure_None;
    pProcedureExecState = 0;
    fProcedureDuration = 0.0f;
    fLastTimeChanged = 0.0f;
    NextTimeToScanWorld.fTime = -3.402823466e+38f;
    NextTimeToChangeLocations.fTime = -3.402823466e+38f;
    AtLocationLongEnough.fTime = -3.402823466e+38f;
    bMightHaveNextLocation = true;
    hCurrentTargetObject = BSUntypedPointerHandle_21_5_hNull;
    hPrevTargetObject = BSUntypedPointerHandle_21_5_hNull;
    cCurrentTargetMarker = 0xff;
    eState = BGSSandbox::kState_1;
    iActivityStartDay = 0;
    fActivityStartHour = 0.0f;
    fActivityDuration = 0.0f;
    fEnergy = 0.0f;
    fMinWanderDist = 0.0f;
    eActivity = BGSSandbox::kActivity_None;
    memset(ucProcedureWeight, 0x80, 7);
    bStarted = false;
    bShouldPickNewProcedure = true;
    bChair = false;
    bBed = false;
    bWanderPreferred = false;
    bReservationWasStolen = false;
    bSceneFiller = false;
    spPathToFurnitureQueue = new BSActorPathingMessageQueue;
    iNumPendingPathRequests = 0;
}
}   // namespace ns_BGSProcedureSandboxExecState_ctor

// @f4 0x1406f43e0  shared/ai/BGSProcedureSandbox.cpp:3672
namespace ns_BGSProcedureSandboxExecState_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        Clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Clear()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pObject;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pObject;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
};

class BSActorPathingMessageQueue
{
public:
    volatile long uiRefCount;
};

// The game releases this queue through its scalar deleting destructor.
void* BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* queue, unsigned int flags);

class BSActorPathingMessageQueuePtr
{
public:
    ~BSActorPathingMessageQueuePtr()
    {
        BSActorPathingMessageQueue* pTemp = pObject;
        if (pTemp)
        {
            if (_InterlockedDecrement(&pTemp->uiRefCount) == 0)
                BSActorPathingMessageQueue_scalar_deleting_dtor(pTemp, 1);
        }
    }

    BSActorPathingMessageQueue* pObject;
};

struct SandBoxTarget;
class SandboxFurnitureArray;
void BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_dtor(SandboxFurnitureArray* array);

// BSTArray<SandboxFurnitureInfo>: its destructor is out of line in the game.
class SandboxFurnitureArray
{
public:
    ~SandboxFurnitureArray() { BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_dtor(this); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BGSPackageDataRef;
void BGSPackageDataPointerTemplate_dtor_IAITarget(BGSPackageDataRef* ref);

// BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>; destructor out of line.
class BGSPackageDataRef
{
public:
    ~BGSPackageDataRef() { BGSPackageDataPointerTemplate_dtor_IAITarget(this); }

    void* refVtable;
    void* pInterfaceVtable;
    void* pData;
    void* pPackage;
};

class IAIWorldLocation;
class PackageTarget;

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() {}
    virtual void RecycleChildren();
};

class BGSProcedureSandboxExecState : public BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureSandboxExecState();
    virtual void RecycleChildren();

    int eState;
    BSTArray<SandBoxTarget> PotentialTargets;
    SandboxFurnitureArray PotentialFurnitures;
    const IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    BSTSmartPointer<BSPathingRequest> spPathRequest;
    BSActorPathingMessageQueuePtr spPathToFurnitureQueue;
    int iNumPendingPathRequests;
    unsigned int uiBitFlag;
    int eProcedure;
    IProcedureTreeExecState* pProcedureExecState;
    BGSPackageDataRef TargetWrapper;
};

// src: PC_PDB_2019 0x1406f43e0
BGSProcedureSandboxExecState::~BGSProcedureSandboxExecState()
{
    BGSProcedureSandboxExecState::RecycleChildren();
}
}   // namespace ns_BGSProcedureSandboxExecState_dtor

// @f4 0x1406f5ad0  shared/ai/BGSProcedureSandbox.cpp:3582
namespace ns_BGSProcedureSandboxExecState_ProcessLow {
class Actor;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingRequest;
class BSActorPathingMessageQueue;
class BGSProcessContext;
struct BSIntrusiveRefCounted {
  unsigned int IncRef() {
    return _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  unsigned int DecRef() {
    return _InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount));
  }
  unsigned int uiRefCount;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T *apPtr) { apPtr->IncRef(); }
  static void Release(T *apPtr) {
    if (apPtr->DecRef() == 0)
      apPtr->DeleteThis();
  }
};

template <class T, template <class> class RefManager =
                       BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : _ptr(nullptr) {}
  ~BSTSmartPointer() {
    T *pold = _ptr;
    if (pold)
      RefManager<T>::Release(pold);
  }
  const BSTSmartPointer &operator=(T *apRhs);
  void Assign(T *apRhs) {
    T *pold = _ptr;
    if (apRhs != pold) {
      if (apRhs)
        RefManager<T>::Acquire(apRhs);
      _ptr = apRhs;
      if (pold)
        RefManager<T>::Release(pold);
    }
  }
  void Reset() { Assign(nullptr); }
  operator bool() const { return _ptr != nullptr; }
  T *operator->() const { return _ptr; }
  bool operator!=(const BSTSmartPointer &arRhs) const {
    return _ptr != arRhs._ptr;
  }
  T *_ptr;
};

class ActorState {
public:
  virtual void StateSlot0();
  virtual void StateSlot1();
  virtual void StateSlot2();
  virtual void StateSlot3();
  virtual void StateSlot4();
  virtual void StateSlot5();
  virtual void StateSlot6();
  virtual void StateSlot7();
  virtual void StateSlot8();
  virtual void StateSlot9();
  virtual void StateSlot10();
  virtual void StateSlot11();
  virtual void StateSlot12();
  virtual void StateSlot13();
  virtual void StateSlot14();
  virtual void StateSlot15();
  virtual void StateSlot16();
  virtual void StateSlot17();
  virtual void StateSlot18();
  virtual void StateSlot19();
  virtual void StateSlot20();
  virtual void StateSlot21();
  virtual void StateSlot22();
  virtual void StateSlot23();
  virtual void StateSlot24();
  virtual void StateSlot25();
  virtual void StateSlot26();
  virtual void StateSlot27();
  virtual void StateSlot28();
  virtual void StateSlot29();
  virtual void StateSlot30();
  virtual void StateSlot31();
  virtual void StateSlot32();
  virtual void StateSlot33();
  virtual void StateSlot34();
  virtual void StateSlot35();
  virtual unsigned GetSitSleepState() const;
};
class TESObjectREFR : public TESForm {
public:
  char referenceData[0xb8 - 0x20];
  TESObjectCELL *parentCell;
  char extraData[0x128 - 0xc0];
};
class Actor : public TESObjectREFR, public ActorState {
public:
  virtual void Slot74();
  virtual void Slot75();
  virtual void Slot76();
  virtual void Slot77();
  virtual void Slot78();
  virtual void Slot79();
  virtual void Slot80();
  virtual void Slot81();
  virtual void Slot82();
  virtual void Slot83();
  virtual void Slot84();
  virtual void Slot85();
  virtual void Slot86();
  virtual void Slot87();
  virtual void Slot88();
  virtual void Slot89();
  virtual void Slot90();
  virtual void Slot91();
  virtual void Slot92();
  virtual void Slot93();
  virtual void Slot94();
  virtual void Slot95();
  virtual void Slot96();
  virtual void Slot97();
  virtual void Slot98();
  virtual void Slot99();
  virtual void Slot100();
  virtual void Slot101();
  virtual void Slot102();
  virtual void Slot103();
  virtual void Slot104();
  virtual void Slot105();
  virtual void Slot106();
  virtual void Slot107();
  virtual void Slot108();
  virtual void Slot109();
  virtual void Slot110();
  virtual void Slot111();
  virtual void Slot112();
  virtual void Slot113();
  virtual void Slot114();
  virtual void Slot115();
  virtual void Slot116();
  virtual void Slot117();
  virtual void Slot118();
  virtual void Slot119();
  virtual void Slot120();
  virtual void Slot121();
  virtual void Slot122();
  virtual void Slot123();
  virtual void Slot124();
  virtual void Slot125();
  virtual void Slot126();
  virtual void Slot127();
  virtual void Slot128();
  virtual void Slot129();
  virtual void Slot130();
  virtual void Slot131();
  virtual void Slot132();
  virtual void Slot133();
  virtual void Slot134();
  virtual void Slot135();
  virtual void Slot136();
  virtual void Slot137();
  virtual void Slot138();
  virtual void Slot139();
  virtual void Slot140();
  virtual void Slot141();
  virtual void Slot142();
  virtual void Slot143();
  virtual void Slot144();
  virtual void Slot145();
  virtual void Slot146();
  virtual void Slot147();
  virtual void Slot148();
  virtual void Slot149();
  virtual void Slot150();
  virtual void Slot151();
  virtual void Slot152();
  virtual void Slot153();
  virtual void Slot154();
  virtual void Slot155();
  virtual void Slot156();
  virtual void Slot157();
  virtual void Slot158();
  virtual void Slot159();
  virtual void Slot160();
  virtual void Slot161();
  virtual void Slot162();
  virtual void Slot163();
  virtual void Slot164();
  virtual void Slot165();
  virtual void Slot166();
  virtual void Slot167();
  virtual void Slot168();
  virtual void Slot169();
  virtual void Slot170();
  virtual void Slot171();
  virtual void Slot172();
  virtual void Slot173();
  virtual void Slot174();
  virtual void Slot175();
  virtual void Slot176();
  virtual void Slot177();
  virtual void Slot178();
  virtual void Slot179();
  virtual void Slot180();
  virtual void Slot181();
  virtual void Slot182();
  virtual void Slot183();
  virtual void Slot184();
  virtual void Slot185();
  virtual void Slot186();
  virtual void Slot187();
  virtual void Slot188();
  virtual void Slot189();
  virtual void Slot190();
  virtual void Slot191();
  virtual void Slot192();
  virtual void Slot193();
  virtual void Slot194();
  virtual void Slot195();
  virtual void Slot196();
  virtual void Slot197();
  virtual void Slot198();
  virtual float GetHeading() const;
  void StopInteractingQuick(bool, bool, bool);
  void WarpTo(const NiPoint3 &, float, float, TESObjectCELL *, TESWorldSpace *, bool, bool, bool);
};
struct BGSProcessParams { Actor &rProcessingActor; };
class BGSProcessContext { public: BGSProcessParams &rParams; };
class TES { public: bool IsCellLoaded(TESObjectCELL *, bool); };
extern TES *tes_2;
class IAIWorldLocation {
public:
  virtual void Slot0();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual void IsInSameSpaceAs();
  virtual void GetRefDistanceSqFrom();
  virtual void IsRefAt();
  virtual float GetOrientation() const;
  virtual const NiPoint3 &GetLocationCoord() const;
  virtual TESObjectCELL *GetParentCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  virtual float GetOuterBoundRadius() const;
  virtual void GetRadius(); virtual void IsMobile();
  virtual bool GetPathingShouldOrientAtEnd() const;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  void DeleteThis() { delete this; }
  unsigned int IncRef() { return RefCount.IncRef(); }
  unsigned int DecRef() { return RefCount.DecRef(); }
  BSIntrusiveRefCounted RefCount;
  char startData[0x48 - 0xc];
  BSPathingGoal Goal;
  char requestAttributes[0x140 - 0x98];
};
extern void *operator_new(size_t);
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  static void *operator new(size_t size) { return operator_new(size); }
};
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *self, unsigned int arg0);
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
public:
  void DeleteThis() { BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1); }
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned int uiPrevious;
  MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) {
    etMemContextS = auiContext;
  }
  ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }
extern bool Actor_GetCurrentPathingRequest(Actor const *self,
                          BSTSmartPointer<BSPathingRequest> &aspRetRequest);
extern bool Actor_IsWaitingOnPath(Actor const *self);
extern bool Actor_IsPathing(Actor const *self);
class BSPathingAvoidNodeArray;
extern void Actor_BuildRequest_TESObjectCELL(Actor *self,
                          const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          NiPoint3 const &aGoalLocation, TESObjectCELL *apCell,
                          TESWorldSpace *apWorldSpace, float afTargetRadius,
                          BSPathingAvoidNodeArray *apAvoidNodes,
                          bool bWalkingExitsOnly);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *self,
                          const BSTSmartPointer<BSPathingRequest> &aspRequest);
template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
struct SandBoxTarget;
struct SandboxFurnitureInfo;
extern const float BSPathingRequest_fDefaultActorRadiusC;
class BGSProcedureSandboxExecState {
public:
  virtual ~BGSProcedureSandboxExecState();
  int eState;
  BSTArray<SandBoxTarget> PotentialTargets;
  BSTArray<SandboxFurnitureInfo> PotentialFurnitures;
  const IAIWorldLocation *pLocation;
  const PackageTarget *pAllowedTargets;
  BSTSmartPointer<BSPathingRequest> spPathRequest;
  BSTSmartPointer<BSActorPathingMessageQueue> spPathToFurnitureQueue;
  int iNumPendingPathRequests;
private:
  void ReleaseReservations();
protected:
  bool UpdateIsActorAtLocation(Actor &);
  bool MoveToNextLocation(Actor &);
  void ProcessLow(BGSProcessContext &);
};

// src: PC_PDB_2019 0x1406f5ad0
void BGSProcedureSandboxExecState::ProcessLow(BGSProcessContext &arContext) {
  Actor &actor = arContext.rParams.rProcessingActor;
  if (spPathRequest) {
    BSTSmartPointer<BSPathingRequest> spcurrentRequest;
    Actor_GetCurrentPathingRequest(&actor, spcurrentRequest);
    if ((spPathRequest != spcurrentRequest || !Actor_IsPathing(&actor)) && !Actor_IsWaitingOnPath(&actor))
      spPathRequest.Reset();
  }
  switch (eState) {
    case 0:
      if (!Actor_IsPathing(&actor)) eState = 1;
      break;
    case 1:
    case 2:
      eState = 3;
    case 3:
      if (pLocation && !spPathRequest) {
        float radius = NiMax(pLocation->GetOuterBoundRadius(), BSPathingRequest_fDefaultActorRadiusC);
        if (!UpdateIsActorAtLocation(actor)) {
          if (actor.GetSitSleepState())
            actor.StopInteractingQuick(true, true, true);
          ReleaseReservations();
          MoveToNextLocation(actor);
          TESObjectCELL *parent = actor.parentCell;
          TESObjectCELL *cell = pLocation->GetParentCell();
          if (parent && parent == cell && !tes_2->IsCellLoaded(parent, false)) {
            float heading = pLocation->GetPathingShouldOrientAtEnd() ? pLocation->GetOrientation() : actor.GetHeading();
            actor.WarpTo(pLocation->GetLocationCoord(), heading, 0.0f, cell, pLocation->GetWorldSpace(), false, false, false);
          } else {
            MemoryContextScope context(0x4a);
            spPathRequest = new PathingRequest;
            Actor_BuildRequest_TESObjectCELL(&actor, spPathRequest, pLocation->GetLocationCoord(), pLocation->GetParentCell(), pLocation->GetWorldSpace(), radius, 0, false);
            BSPathingLocation &goal = spPathRequest->Goal.Location;
            goal.uiClientData &= ~1;
            goal.uiClientData |= 2;
            Actor_SetPathfindingGoal_BSTSmartPointer(&actor, spPathRequest);
          }
        }
      }
      break;
    case 4:
      spPathToFurnitureQueue.Reset();
      iNumPendingPathRequests = 0;
      eState = 2;
      break;
  }
}
}   // namespace ns_BGSProcedureSandboxExecState_ProcessLow

// @f4 0x1406f6280  shared/ai/BGSProcedureSandbox.cpp:428
namespace ns_BGSProcedureSandboxExecState_MoveToNextLocation {
extern unsigned BSUntypedPointerHandle_21_5_hNull;

class Actor;
class AIProcess;
class BGSKeyword;
class BGSPrimitive;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *p) : m_pObject(p) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      if (apObject)
        apObject->IncRefCount();
      T *pOld = m_pObject;
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(const ObjectRefHandle &aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
  BGSPrimitive *GetPrimitive() const throw();
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *pExtraList;
};
class AIProcess {
public:
  void SetSandboxLocation(const class IAIWorldLocation *apLocation) throw();
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x108];
  AIProcess *currentProcess;
};

class IAIWorldLocation {
public:
  virtual void Method0();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual void IsInSameSpaceAs();
  virtual void GetRefDistanceSqFrom();
  virtual void IsRefAt();
  virtual void GetOrientation();
  virtual void GetLocationCoord();
  virtual void GetParentCell();
  virtual void GetWorldSpace();
  virtual void GetOuterBoundRadius();
  virtual float GetRadius() const;
  virtual void IsMobile();
  virtual void GetPathingShouldOrientAtEnd();
  virtual void GetPreferSoftPathing();
  virtual void GetPathingOrientAtEndTolerance();
  virtual void GetWorldLocation();
  virtual void IsSpherical();
  virtual ObjectRefHandle GetRefHandle() const;
};
class BGSAIWorldLocationPrimitive : public IAIWorldLocation {
public:
  static BGSAIWorldLocationPrimitive *
  Allocate(const NiPointer<TESObjectREFR> &aspRef) throw();
};
class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *
  Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius) throw();
};
class BGSAIWorldLocationFactory {
public:
  static void DestroySafe(const IAIWorldLocation *apLoc) throw();
};
extern float AITimer_fTimer;

class BGSProcedureSandboxExecState {
public:
  void *vftable;
  int eState;
  char PotentialTargets[0x18];
  char PotentialFurnitures[0x18];
  const IAIWorldLocation *pLocation;
  char data1[0xa0 - 0x48];
  struct AITimeStamp {
    float value;
  } NextTimeToChangeLocations;
  char data2[0xe8 - 0xa4];
  bool bMightHaveNextLocation;

protected:
  bool MoveToNextLocation(Actor &arActor);
};

// src: PC_PDB_2019 0x1406f6280
bool BGSProcedureSandboxExecState::MoveToNextLocation(Actor &arActor) {
  bool bMoved = false;
  if (bMightHaveNextLocation && pLocation) {
    BSPointerHandleSmartPointer<TESObjectREFR> sploc(pLocation->GetRefHandle());
    if (sploc) {
      if (!(NextTimeToChangeLocations.value - AITimer_fTimer > 0)) {
        TESObjectREFR *pNext = sploc->pExtraList->GetLinkedRef(0, true);
        if (pNext && pNext != sploc) {
          const IAIWorldLocation *pNewLoc;
          if (pNext->pExtraList->GetPrimitive())
            pNewLoc = BGSAIWorldLocationPrimitive::Allocate(
                pNext);
          else
            pNewLoc = BGSAIWorldLocationRefRadius::Allocate(
                pNext, pLocation->GetRadius());
          BGSAIWorldLocationFactory::DestroySafe(pLocation);
          pLocation = pNewLoc;
          if (arActor.currentProcess)
            arActor.currentProcess->SetSandboxLocation(pNewLoc);
          bMoved = true;
        } else {
          bMightHaveNextLocation = false;
        }
      }
    }
  }
  return bMoved;
}
}   // namespace ns_BGSProcedureSandboxExecState_MoveToNextLocation

// @f4 0x1406f67c0  shared/ai/BGSProcedureSandbox.cpp:1801
namespace ns_BGSProcedureSandboxExecState_UpdateIsActorAtLocation {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}


    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

// src: RTTI (BSHandleRefObject: the reference count of a form; the low 10 bits hold the references)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
class TESFileArray;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t pad30[0xc0 - 0x30];
    NiPoint3 kAngle;            // c0  (OBJ_REFR data)
    float fUnknownCC;           // cc
    NiPoint3 kLocation;         // d0
    float fUnknownDC;           // dc
    uint8_t padE0[0x110 - 0xe0];
};


// src: PC_PDB_2019 (FLY_STATE)
enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_PERCHING = 5
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; the fly state is bits 14 to 16 of the first flags)
class ActorState
{
public:
    virtual ~ActorState();

    // src: reasoned name (in the air: any fly state but none and perching)
    bool IsFlying() const
    {
        FLY_STATE eFlyState = static_cast<FLY_STATE>(uiFlyState);
        return eFlyState != FLY_STATE_NONE && eFlyState != FLY_STATE_PERCHING;
    }

    uint32_t uiMoveMode : 14;   // 08
    uint32_t uiFlyState : 3;    // 08
    uint32_t uiLifeState : 4;   // 08
    uint32_t uiFlags0C;         // 0c
};

class AIProcess;

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128; pCurrentProcess at 300)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsInSittingSleepingState(bool abIgnoreSleep);  // src: PC_PDB_2019 0x140d79b00
    float GetFloatHeight() const;                       // src: PC_PDB_2019 0x140d86820
    bool IsTryingToEnterFurniture() const;              // src: PC_PDB_2019 0x140da8850

    uint8_t pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;     // 300
};


// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};


// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e75370 (AIProcess::GetOccupiedFurniture; its decorated name is not in the symbol map)
    BSPointerHandle<TESObjectREFR> GetCurrentFurniture() const;
};

extern float AITimer_fTimer;  // the current AI time

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    // src: reasoned name (the current AI time plus a delay)
    void SetTime(float afDelay) { fTime = AITimer_fTimer + afDelay; }

    float fTime;
};

// src: PC_PDB_2019 (IAIWorldLocation; the names of the virtual functions used here are reasoned)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone() const; virtual void RecycleChildren() const; virtual void IsInSameSpaceAs() const;
    virtual void GetRefDistanceSqFrom() const;
    virtual bool IsRefAtLocation(const TESObjectREFR* apRef) const;     // 05
    virtual void GetOrientation() const;
    virtual const NiPoint3& GetLocation() const;                        // 07
    virtual void GetParentCell() const; virtual void GetWorldSpace() const; virtual void Virtual0A() const;
    virtual void Virtual0B() const; virtual void Virtual0C() const; virtual void Virtual0D() const;
    virtual void Virtual0E() const; virtual void Virtual0F() const; virtual void GetWorldLocation() const;
    virtual bool UseHeightLimits() const;                               // 11
};

// src: PC_PDB_2019 (BGSProcedureSandboxExecState; 0xf0 bytes, only the members used here)
class BGSProcedureSandboxExecState
{
public:
    virtual ~BGSProcedureSandboxExecState();

protected:
    bool UpdateIsActorAtLocation(Actor& arActor);

public:
    uint8_t pad08[0x40 - 0x08];
    const IAIWorldLocation* pLocation;      // 40
    uint8_t pad48[0xa8 - 0x48];
    AITimeStamp AtLocationLongEnough;       // a8
    int32_t iIdleMarkers;                   // ac
    float HeightUp;                         // b0
    float HeightDown;                       // b4
};

extern const float real_3f800000;  // 1.0f

// src: PC_PDB_2019 0x1406f67c0
bool BGSProcedureSandboxExecState::UpdateIsActorAtLocation(Actor& arActor)
{
    AIProcess* pProcess = arActor.pCurrentProcess;
    NiPointer<TESObjectREFR> spfurn;
    if ((arActor.IsTryingToEnterFurniture() || arActor.IsInSittingSleepingState(false)) && pProcess)
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pProcess->GetCurrentFurniture(), spfurn);

    bool bActorAtLocation = pLocation->IsRefAtLocation(&arActor);
    bool bFurnitureAtLocation = spfurn && pLocation->IsRefAtLocation(spfurn);
    bool bAtLocation = bActorAtLocation || bFurnitureAtLocation;
    if (bAtLocation && pLocation->UseHeightLimits() && !arActor.IsFlying() && !(arActor.GetFloatHeight() > 0.0f))
    {
        const NiPoint3& rLocation = pLocation->GetLocation();
        float fDelta = arActor.kLocation.z - rLocation.z;
        if (fDelta > HeightUp || !(fDelta >= HeightDown))
        {
            bAtLocation = false;
            if (spfurn && bFurnitureAtLocation)
            {
                fDelta = spfurn->kLocation.z - rLocation.z;
                if (!(fDelta > HeightUp) && fDelta >= HeightDown)
                    bAtLocation = true;
            }
        }
    }
    if (!bAtLocation)
        AtLocationLongEnough.SetTime(real_3f800000);
    return bAtLocation;
}
}   // namespace ns_BGSProcedureSandboxExecState_UpdateIsActorAtLocation

// @f4 0x1406f6970  shared/ai/BGSProcedureSandbox.cpp:785
namespace ns_BGSProcedureSandboxExecState_ForgetTargetAndPickProcedure {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESFile;
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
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
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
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

class Actor;
class BGSProcessContext;
class PackageTarget;
class IAIWorldLocation;
class BSPathingRequest;
class BSActorPathingMessageQueue;
class SandboxFurnitureInfo;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BGSSandbox {
    enum PROCEDURE : int;
    enum STATE : int;
}
class SandBoxTarget {
public:
    ObjectRefHandle hTarget; // name inferred
    BGSSandbox::PROCEDURE eProcedure; // name inferred
    int uiUnknown08; // meaning unknown
    unsigned int uiUnknown0C; // meaning unknown
    unsigned int uiUnknown10; // meaning unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BGSPackageDataRef : public IAIWorldLocationHandle, public IPackageData {
public:
    const char* pName; // inferred from string initialization
    PackageTarget* pTarget; // inferred from constructor
};

template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class AITimeStamp {
public:
    float fTime; // name inferred
};

class BGSProcedureSandboxExecState : public BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState> {
protected:
    BGSSandbox::STATE eState;
    BSTArray<SandBoxTarget> PotentialTargets;
    BSTArray<SandboxFurnitureInfo> PotentialFurnitures;
    const IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    BSTSmartPointer<BSPathingRequest> spPathRequest;
    BSTSmartPointer<BSActorPathingMessageQueue> spPathToFurnitureQueue;
    int iNumPendingPathRequests;
    unsigned int uiBitFlag;
    BGSSandbox::PROCEDURE eProcedure;
    IProcedureTreeExecState* pProcedureExecState;
    BGSPackageDataRef TargetWrapper;
    float fProcedureDuration;
    float fLastTimeChanged;
    AITimeStamp NextTimeToChangeLocations;
    AITimeStamp NextTimeToScanWorld;
    AITimeStamp AtLocationLongEnough;
    int iIdleMarkers;
    float HeightUp;
    float HeightDown;
    ObjectRefHandle hCurrentTargetObject;

    unsigned int PickProcedure(BGSProcessContext&, Actor&, bool, unsigned int, bool);
    bool ForgetTargetAndPickProcedure(BGSProcessContext&, Actor&);
};

// src: PC_PDB_2019 0x1406f6970
bool BGSProcedureSandboxExecState::ForgetTargetAndPickProcedure(BGSProcessContext& arContext, Actor& arActor)
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCurrentTargetObject, sptarget);
    if (sptarget) {
        const int64_t count = PotentialTargets.size;
        for (int64_t i = 0; i < count; ++i) {
            SandBoxTarget& target = static_cast<SandBoxTarget*>(PotentialTargets.data)[i];
            if (target.hTarget.uiHandle == hCurrentTargetObject.uiHandle)
                target.uiUnknown08 = 0;
        }
    }
    return PickProcedure(arContext, arActor, false, ~0u, false) != ~0u;
}
}   // namespace ns_BGSProcedureSandboxExecState_ForgetTargetAndPickProcedure

// @f4 0x1406f96a0  shared/ai/BGSProcedureSandbox.cpp:2011
namespace ns_BGSProcedureSandboxExecState_InitLoadGame {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BSTArrayBase_ctor(BSTArrayBase* array);

inline void* AllocateMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// The reference-counted part of a reference.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    void* formFields[3];
};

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
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// A reference handle (index and age bits).
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }
    template <class U>
    BSPointerHandle(const BSPointerHandle<U>& other) { this->handle = other.handle; }
};

class Actor;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ActorHandle GetMarkerUser(uint32_t marker, bool includeDead) const;
    bool SetMarkerReserved(uint32_t marker, Actor* user, bool reserved, bool force);
    uint32_t SetFirstFreeMarkerReserved(Actor* user, bool force);
};

class Actor : public TESObjectREFR
{
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// One slot of the global handle table: the age and in-use bits, and the referenced object's handle base.
struct HandleEntry
{
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer)
{
    uint32_t value = handle.handle;
    if (value == 0) {
        pointer = 0;
        return false;
    }

    uint32_t index = value & 0x1fffff;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    pointer = entry.object ? static_cast<T*>(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (pointer->refCount >> 11) == index)
        return true;

    handle.handle = 0;
    pointer = 0;
    return false;
}

// A reference pointer filled from a handle that is only read.
struct SmartPtr : public NiPointer<TESObjectREFR>
{
    using NiPointer<TESObjectREFR>::operator=;
};

// Looks up a handle without clearing it when it is stale.
inline bool ResolveHandle(const uint32_t* handle, SmartPtr& pointer)
{
    uint32_t value = *handle;
    if (value == 0) {
        pointer = 0;
        return false;
    }

    uint32_t index = value & 0x1fffff;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    pointer = entry.object ? static_cast<TESObjectREFR*>(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (pointer->refCount >> 11) == index)
        return true;

    pointer = 0;
    return false;
}
// Load buffer flag and actor accessors.
class BGSLoadFormData
{
public:
    Actor* GetActor();

    void* form;
    void* reserved08;
    TESForm* pForm;
    void* reserved18;
    uint16_t flags;

    bool IsReferenceRestored() const { return (static_cast<uint8_t>(flags >> 5) & 1) != 0; }
};


class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class IAITarget
{
public:
    virtual void Reserved00();
};

enum PACK_TARG_TYPE
{
    PACK_TARG_REFERENCE = 0
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE type);
    void SetTargReference(ObjectRefHandle reference);
};

class BGSPackageDataRef : public IAITarget
{
public:
    void* reserved08;
    void* NameAndFlags;
    PackageTarget* target;
};

class IAIWorldLocation
{
public:
    virtual void Reserved00();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void* GetSecondaryLocation() const;
    virtual void* GetPrimaryLocation() const;
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void ReservedA0();
    virtual void ReservedA8();
    virtual void ReservedB0();
    virtual void ReservedB8();
    virtual void ReservedC0();
    virtual void ReservedC8();
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);
};

class BGSAIWorldLocationFactory
{
public:
    static void DestroySafe(const IAIWorldLocation* location);
};

class IProcedureTreeExecState
{
public:
    virtual void Reserved00();
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    void SetExternalTarget(IAITarget* target);
};

// Array storage that starts in the object and moves to the heap when it grows.
struct SmallArrayAllocator
{
    uint32_t capacity;
    union {
        void* heapItems;
        uint8_t localItems[0x18];
    };
};

// Reader/writer lock: the writing thread and the lock count.
struct BSReadWriteLock
{
    BSReadWriteLock() : writerThread(0), lockValue(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockValue;
};

struct MessageArray
{
    MessageArray()
    {
        allocator.capacity = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue() : refCount(0)
    {
    }

    volatile long refCount;
    MessageArray messages;
    BSReadWriteLock lock;
};

void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* queue, uint32_t flags);


class QueuePointer
{
public:
    void operator=(BSActorPathingMessageQueue* queue)
    {
        BSActorPathingMessageQueue* previous = object;
        if (queue != previous) {
            if (queue)
                _InterlockedIncrement(&queue->refCount);
            object = queue;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                BSActorPathingMessageQueue_scalar_deleting_dtor(previous, 1);
        }
    }

    BSActorPathingMessageQueue* object;
};

struct SandBoxTarget
{
    uint32_t kind;
    uint32_t type;
    uint32_t iBaseScore;
    uint32_t reserved0C;
    uint32_t iCachedScore;
};

struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase
{
    SandBoxTarget& operator[](uint32_t index) { return static_cast<SandBoxTarget*>(data)[index]; }

    void RemoveFast(uint32_t index)
    {
        const uint32_t count = 1;
        const uint32_t following = size - index - count;
        const uint32_t moved = following < count ? following : count;
        MoveItems(data, index, size - moved, moved, sizeof(SandBoxTarget));
        size -= count;
    }
};

struct AITimeStamp
{
    float time;
};

extern float real_ff7fffff;

class BSPathingRequest;
class BGSProcedureSandboxExecState : public IProcedureTreeExecState
{
public:
    // src: PC_PDB_2019 0x1406f96a0
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    int32_t eState;
    SandBoxTargetArray PotentialTargets;
    uint8_t PotentialFurnitures[0x18];
    IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    BSPathingRequest* spPathRequest;
    QueuePointer spPathToFurnitureQueue;
    int32_t iNumPendingPathRequests;
    uint32_t uiBitFlag;
    int32_t eProcedure;
    IProcedureTreeExecState* pProcedureExecState;
    BGSPackageDataRef TargetWrapper;
    float fProcedureDuration;
    float fLastTimeChanged;
    AITimeStamp NextTimeToChangeLocations;
    AITimeStamp NextTimeToScanWorld;
    AITimeStamp AtLocationLongEnough;
    int32_t iIdleMarkers;
    float HeightUp;
    float HeightDown;
    ObjectRefHandle hCurrentTargetObject;
    uint8_t cCurrentTargetMarker;
    ObjectRefHandle hPrevTargetObject;
    uint32_t iActivityStartDay;
    float fActivityStartHour;
    float fActivityDuration;
    float fEnergy;
    float fMinWanderDist;
    int32_t eActivity;
    uint8_t ucProcedureWeight[7];
    bool bStarted;
    bool bShouldPickNewProcedure;
};

// Restores the sandbox state after a load: drops targets that cannot be restored, re-reserves the furniture
// marker the actor was using, and re-initialises the world location.
void BGSProcedureSandboxExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* actor = apLoadGameBuffer->GetActor();
    int32_t targetCount = PotentialTargets.size;
    int32_t index = 0;
    void* queueMemory = AllocateMemory(sizeof(BSActorPathingMessageQueue));
    spPathToFurnitureQueue = new (queueMemory) BSActorPathingMessageQueue;
    iNumPendingPathRequests = 0;
    bool targetLost = false;
    while (index < targetCount) {
        SandBoxTarget& target = PotentialTargets[index];
        bool keep = true;
        if (target.kind == 0) {
            switch (target.type) {
            case 2:
            case 4:
                break;
            default:
                keep = false;
                break;
            }
        }
        if (!keep) {
            PotentialTargets.RemoveFast(index);
            --targetCount;
            targetLost = true;
        } else {
            ++index;
        }
    }

    NiPointer<TESObjectREFR> spcurrentTargetObject;
    BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(hCurrentTargetObject, spcurrentTargetObject);
    if (!apLoadGameBuffer->IsReferenceRestored() && spcurrentTargetObject) {
        ActorHandle ahuser = spcurrentTargetObject->GetMarkerUser(cCurrentTargetMarker, false);
        const ObjectRefHandle userHandle(ahuser);
        SmartPtr spuser;
        ResolveHandle(&userHandle.handle, spuser);
        if (spuser) {
            if (spuser != actor) {
                const uint32_t marker = spcurrentTargetObject->SetFirstFreeMarkerReserved(actor, false);
                if (marker == 0xffffffff)
                    targetLost = true;
                else
                    cCurrentTargetMarker = static_cast<uint8_t>(marker);
            }
        } else {
            spcurrentTargetObject->SetMarkerReserved(cCurrentTargetMarker, actor, true, false);
        }
    }

    PackageTarget* packageTarget = TargetWrapper.target;
    packageTarget->SetTargType(PACK_TARG_REFERENCE);
    packageTarget->SetTargReference(hCurrentTargetObject);
    if (!targetLost && spcurrentTargetObject) {
        switch (eProcedure) {
        case 0:
            static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetExternalTarget(&TargetWrapper);
            break;
        case 1:
            static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetExternalTarget(&TargetWrapper);
            break;
        case 3:
            static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetExternalTarget(&TargetWrapper);
            break;
        case 6:
            static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetExternalTarget(&TargetWrapper);
            break;
        }
    } else {
        eProcedure = -1;
        fProcedureDuration = 0.0f;
        hCurrentTargetObject = BSUntypedPointerHandle_21_5_hNull;
        cCurrentTargetMarker = 0xff;
        bShouldPickNewProcedure = true;
        if (targetLost) {
            AITimeStamp nextScan;
            nextScan.time = real_ff7fffff;
            NextTimeToScanWorld = nextScan;
        }
    }

    if (pLocation && !pLocation->GetPrimaryLocation() && !pLocation->GetSecondaryLocation()) {
        BGSAIWorldLocationFactory::DestroySafe(pLocation);
        pLocation = 0;
    }
    if (pLocation)
        pLocation->InitLoadGame(apLoadGameBuffer);
    pAllowedTargets = 0;
}
}   // namespace ns_BGSProcedureSandboxExecState_InitLoadGame

// @f4 0x1406fa940  shared/ai/BGSProcedureSandbox.cpp:657
namespace ns_BGSProcedureSandboxExecState_ReleaseReservations {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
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

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}



extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // the process lists

// The flag at offset 0x100d of the process lists is not in the shared headers yet.
inline bool QProcessListsFlag(const ProcessLists* apLists)
{
    return *(reinterpret_cast<const bool*>(apLists) + 0x100d);
}

class BGSProcedureSandboxExecState
{
private:
    void ReleaseReservations();

    // The reserved marker's reference (offset 0xb8) and marker index (offset 0xbc) are not in the shared headers yet.
    BSPointerHandle<TESObjectREFR>& QReservedRef() { return *reinterpret_cast<BSPointerHandle<TESObjectREFR>*>(this + 0xb8); }
    unsigned char& QMarkerIndex() { return *(reinterpret_cast<unsigned char*>(this) + 0xbc); }
};

// src: PC_PDB_2019 0x1406fa940
void BGSProcedureSandboxExecState::ReleaseReservations()
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler || !QProcessListsFlag(BSTSingletonSDMBase_pinstanceS_TESDataHandler))
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(QReservedRef(), sptarget);
        if (sptarget)
            sptarget->SetMarkerReserved(QMarkerIndex(), 0, false, false);
    }
    QReservedRef() = BSUntypedPointerHandle_21_5_hNull;
    QMarkerIndex() = 0xff;
}
}   // namespace ns_BGSProcedureSandboxExecState_ReleaseReservations

// @f4 0x1406faa00  shared/ai/BGSProcedureSandbox.cpp:1719
namespace ns_BGSProcedureSandboxExecState_ScanWorld {
extern unsigned BSUntypedPointerHandle_21_5_hNull;

class TESFurniture;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      if (apObject)
        apObject->IncRefCount();
      T *pOld = m_pObject;
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectCELL {
public:
  bool IsInterior() const { return (cellFlags & 1) != 0; }
  TESWorldSpace *GetWorldSpace() const {
    return IsInterior() ? 0 : pWorldSpace;
  }
  char form[0x40];
  unsigned char cellFlags;
  char cellData[0xc8 - 0x41];
  TESWorldSpace *pWorldSpace;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};

class BSActorPathingMessageQueue;
class MemoryManager;
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
extern void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned) throw();
class BSActorPathingMessageQueue {
public:
  long refs;

  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                         0, false);
  }
  struct Messages {
    unsigned capacity;
    __declspec(align(8)) char localMessages[24];
    BSTArrayBase count;
    Messages() : capacity(0x80000000) { BSTArrayBase_ctor(&count); }
  } MessagesA;
  struct QueueLock : BSSpinLock {
    QueueLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } MessagesALock;
  BSActorPathingMessageQueue() : refs(0), MessagesALock() {}
};
static_assert(sizeof(BSActorPathingMessageQueue) == 56, "Queue size");
struct QueuePtr {
  BSActorPathingMessageQueue *ptr;
  void operator=(BSActorPathingMessageQueue *p) {
    BSActorPathingMessageQueue *old = ptr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refs);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refs))
        BSActorPathingMessageQueue_scalar_deleting_dtor(old, 1);
    }
  }
};
class IAIWorldLocation {
public:
  virtual void Method0();
  virtual void Method1();
  virtual void Method2();
  virtual void Method3();
  virtual void Method4();
  virtual void Method5();
  virtual void Method6();
  virtual const NiPoint3 &GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  virtual float GetRadius() const;
  virtual void Method11();
  virtual void Method12();
  virtual void Method13();
  virtual void Method14();
  virtual void Method15();
  virtual void Method16();
  virtual bool IsUnbounded() const;
};

extern void TESObjectREFR_SetTargeted(TESObjectREFR *, bool) throw();
struct SandBoxTarget {
  SandBoxTarget(int procedure)
      : eProcedure(procedure), iBaseScore(1), iFurnitureIndex(~0u),
        iCachedScore(0) {
    NiPointer<TESObjectREFR> ref;
    RefManager::GetSmartPointer(hTarget, ref);
    if (ref)
      TESObjectREFR_SetTargeted(ref, true);
  }
  ObjectRefHandle hTarget;
  int eProcedure;
  int iBaseScore;
  unsigned iFurnitureIndex;
  int iCachedScore;
};

struct BSPathingRequest {
  virtual ~BSPathingRequest();
  long uiRefCount;
};
struct SandboxFurnitureInfo {
  unsigned handle;
  BSPathingRequest *request;
  char info[0x40];
  ~SandboxFurnitureInfo() {
    BSPathingRequest *p = request;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      delete p;
  }
};
template <class T>
class SandboxArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  __forceinline void Clear() {
    if (data) {
      T *p = static_cast<T *>(data);
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  __forceinline void AddUnique(const T &item) {
    unsigned idx = ~0u;
    for (unsigned i = 0; i < size && idx == ~0u; ++i) {
      if ((*this)[i].hTarget.iBits == item.hTarget.iBits &&
          (*this)[i].eProcedure == item.eProcedure)
        idx = i;
    }
    if (idx == ~0u) {
      unsigned cap = capacity;
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      unsigned next = AddUninitialized(functor, cap, sizeof(T));
      if (next != ~0u)
        new (static_cast<T *>(data) + next) T(item);
    }
  }
};
class TESQuest;
class BSPathingLocation {
public:
  BSPathingLocation() throw();
  ~BSPathingLocation() throw();
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  char location[0x30];
};
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const NiPoint3 &,
                                        TESObjectCELL *) throw();
  BSPathingLocation MakePathingLocation(const NiPoint3 &,
                                        TESWorldSpace *) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern float fSandBoxSearchRadius_uValue_str, fMinSandboxRescanSeconds_uValue_str, fMaxSandboxRescanSeconds_uValue_str, AITimer_fTimer;
extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern bool BGSAIOperationsMeter_CheckPermissionForEnumRefs(BGSAIOperationsMeter *) throw();
extern void BGSAIOperationsMeter_LogEnumRefs(BGSAIOperationsMeter *) throw();
extern float BSRandom_Float(float, float) throw();
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
typedef bool (*EnumRef)(TESObjectREFR *, __int64);
extern void BGSLoadedReferenceCollection_EnumIdleMarkersCloseToPoint(BGSLoadedReferenceCollection *, const NiPoint3 &,
                          float, EnumRef, __int64) throw();
extern void BGSLoadedReferenceCollection_EnumFurnitureCloseToPoint(BGSLoadedReferenceCollection *, const NiPoint3 &,
                          float, EnumRef, __int64) throw();
extern void TESObjectREFR_SetTargeted(TESObjectREFR *, bool) throw();
class PackageTarget;
class BSPathingRequest;
class IProcedureTreeExecState;
class BGSProcedureSandboxExecState {
public:
  void *vftable;
  int eState;
  SandboxArray<SandBoxTarget> PotentialTargets;
  SandboxArray<SandboxFurnitureInfo> PotentialFurnitures;
  const IAIWorldLocation *pLocation;
  PackageTarget* pAllowedTargets;
  BSPathingRequest* spPathRequest;
  QueuePtr spPathToFurnitureQueue;
  int iNumPendingPathRequests;
  unsigned uiBitFlag;
  bool TestFlag(unsigned bit) const { return ((uiBitFlag >> bit) & 1) != 0; }
  int eProcedure;
  IProcedureTreeExecState* pProcedureExecState;
  char TargetWrapper[32];
  float fProcedureDuration, fLastTimeChanged;
  struct AITimeStamp {
    float value;
    AITimeStamp(float v) : value(v) {}
  };
  AITimeStamp NextTimeToChangeLocations, NextTimeToScanWorld,
      AtLocationLongEnough;
  int iIdleMarkers;
  float HeightUp, HeightDown;
  ObjectRefHandle hCurrentTargetObject;
  unsigned char cCurrentTargetMarker;
  ObjectRefHandle hPrevTargetObject;
  unsigned iActivityStartDay;
  float fActivityStartHour, fActivityDuration, fEnergy, fMinWanderDist;
  int eActivity;
  unsigned char ucProcedureWeight[7];
  bool bStarted, bShouldPickNewProcedure, bChair, bBed, bWanderPreferred,
      bMightHaveNextLocation, bReservationWasStolen, bUseOwnedOnly,
      bSceneFiller;

protected:
  static bool EvaluateReferenceforUse(TESObjectREFR *, __int64);

private:
  void ScanWorld(Actor &, TESQuest *, bool);
};
struct ScanContext {
  Actor *actor;
  TESQuest *quest;
  BGSProcedureSandboxExecState *state;
  void *allowed;
  float radius;
  BSPathingLocation *packageLoc;
  const IAIWorldLocation *filter;
};
// src: PC_PDB_2019 0x1406faa00
void BGSProcedureSandboxExecState::ScanWorld(Actor &arActor, TESQuest *apQuest,
                                             bool abInitializingProcedure) {
  PotentialTargets.Clear();
  PotentialFurnitures.Clear();
  spPathToFurnitureQueue = new BSActorPathingMessageQueue();
  iNumPendingPathRequests = 0;
  bChair = false;
  bBed = false;
  if (eState == 4)
    eState = 1;
  TESObjectCELL *cell = pLocation->GetCell();
  TESWorldSpace *world = pLocation->GetWorldSpace();
  NiPoint3 packageLoc = pLocation->GetLocation();
  float radius = pLocation->GetRadius();
  if (!(radius > 0))
    radius = fSandBoxSearchRadius_uValue_str;
  if (!cell || !cell->IsInterior())
    cell = 0;
  BSPathingLocation *path = 0;
  BSPathingLocation center;
  if (abInitializingProcedure) {
    path = &center;
    if (cell)
      center = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(packageLoc, cell);
    else
      center = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(packageLoc, world);
  }
  const IAIWorldLocation *pfilter = pLocation->IsUnbounded() ? 0 : pLocation;
  ScanContext context;
  context.actor = &arActor;
  context.quest = apQuest;
  context.state = this;
  context.allowed = pAllowedTargets;
  context.radius = radius;
  context.packageLoc = path;
  context.filter = pfilter;
  if (abInitializingProcedure || BGSAIOperationsMeter_CheckPermissionForEnumRefs(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter)) {
    BGSAIOperationsMeter_LogEnumRefs(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter);
    float now = AITimer_fTimer;
    NextTimeToScanWorld = now + BSRandom_Float(fMinSandboxRescanSeconds_uValue_str, fMaxSandboxRescanSeconds_uValue_str);
    if (TestFlag(3))
      BGSLoadedReferenceCollection_EnumIdleMarkersCloseToPoint(pLoadedReferenceCollection, packageLoc, radius, EvaluateReferenceforUse,
                    reinterpret_cast<__int64>(&context));
    if ((TestFlag(4)) || (TestFlag(1)) || (TestFlag(6)))
      BGSLoadedReferenceCollection_EnumFurnitureCloseToPoint(pLoadedReferenceCollection, packageLoc, radius, EvaluateReferenceforUse,
                    reinterpret_cast<__int64>(&context));
  }
  if (uiBitFlag & 1)
    PotentialTargets.AddUnique(SandBoxTarget(2));
  if (TestFlag(5))
    PotentialTargets.AddUnique(SandBoxTarget(4));
}
}   // namespace ns_BGSProcedureSandboxExecState_ScanWorld

// @f4 0x1406fcf00  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureSandbox_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureSandbox : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureSandbox();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureSandbox_IProcedure_Create()
{
    return new BGSProcedureSandbox();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureSandbox_IProcedure_Create

// @f4 0x142a5ed80  shared/ai/BGSProcedureSandbox.cpp:151
namespace ns_init_bSandboxPathFailedDebug {
// src: PC_PDB_2019 0x142a5ed80: bSandboxPathFailedDebug. One definition, two functions: its dynamic initializer 0x142a5ed80 and its atexit
// destructor 0x142bbb790.
SettingT<INISettingCollection> bSandboxPathFailedDebug("bSandboxPathFailedDebug:AI", false);
}   // namespace ns_init_bSandboxPathFailedDebug

// @f4 0x142a5ede0  shared/ai/BGSProcedureSandbox.cpp:149
// src: PC_PDB_2019 0x142a5ede0: bSandboxSmoothPathDebug. One definition, two functions: its dynamic initializer 0x142a5ede0 and its atexit
// destructor 0x142bbb7d0.
SettingT<INISettingCollection> bSandboxSmoothPathDebug("bSandboxSmoothPathDebug:AI", false);

// @f4 0x142a5ee40  shared/ai/BGSProcedureSandbox.cpp:150
namespace ns_init_bSandboxStandingEnterDebug {
// src: PC_PDB_2019 0x142a5ee40: bSandboxStandingEnterDebug. One definition, two functions: its dynamic initializer 0x142a5ee40 and its atexit
// destructor 0x142bbb810.
SettingT<INISettingCollection> bSandboxStandingEnterDebug("bSandboxStandingEnterDebug:AI", false);
}   // namespace ns_init_bSandboxStandingEnterDebug

// @f4 0x142bbb790
// src: PC_PDB_2019 0x142a5ed80: bSandboxPathFailedDebug. One definition, two functions: its dynamic initializer 0x142a5ed80 and its atexit
// destructor 0x142bbb790.
SettingT<INISettingCollection> bSandboxPathFailedDebug("bSandboxPathFailedDebug:AI", false);

// @f4 0x142bbb7d0
namespace ns_atexit_bSandboxSmoothPathDebug {
// src: PC_PDB_2019 0x142a5ede0: bSandboxSmoothPathDebug. One definition, two functions: its dynamic initializer 0x142a5ede0 and its atexit
// destructor 0x142bbb7d0.
SettingT<INISettingCollection> bSandboxSmoothPathDebug("bSandboxSmoothPathDebug:AI", false);
}   // namespace ns_atexit_bSandboxSmoothPathDebug

// @f4 0x142bbb810
// src: PC_PDB_2019 0x142a5ee40: bSandboxStandingEnterDebug. One definition, two functions: its dynamic initializer 0x142a5ee40 and its atexit
// destructor 0x142bbb810.
SettingT<INISettingCollection> bSandboxStandingEnterDebug("bSandboxStandingEnterDebug:AI", false);

// @f4 0x142bbb850
// src: PC_PDB_2019 0x142a5ef40: fStandingEnterOnlyWeightMultiplier. One definition, two functions: its dynamic initializer 0x142a5ef40 and its atexit
// destructor 0x142bbb850.
SettingT<INISettingCollection> fStandingEnterOnlyWeightMultiplier("fStandingEnterOnlyWeightMultiplier:AI", 0.5f);
