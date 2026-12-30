#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "OBJ_REFR.h"
#include "shared/BGSEquipIndex.h"

// src: PC_PDB_2019 0x1401c4510 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases, layouts
// and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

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

// src: PDB 1.10.155 (member, the default constructor, the copy constructor and its parameter, the destructor, the
// assignments from a pointer and from a smart pointer, the conversions, operator->, getPtr, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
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

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arOther.m_pObject);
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
    unsigned char unknown020[0x48];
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
// src: PDB 1.10.155 (base over the shared NiRefObject; the size, 0x10)
// src: PDB 1.10.155 (base, the destructor; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, the destructor; the size, 0x120)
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

namespace BSModelDB
{
    // src: PDB 1.10.155 (the model database traits: the data type and the arguments type)
    struct DBTraits
    {
        typedef NiPointer<NiNode> DataType;

        struct ArgsType
        {
            unsigned char unknown000[0xc];
        };
    };
}

namespace BSResource
{
    template <class Traits>
    class EntryDB;

    template <class EntryType, class Database>
    class RHandleType;

    // src: PDB 1.10.155 (the entry base: its layout is a gap named by its offset)
    struct EntryBase
    {
        unsigned char unknown000[0x18];
    };

    // src: PDB 1.10.155 (the entry: its base, the next pointer, the data and the user flags)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry<T, Args>* pNext;
        T Data;
        unsigned int UserFlags;
    };

    // src: PDB 1.10.155 (the database traits: the argument type and the entry type)
    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs
        {
            unsigned char unknown000[0x18];
        };
        typedef Entry<typename Traits::DataType, CArgs> EntryType;
    };

    // src: PDB 1.10.155 (the database base helper: ReleaseEntryAction)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        unsigned char unknown000[0x10];
    };

    // src: PDB 1.10.155 (the entry queue: Push; its members are a gap named by its offset)
    template <class EntryType>
    struct EntryQueue
    {
        void Push(EntryType* apEntry);

        unsigned char unknown000[0x18];
    };

    // src: PDB 1.10.155 (the bucket queue: its buckets, the volatile step count, Push)
    template <class EntryType, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        void Push(EntryType* apEntry, unsigned int auiStepDelay)
        {
            PushAbsolute(apEntry, uiStep + auiStepDelay);
        }

        void PushAbsolute(EntryType* apEntry, unsigned int auiAbsoluteStep)
        {
            Buckets[auiAbsoluteStep & (BucketCount - 1)].Push(apEntry);
        }

        EntryQueue<EntryType> Buckets[BucketCount];
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (the database base: Release, QueueRelease and the release queue at +0x88600)
    template <class Traits>
    struct EntryDBBase : protected EntryDBBaseUtil
    {
        void Release(typename Traits::EntryType* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                QueueRelease(apEntry);
        }

        void QueueRelease(typename Traits::EntryType* apEntry) { ReleaseQueue.Push(apEntry, 511); }

        unsigned char unknown010[0x885f0];
        EntryBucketQueue<typename Traits::EntryType, 512> ReleaseQueue;
    };

    // src: PDB 1.10.155 (the database interface: the virtual destructor; the rest is a gap named by its offset)
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();

    private:
        unsigned char unknown008[0xf8];
    };

    // src: PDB 1.10.155 (the database: its interface and base)
    template <class Traits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    };
}

// The model database's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised instance pointer of the database's singleton base (src: PDB 1.10.155), which the
// game reads where a handle is released.
extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource
{
    // src: PDB 1.10.155 (the resource handle: its entry pointer, the destructor and Release)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType() { Release(pEntry); }

        static void Release(EntryType* apEntry)
        {
            if (apEntry)
                BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(apEntry);
        }

        EntryType* GetPtr() const { return pEntry; }

        EntryType* pEntry;
    };
}

namespace BSModelDB
{
    bool GetCached(const char* apNameText,
                   BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                       BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                       BSResource::EntryDB<DBTraits> >& arResult);
}

