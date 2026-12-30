// Functions of shared/tesforms/character/BGSEntryPointFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "TESObjectREFR.h"
#include "types/BGSKeyword.h"
#include "types/BGSPerk.h"
#include "types/BGSEntryPointFunction.h"

// @f4 0x140561be0  shared/tesforms/character/BGSEntryPointFunction.cpp:404
namespace ns_BGSEntryPointFunction_AddLeveledListToTargetFunction {
class ScrapHeap;
class TESObjectREFR;
class ExtraDataList;

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);

// The block of a BSScrapArray: the scrap heap it was taken from, then the items.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

// A BSTArray on the scrap heap.
template <class T>
class BSScrapArray {
public:
    BSScrapArray(uint32_t auiInitialCapacity)
    {
        allocator.pHeap = 0;
        allocator.pData = 0;
        allocator.uiCapacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, auiInitialCapacity, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (allocator.pData) {
            T* pItems = Items();
            uint32_t uiSize = base.size;
            for (uint32_t i = 0; i < uiSize; ++i) {
                pItems[i].~T();
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* Items() { return static_cast<T*>(allocator.pData); }
    T* begin() { return base.size == 0 ? 0 : Items(); }
    T* end() { return base.size == 0 ? 0 : Items() + base.size; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};


template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class TESForm;
class TESGlobal;

// src: PDB layout (size 0x18)
class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm* pOwnerForm;
    union {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};

// src: PDB layout (size 0x28)
struct INSTANCE_FILTER {
    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, uint32_t> > KeywordChanceA;
};

class TESBoundObject;

// One object a leveled list resolved to.
struct CALCED_OBJECT {
    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra Extra;
    INSTANCE_FILTER InstanceFilter;
};

class TESFileArray;
class TESForm {
public:
    virtual void vf00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void vf1d();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool GetPlayable() const;

    TESFileArray* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};


class TESBoundObject;

namespace BGSMod {
    namespace Template {
        // src: PDB layout (size 0x20)
        class Items : public BaseFormComponent {
        public:
            void* pTemplateA;
            void* pParentTemplateA;
            uint32_t uiCount;
        };
    }
}

// src: PDB layout (size 0x10)
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* pTransform;
};

// src: PDB layout (size 0x8)
class BGSSoundTagComponent : public BaseFormComponent {
};

// src: PDB layout (size 0x68)
class TESBoundObject : public TESForm {
public:
    struct BOUND_DATA {
        int16_t BoundMin[3];
        int16_t BoundMax[3];
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

// src: PDB layout (size 0x30)
class LEVELED_OBJECT;
class TESLeveledList {
public:
    virtual ~TESLeveledList();

    void CalculateCurrentFormListForRef(TESObjectREFR* apRef, BSScrapArray<CALCED_OBJECT>& arCont, bool abSkipped);

    TESGlobal* pChanceGlobal;
    void* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    void* pScriptAddedListA;
    uint8_t ucScriptListCount;
    uint8_t ucBaseListCount;
    int8_t cChanceNone;
    uint8_t cLLFlags;
    uint8_t cMaxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList {
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& aOther);
    ~BSTSmartPointer();

    T* pObject;
};

enum ITEM_REMOVE_REASON {
    IRR_NONE = 0
};

class TESObjectREFR {
public:
    virtual void vf00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf32();
    virtual void vf33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf4c();
    virtual void vf4d();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf70();
    virtual void vf71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjectToContainer(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, int aiCount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON aeReason);
};

class BGSEntryPointFunctionData {
public:
    virtual ~BGSEntryPointFunctionData();
    virtual int GetType() const;
};

class BGSEntryPointFunctionDataLeveledList : public BGSEntryPointFunctionData {
public:
    BGSPerk* pUnk08;
    void* pUnk10;
    TESLevItem* pLeveledList;
};

extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount[];

class BGSEntryPointFunction {
public:
    enum ENTRY_POINT_FUNCTION_TYPE {
        EPFT_ADD_LEVELED_LIST = 1
    };

protected:
    static void AddLeveledListToTargetFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561be0
void BGSEntryPointFunction::AddLeveledListToTargetFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != EPFT_ADD_LEVELED_LIST || BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount[aeFunctionType] != acArgumentCount) {
        return;
    }
    for (uint32_t i = 0; i < acArgumentCount; ++i) {
        if (!apFunctionArgument[i]) {
            return;
        }
    }
    BGSEntryPointFunctionDataLeveledList* pData = static_cast<BGSEntryPointFunctionDataLeveledList*>(apData);
    if (pData && pData->GetType() != 3) {
        return;
    }
    TESObjectREFR* pTarget = static_cast<TESObjectREFR*>(apFunctionArgument[0]);
    BSScrapArray<CALCED_OBJECT> calcobjA(16);
    pData->pLeveledList->CalculateCurrentFormListForRef(apPerkOwner, calcobjA, false);
    for (CALCED_OBJECT& calc : calcobjA) {
        // The object is read and tested again after the virtual call.
        if (calc.pObject && calc.pObject->GetPlayable() && calc.pObject) {
            pTarget->AddObjectToContainer(calc.pObject, BSTSmartPointer<ExtraDataList>(), calc.iCount, 0, IRR_NONE);
        }
    }
}
}   // namespace ns_BGSEntryPointFunction_AddLeveledListToTargetFunction

// @f4 0x140561f20  shared/tesforms/character/BGSEntryPointFunction.cpp:452
namespace ns_BGSEntryPointFunction_SetBooleanGraphVariableFunction {
// src: PC_PDB_2019 0x140561f20
// Perk entry point "set boolean graph variable": sets the variable named by the entry's text to true on the
// target reference.


class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

bool BShkbAnimationGraph_SetVariableImpl_bool(TESObjectREFR* apRef, const BSFixedString& arName, bool abValue);   // sets a graph variable

class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    virtual int GetType() const;
};

class BGSEntryPointFunctionDataText : public BGSEntryPointFunctionData
{
public:
    const char* GetText() const { return pText ? pText : ""; }

    uint8_t unk08[0x18 - 0x08];
    const char* pText;
};

extern unsigned int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount_5;   // argument count of this entry point function

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE
    {
    };

protected:
    static void SetBooleanGraphVariableFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
        unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

inline bool CheckArguments(unsigned char acArgumentCount, void** apFunctionArgument)
{
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount_5 != acArgumentCount)
        return false;
    for (unsigned int i = 0; i < acArgumentCount; ++i)
    {
        if (!apFunctionArgument[i])
            return false;
    }
    return true;
}

void BGSEntryPointFunction::SetBooleanGraphVariableFunction(TESObjectREFR* apPerkOwner,
    ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument,
    void* apData)
{
    if (aeFunctionType == ::BGSEntryPointFunction::SET_BOOLEAN_GRAPH_VARIABLE_FUNCTION && CheckArguments(acArgumentCount, apFunctionArgument))
    {
        BGSEntryPointFunctionDataText* pData = (BGSEntryPointFunctionDataText*)apData;
        if (!pData || pData->GetType() == 6)
        {
            TESObjectREFR* pRef = (TESObjectREFR*)apFunctionArgument[0];
            if (pRef && strlen(pData->GetText()))
            {
                BSFixedString svariable(pData->GetText());
                BShkbAnimationGraph_SetVariableImpl_bool(pRef, svariable, true);
            }
        }
    }
}
}   // namespace ns_BGSEntryPointFunction_SetBooleanGraphVariableFunction

// @f4 0x140562800  shared/tesforms/character/BGSEntryPointFunction.cpp:888
namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_LoadImpl {
extern __declspec(thread) int etMemContextS;

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
bool TESFile_GetChunkData_char(void*, char*) throw();

struct TESFile
{
    uint8_t pad0[0x2b8];
    uint32_t uiChunkSize;
};

struct MemoryContextScope
{
    int iSaved;

    MemoryContextScope(int aiContext) throw()
        : iSaved(etMemContextS)
    {
        etMemContextS = aiContext;
    }

    ~MemoryContextScope() throw()
    {
        etMemContextS = iSaved;
    }
};

struct BGSEntryPointFunctionDataBooleanGraphVariable
{
    bool BGSEntryPointFunctionDataBooleanGraphVariable_LoadImpl(TESFile* apFile);
};

bool BGSEntryPointFunctionDataBooleanGraphVariable::BGSEntryPointFunctionDataBooleanGraphVariable_LoadImpl(TESFile* apFile)
{
    MemoryContextScope scope(0x62);
    MemoryManager::AutoScrapBuffer buffer(apFile->uiChunkSize, 8);
    char* pBuffer = static_cast<char*>(buffer.pPtr);
    TESFile_GetChunkData_char(apFile, pBuffer);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(this + 0x18, pBuffer, 0);
    return true;
}
}   // namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_LoadImpl

// @f4 0x140563000  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor {
extern __declspec(thread) uint32_t etMemContextS;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS) { etMemContextS = tag; }
    ~MemTagGuard() { etMemContextS = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct SmallArr_563000 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        void** ptr;
        void* inlineBuf[1];
    };
    uint32_t size;

    void** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Fn_563000 {
    void* actor;
    uint32_t ep;
};

struct Obj {
    uint8_t unk00[0x40];
    SmallArr_563000 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;

    void TargetFunc(Fn_563000* fn);
};

extern "C" bool BGSEntryPoint_HandleEntryPoint(uint32_t ep, void* actor, void* graph);

void Obj::TargetFunc(Fn_563000* arFunctor) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    for (uint32_t i = 0; i < arr40.size; ++i) {
        void* graph = arr40.Data()[i];
        if (graph) {
            BGSEntryPoint_HandleEntryPoint(arFunctor->ep, arFunctor->actor, graph);
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor
