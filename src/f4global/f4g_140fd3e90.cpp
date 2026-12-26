#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "TESFileContainer.h"
#include "ENUM_FORM_ID.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140fd3e90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (base, IncRefCount, DecRefCount, QRefCount, IsHandleValid, QHandleEntryIndex, ClearHandleEntryIndex and
// SetHandleEntryIndex; a private stand-in because the shared header declares no QRefCount)
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QRefCount() const { return m_uiRefCount & 0x3ff; }
    bool IsHandleValid() const { return QRefCount() != 0; }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
    void ClearHandleEntryIndex();
    void SetHandleEntryIndex(unsigned int auiIndex);
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the game's own
// copies above have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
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

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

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

// src: PDB 1.10.155 (class template, base, the constructors and assignments; a private stand-in because the shared header declares no constructors)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiVal) : Handle()
    {
        this->iBits = aiVal;
    }

    const BSPointerHandle& operator=(const Handle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
class BSReadWriteLock;
class BaseFormComponent;
enum CHUNK_ID;
enum ENUM_FORM_ID;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class Actor;
class TESForm;
class TESObjectREFR;
namespace BGSMod { namespace Template
{
    class Items;
}}
template <class T0, class TScatterValue> struct BSTDefaultScatterTable;
template <class T0, class TScatterValue, template <class, class> class TScatterTable> class BSTHashMap;

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 7 to 73 (overload groups in descending slot order), the overrides declared, methods GetFormByNumericID, GetFormID, parameter names, static members, the size, 0x20, gaps named by their offset)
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
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    static TESForm* GetFormByNumericID(unsigned int aiSearchID);
    unsigned int GetFormID() const { return iFormID; }
    Actor* IsActor() { return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0; }   // ACHR_ID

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

    TESFileContainer SourceFiles;    // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
    unsigned char unknown01b[0x5];
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

class BSAnimationGraphManager;
class BSAnimationGraphChannel;
class BShkbAnimationGraph;
class NiAVObject;
template <class T> class BSScrapArray;
template <class T, template <class> class TRefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class, virtual slots, NotifyAnimationGraph and its parameter; a private stand-in because the shared header declares no NotifyAnimationGraph)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
protected:
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
public:
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
private:
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, bool& arbOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, int& ariOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, float& arfOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, float& arOut) const;
public:
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);

    bool NotifyAnimationGraph(const BSFixedString& arEventName) { return NotifyAnimationGraphImpl(arEventName); }
};

class TESObjectREFR;
class TrapData;
class HandleManager;

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle, a .rdata value the shared map does not name; read through its placeholder
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as the game's own copies
// of the 21 / 5 instance have them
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

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (class template, GetHandle and CreateHandle with their parameters)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;

    static HandleType CreateHandle(T* apPtr);
    static HandleType GetHandle(T* apPtr)
    {
        if (apPtr && !apPtr->QRefCount())
            return DAT_1438cce04;
        return CreateHandle(apPtr);
    }

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the base, the constructors with their parameter ahHandle)
template <class TManager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManager::GetSmartPointer(ahHandle, *this);
    }
};

class ActorCause;
class TESObjectCELL;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSLocation;
class BGSOutfit;
class BGSObjectInstance;
class BGSScene;
class BSFaceGenNiNode;
class DialogueResponse;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TargetEntry;
class TESActorBase;
class TESBoundObject;
class TESPackage;
class TESTopicInfo;
class TrapEntry;
class BGSEquipIndex;
struct BGSEquipSlot;
enum BIPED_OBJECT
{
};
enum RESET_3D_FLAGS
{
};
enum ITEM_REMOVE_REASON
{
};
namespace MagicSystem
{
    enum CastingSource
    {
    };
}
// src: PDB 1.10.155 (class template, member)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T0>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T0& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T0* apItem) : pCurrent(apItem) {}

    const T0* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator)
