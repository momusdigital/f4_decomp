#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSPointerHandle.h"
#include "NiPoint3A.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "BSScrapArray.h"
#include "shared/BSTArrayIterator.h"
#include "BSReadWriteLock.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BSStaticStringT.h"
#include "shared/BSTAtomicValue.h"

inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

inline void operator delete(void* apPtr) throw()
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class BSCombinedTriShape;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSGeometrySegmentData;
class BSLines;
class BSMergeInstancedTriShape;
class BSMultiBoundNode;
class BSMultiIndexTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiBound;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
namespace BSGraphics
{
    class IndexBuffer;
}
class BSGeometrySegmentSharedData;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
class NiExtraData;
class NiExtraDataContainer;
class NiProperty;
class NiTimeController;
namespace BSSkin
{
    class Instance;
}


class Actor;
class HandleManager;
class TESObjectREFR;


template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned __int64 aMask) const { return (Flags >> aMask) & 1; }

    unsigned __int64 Flags;
};

template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(TObject* apObject) : m_pObject(apObject) { m_pObject = Acquire(apObject); }
    ~NiPointer() throw() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject) throw()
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
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject) throw()
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject) throw()
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    const BSFixedString& GetName() const { return m_kName; }
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};


class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK;
    static const unsigned __int64 SELECTIVE_RIGID_MASK;
    static const unsigned __int64 DISPLAY_OBJECT_MASK;
    static const unsigned __int64 DISABLE_SORTING;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA;
    static const unsigned __int64 NO_DECALS;
    static const unsigned __int64 ALWAYS_DRAW;
    static const unsigned __int64 MESH_LOD;
    static const unsigned __int64 FIXED_BOUND;
    static const unsigned __int64 TOP_FADENODE;
    static const unsigned __int64 IGNORE_FADE;
    static const unsigned __int64 NO_ANIMSYNC_X;
    static const unsigned __int64 NO_ANIMSYNC_Y;
    static const unsigned __int64 NO_ANIMSYNC_Z;
    static const unsigned __int64 NO_ANIMSYNC_S;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY;
    static const unsigned __int64 MATERIALS_APPLIED;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL;
    static const unsigned __int64 FORCE_UPDATE;
    static const unsigned __int64 PREPROCESSED_NODE;
    static const unsigned __int64 OBJECT_PREPARED_MASK;
    static const unsigned __int64 MANDATORY_UPDATE;
    static const unsigned __int64 SCENEGRAPH_CHANGE;
    static const unsigned __int64 WORLD_BOUND_CHANGE;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER;
    static const unsigned __int64 INSTANCED;
    static const unsigned __int64 LOD_FADING_OUT;
    static const unsigned __int64 FADED_IN;
    static const unsigned __int64 FORCE_FADEOUT;
    static const unsigned __int64 NOT_VISIBLE;
    static const unsigned __int64 NOT_SHADOW_CASTER;
    static const unsigned __int64 NEEDS_RENDERER_DATA;
    static const unsigned __int64 ACCUMULATED;
    static const unsigned __int64 ALREADY_TRAVERSED;
    static const unsigned __int64 PICK_OFF;
    static const unsigned __int64 TRANS_IS_IDENTITY;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER;
    static const unsigned __int64 LOCKED_CHILDREN;
    static const unsigned __int64 NO_OCCLUSION;
    static const unsigned __int64 HAS_MOVING_SOUND;
    static const unsigned __int64 FIRST_PERSON_HIRES;
    static const unsigned __int64 DEFERRED_ATTACHES;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE;
    static NiBound NullBoundS;

    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }
    bool QNoDismember() const { return ((m_uFlags.Flags >> 20) & 1) != 0; }

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};


class BSGeometry : public NiAVObject
{
protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);
public:
    BSGeometry();

    virtual ~BSGeometry();
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    virtual BSGeometrySegmentData* GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData*);
    virtual BSGraphics::IndexBuffer* GetCustomIndexBuffer() const;
    virtual BSCombinedTriShape* IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape* IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);

    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x10];
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    unsigned char unknown148[0x18];
};


