#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSEquipIndex.h"

// src: PC_PDB_2019 0x140ec0380 (function name, parameter)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

class ActorCause;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSLocation;
class BGSOutfit;
class BGSScene;
class BGSSoundDescriptorForm;
class BSAnimationGraphManager;
class BSFaceGenNiNode;
class NiAVObject;
class TESTopicInfo;
class TESBoundObject;
class TrapData;
class TrapEntry;
class TESObjectCELL;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct TargetEntry;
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
enum CHUNK_ID;
enum IO_TASK_PRIORITY
{
};
enum MENU_RENDER_CONTEXT
{
};
enum RESET_3D_FLAGS
{
};
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BGSWorldSpace;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESFile;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class MagicTarget;
struct BSAnimationUpdateData;
struct NiCloningProcess;
class NiNode;
class NiObject;
class NiPoint3;
class NiTransform;
class TESActorBase;
class TESPackage;
class DialogueResponse;
class ExtraDataList;
class BGSEquipSlot;
struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct TESHitEvent;
struct BGSActorCellEvent;
struct BGSActorDeathEvent;
struct PositionPlayerEvent;
struct PickRefUpdateEvent;
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
}
enum ITEM_REMOVE_REASON
{
};
class MagicCaster;
class TESContainer;
class BGSInventoryItem
{
public:
    class Stack;
};
class BGSBehaviorRootData;
class BGSStatic;
class TESModel;
class Explosion;
class Projectile;
class BGSDecalGroup;
struct hkVector4f;
struct hknpBodyId;
class BSStaticStringT;

// src: PDB 1.10.155 (class NiPoint4, the entries)
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155 (class NiMatrix3, the entries)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];  // 00
};

// src: PDB 1.10.155 (class NiTransform, sizes)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3c
};

// src: PDB 1.10.155 (class, the reference counting and the local transform; the size, 0x120)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    void IncRefCount();
    void DecRefCount();

    uint8_t unknown008[0x20];
    NiNode* m_pkParent;      // 28
    NiTransform m_kLocal;    // 30
    uint8_t unknown070[0xb0];
};

// src: PDB 1.10.155 (base; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    uint8_t unknown120[0x20];
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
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
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (struct template, the members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;    // 00
    TSecond Second;  // 04
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: QSize and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 (base, members, Find and the bone accessors; the size, 0x180)
class BSFlattenedBoneTree : public NiNode
{
public:
    // src: PDB 1.10.155 (struct, the transforms, the indices, the node pointer and the name; the size, 0xa0)
    struct FlattenedBone
    {
        NiTransform Local;              // 00
        NiTransform World;              // 40
        short iParent;                  // 80
        short iFirstChild;              // 82
        unsigned short uiChildCount;    // 84
        short iNextSibling;             // 86
        NiPointer<NiNode> spGBNode;     // 88
        BSFixedString Name;             // 90
        bool bDeferredAttach;           // 98
        uint8_t unknown099[0x7];
    };

    static BSFlattenedBoneTree* Find(NiAVObject* apRoot, int aDepth);

    const NiMatrix3& GetBoneRotate(int aiBone) const;
    const NiPoint3& GetBoneTranslate(int aiBone) const;
    float GetBoneScale(int aiBone) const;

    const NiTransform& GetBoneLocalTransform(int aiBone) const
    {
        const FlattenedBone& bone = pBoneA[aiBone];
        return bone.spGBNode ? bone.spGBNode->m_kLocal : bone.Local;
    }

    void SetBoneTranslate(int aiBone, float x, float y, float z)
    {
        FlattenedBone& bone = pBoneA[aiBone];
        if (bone.spGBNode)
            bone.spGBNode->m_kLocal.m_Translate = NiPoint3(x, y, z);
        else
            bone.Local.m_Translate = NiPoint3(x, y, z);
    }

    void SetBoneScale(int aiBone, float fScale)
    {
        FlattenedBone& bone = pBoneA[aiBone];
        if (bone.spGBNode)
            bone.spGBNode->m_kLocal.m_fScale = fabsf(fScale);
        else
            bone.Local.m_fScale = fabsf(fScale);
    }

    void SetBoneRotate(int aiBone, const NiMatrix3& arRotate);

    int iBoneCount;                  // 140
    int iExpandedBoneCount;          // 144
    FlattenedBone* pBoneA;           // 148
    uint8_t unknown150[0x30];
};

// src: PDB 1.10.155 (class template, the pointer policy's types)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template, the smart pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (the event sources' size, 0x58)
template <class TEvent>
class BSTEventSource
{
public:
    uint8_t unknown000[0x58];
};

// src: PDB 1.10.155 (the movement filter interface, the size, 0x8)
class IMovementPlayerControlsFilter
{
public:
    virtual ~IMovementPlayerControlsFilter();
};

// src: PDB 1.10.155 (interface, the post-update slot; a private stand-in over the shared declaration)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
protected:
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspAnimGraphMgrC) const;
};