template <class T0>
class BSTArrayIterator : public BSTArrayConstIterator<T0>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T0& operator*() const { return *const_cast<T0*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T0* apItem) : BSTArrayConstIterator<T0>(apItem) {}
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, operator[], AddUninitialized
// and ConstructDefaultItems with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    typedef BSTArrayConstIterator<T> const_iterator;

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add()
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            ConstructDefaultItems(uiIndex, 1);
        return uiIndex;
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};




// src: PDB 1.10.155 (class template, Notify, members at their offsets, the size, 0x58); a private stand-in for the
// kit header, which does not declare Notify
template <class TEvent>
class BSTEventSource
{
public:
    void Notify(const TEvent&);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
    uint8_t unknown051[0x7];
};

// src: PDB 1.10.155 (bases, virtual slots 74 to 112 in descending order for overload groups, GetHandle, the size, 0x110; a private
// stand-in because the shared header declares no virtual list)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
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

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() { return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(this); }

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    // TESObjectREFR::SetTargeted (src: PDB 1.10.155): the shared map has no name at this address.
    void FUN_1403f4c10(bool abVal);

    TESObjectCELL* pParentCell;   // B8
    uint8_t unknown0c0[0x50];
};

// src: PDB 1.10.155 (enumeration COL_LAYER, the enumerators used here)
enum COL_LAYER
{
    L_UNIDENTIFIED = 0,
    L_BIPED = 8,
    L_WATER = 0xb,
    L_DEADBIP = 0x20,
    L_BIPED_NO_CC = 0x21
};

// src: PDB 1.10.155 (enumeration ImpactResult, the enumerators)
enum ImpactResult
{
    IR_NONE = 0,
    IR_DESTROY = 1,
    IR_BOUNCE = 2,
    IR_IMPALE = 3,
    IR_STICK = 4,
    IR_COUNT = 5
};

namespace BGSBodyPartDefs
{
    // src: PDB 1.10.155 (enumeration, the enumerator used here)
    enum LIMB_ENUM
    {
        LIMB_NONE = -1
    };
}


class BGSSaveGameBuffer;
class BGSSaveFormBuffer;
class BGSImpactDataSet;
class BGSMaterialType;
class TESAmmo;
class TESObjectWEAP;
class TBO_InstanceData;

// src: PDB 1.10.155 (class, members, the size, 0x4, and SaveGame with its parameter)
class BGSEquipIndex
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    unsigned int uiIndex;
};

// src: PDB 1.10.155 (class, members, the size, 0x18, GetActorCauseID and iActorCauseID)
class ActorCause
{
public:
    int GetActorCauseID() { return iActorCauseID; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x10, and the SaveGame overload used here with its parameters)
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahShooter) const;

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template over its base, the size, 0x10)
template <class T0>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, SaveFormID and SaveVariableSizedValue, with their parameters); SaveData writes a value of its own
// size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the
// game's own copies of them do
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
    void SaveData(const int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const NiMatrix3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    void SaveVariableSizedValue(unsigned int aiVariableValue);

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (class, the base, the size, 0x30)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
    uint8_t unknown018[0x18];
};

// src: PDB 1.10.155 (class, the member at its offset, the size, 0x8)
struct bhkCollisionQueryResultHandle
{
    unsigned __int64 ullData;
};

class bhkNPCollisionObject;
class BSMagicShaderParticles;
class EffectSetting;
class NiLight;
class NiNode;
class QueuedFile;
class hknpAllHitsCollector;
class hknpShape;

namespace CELLJobs
{
    struct AnimatedRefJobData;
}

// src: PDB 1.10.155 (class, the base, the size, 0x148)
class BGSExplosion : public TESForm
{
    uint8_t unknown020[0x128];
};

// src: PDB 1.10.155 (class, the base, the size, 0xd0)
class MagicItem : public TESForm
{
    uint8_t unknown020[0xb0];
};

// src: PDB 1.10.155 (class, the base, the size, 0x1b0)
class TESAmmo : public TESForm
{
    uint8_t unknown020[0x190];
};