class BSTriShape : public BSGeometry
{
public:
    BSTriShape();
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);

    virtual ~BSTriShape();

    static const NiRTTI ms_RTTI;

    unsigned char unknown160[0x10];
};

class BSSubIndexTriShape : public BSTriShape
{
public:
    BSSubIndexTriShape();
    BSSubIndexTriShape(unsigned int auiTriangleCount, unsigned int auiSegmentCount, unsigned int auiVertexCount);
    BSSubIndexTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiSegmentCount);

    static const NiRTTI ms_RTTI;
    static bool bDisableSegmentedTriShapes;

    NiPointer<BSGeometrySegmentData> spSegmentData;
    BSGraphics::IndexBuffer* pCustomIndexBuffer;
    unsigned int uiNumCustomIndices;
    unsigned char unknown184[0xc];
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1,
        LIMB_BEGIN = 0,
        LIMB_TORSO = 0,
        LIMB_HEAD_1 = 1,
        LIMB_EYE_1 = 2,
        LIMB_LOOKAT_1 = 3,
        LIMB_FLY_GRAB = 4,
        LIMB_HEAD_2 = 5,
        LIMB_LEFT_ARM_1 = 6,
        LIMB_LEFT_ARM_2 = 7,
        LIMB_RIGHT_ARM_1 = 8,
        LIMB_RIGHT_ARM_2 = 9,
        LIMB_LEFT_LEG_1 = 10,
        LIMB_LEFT_LEG_2 = 11,
        LIMB_LEFT_LEG_3 = 12,
        LIMB_RIGHT_LEG_1 = 13,
        LIMB_RIGHT_LEG_2 = 14,
        LIMB_RIGHT_LEG_3 = 15,
        LIMB_BRAIN = 0x10,
        LIMB_WEAPON = 0x11,
        LIMB_ROOT = 0x12,
        LIMB_COM = 0x13,
        LIMB_PELVIS = 0x14,
        LIMB_CAMERA = 0x15,
        LIMB_OFFSET_ROOT = 0x16,
        LIMB_LEFT_FOOT = 0x17,
        LIMB_RIGHT_FOOT = 0x18,
        LIMB_FACE_TARGET_SOURCE = 0x19,
        LIMB_COUNT = 0x1a
    };
}

template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer(BSTSmartPointer<T0, T1>&&);
    BSTSmartPointer(const BSTSmartPointer<T0, T1>& aRhs);
    BSTSmartPointer(T0*);
    BSTSmartPointer();
    ~BSTSmartPointer();
    const BSTSmartPointer<T0, T1>& operator=(const BSTSmartPointer<T0, T1>& aRhs);

    T0* pPtr;
};

template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() throw() {}

    bool operator==(const BSTArrayConstIterator& arOther) const { return pCurrent == arOther.pCurrent; }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};


template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    template <class TArg>
    unsigned int Add(TArg aP0);

    T* rawData() { return static_cast<T*>(QBuffer()); }
    unsigned int rawSize() { return size; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : QBuffer()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : QBuffer() + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : QBuffer()); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : QBuffer() + size); }
};


struct DISMEMBERMENT_CREATION_DATA
{
    DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs);
    DISMEMBERMENT_CREATION_DATA();
    ~DISMEMBERMENT_CREATION_DATA();
    const DISMEMBERMENT_CREATION_DATA& operator=(const DISMEMBERMENT_CREATION_DATA& aRhs);

    unsigned char unknown000[0x40];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned char unknown044[0x48];
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    unsigned char unknown090[0x4];
    unsigned int uiSeg;
    unsigned char unknown098[0x8];
};

class TESForm;



class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
enum CHUNK_ID;
enum ENUM_FORM_ID;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
namespace BGSMod { namespace Template
{
    class Items;
}}
template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;

