#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "OBJ_REFR.h"
#include "BSTEventSink.h"
#include "shared/BGSEquipIndex.h"

// src: PC_PDB_2019 0x1401c0040 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases, layouts
// and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (class BSFixedString: its constructor from a string 0x141b41d40 and destructor 0x141b41e60); src: PDB
// 1.10.155 (the member)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class TESObjectREFR;
class HandleManager;
class TESBoundObject;
class TESFile;
class TBO_InstanceData;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
struct FORM;
struct FORM_GROUP;
namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}
template <class, class>
struct BSTDefaultScatterTable;
template <class, class, template <class, class> class>
class BSTHashMap;

// src: PDB 1.10.155 (base over the shared BaseFormComponent, the destructor, virtual slots 2 to 73 with their parameters
// (the IsReference pair in descending slot order), members, GetFormID with the body of the game's own copy 0x1400234c0;
// the size, 0x20); a private stand-in until the shared TESForm has its inline members
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>*);
    virtual bool AddChange(int);
    virtual void RemoveChange(int);
    virtual bool FindInFileFast(TESFile*);
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char*, unsigned int) const;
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
    virtual void SetOnLocalMap(bool);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool);
    virtual void SetAltered(bool);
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
    virtual const char* GetTextForParsedSubTag(const BSFixedString&) const;
    virtual void Copy(TESForm*);
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void CreateGroupData(FORM*, FORM_GROUP*);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char*);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char);
    virtual bool LoopingActivate(TESObjectREFR*, TESObjectREFR*);
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    virtual void SetFormID(unsigned int, bool);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData*, const TESForm*) const;

    unsigned int GetFormID() const { return iFormID; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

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

// src: PDB 1.10.155 (member, the constructor from a pointer, the destructor, operator->)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }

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

// src: PDB 1.10.155 (base, the copy constructor and its parameter, the assignment from a value)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}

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
// operator*, operator->, operator== with a pointer, getPtr, Acquire and Release)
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
    TObject& operator*() const { return *m_pObject; }
    TObject* operator->() const { return m_pObject; }
    bool operator==(TObject* apObject) const { return m_pObject == apObject; }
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

class BGSAnimationSequencer;
class BGSDialogueBranch;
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
class ActorCause;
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
class BSFixedString;
class NiCullingProcess;

// src: PDB 1.10.155 (base over the shared NiRefObject, the destructor, virtual slots 2 to 39 with their parameters
// (the IsNode pair in descending slot order))
// src: PDB 1.10.155 (base, the destructor; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    // NiObjectNET::SetName(BSFixedString&& amName) (src: PDB 1.10.155, with its parameter): the shared map does not name
    // this copy
    void SetName(BSFixedString&& amName);

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 57 with their parameters, m_pkParent; the size, 0x120)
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

    NiNode* m_pkParent;
    unsigned char unknown030[0xf0];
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

class AIProcess;

// src: PDB 1.10.155 (base, pCurrentProcess; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x1f0];
    AIProcess* pCurrentProcess;
    unsigned char unknown308[0x188];
};

class BipedAnim;

// src: PDB 1.10.155 (ForceWeaponDrawnSheathed and its parameters; the size, 0xe8)
class AIProcess
{
public:
    void ForceWeaponDrawnSheathed(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, Actor* apActor,
                                  BIPED_OBJECT aeBipedObjectWeapon);

    unsigned char unknown000[0xe8];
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

// FixedStrings::strWeaponSpeed (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString FixedStrings_strWeaponSpeed;

namespace FixedStrings
{
    // src: PDB 1.10.155 (QWeaponSpeed; its game copy in this unit returns the string above)
    inline const BSFixedString& QWeaponSpeed() { return FixedStrings_strWeaponSpeed; }
}

// src: PDB 1.10.155 (base, the virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (enumerator used here, its value)
enum WEAPON_TYPE
{
    WEAPON_NONE = -1
};

// src: PDB 1.10.155 (base, the nested InstanceData (base, fSpeed, eType, the virtual destructor; the size, 0x138) and Data,
// WeaponData; the size, 0x300)
class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        virtual ~InstanceData();

