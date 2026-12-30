// Functions of game/ai/combat/CombatState in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "BaseFormComponent.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x14108c560  game/ai/combat/CombatState.cpp:975
namespace ns_CombatUnreachableTarget_SaveGame {
// src: PC_PDB_2019 0x14108c560 (function name, parameter name)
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

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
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

// src: PDB 1.10.155 (members, SaveGame; the size, 0x28)
class CombatUnreachableTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSWorldLocation TargetLocation;
    float fDistance;
    AITimeStamp fTimeStamp;
};

// Saves the target the handle names (none when the handle is stale), where it was, how far away and when. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatUnreachableTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    TargetLocation.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fDistance, sizeof(fDistance), 0);
    fTimeStamp.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatUnreachableTarget_SaveGame

// @f4 0x14108c920  game/ai/combat/CombatState.cpp:95
namespace ns_CombatState_DoInitialUpdate {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};


class Actor
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    BSHandleRefObject refObj;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    ActorValueOwner avOwner;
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

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}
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

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* operator->() const { return m_pair.pObject; }
};

struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class ActorValue
{
public:
    Block64 blk00;
    Block64 blk40;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    ActorValueInfo* pConfidence;
};


class CombatController
{
public:
    Block64 blk00;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    ActorHandle hAttacker;
    unsigned int hTarget_iBits;
    Block64 blk70;
    Block64 blkb0;
    Block64 blkf0;
    Block64 blk130;
    unsigned long long unk170;
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

class CombatState
{
public:
    void DoInitialUpdate();
    void Update();

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    CombatController* pCombatController;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned int fPathStartedTimeStamp_fTimeStamp;
    bool bInitializing;
    bool bFleeing;
    unsigned char cStartingConfidence;
    unsigned char cCurrentConfidence;
};

// src: PC_PDB_2019 0x14108c920
void CombatState::DoInitialUpdate()
{
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    Update();
    ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
    float fConfidence = spattacker->avOwner.GetActorValue(*av.pConfidence);
    bInitializing = false;
    unsigned char cConfidence = static_cast<unsigned char>(static_cast<unsigned int>(fConfidence));
    cStartingConfidence = cConfidence;
    cCurrentConfidence = cConfidence;
}
}   // namespace ns_CombatState_DoInitialUpdate

// @f4 0x14108c9f0  game/ai/combat/CombatState.cpp:107
namespace ns_CombatState_Update {
// A reference-counted object.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.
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

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFile;

class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// A placed reference; the virtual functions are not named here.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual bool Unk04E();
};

class MagicItem;

// The second word of the actor's state flags; only the fields read here are listed.
struct ActorStateFlags {
    uint32_t unk00 : 11;
    uint32_t unk0b : 3;
    uint32_t unk0e : 4;
};

class Actor : public TESObjectREFR {
public:
    bool IsMeleeAttacking() const;
    bool IsCasting(MagicItem* apItem);
    bool IsIgnoringCombat() const;

    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    ActorStateFlags stateFlags; // +0x134
};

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

    T* m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied member by member.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aHandle) : Handle(aHandle) {}
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// The table of objects that handles point at.
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A cached object pointer, with the handle to look it up by when there is none.
template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject)
        , hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}
};

template <class T>
class CombatHandlePtr {
public:
    NiPointer<T> spObject;
    T* pObject;