class TESForm : public BaseFormComponent
{
public:
    struct AllFormsByEditorID;
    struct InitItemFunctor;

    TESForm(const TESForm&);
    TESForm();
    TESForm& operator=(const TESForm&);

    virtual ~TESForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile*);
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData*) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile*);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile*);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char*);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData*, const TESForm*) const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static TESForm::InitItemFunctor InitItemFunc;
    static bool bFormIDsBashed;
    static BSReadWriteLock AllFormsMapLock;
    static BSTHashMap<unsigned int, TESForm*, BSTDefaultScatterTable>* pAllForms;
    static BSReadWriteLock AllFormsEditorIDMapLock;
    static TESForm::AllFormsByEditorID* pAllFormsByEditorID;
    static unsigned int iTotalFormCount;
    static const unsigned int uiTypeID;
    static void* pFormBuffer;
    static unsigned int iBufferSize;
    static bool bOptimizingESM;

    unsigned char unknown008[0x18];
};

template <class TEvent>
class BSTEventSource
{
private:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class ActorCause;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSInventoryList;
class BGSKeyword;
class BGSLocation;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
class BShkbAnimationGraph;
class BipedAnim;
class DialogueResponse;
class Explosion;
class ExtraDataList;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
struct LOADED_REF_DATA;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class Projectile;
enum RESET_3D_FLAGS;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESForm;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class hkVector4f;
struct hknpBodyId;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryItem
{
    class Stack;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0> class BSScrapArray;
template <class T0> class BSTEventSource;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;
template <class T0> class SettingT;


class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
    TESObjectREFR();
    TESObjectREFR(const TESObjectREFR&);
    TESObjectREFR& operator=(const TESObjectREFR&);

    virtual ~TESObjectREFR();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const throw();
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
protected:
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
public:
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;
protected:
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
public:
    virtual bool HasKeywordHelper(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const;
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvtC, BSTEventSource<BGSInventoryListEvent::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& arEvtC, BSTEventSource<BSAnimationGraphEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BSActiveGraphIfInactiveEvent&, BSTEventSource<BSActiveGraphIfInactiveEvent>*);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const;

    bool Get3D(BSScrapArray<NiAVObject*>& ar3DA) const;

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;
    static TESObjectREFR* pPlayerRefr;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }

    BSPointerHandleSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};


class NiNode : public NiAVObject
{
public:
    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x20];
};

class BSDismember
{
public:
    struct DismemberCSData
    {
        void ClearBuffers() throw();
        void DeleteBuffers() throw();

        unsigned char unknown000[0x1f0];
        NiPointer<BSSubIndexTriShape> pOriginalTri;
        unsigned int SegmentId;
        unsigned char unknown1fc[0x4];
    };
};

class BGSDismembermentManager;


template <class T0, class T1>
struct BSTSDMTraits
{
    unsigned char unknown000[0x1];
};


template <class T0>
struct BSTSingletonSDMOpStaticBuffer
{
    BSTSingletonSDMOpStaticBuffer(const BSTSingletonSDMOpStaticBuffer<T0>&);
    BSTSingletonSDMOpStaticBuffer();
    ~BSTSingletonSDMOpStaticBuffer();
    const BSTSingletonSDMOpStaticBuffer<T0>& operator=(const BSTSingletonSDMOpStaticBuffer<T0>&);

    unsigned char unknown000[0x1];
};


template <class T0>
struct BSTSingletonSDMBase : public T0, private BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>
{
    BSTSingletonSDMBase(const BSTSingletonSDMBase<T0>&);
    BSTSingletonSDMBase();
    ~BSTSingletonSDMBase();
    const BSTSingletonSDMBase<T0>& operator=(const BSTSingletonSDMBase<T0>&);

    unsigned char unknown000[0x1];
};