        unsigned char unknown010[0xb8];
        float fSpeed;
        unsigned char unknown0cc[0x6b];
        char eType;
    };

    // src: PDB 1.10.155 (base; the size, 0x138)
    struct Data : public InstanceData
    {
    };

    // src: PDB 1.10.155 (QWeaponType, GetSpeed and its parameter, the bodies of the game's copies 0x140074de0 and
    // 0x1401c8a90)
    WEAPON_TYPE QWeaponType() const { return static_cast<WEAPON_TYPE>(WeaponData.eType); }
    float GetSpeed(const InstanceData* apData) const { return apData ? apData->fSpeed : WeaponData.fSpeed; }

    unsigned char unknown068[0x130];
    Data WeaponData;
    unsigned char unknown2d0[0x30];
};

// src: PDB 1.10.155 (members, the constructor from a form, IsValid, operator==, operator->)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    bool IsValid() const { return pObject != 0; }
    bool operator==(const BGSObjectInstance& arObjectInstance) const
    {
        return arObjectInstance.pObject == pObject && arObjectInstance.spInstanceData.pPtr == spInstanceData.pPtr;
    }
    TESForm* operator->() const { return pObject; }

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (base, operator->, QInstanceData)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* operator->() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(spInstanceData.pPtr);
    }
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

class BSAnimationGraphEvent;
class BSAnimationGraphManager;
class NiQuaternion;

// src: PDB 1.10.155 (the virtual destructor, the SetGraphVariable overloads and their parameters; the size, 0x8)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool SetGraphVariable(const BSFixedString& arVariable, const NiQuaternion& arValue);
    bool SetGraphVariable(const BSFixedString& arVariable, const NiPoint3& arValue);
    bool SetGraphVariable(const BSFixedString& arVariable, float afValue);
    bool SetGraphVariable(const BSFixedString& arVariable, int aiValue);
    bool SetGraphVariable(const BSFixedString& arVariable, bool abValue);
};

// src: PDB 1.10.155 (bases, members; the size, 0x28)
class WeaponAnimationGraphManagerHolder : public IAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>,
                                          public BSIntrusiveRefCounted
{
public:
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
};


// src: PDB 1.10.155 (base, members, the destructor, SetBipedWeapon, AttachBipedWeapon, LoadAndAttachAddOn, GetBipedObject
// and CreateAnimationGraphManagerHolder (private) with their parameters)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    void SetBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    void AttachBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    static NiAVObject* LoadAndAttachAddOn(TESModel* apModel, BIPED_OBJECT aeAttachmentType, TESObjectREFR* apRequester,
                                          BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped,
                                          NiAVObject* apObj3D);
    static BIPED_OBJECT GetBipedObject(TESObjectREFR* apActor, TESForm* apItem, BGSEquipIndex aEquipIndex);

private:
    bool CreateAnimationGraphManagerHolder(const BIPED_OBJECT aeSlotC, TESObjectREFR& arParentHolder);

public:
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

// pPlayer (src: PDB 1.10.155), the player: a global the shared map does not name
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PDB 1.10.155 (iGlobalFlags, GetSaveGameLoading with the body of the game's copy 0x1400b31f0; the size, 0x370)
class BGSSaveLoadGame
{
public:
    bool GetSaveGameLoading() const { return (iGlobalFlags & 2) ? true : false; }

    unsigned char unknown000[0x360];
    unsigned int iGlobalFlags;
    unsigned char unknown364[0xc];
};

// pSaveLoadGame (src: PDB 1.10.155): a global the shared map does not name
extern BGSSaveLoadGame* pSaveLoadGame;

class ProcessLists;
class PositionPlayerEvent;

// The function-local static the shared map does not name (src: PDB 1.10.155 for its name)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // QInstancePtr's pinstanceS, ProcessLists' singleton

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits: the singleton's type and its storage operations; both typedef names
// are ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base, its private storage-operations base,
// QInstance and QInstancePtr). QInstancePtr's function-local static pinstanceS has no map name: the one instance this
// text uses (ProcessLists') is read through its address.
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    static ObjectType& QInstance() { return *QInstancePtr(); }

private:
    static ObjectType*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_ProcessLists; }
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

// src: PDB 1.10.155 (bases, SuspendReferenceTempEffects and its parameter; the size, 0x218)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SuspendReferenceTempEffects(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReference);

    unsigned __int64 unknown010[0x41];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BipedAnim::AttachBipedWeapon.