    CombatHandlePtr(const CombatHandlePtrProxy<T>& aProxy)
    {
        if (aProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = aProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

class CombatController {
public:
    bool IsSearching() const;

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    BSPointerHandle<Actor> hAttacker;   // +0x68
    uint32_t hTarget_iBits;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pCurrentCombatStyle;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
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
    Actor* pAttacker;                   // +0x178

    CombatHandlePtrProxy<Actor> GetAttackerProxy() const { return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker); }
};

class CombatDialogueManager {
public:
    bool CheckDialogueTimer(CombatController* apController, int aeType, int aeSubtype, float afTime) const;
    bool StartDialogue(CombatController* apController, int aeType, int aeSubtype, bool abForce, float afTime) const;
    void SetDialogueTimer(CombatController* apController, int aeType, int aeSubtype, bool abForce, float afTime) const;
};
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;


class CombatThreatMap {
public:
    AITimeStamp GetLastUpdateTimeStamp() const { return LastUpdateTimeStamp; }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t ThreatMap_pTerminator;
    uint64_t unk28;
    uint64_t ThreatMap_pTable;
    uint64_t unk38;
    AITimeStamp LastUpdateTimeStamp; // +0x40
};
extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

class CombatUtilities {
public:
    static bool IsTargetIncapacitated(Actor* apTarget);
};

namespace BSRandom {
    float Float(float afMin, float afMax);
}

extern float AITimer_fTimer;
extern float AITimer_fLastTime;

extern SettingT<GameSettingCollection> fCombatTargetVisibilityGrowthRate;
extern SettingT<GameSettingCollection> fCombatTargetVisibilityDecayRate;
extern SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime;
extern SettingT<GameSettingCollection> fCombatThreatUpdateTimeMin;
extern SettingT<GameSettingCollection> fCombatThreatUpdateTimeMax;
extern SettingT<GameSettingCollection> fCombatDialogueTauntMinRetryTime;
extern SettingT<GameSettingCollection> fCombatDialogueTauntMaxRetryTime;

struct AITimer {
    float fStartTime;
    float fTimer;

    void Start(float afTimer)
    {
        fStartTime = AITimer_fTimer;
        fTimer = afTimer;
    }
    float GetElapsed() const { return AITimer_fTimer - fStartTime; }
    bool IsExpired() const { return GetElapsed() >= fTimer; }
};

// The storage of a BSTArray (allocator, then count).
struct CombatStateArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatState {
public:
    void Update();
    void UpdateThreatRatio();
    void UpdateAnticipatedThreats();
    void UpdateMissedThreats();

    CombatStateArray UnreachableTargetArray; // +0x00
    CombatController* pCombatController;  // +0x18
    bool bTargetDetected;  // +0x20
    bool bTargetLost;  // +0x21
    bool bTargetKnown;  // +0x22
    bool bTargetSuspected;  // +0x23
    bool bTargetInvestigated;  // +0x24
    bool bTargetConfirmed;  // +0x25
    bool bTargetLOS;  // +0x26
    bool bTarget360LOS;  // +0x27
    bool bTargetObstructed;  // +0x28
    int eTargetLOSLocation; // +0x2c
    float TargetLastSeenLocation[3]; // +0x30
    float TargetLastVisibleLocation[3]; // +0x3c
    AITimeStamp fTargetLastSeenTimeStamp; // +0x48
    AITimeStamp fTargetLastDetectedTimeStamp; // +0x4c
    AITimeStamp fTargetLastObstructedTimeStamp; // +0x50
    float fTargetVisibility;  // +0x54
    AITimeStamp fLastAttackTimeStamp; // +0x58
    AITimeStamp fLastAttackedTimeStamp; // +0x5c
    AITimeStamp fLastDamagedTimeStamp; // +0x60
    AITimeStamp fLastIncapacitatedTimeStamp; // +0x64
    AITimeStamp fPathStartedTimeStamp; // +0x68
    bool bInitializing;  // +0x6c
    bool bFleeing;  // +0x6d
    uint8_t cStartingConfidence;  // +0x6e
    uint8_t cCurrentConfidence;  // +0x6f
    float fThreatRatio;  // +0x70
    float fConfidenceModifier;  // +0x74
    float fContinuousDamageTaken;  // +0x78
    float fThreatScore;  // +0x7c
    CombatStateArray AnticipatedThreatArray; // +0x80
    CombatStateArray UnreachableLocations; // +0x98
    AITimer ThreatRatioUpdateTimer; // +0xb0
    AITimer ThreatUpdateTimer; // +0xb8
};

// src: PC_PDB_2019 0x14108c9f0
void CombatState::Update()
{
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttackerProxy());

    if (spattacker->stateFlags.unk0b - 2 > 3 || ((spattacker->stateFlags.unk0e - 6) & ~2) == 0) {
        float fRate = bTarget360LOS ? fCombatTargetVisibilityGrowthRate.uValue.f : -fCombatTargetVisibilityDecayRate.uValue.f;
        float fVisibility = fTargetVisibility + (AITimer_fTimer - AITimer_fLastTime) * fRate;
        fTargetVisibility = fVisibility > 1.0f ? 1.0f : (fVisibility >= 0.0f ? fVisibility : 0.0f);
    }

    if (CombatUtilities::IsTargetIncapacitated(spattacker)) {
        fLastIncapacitatedTimeStamp.fTimeStamp = AITimer_fTimer;
    }

    if (ThreatRatioUpdateTimer.IsExpired()) {
        UpdateThreatRatio();
        ThreatRatioUpdateTimer.Start(fCombatThreatRatioUpdateTime.uValue.f);
    }

    if (ThreatUpdateTimer.IsExpired()
        || (ThreatUpdateTimer.GetElapsed() >= fCombatThreatUpdateTimeMin.uValue.f
            && BSTSingletonSDMBase_pinstanceS_CombatThreatMap->GetLastUpdateTimeStamp().fTimeStamp > ThreatUpdateTimer.fStartTime)) {
        UpdateAnticipatedThreats();
        UpdateMissedThreats();
        ThreatUpdateTimer.Start(fCombatThreatUpdateTimeMax.uValue.f);
    }

    if (BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->CheckDialogueTimer(pCombatController, 3, 0x22, -1.0f)) {
        if (!pCombatController->IsSearching() && !bFleeing && !spattacker->Unk04E()
            && !CombatUtilities::IsTargetIncapacitated(spattacker) && !spattacker->IsMeleeAttacking()
            && !spattacker->IsCasting(nullptr) && !spattacker->IsIgnoringCombat()) {
            BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(pCombatController, 3, 0x22, false, -1.0f);
        } else {
            BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->SetDialogueTimer(pCombatController, 3, 0x22, false,
                BSRandom::Float(fCombatDialogueTauntMinRetryTime.uValue.f, fCombatDialogueTauntMaxRetryTime.uValue.f));
        }
    }
}
}   // namespace ns_CombatState_Update

