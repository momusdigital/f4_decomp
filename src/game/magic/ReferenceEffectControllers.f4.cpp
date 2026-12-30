// Functions of game/magic/ReferenceEffectControllers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/ReferenceEffectController.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/ActorHandle.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/TESEffectShader.h"
#include "AIProcess.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/ActiveEffect.h"
#include "types/NiNode.h"

// @f4 0x140c7d2b0  game/magic/ReferenceEffectControllers.cpp:238
namespace ns_OwnedController_SaveGame {
// src: PC_PDB_2019 0x140c7d2b0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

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


// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID and the SaveFormID
// template for a handle with its local spForm, with their parameters); the handle overload resolves the handle and
// saves the form it names, as the game's own copies of them do (SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5>
// > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};




// src: PDB 1.10.155 (base)
class BGSArtObject : public TESForm
{
};


// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x28)
class OwnedController : public ReferenceEffectController
{
protected:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    TESEffectShader* pShader;
    BGSArtObject* pArt;
    NiPointer<NiAVObject> spAttachRootOverride;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFacingTarget;
};

// Saves the target the handle names (none when the handle is stale), the effect shader and art object, then the
// reference the effect faces. The metadata argument is unused by these writes and the game's code shows no value for
// it: written 0.
void OwnedController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveFormID(pShader, 0);
    apSaveGameBuffer->SaveFormID(pArt, 0);
    apSaveGameBuffer->SaveFormID(hFacingTarget, 0);
}
}   // namespace ns_OwnedController_SaveGame

// @f4 0x140c7d460  game/magic/ReferenceEffectControllers.cpp:372
namespace ns_OwnedController_UpdateAttachRootOverride {


class IntrusiveSharedObject;
class IntrusiveObjectPtr
{
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* p);
    IntrusiveSharedObject* m_pObject;
};


namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1 }; }


class DismemberedLimb
{
public:
    char pad00[0x24];
    uint8_t eLimb;          // 0x24
    char pad25[3];
    bool bAttached;         // 0x28
};


class ExtraDismemberedLimbs : public BSExtraData
{
public:
    DismemberedLimb* GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    char pad18[0x30 - 0x18];
    int iCount;             // 0x30
    char pad34[0x44 - 0x34];
    BGSBodyPartDefs::LIMB_ENUM eLimb;   // 0x44
};

class ExtraDataList
{
public:
    ExtraDismemberedLimbs* GetDismembermentExtra();
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x12];
    uint8_t formType;       // 0x1a
    char pad1b[5];
};

class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;      // 0x100

    Actor* AsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR
{
public:
    char pad108[0x300 - 0x108];
    AIProcess* currentProcess;      // 0x300

    AIProcess* GetCurrentProcess() const { return currentProcess; }
};


class TESEffectShader
{
public:
    char pad00[0xe8];
    uint32_t uiFlags;       // 0xe8
    bool GetAttachToDismemberedLimb() const { return (uiFlags >> 12) & 1; }
};

class BGSArtObject;

class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void HandleEvent();
    virtual void GetElapsedTime();
    virtual void GetScale();
    virtual void SwitchAttachedRoot();
    virtual void GetSourcePosition();
    virtual void GetUseSourcePosition();
    virtual void GetNoInitialFlare();
    virtual void GetEffectPersists();
    virtual void GetGoryVisuals();
    virtual void RemoveHitEffect();
    virtual TESObjectREFR* GetTargetReference();   // 0x58
};

class OwnedController : public ReferenceEffectController
{
protected:
    void UpdateAttachRootOverride();

    TESEffectShader* pShader;               // 0x08
    BGSArtObject* pArt;                     // 0x10
    IntrusiveObjectPtr spAttachRootOverride;    // 0x18
};

// src: PC_PDB_2019 0x140c7d460
void OwnedController::UpdateAttachRootOverride()
{
    if (!spAttachRootOverride.m_pObject && pShader && pShader->GetAttachToDismemberedLimb())
    {
        NiPointer<TESObjectREFR> spTarget(GetTargetReference());
        Actor* pActor = spTarget ? spTarget->AsActor() : 0;
        AIProcess* pProcess = pActor ? pActor->GetCurrentProcess() : 0;
        if (pActor)
        {
            ExtraDismemberedLimbs* pLimbs = pActor->pExtraList->GetDismembermentExtra();
            if (pLimbs && pLimbs->iCount == 1 && pProcess)
            {
                DismemberedLimb* pLimb = pLimbs->GetDismemberedLimb(pLimbs->eLimb);
                if (pLimb)
                {
                    pLimb->bAttached = true;
                    spAttachRootOverride = (IntrusiveSharedObject*)pProcess->GetDamageNode((BGSBodyPartDefs::LIMB_ENUM)pLimb->eLimb);
                }
            }
        }
    }
}
}   // namespace ns_OwnedController_UpdateAttachRootOverride

// @f4 0x140c7dc40  game/magic/ReferenceEffectControllers.cpp:572
namespace ns_ActiveEffectReferenceEffectController_SaveGame {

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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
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
// src: PC_PDB_2019 0x14000ac90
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


// Drives a reference effect for an active effect.  src: PC_PDB_2019 ActiveEffectReferenceEffectController
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
protected:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

public:
    ActiveEffect* pEffect;
    NiPoint3 WindPoint;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

// Saves the target reference's form ID.
// src: PC_PDB_2019 0x140c7dc40
void ActiveEffectReferenceEffectController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef = hTarget;
    NiPointer<TESObjectREFR> spTarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spTarget);
    apSaveGameBuffer->SaveFormID(spTarget, 0);
}
}   // namespace ns_ActiveEffectReferenceEffectController_SaveGame

// @f4 0x140c7e320  game/magic/ReferenceEffectControllers.cpp:624
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

struct LookupResult {
    __forceinline ~LookupResult() {
        RefCounted* current = owner;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }

    uint64_t value;
    RefCounted* owner;
};

struct Process;
Process* Actor_GetMagicEquipSlot(ActorHandle* actor);
uint32_t* TESObjectREFR_GetEquipIndex(ActorHandle* actor, uint32_t* handle, Process* process);
LookupResult* Actor_GetCurrentWeapon(ActorHandle* actor, LookupResult* result, uint32_t id);

// Looks up the actor's current target value.
uint64_t GetWeaponHelper(ActorHandle* actor, void* unused) {
    uint32_t handle;
    uint32_t id = *TESObjectREFR_GetEquipIndex(actor, &handle, Actor_GetMagicEquipSlot(actor));
    LookupResult result;
    return Actor_GetCurrentWeapon(actor, &result, id)->value;
}