// src: PDB 1.10.155 (class, members, the size, 0x8)
class BSSoundHandle
{
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
    unsigned char unknown006[2];
};

// src: PDB 1.10.155 (enumeration, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_GAME_PROJECTILE = 0x6a
};

// src: PDB 1.10.155 (member, constructor, destructor, Enter, Leave and their parameters); the thread's memory
// context is set for the scope and the old one put back at its end
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (class, member, the size, 0x4, and GetLayer)
class CFilter
{
public:
    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7f); }

    unsigned int uiFilter;
};

// src: Havok 2014.1.0 SDK, hkHandle.h (struct hknpBodyId over hkHandle)
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class NiRTTI;
class bhkWorld;
class hknpBSWorld;

// src: PDB 1.10.155 (class, base public NiRefObject, virtual slots 2 to 4 (the IsNode pair in descending slot order), the size, 0x10)
class NiExtraDataContainer;
class NiTimeController;

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PDB 1.10.155 (class, base, m_pkParent and m_kWorld at their offsets, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    uint8_t unknown030[0x40];
    NiTransform m_kWorld;
    uint8_t unknown0a8[0x78];
};

// src: PDB 1.10.155 (class, base, the IsNode override used here, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual NiNode* IsNode();

    uint8_t unknown120[0x20];
};

// src: PDB 1.10.155 (class, the member at its offset, the size, 0x18)
class NiCollisionObject : public NiObject
{
public:
    NiAVObject* m_pkSceneObject;
};

// src: PDB 1.10.155 (class, the base, the size, 0x20)
class bhkNPCollisionObjectBase : public NiCollisionObject
{
    uint8_t unknown018[0x8];
};

class bhkPhysicsSystem;

// src: PDB 1.10.155 (class, bases, members at their offsets, the size, 0x30, and the static Getbhk and
// GetbhkNPCollisionObject with their parameters)
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObj);

    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
    uint8_t unknown02c[0x4];
};

// src: PDB 1.10.155 (class, the base, member at its offset, the size, 0x180)
class bhkWorld : public NiObject
{
public:
    uint8_t unknown010[0x50];
    hkRefPtr<hknpBSWorld> spWorldNP;
    uint8_t unknown068[0x118];
};

// src: PDB 1.10.155 (class, the base, GetbhkWorld, the size, 0xf0)
class TESObjectCELL : public TESForm
{
public:
    bhkWorld* GetbhkWorld() const;

    uint8_t unknown020[0xd0];
};

// src: PDB 1.10.155 (class, the base, GetClosestBone and GetDamageLocation with their parameters, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    NiNode* GetClosestBone(NiPoint3& arImpactLocation, const NiPoint3& arMovementDirection);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode* apNode);

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x24)
struct DECAL_DATA_DATA
{
    float fDecalMinWidth;
    float fDecalMaxWidth;
    uint8_t unknown008[0x1c];
};

// src: PDB 1.10.155 (class, member, the size, 0x24)
class DecalData
{
public:
    DECAL_DATA_DATA Data;
};

class BGSImpactData;

// src: PDB 1.10.155 (class, the base, GetImpactData with its parameter, the size, 0x58)
class BGSImpactDataSet : public TESForm
{
public:
    BGSImpactData* GetImpactData(const BGSMaterialType* apType);

    uint8_t unknown020[0x38];
};

// src: PDB 1.10.155 (class, the base, members at their offsets, the size, 0xc0)
class BGSImpactData : public TESForm
{
public:
    // src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
    struct IMPACT_DATA_DATA
    {
        uint8_t unknown000[0x15];
        unsigned char cResultOverride;
        uint8_t unknown016[2];
    };

    uint8_t unknown020[0x30];
    IMPACT_DATA_DATA Data;
    uint8_t unknown068[0x30];
    DecalData DData;
    float MaxFootstepParticleDist;
};

// src: PDB 1.10.155 (class, the base, GetImpactDataSet with its parameter, the size, 0x1b0)
class EffectSetting : public TESForm
{
public:
    BGSImpactDataSet* GetImpactDataSet(bool abDualCasting);