// src: PDB 1.10.155 (its class key, the captures pssn, pactor and bfirstPerson, the constructor and the call operator's
// declaration); the closure only carries the captures here: its call operator is inlined into the instance below
class lambda_b548809170cc7245b61d6187626d0412
{
public:
    lambda_b548809170cc7245b61d6187626d0412(ShadowSceneNode*& _Pssn, Actor*& _Pactor, bool& _BfirstPerson)
        : pssn(_Pssn), pactor(_Pactor), bfirstPerson(_BfirstPerson) {}
    BSVisit::BSVisitControl operator()(NiAVObject* apObj) const;

    ShadowSceneNode*& pssn;
    Actor*& pactor;
    bool& bfirstPerson;
};

// BSVisit::TraverseScenegraphAVObjects<lambda_b548809170cc7245b61d6187626d0412> (src: PDB 1.10.155, with its
// parameters): an instance over the lambda type that the shared map does not name
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_b5488091(NiAVObject* apAVObject, const lambda_b548809170cc7245b61d6187626d0412& visitor);

// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char*, unsigned __int64, const char*, ...);

// src: PC_PDB_2019 0x1401c0040
void BipedAnim::AttachBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
{
    if (!arWeapon.IsValid() || arWeapon->cFormType != 0x2b || arWeapon->QWeaponType() <= WEAPON_NONE)   // WEAP_ID
        return;

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactorRef(hActorRef);
    if (!spactorRef)
        return;

    // Q14: the weapon's biped slot, kept for the bytes (the PDB lists no such local)
    const BIPED_OBJECT eBipedObject = GetBipedObject(spactorRef, arWeapon.pObject, aEquipIndex);
    if (eBipedObject == BO_NONE)
        return;

    if (arWeapon == object[eBipedObject].Parent && object[eBipedObject].spPartClone)
        return;
    if (object[eBipedObject].pPart && bufferedObjects[eBipedObject].spPartClone &&
        object[eBipedObject].pPart == bufferedObjects[eBipedObject].pPart &&
        object[eBipedObject].Parent == bufferedObjects[eBipedObject].Parent)
        return;

    SetBipedWeapon(arWeapon, aEquipIndex);
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spthis(this);
    ProcessLists::QInstance().SuspendReferenceTempEffects(hActorRef);

    bool bfirstPerson = false;
    Actor* pactor = 0;
    if (spactorRef->cFormType == 0x41)   // ACHR_ID
        pactor = static_cast<Actor*>(spactorRef.getPtr());
    if (spactorRef == pPlayer_2)
    {
        bfirstPerson = pPlayer_2->Is1stPersonBiped(spthis);
        object[eBipedObject].spPartClone = LoadAndAttachAddOn(object[eBipedObject].pPart, eBipedObject, spactorRef, spthis,
                                                              pPlayer_2->Get3D(bfirstPerson));
    }
    else
    {
        object[eBipedObject].spPartClone = LoadAndAttachAddOn(object[eBipedObject].pPart, eBipedObject, spactorRef, spthis, 0);
    }

    if (object[eBipedObject].spPartClone)
    {
        char newName[260];
        BSsprintf(newName, 260, "Weapon %s (%08X)", object[eBipedObject].Parent->GetFormEditorID(),
                  object[eBipedObject].Parent->GetFormID());
        object[eBipedObject].spPartClone->SetName(BSFixedString(newName));

        if (CreateAnimationGraphManagerHolder(eBipedObject, *spactorRef))
            object[eBipedObject].spObjectGraphManager->SetGraphVariable(FixedStrings::QWeaponSpeed(),
                                                                         arWeapon->GetSpeed(arWeapon.QInstanceData()));

        if (pactor)
        {
            if (pactor->pCurrentProcess && !pSaveLoadGame->GetSaveGameLoading())
                pactor->pCurrentProcess->ForceWeaponDrawnSheathed(spthis, pactor, eBipedObject);

            ShadowSceneNode* pssn = BSShaderManager::GetShadowSceneNode(0);
            if (pssn)
                BSVisit_TraverseScenegraphAVObjects_lambda_b5488091(object[eBipedObject].spPartClone, lambda_b548809170cc7245b61d6187626d0412(pssn, pactor, bfirstPerson));
        }
    }
}