// @f4 0x14108cf70  game/ai/combat/CombatState.cpp:236
namespace ns_CombatState_TargetChanged {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class DetectionState;
extern DetectionState *Actor_RequestDetectionState(Actor *self, Actor *apTarget, int aePriority);
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
};
extern NiPoint3 NiPoint3_ZERO;
class AITimeStamp {
public:
  float fTimeStamp;
  AITimeStamp() : fTimeStamp(-FLT_MAX) {}
};
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatState {
public:
  void TargetChanged();
  void UpdateDetection(Actor *apTarget, const DetectionState *apDetectionState);
  char UnreachableTargetArray[0x18];
  CombatController *pCombatController;
  bool bTargetDetected;
  bool bTargetLost;
  bool bTargetKnown;
  bool bTargetSuspected;
  bool bTargetInvestigated;
  bool bTargetConfirmed;
  bool bTargetLOS;
  bool bTarget360LOS;
  bool bTargetObstructed;
  int eTargetLOSLocation;
  NiPoint3 TargetLastSeenLocation;
  NiPoint3 TargetLastVisibleLocation;
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp fTargetLastDetectedTimeStamp;
  AITimeStamp fTargetLastObstructedTimeStamp;
  float fTargetVisibility;
};

// src: PC_PDB_2019 0x14108cf70
void CombatState::TargetChanged() {
  bTargetDetected = false;
  bTargetLost = false;
  bTargetKnown = false;
  bTargetSuspected = false;
  bTargetInvestigated = false;
  bTargetConfirmed = false;
  bTargetLOS = false;
  bTarget360LOS = false;
  bTargetObstructed = true;
  TargetLastSeenLocation = NiPoint3_ZERO;
  TargetLastVisibleLocation = NiPoint3_ZERO;
  fTargetLastSeenTimeStamp = AITimeStamp();
  eTargetLOSLocation = 0;
  fTargetLastDetectedTimeStamp = AITimeStamp();
  fTargetVisibility = 1.0f;
  fTargetLastObstructedTimeStamp = AITimeStamp();
  ActorRef sptarget(ActorSource(pCombatController->spCachedTarget, ActorHandle(pCombatController->hTarget)));
  if (sptarget.actor) {
    ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, ActorHandle(pCombatController->hAttacker)));
    DetectionState *pDetectionState = Actor_RequestDetectionState(spattacker.actor, sptarget.actor, DETECTION_PRIORITY_NORMAL);
    if (pDetectionState)
      UpdateDetection(sptarget.actor, pDetectionState);
  }
}
}   // namespace ns_CombatState_TargetChanged

// @f4 0x14108d150  game/ai/combat/CombatState.cpp:515
namespace ns_CombatState_GetTargetLastSeenLocation {

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    operator bool() const { return iBits != 0; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

// The handle that refers to no object.
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
// The current AI time.
extern float AITimer_fTimer;

class AITimeStamp {
public:
    float GetElapsed() const { return AITimer_fTimer - fTime; }

    float fTime;
};

// A combat target: the cached pointer while it is set, otherwise the handle.
class CombatTargetRef {
public:
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// Resolves a combat target, holding a reference when it came from the handle.
class CombatTargetPtr {
public:
    CombatTargetPtr(const CombatTargetRef& arRef) {
        if (arRef.hActor) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arRef.hActor, spActor);
            pActor = spActor;
        } else {
            pActor = arRef.pActor;
        }
    }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatController {
public:
    CombatTargetRef GetTarget() const { return CombatTargetRef(pCachedTarget, hTarget); }

    uint8_t pad00[0x6C];
    BSPointerHandle<Actor> hTarget;
    uint8_t pad70[0x110];
    Actor* pCachedTarget;
};

class CombatState {
public:
    bool GetTargetLastSeenLocation(NiPoint3& arLastSeenLocation) const;

    uint8_t UnreachableTargetArray[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    uint8_t pad27[0x9];
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    AITimeStamp fTargetLastSeenTimeStamp;
};

// src: PC_PDB_2019 0x14108d150
// Gives the target's position while it is in sight, otherwise where it was last seen; fails after a minute.
bool CombatState::GetTargetLastSeenLocation(NiPoint3& arLastSeenLocation) const {
    if (!(fTargetLastSeenTimeStamp.GetElapsed() >= 60.0f)) {
        CombatTargetPtr sptarget(pCombatController->GetTarget());
        const NiPoint3& rLocation =
            (sptarget.pActor && bTargetLOS) ? sptarget.pActor->data.Location : TargetLastSeenLocation;
        arLastSeenLocation = rLocation;
        return true;
    }
    return false;
}
}   // namespace ns_CombatState_GetTargetLastSeenLocation

// @f4 0x14108d380  game/ai/combat/CombatState.cpp:551
namespace ns_CombatState_GetTargetLastDetectedLocation {

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0xa0];
    NiPoint3 location;

    const NiPoint3& GetLocation() const { return location; }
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

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}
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

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
    operator bool() const { return m_pair.pObject != 0; }
};

