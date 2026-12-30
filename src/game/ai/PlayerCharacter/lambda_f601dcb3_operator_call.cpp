#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "shared/BGSEquipIndex.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140ec6e40 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

class ActorCause;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSLocation;
class BGSOutfit;
class BGSScene;
class BSAnimationGraphManager;
class BSFaceGenNiNode;
class DialogueResponse;
class ExtraDataList;
class MagicTarget;
class NiAVObject;
class NiNode;
class TESTopicInfo;
class TESBoundObject;
class TrapData;
class TrapEntry;
class TESObjectCELL;
class TESPackage;
class TESRace;
class TESActorBase;
class NiTransform;
class TESModel;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
struct TargetEntry;
template <int>
class BSStaticStringT;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource
    {
    };
}
enum BIPED_OBJECT
{
};
enum IO_TASK_PRIORITY
{
};
enum RESET_3D_FLAGS
{
};
enum ITEM_REMOVE_REASON
{
};
class BGSBehaviorRootData;
class BGSInventoryItem
{
public:
    class Stack;
};
class BGSEquipSlot;
class MagicCaster;

// src: PDB 1.10.155 (namespace, enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class, member and the reference counting; the size, 0x120)
class NiAVObject : public NiRefObject
{
public:
    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }

    uint8_t unknown010[0x18];
    NiNode* m_pkParent;  // 28
    uint8_t unknown030[0xf0];
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* p = m_pObject; if (p) p->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (struct, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the pointer, the constructors, the destructor, the assignments, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = arspOther.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, the torch accessor and the destructor; the size, 0x1e58)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    void GetTorchObject(BGSEquipIndex aeIndex, NiPointer<NiAVObject>& aspTorch) const;

    NiNode* pRoot;  // 08
    uint8_t unknown010[0x1e40];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;  // 1e50
    uint8_t unknown1e54[0x4];
};


// src: PDB 1.10.155 (class, members; the size, 0x28)
class EquippedItem
{
public:
    uint8_t unknown000[0x10];
    const BGSEquipSlot* pEquipSlot;        // 10
    BGSEquipIndex EquipIndex;              // 18
    NiPointer<class EquippedItemData> spData;  // 20
};

// src: PDB 1.10.155 (class, the method called)
class ShadowSceneNode
{
public:
    void FindAndCullLight(NiNode* apNode, bool abCull, bool abNoCull);
};

// a .data global with no name in the shared map: the shader manager's state (St, src: PDB 1.10.155); its shadow scene node array is read at its use
struct BSShaderManagerState
{
    ShadowSceneNode* pShadowSceneNode[5];  // 00
    uint8_t unknown028[0x3c8];
};
extern BSShaderManagerState BSShaderManager_St;

// src: PDB 1.10.155 (class template over the kit's allocator and base: operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 (base; the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (bases, the destructor, the new virtual functions up to GetBiped in the PDB's order, the members; the size, 0x110)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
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
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int,
        unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
        int, TESObjectREFR*, ITEM_REMOVE_REASON);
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
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;

    virtual bool PopulateGraphProjectsToLoad(const NiAVObject*, BSScrapArray<BSStaticStringT<260> >&) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform&) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>&) const;
    virtual void OnHeadInitialized();
    virtual bool InitNonNPCAnimation(NiNode&);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode&);
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool) const;
    uint8_t unknown060[0x98];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x980];
};

// The lambda of PlayerCharacter::EnableTorchLight, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda type, the captures in order)
class lambda_f601dcb35765f421f90f8e020102dee7
{
public:
    PlayerCharacter* __this;
    bool& b1stperson;

    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;
};

// src: PC_PDB_2019 0x140ec6e40
BSContainer::ForEachResult lambda_f601dcb35765f421f90f8e020102dee7::operator()(const EquippedItem& arEquippedItem) const
{
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped = __this->GetBiped(b1stperson);
    if (spBiped)
    {
        NiPointer<NiAVObject> sptorch;
        spBiped->GetTorchObject(arEquippedItem.EquipIndex, sptorch);
        if (sptorch)
            BSShaderManager_St.pShadowSceneNode[0]->FindAndCullLight(sptorch->GetParent(), false, false);
    }

    spBiped = __this->GetBiped(!b1stperson);
    if (spBiped)
    {
        NiPointer<NiAVObject> sptorch;
        spBiped->GetTorchObject(arEquippedItem.EquipIndex, sptorch);
        if (sptorch)
            BSShaderManager_St.pShadowSceneNode[0]->FindAndCullLight(sptorch->GetParent(), true, false);
    }

    return BSContainer::Continue;
}
