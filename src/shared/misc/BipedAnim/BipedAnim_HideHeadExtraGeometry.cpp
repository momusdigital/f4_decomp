#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSAnimationSequencer.h"
#include "types/ActorCause.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSEquipSlot.h"

// src: PC_PDB_2019 0x1401c3900 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases, layouts
// and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class TESObjectREFR;
class HandleManager;


// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor from a pointer, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apRhs) : pPtr(apRhs) { RefCountPolicy<T>::Acquire(apRhs); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the assignment from a value)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default constructor and the one from a pointer, the destructor, the assignment from a pointer, the conversion,
// operator->, getPtr, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class BGSLocation;
class BGSOutfit;
class BGSScene;
class BGSTopicInfo;
class BSFaceGenNiNode;
class DialogueResponse;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class NiPoint3;
class TESActorBase;
class TESPackage;
class TESTopicInfo;
struct TargetEntry;
struct TrapData;
struct TrapEntry;
namespace BGSInventoryItem
{
    struct Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}
enum BIPED_OBJECT;
enum ITEM_REMOVE_REASON;
enum RESET_3D_FLAGS;

// src: PDB 1.10.155 (base; the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (bases, virtual slots 74 to 129 with their parameters (overload pairs in descending slot order),
// GetObjectReference, the member it reads; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool, BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int, unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();

    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }

    unsigned char unknown030[0x90];
    OBJ_REFR data;
    unsigned char unknown0f0[0x20];
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry; a stale entry clears the handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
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

// src: PDB 1.10.155 (the base, the constructor from a handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

namespace BSVisit
{
    // src: PDB 1.10.155 (enumeration BSVisit::BSVisitControl)
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

class BSGeometry;

// src: PDB 1.10.155 (enumeration; no enumerator is used here)
enum BIPED_OBJECT
{
};

// src: PDB 1.10.155 (base over the shared NiRefObject; the size, 0x10)
// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    unsigned char unknown028[0xf8];
};

// src: PDB 1.10.155 (base; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned char unknown120[0x20];
};

// src: PDB 1.10.155 (base; the size, 0x190)
class BSFaceGenNiNode : public NiNode
{
public:
    unsigned char unknown140[0x50];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BipedAnim::HideHeadTri.
// src: PDB 1.10.155 (its class key, the capture aeBipedObject, the constructor and the call operator's declaration); the
// closure only carries the capture here: its call operator is inlined into the instance below
class lambda_79cae000fc97e679212bbfba28f0089d
{
public:
    lambda_79cae000fc97e679212bbfba28f0089d(BIPED_OBJECT& _AeBipedObject) : aeBipedObject(_AeBipedObject) {}
    BSVisit::BSVisitControl operator()(BSGeometry* apGeom) const;

    BIPED_OBJECT& aeBipedObject;
};

// BSVisit::TraverseScenegraphGeometries<lambda_79cae000fc97e679212bbfba28f0089d> (src: PDB 1.10.155, with its
// parameters): an instance over the lambda type that the shared map does not name
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_79cae000(NiAVObject* apAVObject, const lambda_79cae000fc97e679212bbfba28f0089d& visitor);

// src: PDB 1.10.155 (members, HideHeadExtraGeometry, HideHeadTri and their parameters; the size, 0x1e58)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void HideHeadExtraGeometry(BIPED_OBJECT aeBipedObject);
    void HideHeadTri(NiAVObject* apObj, BIPED_OBJECT aeBipedObject);

    NiNode* pRoot;
    unsigned char unknown010[0x1e40];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};

// src: PDB 1.10.155 (HideHeadTri, its parameters; its own copy, which the shared map does not name, is the same code)
void BipedAnim::HideHeadTri(NiAVObject* apObj, BIPED_OBJECT aeBipedObject)
{
    BSVisit_TraverseScenegraphGeometries_lambda_79cae000(apObj, lambda_79cae000fc97e679212bbfba28f0089d(aeBipedObject));
}

// src: PC_PDB_2019 0x1401c3900
void BipedAnim::HideHeadExtraGeometry(BIPED_OBJECT aeBipedObject)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactorRef(hActorRef);
    if (spactorRef)
    {
        TESBoundObject* pbase = spactorRef->GetObjectReference();
        if (pbase && pbase->cFormType == 0x2d)   // NPC__ID
        {
            NiPointer<BSFaceGenNiNode> spfaceNode(spactorRef->GetFaceNodeSkinned());
            HideHeadTri(spfaceNode, aeBipedObject);
        }
    }
}