    uint8_t unknown020[0x190];
};

// src: PDB 1.10.155 (class, base, the size, 0x10)
class TBO_InstanceData
{
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (class, nested InstanceData and Data, the member at its offset, the size, 0x300)
class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData : TBO_InstanceData
    {
        uint8_t unknown010[0x48];
        BGSImpactDataSet* pImpactDataSet;
        uint8_t unknown060[0xd8];
    };
    struct Data : InstanceData
    {
    };

    uint8_t unknown020[0x178];
    Data WeaponData;
    uint8_t unknown2d0[0x30];
};

// src: PDB 1.10.155 (class, QueueWaterSplashEffects with its parameters, the size, 0x18)
class TaskQueueInterface
{
public:
    void QueueWaterSplashEffects(float afSplashingBodySize, const NiPoint3& aSplashLocation);

    uint8_t unknown000[0x18];
};

// the task queue singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the static pInstance of TaskQueueInterface (src: PDB 1.10.155)
extern TaskQueueInterface* DAT_145ac64f0;

namespace BSRandom
{
    // src: PDB 1.10.155 (Float with its parameters)
    float Float(float aMin, float aMax);
}

// src: PDB 1.10.155 (class, Stop, the size, 0x20)
class BSMagicShaderParticles
{
public:
    void Stop();

    uint8_t unknown000[0x20];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slots 198 to 233 (overload groups in descending slot order), the overrides declared, methods GetShooter, GetDesiredTarget, IsFlagSet and its parameter, SaveGame and its parameter, parameter names, static members, the size, 0x270, gaps named by their offset)
class Projectile : public TESObjectREFR
{
public:
    // src: PDB 1.10.155 (struct, members at their offsets, the size, 0x40)
    struct ImpactCreation
    {
        NiPoint3A ContactPoint;
        NiPoint3A ContactNormal;
        TESObjectREFR* pCollidee;
        CFilter CollisionFilter;
        hknpBodyId CollisionBodyId;
        unsigned int iCollisionShapeKey;
        bool bSpellCast;
        bool bBackface;
        bool bTrigger;
        uint8_t unknown037[0x9];
    };

    // src: PDB 1.10.155 (class, members at their offsets, the size, 0x60)
    class ImpactData
    {
    public:
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