extern const NiPoint3 NiPoint3_ZERO;

class BGSWorldLocation
{
public:
    BGSWorldLocation()
    {
        Location.x = NiPoint3_ZERO.x;
        Location.y = NiPoint3_ZERO.y;
        Location.z = NiPoint3_ZERO.z;
        pSpace = 0;
    }

    NiPoint3 Location;
    TESForm* pSpace;
};

class CombatGroup
{
public:
    bool GetTargetLastDetectedLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    unsigned char pad48[0x24];
    ActorHandle hTarget;
    unsigned char pad70[0x110];
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }
};

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;

    bool GetTargetLastDetectedLocation(NiPoint3& arLastDetectedLocation) const;
};

// src: PC_PDB_2019 0x14108d380
bool CombatState::GetTargetLastDetectedLocation(NiPoint3& arLastDetectedLocation) const
{
    bool bResult = true;
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    if (sptarget)
    {
        BGSWorldLocation lastDetectedWorldLoc;
        if (bTargetDetected)
        {
            arLastDetectedLocation = sptarget->GetLocation();
        }
        else if (pCombatController->GetCombatGroup()->GetTargetLastDetectedLocation(sptarget.get(), lastDetectedWorldLoc, FLT_MAX))
        {
            arLastDetectedLocation = lastDetectedWorldLoc.Location;
        }
        else
        {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace ns_CombatState_GetTargetLastDetectedLocation

// @f4 0x14108d4e0  game/ai/combat/CombatState.cpp:574
namespace ns_CombatState_GetTargetLastKnownLocation {

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0xa0];
    NiPoint3 location;

    const NiPoint3& GetLocation() const { return location; }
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

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}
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

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
    operator bool() const { return m_pair.pObject != 0; }
};

extern const NiPoint3 NiPoint3_ZERO;

class BGSWorldLocation
{
public:
    BGSWorldLocation()
    {
        Location.x = NiPoint3_ZERO.x;
        Location.y = NiPoint3_ZERO.y;
        Location.z = NiPoint3_ZERO.z;
        pSpace = 0;
    }

    NiPoint3 Location;
    TESForm* pSpace;
};

class CombatGroup
{
public:
    bool GetTargetLastKnownLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    unsigned char pad48[0x24];
    ActorHandle hTarget;
    unsigned char pad70[0x110];
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }
};

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;

    bool GetTargetLastKnownLocation(NiPoint3& arLastKnownLocation) const;
};