// src: PDB 1.10.155 (bases, the destructor, the new virtual functions up to Get3D in the PDB's order, the members; the size, 0x110)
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

// src: PDB 1.10.155 (bases, members; the size, 0xe10)
class PlayerCharacter : public Actor, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<MenuModeChangeEvent>,
    public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>,
    public BSTEventSink<TESHitEvent>, public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>, public IMovementPlayerControlsFilter,
    public BSTEventSource<BGSActorCellEvent>, public BSTEventSource<BGSActorDeathEvent>,
    public BSTEventSource<PositionPlayerEvent>, public BSTEventSource<PickRefUpdateEvent>
{
protected:
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspAnimGraphMgrC) const;

public:
    uint8_t unknown628[0x550];
    NiPointer<NiNode> sp1stPerson3D;  // b78
    uint8_t unknownb80[0x248];
    BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator> BoneMapping1stTo3rdA;  // dc8
    uint8_t unknownde0[0x1c];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    uint8_t unknownE00[0x10];
};

// src: PC_PDB_2019 0x140ec0380
void PlayerCharacter::PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspAnimGraphMgrC) const
{
    if (bIs3rdPersonModelShown) return;

    NiNode* p1stNode = sp1stPerson3D; // Q14: the first-person node, kept for the bytes (inlined into the find call the function is still 350 B but 110 bytes differ; the PDB lists no such local)
    NiAVObject* p3d = Get3D(false); // Q14: the third-person object, kept for the bytes (inlined into the find call the function is still 350 B but 122 bytes differ; the PDB lists no such local)
    BSFlattenedBoneTree* pTree1 = BSFlattenedBoneTree::Find(p1stNode, 1); // the first-person bone tree, a call result used again (the PDB lists no such local)
    BSFlattenedBoneTree* pTree2 = BSFlattenedBoneTree::Find(p3d, 1); // the third-person bone tree, a call result used again (the PDB lists no such local)
    if (!pTree1 || !pTree2) return;

    for (unsigned int uiBoneMapIndex = 0; uiBoneMapIndex < BoneMapping1stTo3rdA.QSize(); ++uiBoneMapIndex) // the bone mapping index, the loop counter (the PDB lists no such local)
    {
        int iSourceBone = BoneMapping1stTo3rdA[uiBoneMapIndex].First; // the source bone index, read once from the mapping (the PDB lists no such local)
        const NiTransform& kSrcLocal = pTree1->GetBoneLocalTransform(iSourceBone); // the source local transform, read by the three setter calls below (the PDB lists no such local)
        int iDestBone = BoneMapping1stTo3rdA[uiBoneMapIndex].Second; // the destination bone index, used by the three setter calls (the PDB lists no such local)
        pTree2->SetBoneTranslate(iDestBone, kSrcLocal.m_Translate.x, kSrcLocal.m_Translate.y, kSrcLocal.m_Translate.z);
        pTree2->SetBoneScale(iDestBone, kSrcLocal.m_fScale);
        pTree2->SetBoneRotate(iDestBone, kSrcLocal.m_Rotate);
    }
}