        ImpactData();

        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollidee;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
        COL_LAYER eCollisionLayer;
        NiPointer<NiNode> spClosestBone;
        ImpactResult eResultOverride;
        float fDecalSize;
        unsigned int iCollisionShapeKey;
        short sTargetWorldObjectCount;
        short sTargetWorldObjectIndex;
        bool bProcessed;
        bool bSpellCast;
        bool bEffectSpawned;
        bool bBackface;
        uint8_t unknown05c[4];
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject* ap3D);
    virtual void UpdateImpl(float) = 0;
    virtual bool ProcessImpacts();
    virtual void Update3D(CELLJobs::AnimatedRefJobData& arData);
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool TurnOff(Actor* apActionActor, bool abSilent);
    virtual bool IsPermanent();
    virtual float GetGravity() const;
    virtual void CleanUpPointersOnDisable();
    virtual bool RunTargetPick();
    virtual bool GetKillOnCollision() const;
    virtual bool ShouldBeLimited() const;
    virtual bool TargetsWholeBody() const;
    virtual bool GetAllowMovement() const;
    virtual unsigned int GetCollisionGroup() const;
    virtual hknpShape* GetCollisionShape();
    virtual void InitializeImpl();
    virtual void Relaunch();
protected:
    virtual unsigned int AddImpact(const Projectile::ImpactCreation& arCData);
    virtual bool HandleHits(const hknpAllHitsCollector& arCollector, const NiPoint3& arFrom, const NiPoint3& arTo);
public:
    virtual void OnEnterTrigger();
    virtual void AddInitialVelocity();
    virtual void Handle3DLoaded();
    virtual bool ShouldUseDesiredTarget();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetShooter() const { return hShooter; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetDesiredTarget() const { return hDesiredTarget; }
    bool IsFlagSet(unsigned __int64 aeFlag) const { return (uiFlags & aeFlag) != 0; }
    BGSMaterialType* GetMaterialAtImpact(TESObjectREFR* apTargetRef, const NiPoint3& arHitLocation, CFilter aCollisionFilter, hknpBodyId aBodyId, unsigned int aShapeKey, NiNode* apClosestBone, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);

    static const unsigned __int64 ALWAYS_HIT_TARGET = 1ULL << 12;
    static const unsigned __int64 DUAL_CAST = 1ULL << 28;
    static const unsigned __int64 IMPACTED_WATER = 1ULL << 40;

    BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator> ImpactsA;  // 110
    uint8_t unknown128[0x8];
    NiTransform kFollowOffset;                                       // 130
    NiPointer<bhkNPCollisionObject> spCollisionObject;               // 170
    NiPointer<TESObjectREFR> spDroppedRefr;                          // 178
    NiPoint3 MovementDirection;                                      // 180
    NiPoint3 Velocity;                                               // 18c
    NiPointer<NiLight> spLight;                                      // 198
    NiPointer<ActorCause> spActorCause;                              // 1a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;  // 1ac
    BSSoundHandle hSndHandle;                                        // 1b0
    BSSoundHandle hSndCountdown;                                     // 1b8
    BGSExplosion* pExplosion;                                        // 1c0
    MagicItem* pSpell;                                               // 1c8
    MagicSystem::CastingSource eCastingSource;                       // 1d0
    uint8_t unknown1d4[0x4];
    EffectSetting* pAVEffect;                                        // 1d8
    NiPointer<QueuedFile> spProjectileDBFiles;                       // 1e0
    uint8_t unknown1e8[0x8];
    NiPointer<NiNode> spMuzzleFlashArt;                              // 1f0
    BSMagicShaderParticles* pParticles;                              // 1f8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;                          // 200
    uint8_t unknown204[0x4];
    NiPointer<NiAVObject> spTargetLimbObj;                           // 208
    NiAVObject* pClonePoolKey;                                       // 210
    float fPower;                                                    // 218
    float fSpeedMult;                                                // 21c
    float fRange;                                                    // 220
    float fAge;                                                    // 224
    float fDamage;                                                 // 228
    float fAlpha;                                                    // 22c
    float fExplosionTimer;                                           // 230
    float fBlinkTimer;                                   // 234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;                  // 238
    TESAmmo* pAmmoSource;                                            // 248
    BGSEquipIndex EquipIndex;                                        // 250
    float fDistanceMoved;                                            // 254
    float fMovementDelta;                                            // 258
    float fScale;                                                    // 25c
    unsigned __int64 uiFlags;                                        // 260
    bool bArtRequested;                                              // 268
    bool bAnimationsLoaded;                                          // 269
    uint8_t unknown26a[0x6];
};

// src: PC_PDB_2019 0x140fd3e90
unsigned int Projectile::AddImpact(const Projectile::ImpactCreation& arCData)
{
    AutoMemContext memContext(MC_GAME_PROJECTILE, false, __FILE__, __LINE__);

    unsigned int uiIndex = ImpactsA.Add();

    ImpactData& rImpact = ImpactsA[uiIndex];

    rImpact.eCollisionLayer = arCData.CollisionFilter.GetLayer();
    rImpact.bSpellCast = arCData.bSpellCast;
    rImpact.bBackface = arCData.bBackface;
    rImpact.iCollisionShapeKey = arCData.iCollisionShapeKey;

    bhkWorld* pWorld = pParentCell ? pParentCell->GetbhkWorld() : 0;
    rImpact.spColObj = bhkNPCollisionObject::Getbhk(pWorld ? pWorld->spWorldNP.val() : 0, arCData.CollisionBodyId);

    rImpact.kLocation = arCData.ContactPoint;
    rImpact.kNormal = arCData.ContactNormal;

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spdesiredTarget(hDesiredTarget);

    if (ImpactsA.size == 1 && IsFlagSet(ALWAYS_HIT_TARGET) && spdesiredTarget && rImpact.hCollidee.iBits != hDesiredTarget.iBits)
    {
        rImpact.hCollidee = hDesiredTarget;
        rImpact.eDamageLimb = eTargetLimb;
        rImpact.spColObj = 0;

        if (spTargetLimbObj)
        {
            rImpact.kLocation = spTargetLimbObj->m_kWorld.m_Translate;
            rImpact.kNormal = -MovementDirection;
            rImpact.kNormal.Unitize();
        }

        Actor* pActor = spdesiredTarget ? spdesiredTarget->IsActor() : 0;
        if (pActor && rImpact.eDamageLimb == BGSBodyPartDefs::LIMB_NONE)
        {
            rImpact.spClosestBone = spTargetLimbObj ? spTargetLimbObj->IsNode() : 0;
            if (!rImpact.spClosestBone)
            {
                NiPoint3 loc = rImpact.kLocation;
                rImpact.spClosestBone = pActor->GetClosestBone(loc, MovementDirection);
            }
            if (rImpact.spClosestBone)
            {
                rImpact.eDamageLimb = pActor->GetDamageLocation(rImpact.spClosestBone);
                rImpact.spColObj = bhkNPCollisionObject::GetbhkNPCollisionObject(rImpact.spClosestBone);
            }
        }
    }
    else
    {
        rImpact.hCollidee = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(arCData.pCollidee);

        Actor* pActor = arCData.pCollidee ? arCData.pCollidee->IsActor() : 0;
        if (pActor && !arCData.bTrigger)
        {
            COL_LAYER eLayer = arCData.CollisionFilter.GetLayer();
            if (eLayer == L_BIPED || eLayer == L_DEADBIP || eLayer == L_BIPED_NO_CC)
            {
                if (rImpact.spColObj)
                {
                    NiAVObject* pSceneObject = rImpact.spColObj->m_pkSceneObject;
                    rImpact.eDamageLimb = pActor->GetDamageLocation(pSceneObject ? pSceneObject->IsNode() : 0);
                }
            }
        }

        if (rImpact.eCollisionLayer == L_WATER)
            DAT_145ac64f0->QueueWaterSplashEffects(10.0f, rImpact.kLocation);

        if (!IsFlagSet(IMPACTED_WATER))
            rImpact.pMaterialType = GetMaterialAtImpact(arCData.pCollidee, rImpact.kLocation, arCData.CollisionFilter, arCData.CollisionBodyId, arCData.iCollisionShapeKey, 0, rImpact.eDamageLimb);
    }

    BGSImpactDataSet* pImpactDataSet = 0;
    if (WeaponSource.pObject)
    {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(WeaponSource.pObject);
        if (WeaponSource.spInstanceData.pPtr)
            pImpactDataSet = static_cast<TESObjectWEAP::InstanceData*>(WeaponSource.spInstanceData.pPtr)->pImpactDataSet;
        else
            pImpactDataSet = pWeapon->WeaponData.pImpactDataSet;
    }
    else if (pAVEffect)
        pImpactDataSet = pAVEffect->GetImpactDataSet(IsFlagSet(DUAL_CAST));

    if (pImpactDataSet && rImpact.pMaterialType)
    {
        BGSImpactData* pImpactData = pImpactDataSet->GetImpactData(rImpact.pMaterialType);
        if (pImpactData)
        {
            rImpact.eResultOverride = static_cast<ImpactResult>(pImpactData->Data.cResultOverride);
            rImpact.fDecalSize = BSRandom::Float(pImpactData->DData.Data.fDecalMinWidth, pImpactData->DData.Data.fDecalMaxWidth);
        }
    }

    if (arCData.pCollidee)
        arCData.pCollidee->FUN_1403f4c10(true);

    if (pParticles)
        pParticles->Stop();

    return uiIndex;
}
