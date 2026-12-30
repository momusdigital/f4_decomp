#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include <new>
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "BSReadWriteLock.h"
#include "shared/BGSObjectInstanceT.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
}

class ActorCause;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSKeyword;
class BGSLocation;
class BGSModelMaterialSwap;
class BGSOutfit;
class BGSScene;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
class BShkbAnimationGraph;
class BipedAnim;
class DialogueResponse;
enum BIPED_OBJECT;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
enum RESET_3D_FLAGS;
class hkVector4f;
class Explosion;
class ExtraDataList;
class INISettingCollection;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiPoint3A;
class NiTransform;
class Projectile;
class TargetEntry;
class TrapData;
class TrapEntry;
class TESActorBase;
class TBO_InstanceData;
class TESContainer;
class TESModel;
class TESObjectCELL;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class BGSLoadFormBuffer;
class BGSSoundTagComponent;
class BGSPreviewTransform;
class TESObjectREFR;
template <class T0, class T1> struct BSTDefaultScatterTable;
class BGSSaveFormBuffer;
enum CHUNK_ID;
enum ENUM_FORM_ID;
struct FORM;
struct FORM_GROUP;
class TESBoundObject;
class TESFile;
namespace BGSMod { namespace Template
{
    class Items;
}}
struct hknpBodyId;
namespace BSStringPool
{
    class Entry;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
template <class T0> class BSTEventSource;
template <class T0> class BSScrapArray;
template <int I0> class BSStaticStringT;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;
template <class T0> class SettingT;
namespace BGSInventoryItem
{
    class Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}

// src: PDB 1.10.155 (class, the member, the constructors, the destructor, QString and the comparison)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (struct, the member and the constructors)
struct SubgraphIdentifier
{
    SubgraphIdentifier();
    SubgraphIdentifier(unsigned __int64 aulIdentifier);

    unsigned __int64 ulIdentifier;
};

// src: PDB 1.10.155 (enumeration, the enumerators used here)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

// src: PDB 1.10.155 (enumeration, the enumerators used here)
enum DEFAULT_OBJECT
{
    DO_ACTION_ACTIVATE = 0x2b,
    DO_ACTION_LARGE_MOVEMENT_DELTA = 0x4c
};

// src: PDB 1.10.155 (struct, the members and the constructors)
struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();
    EVENT_COLLECT_FILTER(unsigned int auiAnimationFilter);

    unsigned int AnimationFilter;
    bool bDefaultCheckConditions;
};

class TESIdleForm;

// src: PDB 1.10.155 (struct and its members)
struct BGSBehaviorRootData
{
    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 7 to 73 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x20, gaps named by their offset)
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

    void SetTemporary();
    unsigned int GetFormID() const { return iFormID; }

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

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    unsigned int iFormID;
    uint64_t unk18;
};

// src: PDB 1.10.155 (class, the base, the touched member and the size, 0x70)
class TESIdleForm : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050;
    BSFixedString AnimFileName;
    uint64_t unk060, unk068;
};

// src: PDB 1.10.155 (struct and its members)
struct CollectQualifyingIdlesHelperData
{
    const SubgraphIdentifier IdentifierC;
    const BSFixedString GraphForIdentifierC;
    const BSFixedString DynamicAnimationFilenameC;
    const TESIdleForm& rIdleFormC;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor, begin, end,
// InitialReserve and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size); }

    bool InitialReserve(unsigned int auiCount)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiCount, sizeof(T));
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            // Q14: the element count read once into a local
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template, the base and the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (struct, the base and the member)
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155 (struct and its base)
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
};

// src: PDB 1.10.155 (class template, the base, the nested Page and Iterator with their members and methods, the
// constructor, the destructor, PageEnd, Begin, End, Reserve, Add and the arena members, the size, 0x40)
template <class T, class Allocation, unsigned int PageCapacity>
class BSTObjectArena : protected Allocation
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    class Iterator
    {
        friend class BSTObjectArena;

    public:
        Iterator() : pCurrPos(0), pCurrPage(0) {}
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        Iterator(const Iterator& arOther) : pCurrPos(arOther.pCurrPos), pCurrPage(arOther.pCurrPage) {}
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (reinterpret_cast<char*>(pCurrPos) >= const_cast<char*>(PageEnd(pCurrPage)))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage) pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
            }
            return *this;
        }

    private:
        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }

    // Q14: the add position moved to the next page when it sits at a page's end, shared by Begin and End
    static T* QAddPos(char* apPos, const Page* apPage)
    {
        if (apPage && apPos >= PageEnd(apPage))
        {
            Page* pNext = apPage->pNext;
            if (pNext) apPos = pNext->cBuffer;
        }
        return reinterpret_cast<T*>(apPos);
    }

    Iterator Begin() const
    {
        // Q14: head position compared first; both results are iterator temporaries
        return pCurrHeadPos == pCurrAddPos ? Iterator(QAddPos(pCurrAddPos, pCurr), 0)
                                           : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }
    Iterator End() const { return Iterator(QAddPos(pCurrAddPos, pCurr), pCurr); }
    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }


    unsigned int Add(const T& arElem)
    {
        T* pNew = static_cast<T*>(Reserve());
        if (pNew) new (pNew) T(arElem);
        return Size - 1;
    }

