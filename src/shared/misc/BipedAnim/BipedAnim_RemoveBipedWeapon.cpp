#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "BSFixedString.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorCause.h"

// src: PC_PDB_2019 0x1401c03e0 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases, layouts
// and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class TESObjectREFR;
class HandleManager;

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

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
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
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

class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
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
enum IO_TASK_PRIORITY;
class NiAVObject;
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
    unsigned char pad_020[0x48];
};

// src: PDB 1.10.155 (bases, virtual slots 74 to 140 with their parameters (overload pairs in descending slot order),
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
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;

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

// src: PDB 1.10.155 (members)
class NiRTTI
{
private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (members, the destructor)
template <class T, class TStorage>
class NiTArray
{
public:
    virtual ~NiTArray();

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;

// src: PDB 1.10.155 (base over the shared NiRefObject, the destructor, virtual slots 2 to 39 with their parameters
// (the IsNode pair in descending slot order))
// src: PDB 1.10.155 (base, the destructor; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 57 with their parameters, m_pkParent, GetParent; the
// size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* GetParent() { return m_pkParent; }

    NiNode* m_pkParent;
    unsigned char unknown030[0xf0];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 58 to 66 with their parameters (overload pairs in descending
// slot order), m_kChildren; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

// src: PDB 1.10.155 (enumerators used here, their values)
enum BIPED_OBJECT
{
    BO_NONE = -1,
    BIPED_OBJECT_COUNT = 0x2c
};

class TESModel;
class BGSTextureSet;
class BGSObjectInstanceExtra;
class TESObjectARMA;
class ModelReferenceEffect;
class WeaponAnimationGraphManagerHolder;
class TESObjectWEAP;
class ShadowSceneNode;

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (base, AtomicUpdateGeomArray and its parameter; the size, 0x1c0)
class BSFadeNode : public NiNode
{
public:
    bool AtomicUpdateGeomArray(bool abBreak);

    unsigned char unknown140[0x80];
};

// src: PDB 1.10.155 (State and its member, GetShadowSceneNode and its parameter)
class BSShaderManager
{
public:
    struct State;

    static ShadowSceneNode* GetShadowSceneNode(int aiIndex);
};

// src: PDB 1.10.155 (member; the size, 0x3f0)
struct BSShaderManager::State
{
    ShadowSceneNode* pShadowSceneNode[5];
    unsigned char unknown028[0x3c8];
};

// BSShaderManager::St (src: PDB 1.10.155), a static the shared map does not name
extern BSShaderManager::State BSShaderManager_St;

// src: PDB 1.10.155 (the body of the game's copy 0x140109f40)
inline ShadowSceneNode* BSShaderManager::GetShadowSceneNode(int aiIndex)
{
    return BSShaderManager_St.pShadowSceneNode[aiIndex];
}

// src: PDB 1.10.155 (GetObjectByName and its parameters)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool bTestScenegraph, bool abDefer);
};

// FixedStrings::strBackpack (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString FixedStrings_strBackpack;

namespace FixedStrings
{
    // src: PDB 1.10.155 (QBackpack; its game copy in this unit returns the string above)
    inline const BSFixedString& QBackpack() { return FixedStrings_strBackpack; }
}

// src: PDB 1.10.155 (base, the virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (members, the constructor from a form, operator=, IsValid, operator==, the form-pointer member template
// operator!=, operator->)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy);

    bool IsValid() const { return pObject != 0; }
    bool operator==(const BGSObjectInstance& arObjectInstance) const
    {
        return arObjectInstance.pObject == pObject && arObjectInstance.spInstanceData.pPtr == spInstanceData.pPtr;
    }
    template <class T>
    bool operator!=(T* apObject) const { return apObject != pObject; }
    TESForm* operator->() const { return pObject; }

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (base, the constructor from an instance and its parameter)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(const BGSObjectInstance& arObjectInstance)
        : BGSObjectInstance(arObjectInstance.pObject, arObjectInstance.spInstanceData.pPtr) {}
};


namespace BSModelDB
{
// src: PDB 1.10.155 (member)
class HandleListHead
{
public:
    struct HandleList;