// src: PC_PDB_2019 0x14108d4e0
bool CombatState::GetTargetLastKnownLocation(NiPoint3& arLastKnownLocation) const
{
    bool bResult = true;
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    if (sptarget)
    {
        BGSWorldLocation lastKnownWorldLoc;
        if (bTargetKnown)
        {
            arLastKnownLocation = sptarget->GetLocation();
        }
        else if (pCombatController->GetCombatGroup()->GetTargetLastKnownLocation(sptarget.get(), lastKnownWorldLoc, FLT_MAX))
        {
            arLastKnownLocation = lastKnownWorldLoc.Location;
        }
        else
        {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace ns_CombatState_GetTargetLastKnownLocation

// @f4 0x14108d640  game/ai/combat/CombatState.cpp:597
namespace ns_CombatState_GetTargetLastSuspectedLocation {
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied by value; the copy is a plain bit copy.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// The handle that names no object.
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};


// src: RTTI (TESForm)
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// Stand-in for a placed reference.  src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 data_location;  // +0xd0
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// src: PC_PDB_2019 NiPointer<Actor>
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

    T* m_pObject;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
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

// src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || ((unsigned int)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A cached object, or a handle to look it up by when nothing is cached.
template <class T>
struct CombatHandlePtrProxy {
    CombatHandlePtrProxy(T* apObject, const BSPointerHandle<T>& ahObject)
        : pObject(apObject)
        , hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;
    BSPointerHandle<T> hObject;
};

// Holds the object of a proxy for the length of a scope.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};


extern const float real_ff7fffff;

// Stand-in: what a group knows about one of its targets.
class CombatTarget {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    NiPoint3 LastSeenLocation;      // +0x18
    uint32_t unk24;
    uint64_t LastKnownLocation_pSpace;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t LastDetectedLocation_pSpace;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t LastSeenLocation_pSpace;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t LastVisibleLocation_pSpace;
    NiPoint3 LastDetectedLocation;  // +0x78
    uint32_t unk84;
    uint64_t LastAttackLocation_pSpace;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t LastDetectedEventLocation_pSpace;
    uint64_t unka8;
    AITimeStamp fLastSeenTimeStamp;      // +0xb0
    AITimeStamp fLastDetectedTimeStamp;  // +0xb4

    AITimeStamp GetLastSeenTimeStamp() const { return fLastSeenTimeStamp; }
    AITimeStamp GetLastDetectedTimeStamp() const { return fLastDetectedTimeStamp; }
    bool IsSuspected() const
    {
        return GetLastSeenTimeStamp().fTimeStamp > real_ff7fffff || GetLastDetectedTimeStamp().fTimeStamp > real_ff7fffff;
    }
    const NiPoint3& GetLastKnownLocation() const
    {
        return GetLastSeenTimeStamp().fTimeStamp > GetLastDetectedTimeStamp().fTimeStamp ? LastSeenLocation : LastDetectedLocation;
    }
};

class CombatGroup {
public:
    // src: PC_PDB_2019 0x14102b690
    CombatTarget* GetCombatTargetForActor(Actor* apActor);
};

// Stand-in for CombatController.
class CombatController {
public:
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, GetTargetHandle()); }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t unk30;
    uint64_t unk38;
    CombatGroup* pCombatGroup;    // +0x40
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    uint32_t hAttacker_iBits;
    BSPointerHandle<Actor> hTarget;  // +0x6c
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pCurrentCombatStyle;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    uint64_t spCachedAttacker_m_pObject;
    Actor* pCachedTarget;         // +0x180
};

class CombatState {
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLastSuspectedLocation) const;

    char UnreachableTargetArray[0x18];
    CombatController* pCombatController;  // +0x18
    bool bTargetDetected;  // +0x20
    bool bTargetLost;  // +0x21
    bool bTargetKnown;  // +0x22
};

// src: PC_PDB_2019 0x14108d640
bool CombatState::GetTargetLastSuspectedLocation(NiPoint3& arLastSuspectedLocation) const
{
    bool bFound = false;
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    if (sptarget) {
        if (bTargetKnown) {
            arLastSuspectedLocation = sptarget->data_location;
            bFound = true;
        } else {
            CombatTarget* pTarget = pCombatController->GetCombatGroup()->GetCombatTargetForActor(sptarget);
            if (pTarget && pTarget->IsSuspected()) {
                arLastSuspectedLocation = pTarget->GetLastSeenTimeStamp().fTimeStamp > pTarget->GetLastDetectedTimeStamp().fTimeStamp ? pTarget->LastSeenLocation : pTarget->LastDetectedLocation;
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace ns_CombatState_GetTargetLastSuspectedLocation

// @f4 0x14108d7a0  game/ai/combat/CombatState.cpp:627
namespace ns_CombatState_GetTargetLocation {

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0xa0];
    NiPoint3 location;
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

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}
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

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
    operator bool() const { return m_pair.pObject != 0; }
};

struct AITimeStamp
{
    float fTime;

    bool IsValid() const { return fTime > -FLT_MAX; }
    bool operator>(AITimeStamp aRhs) const { return fTime > aRhs.fTime; }
};

class CombatTarget
{
public:
    unsigned char pad00[0x18];
    NiPoint3 lastDetectedLocation;
    unsigned char pad24[0x54];
    NiPoint3 lastKnownLocation;
    unsigned char pad84[0x2c];
    AITimeStamp lastDetectedTimeStamp;
    AITimeStamp lastKnownTimeStamp;

    AITimeStamp GetLastDetectedTimeStamp() const { return lastDetectedTimeStamp; }
    AITimeStamp GetLastKnownTimeStamp() const { return lastKnownTimeStamp; }
};

class CombatGroup
{
public:
    CombatTarget* GetCombatTargetForActor(Actor* apActor);
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
    unsigned char pad48[0x24];
    ActorHandle hTarget;
    unsigned char pad70[0x110];
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetTargetHandle() const { return hTarget; }
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }
};

extern const NiPoint3 NiPoint3_ZERO;

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;

    const NiPoint3& GetTargetLocation() const;
};