class BGSModelMaterialSwap;
class Actor;

namespace BSResource
{
    struct ID;
}

// src: PDB 1.10.155 (base, virtual slot 7 GetModel, members at their offsets; the size, 0x30)
class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel();
    virtual const char* GetModel() const;

    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
    unsigned char unknown02d[0x3];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (RetrieveBehaviorGraphDataFrom3D and its parameters)
namespace AnimationSystemUtils
{
    bool RetrieveBehaviorGraphDataFrom3D(const NiAVObject& ar3D, const char* apModelName, BSFixedString& arGraphPath);
}

// src: PDB 1.10.155 (GetProjectForActor and its parameter)
namespace BGSAnimationSystemUtils
{
    const char* GetProjectForActor(const Actor& arActorC);
}

// src: PDB 1.10.155 (the comparison and its parameters)
bool operator!=(const BSFixedString& aLhs, const char* apRhs);

// src: PDB 1.10.155 (enumerators used here, their values)
enum BIPED_OBJECT
{
    BO_NONE = -1,
    BO_QUIVER = 0x28,
    BIPED_OBJECT_COUNT = 0x2c
};

class TESAmmo;
class TESObjectARMA;
class BGSTextureSet;
class BGSObjectInstanceExtra;
class ModelReferenceEffect;
class WeaponAnimationGraphManagerHolder;

// src: PDB 1.10.155 (base, the virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (members, the constructor from a form, the assignment, IsValid, operator==, operator!=,
// operator->)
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
    bool operator!=(const BGSObjectInstance& arObjectInstance) const
    {
        return arObjectInstance.pObject != pObject || arObjectInstance.spInstanceData.pPtr != spInstanceData.pPtr;
    }
    TESForm* operator->() const { return pObject; }

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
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

// src: PDB 1.10.155 (base, members, the destructor, GetBipObject with its parameter, AttachBipedAmmo and
// RetrieveProjectForBipedSlot (private) with their parameters; the size, 0x1e58)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
    void AttachBipedAmmo(TESAmmo* apAmmo);
    BIPOBJECT* GetBipObject(BIPED_OBJECT aeBipedObject) { return &object[aeBipedObject]; }

private:
    bool RetrieveProjectForBipedSlot(BIPED_OBJECT aeSlot, BSFixedString& arProjectPath);

public:
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};


// src: PC_PDB_2019 0x1401c4510
bool BipedAnim::RetrieveProjectForBipedSlot(BIPED_OBJECT aeSlot, BSFixedString& arProjectPath)
{
    bool bRetVal = false;  // result for this slot
    if (GetBipObject(aeSlot)->Parent.IsValid() && GetBipObject(aeSlot)->Parent->cFormType != 0x69)   // ARMA_ID
    {
        NiPointer<NiAVObject> spPartClone(object[aeSlot].spPartClone);  // the part clone for this slot
        if (!spPartClone)
        {
            if (object[aeSlot].pPart)
            {
                BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
                    BSResource::EntryDB<BSModelDB::DBTraits> >
                    modelHandle;
                if (BSModelDB::GetCached(object[aeSlot].pPart->GetModel(), modelHandle))
                    spPartClone = modelHandle.GetPtr()->QData();
            }
        }
        if (spPartClone)
        {
            bRetVal = AnimationSystemUtils::RetrieveBehaviorGraphDataFrom3D(*spPartClone, 0, arProjectPath);
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprefr(hActorRef);
            Actor* pactor = 0;  // the actor, when the handle resolves to one
            if (sprefr && sprefr->cFormType == 0x41)   // ACHR_ID
                pactor = static_cast<Actor*>(sprefr.getPtr());
            if (bRetVal && pactor)
                bRetVal = arProjectPath != BGSAnimationSystemUtils::GetProjectForActor(*pactor);
        }
    }
    return bRetVal;
}