    HandleList* pHead;
};
}

// src: PDB 1.10.155 (members, the destructor)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};

// src: PDB 1.10.155 (base, members, the destructor, RemovePart, RemoveBipedWeapon and their parameters)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    void RemovePart(BIPOBJECT* apObj, bool abQueue3DTasks);
    void RemoveBipedWeapon(BIPED_OBJECT aeBipedObject, bool abQueue3DTasks);

    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};


// src: PDB 1.10.155 (base, Is1stPersonBiped and its parameter)
class PlayerCharacter : public Actor
{
public:
    bool Is1stPersonBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
};

// pPlayer (src: PDB 1.10.155), a global the shared map does not name
extern PlayerCharacter* pPlayer_2;
// bSkipRemovePart (src: PDB 1.10.155), a global the shared map does not name
extern bool bSkipRemovePart;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BipedAnim::RemoveBipedWeapon.
// src: PDB 1.10.155 (its class key, the captures pssn, pactor and bfirstPerson, the constructor and the call operator's declaration); the
// closure only carries the captures here: its call operator is inlined into the instance below
class lambda_bb9b499b59714c92d63514925638e778
{
public:
    lambda_bb9b499b59714c92d63514925638e778(ShadowSceneNode*& _Pssn, Actor*& _Pactor, const bool& _BfirstPerson)
        : pssn(_Pssn), pactor(_Pactor), bfirstPerson(_BfirstPerson) {}
    BSVisit::BSVisitControl operator()(NiAVObject* apObj) const;

    ShadowSceneNode*& pssn;
    Actor*& pactor;
    const bool& bfirstPerson;
};

// BSVisit::TraverseScenegraphAVObjects<lambda_bb9b499b59714c92d63514925638e778> (src: PDB 1.10.155, with its
// parameters): an instance over the lambda type that the shared map does not name
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_bb9b499b(NiAVObject* apAVObject, const lambda_bb9b499b59714c92d63514925638e778& visitor);

// src: PC_PDB_2019 0x1401c03e0
void BipedAnim::RemoveBipedWeapon(BIPED_OBJECT aeBipedObject, bool abQueue3DTasks)
{
    if (aeBipedObject == BO_NONE)
        return;

    if (bufferedObjects[aeBipedObject].Parent.IsValid())
    {
        BGSObjectInstanceT<TESObjectWEAP> weapon(bufferedObjects[aeBipedObject].Parent);
        for (int i = 0; i < BIPED_OBJECT_COUNT; ++i)
        {
            if (bufferedObjects[i].Parent == weapon)
                RemovePart(&bufferedObjects[i], abQueue3DTasks);
        }
    }

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactorRef(hActorRef);
    Actor* pactor = spactorRef ? (spactorRef->cFormType == 0x41 ? static_cast<Actor*>(spactorRef.getPtr()) : 0) : 0;   // ACHR_ID
    if (pactor)
    {
        ShadowSceneNode* pssn = BSShaderManager::GetShadowSceneNode(0);
        if (pssn)
        {
            const bool bfirstPerson = pPlayer_2->Is1stPersonBiped(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>(this));
            BSVisit_TraverseScenegraphAVObjects_lambda_bb9b499b(object[aeBipedObject].spPartClone, lambda_bb9b499b59714c92d63514925638e778(pssn, pactor, bfirstPerson));
        }
    }

    if (!bSkipRemovePart)
        RemovePart(&object[aeBipedObject], abQueue3DTasks);

    if (pactor)
    {
        NiAVObject* pbackpack = BSUtilities::GetObjectByName(pRoot, FixedStrings::QBackpack(), true, true);
        if (pbackpack)
            pbackpack->GetParent()->DetachChild(pbackpack);
        static_cast<BSFadeNode*>(pactor->Get3D())->AtomicUpdateGeomArray(false);
    }
}
