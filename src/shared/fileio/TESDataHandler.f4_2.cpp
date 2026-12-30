// Functions of shared/fileio/TESDataHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <new>
#include "shared/TESRegionList.h"
#include "types/TESConditionItem.h"

// @f4 0x14010e450  shared/fileio/TESDataHandler.cpp:761
namespace ns_TESDataHandler_dtor {
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);
void BSResource_UnregisterClearArchiveRegistryEventSink(void* apSink);
void NiFree(void* apMemory);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        if (this->data) {
            Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSSimpleList {
public:
    ~BSSimpleList();

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

template <class T>
class NiTMallocInterface {
public:
    static void Deallocate(T* apMemory) { NiFree(apMemory); }
};

template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray() { Allocator::Deallocate(m_pBase); }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
};

template <class T>
class NiTListItem;

template <class T>
class DFALL;

template <class Allocator, class T>
class NiTPointerListBase {
public:
    ~NiTPointerListBase() { RemoveAll(); }
    void RemoveAll();

    void* m_pkHead;
    void* m_pkTail;
    uint32_t m_uiCount;
};

template <class T>
class NiTList : public NiTPointerListBase<DFALL<NiTListItem<T> >, T> {
};

class TESForm;
class TESFile {
public:
    static void DeleteFileList(BSSimpleList<TESFile*>* apList);
};

class TESFileCollection {
public:
    ~TESFileCollection();

    char pad00[0x30];
};

class TESObjectCELL;
class BGSAddonNode;
class TESObjectList;

class TESRegionDataManager {
public:
    virtual ~TESRegionDataManager();
};

class BGSCameraPathManager {
public:
    ~BGSCameraPathManager();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

extern BGSCameraPathManager* pCameraPathManager;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, uint32_t N> struct BSTScatterTableTraits;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSTScatterTableTraits<ObjectRefHandle, const char*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<ObjectRefHandle, const char*, BSTScatterTableDefaultKVStorage> >, 8> RefNameTraits;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct Entry {
        ObjectRefHandle key;
        const char* value;
        Entry* pNext;
    };

    static void NoOpFunctor(const ObjectRefHandle& arKey, const char* const& arValue);

    __forceinline void Clear()
    {
        if (pEntries) {
            Entry* pEntry = pEntries;
            uint32_t uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

extern BSTScatterTableKernel<RefNameTraits>* TESForm_pAllForms;
extern char RegistryClearListener[];

struct BGSHotloadCompletedEvent;

template <class Event>
class BSTEventSource {
public:
    ~BSTEventSource();

    char pad00[0x58];
};

class TESDataHandler;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Policy>
class BSTSingletonSDM {
public:
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_TESDataHandler = 0; }

    char pad00[0x8];
};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>, public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    ~TESDataHandler();
    void CloseAllRegisteredArchives();

    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
    BSTArray<unsigned int> ReleasedFormIDArray;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
    bool bHasDesiredFiles;
    bool bCheckingModels;
    bool bLoadingFiles;
    bool bDontRemoveIDs;
    unsigned char ucGameSettingsLoadState;
    TESRegionDataManager* pRegionDataManager;
};

// src: PC_PDB_2019 0x14010e450
TESDataHandler::~TESDataHandler()
{
    MemoryContextScope kScope(0x56);
    BSResource_UnregisterClearArchiveRegistryEventSink(RegistryClearListener);
    {
        MemoryContextScope kFileScope(0x56);
        TESFile::DeleteFileList(&listFiles);
    }
    CloseAllRegisteredArchives();
    if (pRegionList)
        delete pRegionList;
    if (pRegionDataManager)
        delete pRegionDataManager;
    delete pCameraPathManager;
    pCameraPathManager = 0;
    if (TESForm_pAllForms)
        TESForm_pAllForms->Clear();
}
}   // namespace ns_TESDataHandler_dtor

// @f4 0x14010f010  shared/fileio/TESDataHandler.cpp:9260
namespace ns_TESDataHandler_GenerateDefaultObjects {
class TESForm;
struct FormDispatch {
    void *baseSlots[41];
    void (*initialize)(TESForm *, bool);
    void *formSlots[17];
    bool (*setEditorID)(TESForm *, const char *);
    void *idSlots[5];
    void (*setFormID)(TESForm *, uint32_t, bool);
};
class TESFileArray;
class TESForm {
  public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    uint32_t flags, id;
    uint16_t revision;
    uint8_t formType;
    FormDispatch *dispatch() { return *reinterpret_cast<FormDispatch **>(this); }
    void SetID(uint32_t id) { dispatch()->setFormID(this, id, true); }
    void SetEditorID(const char *name) { dispatch()->setEditorID(this, name); }
    void Initialize() { dispatch()->initialize(this, false); }
};
struct Model;
struct ModelDispatch {
    void *baseSlots[7];
    const char *(*getPath)(Model *);
    void (*setPath)(Model *, const char *);
};
struct Model {
    ModelDispatch *methods;
    const char *Path() { return methods->getPath(this); }
    void Set(const char *path) { methods->setPath(this, path); }
};
template <class T> struct FormArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
    T *data() const { return static_cast<T *>(heap.data); }
    T *begin() const { return base.size == 0 ? 0 : data(); }
    T *end() const { return base.size == 0 ? 0 : data() + base.size; }
    uint32_t IndexOf(const T& value) const {
        uint32_t found = ~0u;
        for (uint32_t i = 0; i < base.size && found == ~0u; ++i)
            if (data()[i] == value) found = i;
        return found;
    }
};
static_assert(sizeof(TESForm) == 0x20, "Form layout");
struct DataHandler {
    uint8_t formLists[0x758];
    FormArray<TESForm *> worlds;
};
struct NamedFormTable {
    uint8_t metadata[0x20];
    void *entries;
};
struct NamedFormMap {
    void *dispatch;
    NamedFormTable table;
};
struct StoryTree {
    void *state[2];
    TESForm *root;
};
extern __declspec(thread) int32_t etMemContextS;
struct AllocationContext {
    int32_t previous;
    void Enter() {
        previous = etMemContextS;
        etMemContextS = 98;
    }
    void Leave() { etMemContextS = previous; }
};
extern uint8_t MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void *, int32_t *);
void *MemoryManager_Allocate(void *, size_t, uint32_t, bool);
inline void *Allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}
TESForm *TESForm_GetFormByNumericID(uint32_t);
void TESDataHandler_AddFormToDataHandler(DataHandler *, TESForm *);
void *BSTSingletonImplicit_ActorValue_QInstance();
void ActorValue_RegisterActorValues(void *);
void ActorValue_AddHardcodedActorValuesToDataHandler();
extern void *pCameraPathManager;
void BGSCameraPathManager_CreateDefaultPath(void *);
void BGSLocalizedString_SetString(void *, const char *);
void BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESWorldSpace(FormArray<TESForm *> *, uint32_t, TESForm *);
void BSTArray_TESForm_BSTArrayHeapAllocator_Remove(FormArray<TESForm *> *, uint32_t, uint32_t);
extern uint8_t TESForm_AllFormsEditorIDMapLock;
extern NamedFormMap *TESForm_pAllFormsByEditorID;
void BSReadWriteLock_LockForWrite(void *);
void BSReadWriteLock_UnlockWrite(void *);
void TESForm_AllFormsByEditorID_SetAt(NamedFormMap *, const char *, TESForm *);
extern void *pPlayer_2;
void PlayerCharacter_CreateJunkContainer(void *);
void *Sky_GetInstance();
void Sky_SetCurrentClimate(void *, unsigned, bool);
void TESWeather_MakeDefault(TESForm *);
void TESClimate_MakeDefault(TESForm *);
void TESImageSpace_MakeDefaultExterior(TESForm *);
void TESImageSpace_MakeDefaultInterior(TESForm *);
void TESImageSpaceModifier_SetupDefaultInterpolators(TESForm *);
void TESImageSpaceModifier_MakeDefaultGetHit(TESForm *);
void BGSImpactDataSet_CreateDefaultImpactDataSet();
void BGSBodyPartData_GenerateDefaultBodyPartData();
void BGSTextureSet_CreateNullTextureSet();
void BGSEncounterZone_CreateNoZone();
const char **BSFixedString_ctor_char(const char **, const char *);
void BSFixedString_dtor(const char **);
void BSCRC32_GenerateCRC_uint64(uint32_t *, const char *, unsigned);
bool BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(void *, void *, uint32_t, const char **, TESForm **, bool *);
void BSTScatterTableBase_Rehash_BSFixedString_TESForm(void *);
void TESCondition_ctor(void *);
void BGSStoryManagerNodeBase_InitializeData(TESForm *);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
void BSTArrayBase_ctor(BSTArrayBase *);
void EffectSettingCollection_CreateDefaultEffects();
struct Initializer {
    void **methods;
    void Initialize() { reinterpret_cast<void (*)(Initializer *)>(methods[7])(this); }
};
Initializer *BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
Initializer *BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance();
Initializer *BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
extern StoryTree *BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern FormArray<TESForm *> *BGSDefaultObject_pAllObjectsA;
extern DataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
class BGSExplosion : public TESForm {};
class BGSKeyword : public TESForm {};
class TESEyes : public TESForm {};
class TESNPC : public TESForm {};
class TESObjectACTI : public TESForm {};
class TESObjectDOOR : public TESForm {};
class TESObjectMISC : public TESForm {};
class TESObjectSTAT : public TESForm {};
class TESObjectWEAP : public TESForm {};
class TESWaterForm : public TESForm {};
class TESWorldSpace : public TESForm {};
TESForm *TESForm_ctor(void *);
TESForm *BGSExplosion_ctor(void *);
TESForm *TESObjectACTI_ctor(void *);
TESForm *TESObjectCONT_ctor(void *);
TESForm *TESObjectDOOR_ctor(void *);
TESForm *TESObjectMISC_ctor(void *);
TESForm *TESObjectSTAT_ctor(void *);
TESForm *TESObjectWEAP_ctor(void *);
TESForm *TESClimate_ctor(void *);
TESForm *TESImageSpace_ctor(void *);
TESForm *TESImageSpaceModifier_ctor(void *);
TESForm *TESWaterForm_ctor(void *);
TESForm *TESWeather_ctor(void *);
TESForm *TESWorldSpace_ctor(void *);
TESForm *BGSListForm_ctor(void *);
TESForm *BGSMessage_ctor(void *);
TESForm *TESGlobal_ctor(void *);
TESForm *BGSKeyword_ctor(void *);
TESForm *TESEyes_ctor(void *);
TESForm *TESNPC_ctor(void *);
extern TESForm *pPlayCredits;
extern TESForm *pDefLootBag;
extern TESForm *pDoorMarker;
extern TESForm *pBoundMarker;
extern TESForm *pPlaneMarker;
extern TESForm *pRoomMarker;
extern TESForm *pPortalMarker;
extern TESForm *pCollisionMarker;
extern TESForm *pXMarker;
extern TESForm *pXMarkerHeading;
extern TESForm *pCOCMarkerHeading;
extern TESForm *pMapMarker;
extern TESForm *pTravelMarker;
extern TESForm *pNorthMarker;
extern TESForm *pJailMarker;
extern TESForm *pTempleMarker;
extern TESForm *pHolyMarker;
extern TESForm *pLockpick;
extern TESForm *pHorseMarker;
extern TESForm *pDefaultUnarmedWeapon;
extern TESForm *pAshPile1;
extern TESForm *pAshPile2;
extern TESForm *pWaterExplosion;
extern TESForm *pGasTrapDummyWeap;
extern TESForm *pWaterCurrentMarker;
extern TESForm *pCellWaterCurrentMarker;
extern TESForm *pWaterCurrentZoneMarker;
extern TESForm *pSplineEndpointMarker;
extern TESForm *pSplineLinkKeyword;
extern TESForm *pLightBoxMarker;
extern TESForm *pLODClipVolume;
extern TESForm *pDefaultWater;
extern TESForm *pReanimateEyes;
template <size_t Offset> struct FormWithModel : TESForm {
    uint8_t boundObjectData[Offset - sizeof(TESForm)];
    Model model;
};
struct GlobalValue : TESForm {
    uint8_t editorNameData[0x10];
    float value;
};
struct WeaponDefaults : TESForm {
    uint8_t weaponProperties[0x2af];
    uint8_t weaponType;
};
extern "C" const char str_Root[];
// TESForm base as seen by the story manager node constructors.
class TESForm_ctor_ {
  public:
    TESForm_ctor_();
    virtual ~TESForm_ctor_();
    void *sourceFiles;
    uint32_t flags, id;
    uint16_t revision;
    uint8_t formType;
};
struct TESCondition {
    TESCondition();
    TESConditionItem* pHead;
};
struct NodeArray {
    NodeArray() {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};
// src: RTTI
class BGSStoryManagerNodeBase : public TESForm_ctor_ {
  public:
    BGSStoryManagerNodeBase() : nodeType(0) { BGSStoryManagerNodeBase_InitializeData(reinterpret_cast<TESForm *>(this)); }
    virtual ~BGSStoryManagerNodeBase();
    uint32_t nodeType;
    uint8_t nodeData[0x1c];
    TESCondition conditions;
};
// src: RTTI
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
  public:
    BGSStoryManagerBranchNode() { formType = 0x74; }
    virtual ~BGSStoryManagerBranchNode();
    NodeArray children;
};
// src: creates and registers default forms including GameYear, DefaultWaterExplosion and Root.
void InitializeDefaultForms(DataHandler *handler) {
    AllocationContext context;
    pDoorMarker = 0;
    pBoundMarker = 0;
    pXMarker = 0;
    pXMarkerHeading = 0;
    context.Enter();
    pMapMarker = 0;
    pNorthMarker = 0;
    pJailMarker = 0;
    pTempleMarker = 0;
    pHolyMarker = 0;
    pTravelMarker = 0;
    pLockpick = 0;
    pHorseMarker = 0;
    pDefaultWater = 0;
    pReanimateEyes = 0;
    pDefaultUnarmedWeapon = 0;
    pAshPile1 = 0;
    pAshPile2 = 0;
    pWaterExplosion = 0;
    pGasTrapDummyWeap = 0;
    pLightBoxMarker = 0;
    ActorValue_RegisterActorValues(BSTSingletonImplicit_ActorValue_QInstance());
    ActorValue_AddHardcodedActorValuesToDataHandler();
    BGSCameraPathManager_CreateDefaultPath(pCameraPathManager);
    pWaterExplosion = dynamic_cast<BGSExplosion *>(TESForm_GetFormByNumericID(0x1f5));
    if (!pWaterExplosion) {
        void *memory = Allocate(0x148);
        pWaterExplosion = memory ? BGSExplosion_ctor(memory) : 0;
        pWaterExplosion->SetID(0x1f5);
        pWaterExplosion->SetEditorID("DefaultWaterExplosion");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pWaterExplosion) + 0x70, "Water Explosion");
            labelContext.Leave();
        }
        pWaterExplosion->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pWaterExplosion);
    }
    pGasTrapDummyWeap = dynamic_cast<TESObjectWEAP *>(TESForm_GetFormByNumericID(0x1f6));
    if (!pGasTrapDummyWeap) {
        void *memory = Allocate(0x300);
        pGasTrapDummyWeap = memory ? TESObjectWEAP_ctor(memory) : 0;
        pGasTrapDummyWeap->SetID(0x1f6);
        pGasTrapDummyWeap->SetEditorID("GasTrap Dummy");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pGasTrapDummyWeap) + 0x70, "GasTrap Dummy");
            labelContext.Leave();
        }
        pGasTrapDummyWeap->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pGasTrapDummyWeap);
    }
    pReanimateEyes = dynamic_cast<TESEyes *>(TESForm_GetFormByNumericID(0x1a));
    if (!pReanimateEyes) {
        void *memory = Allocate(0x48);
        pReanimateEyes = memory ? TESEyes_ctor(memory) : 0;
        pReanimateEyes->SetID(0x1a);
        pReanimateEyes->SetEditorID("eyeReanimate");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pReanimateEyes) + 0x28, "Reanimate Eyes");
            labelContext.Leave();
        }
        pReanimateEyes->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pReanimateEyes);
    }
    pAshPile1 = dynamic_cast<TESObjectACTI *>(TESForm_GetFormByNumericID(0x1b));
    if (!pAshPile1) {
        void *memory = Allocate(0x148);
        pAshPile1 = memory ? TESObjectACTI_ctor(memory) : 0;
        pAshPile1->SetID(0x1b);
        pAshPile1->SetEditorID("DefaultAshPile1");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pAshPile1) + 0x70, "Ash Pile 1");
            labelContext.Leave();
        }
        pAshPile1->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pAshPile1);
    }
    pAshPile2 = dynamic_cast<TESObjectACTI *>(TESForm_GetFormByNumericID(0x22));
    if (!pAshPile2) {
        void *memory = Allocate(0x148);
        pAshPile2 = memory ? TESObjectACTI_ctor(memory) : 0;
        pAshPile2->SetID(0x22);
        pAshPile2->SetEditorID("DefaultAshPile2");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pAshPile2) + 0x70, "Ash Pile 2");
            labelContext.Leave();
        }
        pAshPile2->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pAshPile2);
    }
    pDefaultWater = dynamic_cast<TESWaterForm *>(TESForm_GetFormByNumericID(0x18));
    if (!pDefaultWater) {
        void *memory = Allocate(0x228);
        pDefaultWater = memory ? TESWaterForm_ctor(memory) : 0;
        pDefaultWater->SetID(0x18);
        pDefaultWater->SetEditorID("DefaultWater");
        pDefaultWater->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pDefaultWater);
    }
    pHorseMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x12));
    if (!pHorseMarker) {
        void *memory = Allocate(0xe8);
        pHorseMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pHorseMarker->SetID(0x12);
        pHorseMarker->SetEditorID("HorseMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pHorseMarker)->model.Set("Marker_Horse.nif");
        pHorseMarker->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pHorseMarker);
    }
    pLockpick = dynamic_cast<TESObjectMISC *>(TESForm_GetFormByNumericID(0xa));
    if (!pLockpick) {
        void *memory = Allocate(0x168);
        pLockpick = memory ? TESObjectMISC_ctor(memory) : 0;
        pLockpick->SetID(0xa);
        pLockpick->SetEditorID("BobbyPin");
        pLockpick->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pLockpick);
    }
    pDoorMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(1));
    if (!pDoorMarker) {
        void *memory = Allocate(0xe8);
        pDoorMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pDoorMarker->SetID(1);
        pDoorMarker->SetEditorID("DoorMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pDoorMarker)->model.Set("MarkerTeleport.nif");
        pDoorMarker->Initialize();
        pDoorMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pDoorMarker);
    }
    TESForm *defaultWorld = dynamic_cast<TESWorldSpace *>(TESForm_GetFormByNumericID(0x3c));
    if (!defaultWorld) {
        void *memory = Allocate(0x2d0);
        TESForm *form = memory ? TESWorldSpace_ctor(memory) : 0;
        form->SetID(0x3c);
        form->SetEditorID("DefaultWorld");
        form->Initialize();
        BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESWorldSpace(&handler->worlds, 0, form);
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "DefaultWorld", form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    } else if (handler->worlds.data()[0] != defaultWorld) {
        uint32_t found = handler->worlds.IndexOf(defaultWorld);
        if (found != ~0u)
            BSTArray_TESForm_BSTArrayHeapAllocator_Remove(&handler->worlds, found, 1);
        BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESWorldSpace(&handler->worlds, 0, defaultWorld);
    }
    pBoundMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x15));
    if (!pBoundMarker) {
        void *memory = Allocate(0xe8);
        pBoundMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pBoundMarker->SetID(0x15);
        pBoundMarker->SetEditorID("MultiBoundMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pBoundMarker)->model.Set("");
        pBoundMarker->Initialize();
        pBoundMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pBoundMarker);
    }
    pPlaneMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x17));
    if (!pPlaneMarker) {
        void *memory = Allocate(0xe8);
        pPlaneMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pPlaneMarker->SetID(0x17);
        pPlaneMarker->SetEditorID("PlaneMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pPlaneMarker)->model.Set("");
        pPlaneMarker->Initialize();
        pPlaneMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pPlaneMarker);
    }
    pRoomMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x1f));
    if (!pRoomMarker) {
        void *memory = Allocate(0xe8);
        pRoomMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pRoomMarker->SetID(0x1f);
        pRoomMarker->SetEditorID("RoomMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pRoomMarker)->model.Set("");
        pRoomMarker->Initialize();
        pRoomMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pRoomMarker);
    }
    pPortalMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x20));
    if (!pPortalMarker) {
        void *memory = Allocate(0xe8);
        pPortalMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pPortalMarker->SetID(0x20);
        pPortalMarker->SetEditorID("PortalMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pPortalMarker)->model.Set("");
        pPortalMarker->Initialize();
        pPortalMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pPortalMarker);
    }
    pCollisionMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x21));
    if (!pCollisionMarker) {
        void *memory = Allocate(0xe8);
        pCollisionMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pCollisionMarker->SetID(0x21);
        pCollisionMarker->SetEditorID("CollisionMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pCollisionMarker)->model.Set("");
        pCollisionMarker->Initialize();
        pCollisionMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pCollisionMarker);
    }
    pLODClipVolume = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x23));
    if (!pLODClipVolume) {
        void *memory = Allocate(0xe8);
        pLODClipVolume = memory ? TESObjectSTAT_ctor(memory) : 0;
        pLODClipVolume->SetID(0x23);
        pLODClipVolume->SetEditorID("LODClipVolume");
        reinterpret_cast<FormWithModel<0x68> *>(pLODClipVolume)->model.Set("");
        pLODClipVolume->Initialize();
        pLODClipVolume->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pLODClipVolume);
    }
    pXMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x3b));
    if (!pXMarker) {
        void *memory = Allocate(0xe8);
        pXMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pXMarker->SetID(0x3b);
        pXMarker->SetEditorID("XMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pXMarker)->model.Set("MarkerX.nif");
        pXMarker->Initialize();
        pXMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pXMarker);
    }
    pXMarkerHeading = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x34));
    if (!pXMarkerHeading) {
        void *memory = Allocate(0xe8);
        pXMarkerHeading = memory ? TESObjectSTAT_ctor(memory) : 0;
        pXMarkerHeading->SetID(0x34);
        pXMarkerHeading->SetEditorID("XMarkerHeading");
        reinterpret_cast<FormWithModel<0x68> *>(pXMarkerHeading)->model.Set("MarkerXHeading.nif");
        pXMarkerHeading->Initialize();
        pXMarkerHeading->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pXMarkerHeading);
    }
    pCOCMarkerHeading = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x32));
    if (!pCOCMarkerHeading) {
        void *memory = Allocate(0xe8);
        pCOCMarkerHeading = memory ? TESObjectSTAT_ctor(memory) : 0;
        pCOCMarkerHeading->SetID(0x32);
        pCOCMarkerHeading->SetEditorID("COCMarkerHeading");
        reinterpret_cast<FormWithModel<0x68> *>(pCOCMarkerHeading)->model.Set("MarkerCOCHeading.nif");
        pCOCMarkerHeading->Initialize();
        pCOCMarkerHeading->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pCOCMarkerHeading);
    }
    pMapMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x10));
    if (!pMapMarker) {
        void *memory = Allocate(0xe8);
        pMapMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pMapMarker->SetID(0x10);
        pMapMarker->SetEditorID("MapMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pMapMarker)->model.Set("Marker_Map.NIF");
        pMapMarker->Initialize();
        pMapMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pMapMarker);
    }
    pTravelMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(2));
    if (!pTravelMarker) {
        void *memory = Allocate(0xe8);
        pTravelMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pTravelMarker->SetID(2);
        pTravelMarker->SetEditorID("TravelMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pTravelMarker)->model.Set("Marker_Travel.nif");
        pTravelMarker->Initialize();
        pTravelMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pTravelMarker);
    }
    pNorthMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(3));
    if (!pNorthMarker) {
        void *memory = Allocate(0xe8);
        pNorthMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pNorthMarker->SetID(3);
        pNorthMarker->SetEditorID("NorthMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pNorthMarker)->model.Set("Marker_North.nif");
        pNorthMarker->Initialize();
        pNorthMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pNorthMarker);
    }
    pJailMarker = dynamic_cast<TESObjectDOOR *>(TESForm_GetFormByNumericID(4));
    if (!pJailMarker) {
        void *memory = Allocate(0x150);
        pJailMarker = memory ? TESObjectDOOR_ctor(memory) : 0;
        pJailMarker->SetID(4);
        pJailMarker->SetEditorID("PrisonMarker");
        reinterpret_cast<FormWithModel<0x78> *>(pJailMarker)->model.Set("Marker_Prison.nif");
        pJailMarker->Initialize();
        pJailMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pJailMarker);
    }
    pTempleMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(6));
    if (!pTempleMarker) {
        void *memory = Allocate(0xe8);
        pTempleMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pTempleMarker->SetID(6);
        pTempleMarker->SetEditorID("TempleMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pTempleMarker)->model.Set("Marker_Temple.nif");
        pTempleMarker->Initialize();
        pTempleMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pTempleMarker);
    }
    pHolyMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(5));
    if (!pHolyMarker) {
        void *memory = Allocate(0xe8);
        pHolyMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pHolyMarker->SetID(5);
        pHolyMarker->SetEditorID("DivineMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pHolyMarker)->model.Set("Marker_Divine.nif");
        pHolyMarker->Initialize();
        pHolyMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pHolyMarker);
    }
    pWaterCurrentMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x62));
    if (!pWaterCurrentMarker) {
        void *memory = Allocate(0xe8);
        pWaterCurrentMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pWaterCurrentMarker->SetID(0x62);
        pWaterCurrentMarker->SetEditorID("WaterCurrentMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pWaterCurrentMarker)->model.Set("");
        pWaterCurrentMarker->Initialize();
        pWaterCurrentMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pWaterCurrentMarker);
    }
    pCellWaterCurrentMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x61));
    if (!pCellWaterCurrentMarker) {
        void *memory = Allocate(0xe8);
        pCellWaterCurrentMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pCellWaterCurrentMarker->SetID(0x61);
        pCellWaterCurrentMarker->SetEditorID("CellWaterCurrentMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pCellWaterCurrentMarker)->model.Set("");
        pCellWaterCurrentMarker->Initialize();
        pCellWaterCurrentMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pCellWaterCurrentMarker);
    }
    pWaterCurrentZoneMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0xc4));
    if (!pWaterCurrentZoneMarker) {
        void *memory = Allocate(0xe8);
        pWaterCurrentZoneMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pWaterCurrentZoneMarker->SetID(0xc4);
        pWaterCurrentZoneMarker->SetEditorID("WaterCurrentZoneMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pWaterCurrentZoneMarker)->model.Set("");
        pWaterCurrentZoneMarker->Initialize();
        pWaterCurrentZoneMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pWaterCurrentZoneMarker);
    }
    pSplineEndpointMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0xc2));
    if (!pSplineEndpointMarker) {
        void *memory = Allocate(0xe8);
        pSplineEndpointMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pSplineEndpointMarker->SetID(0xc2);
        pSplineEndpointMarker->SetEditorID("SplineEndpointMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pSplineEndpointMarker)->model.Set("SplineMarker.nif");
        pSplineEndpointMarker->Initialize();
        pSplineEndpointMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pSplineEndpointMarker);
    }
    pSplineLinkKeyword = dynamic_cast<BGSKeyword *>(TESForm_GetFormByNumericID(0xc1));
    if (!pSplineLinkKeyword) {
        void *memory = Allocate(0x28);
        pSplineLinkKeyword = memory ? BGSKeyword_ctor(memory) : 0;
        pSplineLinkKeyword->SetID(0xc1);
        pSplineLinkKeyword->SetEditorID("SplineLink");
        pSplineLinkKeyword->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pSplineLinkKeyword);
    }
    if (!TESForm_GetFormByNumericID(0xf)) {
        void *memory = Allocate(0x168);
        TESForm *form = memory ? TESObjectMISC_ctor(memory) : 0;
        form->SetID(0xf);
        form->SetEditorID("Caps001");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    pDefLootBag = TESForm_GetFormByNumericID(0xe);
    if (!pDefLootBag) {
        void *memory = Allocate(0x170);
        pDefLootBag = memory ? TESObjectCONT_ctor(memory) : 0;
        pDefLootBag->SetID(0xe);
        pDefLootBag->SetEditorID("LootBag");
        if (!reinterpret_cast<FormWithModel<0x90> *>(pDefLootBag)->model.Path() ||
            !strlen(reinterpret_cast<FormWithModel<0x90> *>(pDefLootBag)->model.Path()))
            reinterpret_cast<FormWithModel<0x90> *>(pDefLootBag)->model.Set("Clutter\\Sack01.NIF");
        pDefLootBag->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pDefLootBag);
        PlayerCharacter_CreateJunkContainer(pPlayer_2);
    }
    pDefaultUnarmedWeapon = TESForm_GetFormByNumericID(0x1f4);
    if (!pDefaultUnarmedWeapon) {
        void *memory = Allocate(0x300);
        pDefaultUnarmedWeapon = memory ? TESObjectWEAP_ctor(memory) : 0;
        pDefaultUnarmedWeapon->SetID(0x1f4);
        pDefaultUnarmedWeapon->SetEditorID("DefaultUnarmedWeapon");
        reinterpret_cast<WeaponDefaults *>(pDefaultUnarmedWeapon)->weaponType = 0;
        reinterpret_cast<FormWithModel<0xf0> *>(pDefaultUnarmedWeapon)->model.Set(0);
        pDefaultUnarmedWeapon->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pDefaultUnarmedWeapon);
    }
    if (!TESForm_GetFormByNumericID(0x28a)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? TESForm_ctor(memory) : 0;
        form->SetID(0x28a);
        form->SetEditorID("PapyrusPersistenceForm");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x28b)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? TESForm_ctor(memory) : 0;
        form->SetID(0x28b);
        form->SetEditorID("InventoryPersistenceForm");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x28c)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? TESForm_ctor(memory) : 0;
        form->SetID(0x28c);
        form->SetEditorID("RadioPersistenceForm");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x294)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? TESForm_ctor(memory) : 0;
        form->SetID(0x294);
        form->SetEditorID("CommandingActorPersistenceForm");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    uint32_t ifurFormID[] = {100, 101, 102, 103, 104};
    const char *pfurFormEdID[] = {"FurnitureMarker01", "FurnitureMarker02", "FurnitureMarker03",
                                    "FurnitureMarker04", "FurnitureMarker05"};
    for (int i = 0; i < 5; ++i) {
        uint32_t markerID = ifurFormID[i];
        if (!TESForm_GetFormByNumericID(markerID)) {
            void *memory = Allocate(0xe8);
            TESForm *form = memory ? TESObjectSTAT_ctor(memory) : 0;
            form->SetID(markerID);
            form->SetEditorID(pfurFormEdID[i]);
            form->Initialize();
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
    }
    if (!TESForm_GetFormByNumericID(0x35)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x35);
        form->SetEditorID("GameYear");
        reinterpret_cast<GlobalValue *>(form)->value = 77.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameYear", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x36)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x36);
        form->SetEditorID("GameMonth");
        reinterpret_cast<GlobalValue *>(form)->value = 8.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameMonth", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x37)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x37);
        form->SetEditorID("GameDay");
        reinterpret_cast<GlobalValue *>(form)->value = 17.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameDay", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x38)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x38);
        form->SetEditorID("GameHour");
        reinterpret_cast<GlobalValue *>(form)->value = 12.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameHour", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x39)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x39);
        form->SetEditorID("GameDaysPassed");
        reinterpret_cast<GlobalValue *>(form)->value = 1.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameDaysPassed", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x3a)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x3a);
        form->SetEditorID("TimeScale");
        reinterpret_cast<GlobalValue *>(form)->value = 30.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "TimeScale", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!dynamic_cast<TESNPC *>(TESForm_GetFormByNumericID(7))) {
        void *memory = Allocate(0x308);
        TESForm *form = memory ? TESNPC_ctor(memory) : 0;
        form->SetID(7);
        form->SetEditorID("Player");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x15e)) {
        void *memory = Allocate(0xfc8);
        TESForm *form = memory ? TESWeather_ctor(memory) : 0;
        form->SetID(0x15e);
        form->SetEditorID("DefaultWeather");
        TESWeather_MakeDefault(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x15f)) {
        void *memory = Allocate(0x88);
        TESForm *form = memory ? TESClimate_ctor(memory) : 0;
        form->SetID(0x15f);
        form->SetEditorID("DefaultClimate");
        TESClimate_MakeDefault(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    Sky_SetCurrentClimate(Sky_GetInstance(), 0, true);
    if (!TESForm_GetFormByNumericID(0x163)) {
        void *memory = Allocate(0x48);
        TESForm *form = memory ? BGSListForm_ctor(memory) : 0;
        form->SetID(0x163);
        form->SetEditorID("HelpManualPC");
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x165)) {
        void *memory = Allocate(0x48);
        TESForm *form = memory ? BGSListForm_ctor(memory) : 0;
        form->SetID(0x165);
        form->SetEditorID("HelpManualXBox");
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    pLightBoxMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x1f7));
    if (!pLightBoxMarker) {
        void *memory = Allocate(0xe8);
        pLightBoxMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pLightBoxMarker->SetID(0x1f7);
        pLightBoxMarker->SetEditorID("LightBox");
        reinterpret_cast<FormWithModel<0x68> *>(pLightBoxMarker)->model.Set("");
        pLightBoxMarker->Initialize();
        pLightBoxMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pLightBoxMarker);
    }
    const char *phelpMessageEditorIDs[32] = {0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 "HelpPipBoyItems",
                                 "HelpPipBoyRepair",
                                 0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 "HelpChargenTagSkills",
                                 "HelpChargenRace",
                                 "HelpLeveling",
                                 "HelpDialogue",
                                 0,
                                 "HelpHacking",
                                 "HelpLockpickingPC",
                                 "HelpVATSPC",
                                 "HelpContainer",
                                 "HelpBarter",
                                 "HelpTerminal",
                                 "HelpPipBoyStats",
                                 "HelpPipBoyData",
                                 "HelpVATSXBox",
                                 "HelpLockpickingXBox",
                                 0,
                                 0,
                                 0};
    for (unsigned i = 0; i < 32; ++i) {
        const char *helpName = phelpMessageEditorIDs[i];
        if (helpName) {
            void *memory = Allocate(0x80);
            TESForm *form = memory ? BGSMessage_ctor(memory) : 0;
            form->SetID(0x168 + i);
            form->SetEditorID(helpName);
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
    }
    if (!TESForm_GetFormByNumericID(0x160)) {
        {
            void *memory = Allocate(0x90);
            TESForm *form = memory ? TESImageSpace_ctor(memory) : 0;
            form->SetID(0x167);
            form->SetEditorID("DefaultImageSpace");
            TESImageSpace_MakeDefaultExterior(form);
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
        {
            void *memory = Allocate(0x90);
            TESForm *form = memory ? TESImageSpace_ctor(memory) : 0;
            form->SetID(0x160);
            form->SetEditorID("DefaultImageSpaceInterior");
            TESImageSpace_MakeDefaultInterior(form);
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
        {
            void *memory = Allocate(0x90);
            TESForm *form = memory ? TESImageSpace_ctor(memory) : 0;
            form->SetID(0x161);
            form->SetEditorID("DefaultImageSpaceExterior");
            TESImageSpace_MakeDefaultExterior(form);
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
    }
    if (!TESForm_GetFormByNumericID(0x162)) {
        void *memory = Allocate(0x2f8);
        TESForm *form = memory ? TESImageSpaceModifier_ctor(memory) : 0;
        TESImageSpaceModifier_SetupDefaultInterpolators(form);
        form->SetID(0x162);
        form->SetEditorID("GetHit");
        TESImageSpaceModifier_MakeDefaultGetHit(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x166)) {
        void *memory = Allocate(0x2f8);
        TESForm *form = memory ? TESImageSpaceModifier_ctor(memory) : 0;
        TESImageSpaceModifier_SetupDefaultInterpolators(form);
        form->SetID(0x166);
        form->SetEditorID("ExplosionInFace");
        TESImageSpaceModifier_MakeDefaultGetHit(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x164)) {
        void *memory = Allocate(0x2f8);
        TESForm *form = memory ? TESImageSpaceModifier_ctor(memory) : 0;
        TESImageSpaceModifier_SetupDefaultInterpolators(form);
        form->SetID(0x164);
        form->SetEditorID("ImageSpaceConcussion");
        TESImageSpaceModifier_MakeDefaultGetHit(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    BGSImpactDataSet_CreateDefaultImpactDataSet();
    BGSBodyPartData_GenerateDefaultBodyPartData();
    BGSTextureSet_CreateNullTextureSet();
    BGSEncounterZone_CreateNoZone();
    pPlayCredits = TESForm_GetFormByNumericID(0x63);
    if (!pPlayCredits) {
        void *memory = Allocate(0x38);
        pPlayCredits = memory ? TESGlobal_ctor(memory) : 0;
        pPlayCredits->SetID(0x63);
        pPlayCredits->SetEditorID("PlayCredits");
        reinterpret_cast<GlobalValue *>(pPlayCredits)->value = 0.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm *value = pPlayCredits;
        NamedFormMap *map = TESForm_pAllFormsByEditorID;
        const char *key;
        const char **interned = BSFixedString_ctor_char(&key, "PlayCredits");
        NamedFormTable *table = &map->table;
        uint32_t hash;
        bool inserted;
        BSCRC32_GenerateCRC_uint64(&hash, *interned, 0);
        const uint32_t keyHash = hash;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(table, table->entries, keyHash, interned, &value, &inserted))
            BSTScatterTableBase_Rehash_BSFixedString_TESForm(table);
        BSFixedString_dtor(&key);
        TESDataHandler_AddFormToDataHandler(handler, pPlayCredits);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x5b)) {
        void *memory = Allocate(0x60);
        BGSStoryManagerBranchNode *node = memory ? new (memory) BGSStoryManagerBranchNode : 0;
        TESForm *form = reinterpret_cast<TESForm *>(node);
        form->SetID(0x5b);
        form->SetEditorID(str_Root);
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager->root = form;
    }
    EffectSettingCollection_CreateDefaultEffects();
    BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->Initialize();
    FormArray<TESForm *> *pending = BGSDefaultObject_pAllObjectsA;
    if (pending) {
        for (TESForm **it = pending->begin(), **last = pending->end(); it != last; ++it)
            TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, *it);
    }
    BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance()->Initialize();
    BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance()->Initialize();
    context.Leave();
}

}   // namespace ns_TESDataHandler_GenerateDefaultObjects

// @f4 0x140123f30  shared/radiant story/BGSStoryManagerBranchNode.h:22
namespace ns_BGSStoryManagerBranchNode_ctor {
// addr: 0x140123f30
// src: PC_PDB_2019 0x140123f30
// src: RTTI class BGSStoryManagerBranchNode

void TESForm_ctor(void* self);   // TESForm::TESForm
void TESCondition_ctor(void* self);   // TESCondition::TESCondition
void BSTArrayHeapAllocator_ctor(void* self);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* self);   // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(void* self);   // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BGSStoryManagerNodeBase_InitializeData(void* self);   // BGSStoryManagerNodeBase::InitializeData
extern void* BGSStoryManagerNodeBase_vftable[];     // BGSStoryManagerNodeBase vftable
extern void* BGSStoryManagerBranchNode_vftable[];     // BGSStoryManagerBranchNode vftable

struct LocalTESForm
{
    LocalTESForm(void** vtbl)
    {
        TESForm_ctor(this);
        vftable = vtbl;
    }
    ~LocalTESForm();

    void** vftable;
    uint8_t pad08[0x12];
    uint8_t formType;    // 1A
    uint8_t pad1B[5];
};

struct LocalTESCondition
{
    LocalTESCondition() { TESCondition_ctor(this); }
    ~LocalTESCondition();

    void* head;
};

struct NodeArray
{
    NodeArray()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
    ~NodeArray()
    {
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct LocalBGSStoryManagerNodeBase : LocalTESForm
{
    LocalBGSStoryManagerNodeBase(void** vtbl) : LocalTESForm(BGSStoryManagerNodeBase_vftable), unk20(0)
    {
        BGSStoryManagerNodeBase_InitializeData(this);
        vftable = vtbl;
    }

    uint32_t unk20;
    uint8_t pad24[0x1C];
    LocalTESCondition conditions;   // 40
};

struct LocalBGSStoryManagerBranchNode : LocalBGSStoryManagerNodeBase
{
    LocalBGSStoryManagerBranchNode();

    NodeArray children;   // 48
};

LocalBGSStoryManagerBranchNode::LocalBGSStoryManagerBranchNode() : LocalBGSStoryManagerNodeBase(BGSStoryManagerBranchNode_vftable)
{
    formType = 0x74;
}
}   // namespace ns_BGSStoryManagerBranchNode_ctor