// src: PC_PDB_2019 0x14108d7a0
const NiPoint3& CombatState::GetTargetLocation() const
{
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    if (sptarget)
    {
        if (!bTargetKnown)
        {
            CombatTarget* pTarget = pCombatController->GetCombatGroup()->GetCombatTargetForActor(sptarget.get());
            if (pTarget)
            {
                if (pTarget->GetLastDetectedTimeStamp().IsValid() || pTarget->GetLastKnownTimeStamp().IsValid())
                {
                    if (pTarget->GetLastDetectedTimeStamp() > pTarget->GetLastKnownTimeStamp())
                        return pTarget->lastDetectedLocation;
                    return pTarget->lastKnownLocation;
                }
            }
        }
        return sptarget->location;
    }
    return NiPoint3_ZERO;
}
}   // namespace ns_CombatState_GetTargetLocation

// @f4 0x14108da20  game/ai/combat/CombatState.cpp:846
namespace ns_CombatState_GetAnticipatedThreat {

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatObject: a reference-counted combat object; its type in vtable slot 2, name assumed)
class CombatObject : public NiRefObject
{
public:
    virtual unsigned int GetObjectType() const = 0;   // slot 2 (+0x10)
};

// src: PC_PDB_2019 (CombatThreat, 112 bytes)
class CombatThreat : public CombatObject
{
};

// src: PC_PDB_2019 (CombatState, 192 bytes: AnticipatedThreatArray at 0x80)
class CombatState
{
public:
    CombatThreat* GetAnticipatedThreat(unsigned int auiThreatType) const;

    char cData[0x80];
    BSTArray<NiPointer<CombatThreat> > AnticipatedThreatArray;
};

// src: reasoned name (the array's inline search: the index of the first item the functor accepts, or -1)
template <class T, class F>
inline unsigned int Find(const BSTArray<T>& arArray, const F& arFunctor)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i]))
            uiIndex = i;
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x14108da20
CombatThreat* CombatState::GetAnticipatedThreat(unsigned int auiThreatType) const
{
    CombatThreat* pThreat = 0;
    if (AnticipatedThreatArray.size)
    {
        // The first threat of the type, or the first threat of all for any type.
        const unsigned int uiIndex = auiThreatType < 0xffffffff
            ? Find(AnticipatedThreatArray, [auiThreatType](const NiPointer<CombatThreat>& arspThreat) {
                  return arspThreat->GetObjectType() == auiThreatType;
              })
            : 0;
        pThreat = uiIndex < 0xffffffff ? AnticipatedThreatArray[uiIndex] : NiPointer<CombatThreat>();
    }
    return pThreat;
}
}   // namespace ns_CombatState_GetAnticipatedThreat

// @f4 0x14108db50  game/ai/combat/CombatState.cpp:780
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatState_UpdateAnticipatedThreats {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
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

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// A smart pointer that releases its object when it goes away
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
    bool operator==(const NiPointer& arRhs) const { return m_pObject == arRhs.m_pObject; }
    T* m_pObject;
};

// CombatHandlePtr releases an actor itself, through the actor's handle reference object
template <>
class NiPointer<Actor>
{
public:
    NiPointer() : m_pObject(0) {}
    Actor* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}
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

    static __forceinline CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
};

// The engine's dynamic array with the element destructors and the allocator release of its Clear and destructor
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return data[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    void Clear(bool abFreeMemory = false)
    {
        if (data)
        {
            T* pData = static_cast<T*>(data);
            const unsigned int uiSize = size;
            for (unsigned int uiIndex = 0; uiIndex < uiSize; uiIndex++)
                pData[uiIndex].~T();
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    ~BSTArray()
    {
        Clear(true);
    }

    // The position of the item apItem points to, or false when it is not in the array
    template <class TO>
    __forceinline bool GetIndexOf(const TO* apItem, unsigned int& arIndex) const
    {
        arIndex = -1;
        for (unsigned int uiIndex = 0; uiIndex < size && arIndex == -1; uiIndex++)
        {
            if (static_cast<const T*>(data)[uiIndex].m_pObject == apItem)
                arIndex = uiIndex;
        }
        return arIndex != -1;
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestination) const;
};

// The same array on the scrap heap
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};



class CombatThreat : public NiRefObject
{
public:
    unsigned int uiThreatID;
    unsigned int hThreatRef;
    unsigned char pad18[0x30];
    AITimeStamp fStartTimeStamp;
};

class CombatNewThreatEvent
{
public:
    AITimeStamp fStartTime;

    CombatNewThreatEvent() {}
    CombatNewThreatEvent(const AITimeStamp& arStartTime) : fStartTime(arStartTime) {}
};

class CombatThreatMap;
extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern const float fCombatThreatAnticipateTime_uValue_str;

class CombatThreatMap
{
public:
    static CombatThreatMap* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_CombatThreatMap; }

    unsigned char pad00[0x14];
    volatile unsigned int uiFree;
    unsigned int uiSize;

    float FindAnticipatedThreats(Actor* apAttacker, float afArg2, float afArg3, BSScrapArray<NiPointer<CombatThreat>>& arThreats, const CombatThreat* apPrevThreat) const;
};