template <class T0, template <class> class T1>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >
{
    BSTSingletonSDM();
    BSTSingletonSDM(const BSTSingletonSDM<T0, T1>&);
    ~BSTSingletonSDM();

    unsigned char unknown000[0x1];
};




class BGSDismembermentManager : public BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    class DismemberState
    {
    public:
        DISMEMBERMENT_CREATION_DATA CreationData;
        BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator> PostProcessShapeDataArray;
        BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator> PostProcessDecalArray;
        NiPointer<NiNode> spPrevLimb;
        NiNode* pLimbRoot;
    };


    class DismemberStateRing
    {
    public:

        struct Buffer
        {
            char Data[224];
        };

        DismemberStateRing();
        ~DismemberStateRing();

        static const unsigned int BufferCount;
        static const unsigned int RingSizeC;
        static const unsigned __int64 WriteMarkC;

        unsigned char unknown000[0xa00];
        BGSDismembermentManager::DismemberStateRing::Buffer BufferA[128];
        BGSDismembermentManager::DismemberState* PendingA[256];
        BSTAtomicValue<unsigned __int64> Claimed;
        unsigned char unknown8208[0x38];
        unsigned __int64 Committed;
        unsigned char unknown8248[0x38];
        unsigned __int64 ProcessCursor;
        unsigned char unknown8288[0x38];
        unsigned __int64 PostProcessCursor;
        unsigned char unknown82c8[0x38];
        BSTAtomicValue<unsigned __int64> ConsumptionBarrier;
        unsigned char unknown8308[0x78];
    };

    BGSDismembermentManager();
    ~BGSDismembermentManager();

private:
    void HandleLimbReplacement(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement) throw();
    void ApplyPostDismemberment(BGSDismembermentManager::DismemberState& arInput) throw();
    void FinalizeDismemberment(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& aspLimb, NiPointer<NiNode>& aspPrevLimb) throw();
    void MergePreviousSeveredLimbs(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& aspLimb, NiPointer<NiNode>& aspPrevLimb, Actor* apActor);
    void PostprocessCut(NiPointer<NiNode>& aOutput, BGSDismembermentManager::DismemberState& arInput) throw();

public:
    static SettingT<INISettingCollection> iNumSteps;
    static SettingT<INISettingCollection> bDisplayCutPlanes;
    static const NiPoint3A NegOneC;
    static const unsigned int NumSubSegmentMaxC;

    unsigned char unknown000[0x7f];
    BGSDismembermentManager::DismemberStateRing StateRing;
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    unsigned char unknown8404[0x3c];
    NiPoint3A RefPoseBinormal;
    NiPoint3A RefPoseTangent;
    float fFinalCutOffset;
    unsigned char unknown8464[0x1c];
};

void BGSDismembermentManager::ApplyPostDismemberment(DismemberState& arInput) throw()
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactorhandle(arInput.CreationData.hActor);

    if (spactorhandle && spactorhandle->Get3D(false))
    {
        NiPointer<NiNode> splimbReplacement;

        PostprocessCut(splimbReplacement, arInput);
        HandleLimbReplacement(arInput.CreationData, splimbReplacement, arInput.spPrevLimb);
        FinalizeDismemberment(arInput.CreationData, splimbReplacement, arInput.spPrevLimb);
    }
    else
    {
        for (BSTArrayIterator<BSDismember::DismemberCSData*> iter(arInput.PostProcessShapeDataArray.rawSize() == 0 ? 0 : arInput.PostProcessShapeDataArray.rawData()), iterEnd(arInput.PostProcessShapeDataArray.rawSize() == 0 ? 0 : arInput.PostProcessShapeDataArray.rawData() + arInput.PostProcessShapeDataArray.rawSize()); iter != iterEnd; ++iter)
        {
            BSDismember::DismemberCSData* pCSData = *iter;

            pCSData->ClearBuffers();
            pCSData->DeleteBuffers();
            pCSData->pOriginalTri = 0;
            delete pCSData;
        }
    }
}