private:
    void* Reserve();

public:

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, the base, the overrides and new virtual functions, the member and the size, 0x30)
class TESModel : public BaseFormComponent
{
public:
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual const char* GetModel() const;
    virtual void SetModel(const char* apModel);
    virtual BGSModelMaterialSwap* GetAsModelMaterialSwap();

    BSFixedString cModel;
    uint64_t unk010, unk018, unk020, unk028;
};

// src: PDB 1.10.155 (class, the base and the SetModel override)
class BGSBehaviorGraphModel : public TESModel
{
public:
    virtual void SetModel(const char* apModel);
};

// src: PDB 1.10.155 (class, the TESForm base, the behavior graph member, the size, 0x6d8; untouched ranges are gaps
// named by their offset)
class TESRace : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058,
        unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098,
        unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8,
        unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118,
        unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158,
        unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198,
        unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8,
        unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218,
        unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258,
        unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298,
        unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8,
        unk2e0;
    BGSBehaviorGraphModel pBehaviorGraph[2];
    uint64_t unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380,
        unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0,
        unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400,
        unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440,
        unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480,
        unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0,
        unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500,
        unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540,
        unk548, unk550, unk558, unk560, unk568, unk570, unk578, unk580,
        unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0,
        unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600,
        unk608, unk610, unk618, unk620, unk628, unk630, unk638, unk640,
        unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680,
        unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8, unk6c0,
        unk6c8, unk6d0;
};

// src: PDB 1.10.155 (class, the bases, the destructor, the default constructor, virtual slots 74 to 197 in the PDB's
// order with overload groups in descending slot order, the static data members, the size, 0x110; the untouched
// member range is a gap named by its offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    TESObjectREFR();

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
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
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

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    static TESObjectREFR* pPlayerRefr;

    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098,
        unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8,
        unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108;
};

// src: PDB 1.10.155 (class template, the constructor, the destructor, the conversion and the dereference)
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

class HandleManager;

// src: PDB 1.10.155 (class template and the static Destroy member)
template <class T, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle);
};

// src: PDB 1.10.155 (class, the size, 0x58; untouched members are not used here)
class BGSAnimationSubGraphDataSingleton
{
public:
    bool RetrieveSubGraphData(unsigned int auiRaceID, const SubgraphIdentifier& arIdentifier, BSFixedString& arSubGraphRoot,
                              BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arUnusedAnimationPathA) const;
};

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;  // the singleton's pinstanceS (src: PDB 1.10.155)
extern TESBoundObject* StimpakObject_pForm;                     // StimpakObject's pForm (src: PDB 1.10.155)
extern TESBoundObject* StealthBoyObject_pForm;                     // StealthBoyObject's pForm (src: PDB 1.10.155)

namespace AnimationSystemUtils
{
    // src: PDB 1.10.155 (function, its parameter names)
    bool GetPotentialFirstPersonProject(const char* apProject, BSFixedString& arFirstPersonProject);
    // src: PDB 1.10.155 (function, its parameter names)
    bool GetRootBehaviorFilenameFromProject(const char* apProject, BSFixedString& arRootBehaviorFilename);
    // src: PDB 1.10.155 (function, its parameter names)
    bool GetDynamicAnimationFilenameForSubgraphOnly(const BSFixedString& arAnimFilename, const unsigned int& arRaceIDC,
                                                   const SubgraphIdentifier& arIdentifier, BSFixedString& arDynamicFilename);
}

// src: PDB 1.10.155 (class and the static member)
class TESNPC
{
public:
    static bool GetRootBehaviorGraphName(const TESRace& arRace, SEX aeGender, BSFixedString& arGraphName, bool abFirstPerson);
};