class CombatEventSource
{
protected:
    template <class T>
    bool NotifyInternal(T& arEvent);

    friend class CombatState;
};

class CombatController : public CombatEventSource
{
public:
    unsigned char pad08[0x68];
    ActorHandle hAttacker;
    unsigned char pad6c[0x10c];
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    unsigned char pad20[0x5c];
    float fThreatScore;
    BSTArray<NiPointer<CombatThreat> > AnticipatedThreatArray;
    unsigned char pad98[0x18];
    AITimer ThreatRatioUpdateTimer;
    AITimer ThreatUpdateTimer;

    void UpdateAnticipatedThreats();
};

// src: PC_PDB_2019 0x14108db50
void CombatState::UpdateAnticipatedThreats()
{
    CombatThreatMap* pThreatMap = CombatThreatMap::GetSingleton();
    if (CombatThreatMap::GetSingleton()->uiFree != pThreatMap->uiSize)
    {
        CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
        BSScrapArray<NiPointer<CombatThreat>> threatArray;
        fThreatScore = CombatThreatMap::GetSingleton()->FindAnticipatedThreats(spattacker.get(), 0.0f, fCombatThreatAnticipateTime_uValue_str, threatArray, 0);
        bool bFound = false;
        CombatNewThreatEvent event;
        const unsigned int uiCount = threatArray.size;
        if (uiCount > AnticipatedThreatArray.size)
        {
            bFound = true;
        }
        else
        {
            for (unsigned int i = 0; i < uiCount && !bFound; i++)
            {
                CombatThreat* pThreat = threatArray[i].m_pObject;
                event.fStartTime = pThreat->fStartTimeStamp;
                unsigned int uiIndex;
                bFound = event.fStartTime.fTimeStamp > ThreatUpdateTimer.fStartTime || !AnticipatedThreatArray.GetIndexOf(pThreat, uiIndex);
            }
        }
        threatArray.CopyTo(AnticipatedThreatArray);
        if (bFound)
        {
            pCombatController->NotifyInternal<const CombatNewThreatEvent>(event);
        }
    }
    else
    {
        AnticipatedThreatArray.Clear();
    }
}
}   // namespace ns_CombatState_UpdateAnticipatedThreats
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14108f640  game/ai/combat/CombatState.cpp:828
namespace ns_CombatState_lambda_821059b4_operator_call {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void Release()
    {
        long count = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((count & 0x3ff) == 0) DeleteThis();
    }
private:
    long refCount;
};
class Actor;
class TESObjectREFR
{
public:
    unsigned char formData[0x1a];
    unsigned char formType;
    unsigned char alignment[5];
    BSHandleRefObject handleRef;
    Actor* AsActor();
};
class Actor : public TESObjectREFR {};
inline Actor* TESObjectREFR::AsActor() { return formType == 0x41 ? static_cast<Actor*>(this) : 0; }

struct SmartPtr { TESObjectREFR* p; };
extern bool ResolveHandle(const unsigned int*, SmartPtr&);
struct ReferenceOwner
{
    TESObjectREFR* p;
    explicit ReferenceOwner(unsigned int handle)
    {
        SmartPtr out = { 0 };
        ResolveHandle(&handle, out);
        p = out.p;
    }
    ~ReferenceOwner() { if (p) p->handleRef.Release(); }
};

struct Threat
{
    unsigned char data[0x54];
    unsigned int owner;
};
class CombatController
{
public:
    bool IsActoraCombatTarget(Actor*) const;
    void AttackedBy(Actor*);
};
struct CombatState
{
    unsigned char state[24];
    CombatController* controller;
};

struct ThreatVisitor
{
    CombatState* state;
    int operator()(Threat* const& arspThreat) const;
};

// src: PC_PDB_2019 0x14108f640
int ThreatVisitor::operator()(Threat* const& arspThreat) const
{
    ReferenceOwner spthreatOwner(arspThreat->owner);
    Actor* actor = spthreatOwner.p ? spthreatOwner.p->AsActor() : 0;
    if (actor && state->controller->IsActoraCombatTarget(actor)) state->controller->AttackedBy(actor);
    return 1;
}
}   // namespace ns_CombatState_lambda_821059b4_operator_call

// @f4 0x141090310  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatNewThreatEvent {
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray_CombatDelegateBase(void* object, void* argument);

extern uint32_t CombatEventT_CombatNewThreatEvent_uiEventID;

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
    uint32_t key = CombatEventT_CombatNewThreatEvent_uiEventID;
    bool result = false;
    void* value;
    if (GetAt(key, value)) {
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    }
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatNewThreatEvent

// @f4 0x141090400  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatUnreachableTargetAddedEvent {
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray_CombatDelegateBase(void* object, void* argument);

extern uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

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
    uint32_t key = CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
    bool result = false;
    void* value;
    if (GetAt(key, value)) {
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    }
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatUnreachableTargetAddedEvent

// @f4 0x1410908f0  game/ai/combat/CombatBlackboard.inl:38
namespace ns_CombatBlackboard_Set_BSTTuple_TESObjectREFR_AITimeStamp {


template <class First, class Second>
struct BSTTuple { // src: PC_PDB_2019 0x1410908f0
    First first;
    Second second;

    BSTTuple& operator=(const BSTTuple& rhs)
    {
        if (&rhs != this) {
            first = rhs.first;
            second = rhs.second;
        }
        return *this;
    }
};


template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase {}; // src: RTTI



namespace BSCRC32 { // src: PC_PDB_2019
void GenerateCRC(unsigned int& crc, uint64_t data, unsigned int seed);
}

class CombatBehaviorStack { // src: PC_PDB_2019 0x1410908f0
public:
    void CheckBuffer(unsigned int size);

    unsigned int Allocate(unsigned int size) // src: reasoned name for reserving stack storage
    {
        unsigned int newSize = used + ((size + 3) & ~3u);
        CheckBuffer(newSize);
        unsigned int offset = used;
        used = newSize;
        return offset;
    }

    char* buffer; // src: reasoned names for the stack buffer and its bounds
    unsigned int capacity;
    unsigned int used;
};

// src: reasoned names for the blackboard's key-to-offset table
struct BlackboardOffsetEntry {
    const CombatBlackboardMemberBase* key;
    unsigned int value;
    BlackboardOffsetEntry* next;
};

struct BlackboardOffsetTable {
    struct NoOpPreviousValueFunctor {};

    unsigned int size;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    BlackboardOffsetEntry* sentinel;
    void* allocator;
    BlackboardOffsetEntry* entries;

    BlackboardOffsetEntry* FindEntry(unsigned int hash, const CombatBlackboardMemberBase* key) const
    {
        BlackboardOffsetEntry* result = 0;
        BlackboardOffsetEntry* entry = entries ? &entries[hash & (capacity - 1)] : 0;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    bool GetAt(const CombatBlackboardMemberBase* const& key, unsigned int& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        BlackboardOffsetEntry* entry = FindEntry(hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

    void Set(const CombatBlackboardMemberBase* const& key, const unsigned int& value);
};

bool BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(BlackboardOffsetTable* table, BlackboardOffsetEntry* entries, unsigned int hash,
    const CombatBlackboardMemberBase* const& key, const unsigned int& value,
    BlackboardOffsetTable::NoOpPreviousValueFunctor& previous);
void BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint(BlackboardOffsetTable* table);

inline void BlackboardOffsetTable::Set(const CombatBlackboardMemberBase* const& key, const unsigned int& value)
{
    NoOpPreviousValueFunctor previous;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
    const unsigned int keyHash = hash;
    if (!BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(this, entries, keyHash, key, value, previous)) {
        do {
            BSTScatterTableBase_Rehash_CombatBlackboardMemberBase_uint(this);
        } while (!BSTScatterTableKernel_SetAt_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(this, entries, keyHash, key, value, previous));
    }
}

struct BlackboardOffsetMap { // src: reasoned name for the blackboard map and its entry table
    void* entryStorage;
    BlackboardOffsetTable table;

    bool GetAt(const CombatBlackboardMemberBase* const& key, unsigned int& value) const
    {
        return table.GetAt(key, value);
    }

    void SetAt(const CombatBlackboardMemberBase* const& key, const unsigned int& value)
    {
        table.Set(key, value);
    }
};

class CombatBlackboard { // src: PC_PDB_2019 0x1410908f0
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

private:
    BlackboardOffsetMap Map;
    CombatBehaviorStack Stack;
    BSReadWriteLock Lock;
    unsigned int uiFlags;
};

typedef BSTTuple<TESObjectREFR*, AITimeStamp> ReferenceTime; // src: reasoned name for the reference and its timestamp

// src: PC_PDB_2019 0x1410908f0
template <>
void CombatBlackboard::Set(const CombatBlackboardKey<ReferenceTime>& arKey, const ReferenceTime& arData)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);

    const unsigned int offsetMask = 0x0fffffff;
    const unsigned int invalidOffset = ~0u;
    unsigned int uioffset;
    const bool found = Map.GetAt(&arKey, uioffset);
    if (!found || (uioffset & ~offsetMask) != 0) {
        if (!found || uioffset == invalidOffset)
            uioffset = Stack.Allocate(arKey.GetSize());
        else
            uioffset &= offsetMask;

        const unsigned int storedOffset = uioffset;
        arKey.Construct(Stack.buffer + storedOffset);
        Map.SetAt(&arKey, storedOffset);
    }

    *reinterpret_cast<ReferenceTime*>(Stack.buffer + uioffset) = arData;
}
}   // namespace ns_CombatBlackboard_Set_BSTTuple_TESObjectREFR_AITimeStamp