namespace
{
    // src: PDB 1.10.155 (function, its parameter names)
    void CreateRootIdleArray(const char* apIdleManagerRootName, const char* apProjectBehaviorRoot,
                             const SubgraphIdentifier& arIdentifier, bool abFirstPerson,
                             BSScrapArray<BGSBehaviorRootData>& arCreatedRootDataA);
    // src: PDB 1.10.155 (function, its parameter names)
    bool CollectQualifyingIdlesForBehaviors(const BSScrapArray<BGSBehaviorRootData>& arRootA, const unsigned int& arRaceIDC,
                                            DEFAULT_OBJECT eAction, const TESObjectREFR* apActionRef,
                                            const TESObjectREFR* apActivatedRef, const EVENT_COLLECT_FILTER* apFilter,
                                            bool abIgnoreConditions, BSScrapArray<CollectQualifyingIdlesHelperData>& arIdleA);
}

// src: PC_PDB_2019 0x1401995e0 (function name and the locals)
namespace InteractionUtils
{

bool GatherPreloadAnimations(const TESRace& arRaceC, const TESObjectREFR& arActorC, const SubgraphIdentifier& arIdentifierC, SEX aeGender,
                             const bool abFirst, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arLargeMovementDeltaAnimationFilenameA)
{
    bool bResult = false;
    BSFixedString raceRootProject;
    BSFixedString raceRootBehavior;
    BSFixedString subGraphRoot;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> unusedAnimationPathA;
    const unsigned int raceIDC = arRaceC.GetFormID();

    if (BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->RetrieveSubGraphData(raceIDC, arIdentifierC, subGraphRoot, unusedAnimationPathA))
    {
        // Q14: the third-person and first-person root lookups are separate branches of one condition
        if ((!abFirst && TESNPC::GetRootBehaviorGraphName(arRaceC, aeGender, raceRootBehavior, false)) ||
            (abFirst && AnimationSystemUtils::GetPotentialFirstPersonProject(arRaceC.pBehaviorGraph[aeGender].GetModel(), raceRootProject) &&
             AnimationSystemUtils::GetRootBehaviorFilenameFromProject(raceRootProject.QString(), raceRootBehavior)))
        {
            BSScrapArray<BGSBehaviorRootData> rootDataA;
            rootDataA.InitialReserve(2);
            CreateRootIdleArray(subGraphRoot.QString(), raceRootBehavior.QString(), arIdentifierC, false, rootDataA);

            BSScrapArray<CollectQualifyingIdlesHelperData> largeMovementDeltaIdleA;
            largeMovementDeltaIdleA.InitialReserve(32);

            EVENT_COLLECT_FILTER filter;

            bool bCollected = CollectQualifyingIdlesForBehaviors(rootDataA, arRaceC.GetFormID(), DO_ACTION_LARGE_MOVEMENT_DELTA, &arActorC, 0, &filter,
                                                                 false, largeMovementDeltaIdleA);

            NiPointer<TESObjectREFR> pTempRefr(new TESObjectREFR);
            pTempRefr->SetTemporary();

            pTempRefr->SetObjectReference(StimpakObject_pForm);
            bCollected |= CollectQualifyingIdlesForBehaviors(rootDataA, arRaceC.GetFormID(), DO_ACTION_ACTIVATE, &arActorC, pTempRefr, &filter, false,
                                                             largeMovementDeltaIdleA);

            pTempRefr->SetObjectReference(StealthBoyObject_pForm);
            bCollected |= CollectQualifyingIdlesForBehaviors(rootDataA, arRaceC.GetFormID(), DO_ACTION_ACTIVATE, &arActorC, pTempRefr, &filter, false,
                                                             largeMovementDeltaIdleA);

            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pTempRefr->GetHandle());

            if (bCollected)
            {
                for (CollectQualifyingIdlesHelperData& rIdleData : largeMovementDeltaIdleA)
                {
                    BSFixedString matchedFilename;
                    if (AnimationSystemUtils::GetDynamicAnimationFilenameForSubgraphOnly(rIdleData.rIdleFormC.AnimFileName, raceIDC, arIdentifierC,
                                                                                          matchedFilename))
                    {
                        // Q14: the arena search keeps the index of the match, -1 when absent
                        unsigned int uiFoundIndex = static_cast<unsigned int>(-1);
                        unsigned int uiIndex = 0;
                        for (const BSFixedString& rFilename : arLargeMovementDeltaAnimationFilenameA)
                        {
                            if (rFilename == matchedFilename)
                            {
                                uiFoundIndex = uiIndex;
                                break;
                            }
                            ++uiIndex;
                        }
                        if (uiFoundIndex == static_cast<unsigned int>(-1))
                        {
                            arLargeMovementDeltaAnimationFilenameA.Add(matchedFilename);
                        }
                    }
                }
            }

            bResult = true;
        }
    }

    return bResult;
}

}
