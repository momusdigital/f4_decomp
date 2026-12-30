// Functions of shared/fileio/TESDataHandler in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <stdlib.h>
#include <functional>
#include <type_traits>
#include <intrin.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <windows.h>
#include <cstdint>
#include "shared/BSIntToType.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/NiTMallocInterface.h"
#include "shared/TESRegionList.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "shared/HandleManager.h"
#include "shared/BGSChangeFlags.h"
#include "TESObjectREFR.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "ActorValue.h"
#include "ENUM_FORM_ID.h"
#include "NiPointer.h"
#include "shared/BSEventFlag.h"
#include "shared/BSStaticStringT.h"
#include "shared/BSStringT.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/BSTArrayIterator.h"
#include "types/ScrapHeap.h"
#include "types/TESObjectCELL.h"
#include "Actor.h"
#include "types/TESRegionDataManager.h"
#include "types/TESTopic.h"
#include "types/EffectSetting.h"
#include "types/TESTopicInfo.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/FILE_HEADER.h"
#include "types/BGSCameraPathManager.h"
#include "types/BGSCreatedObjectManager.h"
#include "types/BGSStoryManager.h"
#include "types/BSLensFlareRenderData.h"
#include "types/ImageSpaceModifierInstance.h"
#include "types/NavMeshObstacleManager.h"
#include "types/Sky.h"
#include "types/TaskQueueInterface.h"
#include "types/TESIdleManager.h"
#include "types/NavMeshObstacleCoverManager.h"
#include "types/BGSObjectVisibilityManager.h"
#include "types/BGSKeyword.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// @f4 0x14010e140  shared/fileio/TESDataHandler.cpp:713
namespace ns_TESDataHandler_ctor {
struct TESDataHandler;
struct Object2;

class TESRegionList;
class TESFile;
struct TESDataHandler
{
    BSSpinLock mLock0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    unsigned char cNotifying; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0xf];
    unsigned char m68; // +0x68
    uint8_t pad69[0xee7];
    void* pRegionList; // +0xf50
    void* mf58; // +0xf58
    void* arrayInteriorCells_m_pBase; // +0xf60
    int mf68; // +0xf68
    int mf6c; // +0xf6c
    void* mf70; // +0xf70
    void* arrayAddonNodes_m_pBase; // +0xf78
    int mf80; // +0xf80
    int mf84; // +0xf84
    void* listBadForms_m_pkHead; // +0xf88
    void* listBadForms_m_pkTail; // +0xf90
    int listBadForms_m_kAllocator_m_uiCount; // +0xf98
    uint8_t padf9c[0x4];
    unsigned int iNextID; // +0xfa0
    uint8_t padfa4[0x4];
    TESFile* pActiveFile; // +0xfa8
    TESFile* listFiles_m_item; // +0xfb0
    void* listFiles_m_pkNext; // +0xfb8
    unsigned char mfc0; // +0xfc0
    uint8_t padfc1[0xf];
    unsigned char mfd0; // +0xfd0
    uint8_t padfd1[0x7];
    unsigned char mfd8; // +0xfd8
    uint8_t padfd9[0xf];
    unsigned char mfe8; // +0xfe8
    uint8_t padfe9[0x7];
    unsigned char mff0; // +0xff0
    uint8_t padff1[0x17];
    unsigned char bMasterSave; // +0x1008
    unsigned char bBlockSave; // +0x1009
    unsigned char bSaveLoadGame; // +0x100a
    unsigned char bAutoSaving; // +0x100b
    unsigned char bExportingPlugin; // +0x100c
    unsigned char bClearingData; // +0x100d
    unsigned char bHasDesiredFiles; // +0x100e
    unsigned char bCheckingModels; // +0x100f
    unsigned char bLoadingFiles; // +0x1010
    unsigned char bDontRemoveIDs; // +0x1011
    unsigned char ucGameSettingsLoadState; // +0x1012
    uint8_t pad1013[0x5];
    void* pRegionDataManager; // +0x1018
    TESDataHandler();
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern __declspec(thread) int etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char NiTPrimitiveArray_TESObjectCELL_vftable[];
extern unsigned char NiTPrimitiveArray_BGSAddonNode_vftable[];
extern unsigned char RegistryClearListener[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* pCameraPathManager;
void* TESRegionDataManager_ctor(void*);
void* TESRegionList_ctor(void*, unsigned char);
void* BGSCameraPathManager_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_ctor(void*);
void* BSTArrayBase_SetAllocSize(void*, void*, int, int, int);
void* BSTArrayHeapAllocator_ctor(void*);
void* BSResource_RegisterClearArchiveRegistryEventSink(void*);

struct TLSContextScope0
{
    int old;
    TLSContextScope0(int context) : old(etMemContextS) { etMemContextS = context; }
    ~TLSContextScope0() { etMemContextS = old; }
};

inline void StoreGroup0(uint8_t* p, void* a0)
{
    *(int*)(p + 0x10) = 0;
    *(int*)(p + 0x14) = 0x10000;
    *(void**)(p + 0x8) = 0;
    *(void**)(p + 0x0) = a0;
}

TESDataHandler::TESDataHandler()
{
    StackObj30 tmp;
    mLock0.owningThread = 0;
    mLock0.lockCount = 0;
    mLock0;
    BSTArrayHeapAllocator_ctor(&this->m8);
    BSTArrayBase_ctor(&this->m18);
    BSTArrayHeapAllocator_ctor(&this->m20);
    BSTArrayBase_ctor(&this->m30);
    BSTArrayHeapAllocator_ctor(&this->m38);
    BSTArrayBase_ctor(&this->m48);
    unsigned char* singletonPtr = &this->m58;
    (&this->cNotifying)[0] = 0;
    if (singletonPtr != 0)
    {
        (&BSTSingletonSDMBase_pinstanceS_TESDataHandler)[0] = (void*)(singletonPtr - 0x58);
    }
    else
    {
        (&BSTSingletonSDMBase_pinstanceS_TESDataHandler)[0] = 0;
    }
    void* cur = &this->m68;
    int cur2 = 0x9e;
    do
    {
        BSTArrayHeapAllocator_ctor(cur);
        BSTArrayBase_ctor((uint8_t*)cur + 0x10);
        cur = (uint8_t*)cur + 0x18;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    StoreGroup0((uint8_t*)this + 0xf58, NiTPrimitiveArray_TESObjectCELL_vftable);
    StoreGroup0((uint8_t*)this + 0xf70, NiTPrimitiveArray_BGSAddonNode_vftable);
    this->listBadForms_m_kAllocator_m_uiCount = 0;
    this->listBadForms_m_pkHead = 0;
    this->listBadForms_m_pkTail = 0;
    this->listFiles_m_item = 0;
    this->listFiles_m_pkNext = 0;
    BSTArrayHeapAllocator_ctor(&this->mfc0);
    BSTArrayBase_ctor(&this->mfd0);
    BSTArrayHeapAllocator_ctor(&this->mfd8);
    BSTArrayBase_ctor(&this->mfe8);
    BSTArrayHeapAllocator_ctor(&this->mff0);
    Object2* sub = (Object2*)&this->mff0;
    BSTArrayBase_ctor(&sub->m10);
    TLSContextScope0 value19(0x56);
    this->iNextID = 0x800;
    this->pActiveFile = 0;
    this->bMasterSave = 0;
    this->bBlockSave = 0;
    this->bSaveLoadGame = 0;
    this->bAutoSaving = 0;
    this->bExportingPlugin = 0;
    this->bClearingData = 0;
    this->bHasDesiredFiles = 1;
    this->bDontRemoveIDs = 0;
    this->ucGameSettingsLoadState = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result16 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
    void* value23;
    if (result16 != 0)
    {
        void* result17 = TESRegionList_ctor(result16, 1);
        value23 = result17;
    }
    else
    {
        value23 = 0;
    }
    this->pRegionList = value23;
    *(unsigned short*)((uint8_t*)this + 0xf6e) = 100;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result19 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x10, 0, 0);
    void* value27;
    if (result19 != 0)
    {
        void* result20 = TESRegionDataManager_ctor(result19);
        value27 = result20;
    }
    else
    {
        value27 = 0;
    }
    this->pRegionDataManager = value27;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result22 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0);
    if (result22 != 0)
    {
        void* result23 = BGSCameraPathManager_ctor(result22);
        pCameraPathManager = result23;
    }
    else
    {
        pCameraPathManager = 0;
    }
    this->bCheckingModels = 0;
    int value32 = sub->m8;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = sub;
    BSTArrayBase_SetAllocSize(&sub->m10, &tmp, value32, 0x400, 4);
    BSResource_RegisterClearArchiveRegistryEventSink(RegistryClearListener);
}
}   // namespace ns_TESDataHandler_ctor

// @f4 0x14010ec30  shared/fileio/TESDataHandler.cpp:1427
namespace ns_TESDataHandler_ReleaseForm {
// src: PC_PDB_2019 0x14010ec30

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

template <class T, class Alloc, class Key>
bool RemoveFirstEqual(BSTArray<T, Alloc>& aArray, const Key& aKey);


template <class T, class Alloc>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetAt(unsigned int uiIndex, const T& element);
    void Compact();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class TESWorldSpace;

class BGSAddonNode : public TESForm {};

// src: PC_PDB_2019 (class name); reasoned layout
class TESObjectCELL : public TESForm {
public:
    uint8_t unk20[0x40 - 0x20];
    uint8_t cCellFlags;
    uint8_t unk41[0xc8 - 0x41];
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 (class and member names)
class TESWorldSpace : public TESForm {
public:
    void ReleaseCell(TESObjectCELL* apCell);
};


// src: PC_PDB_2019 (class and member names)
class EffectSettingCollection {
public:
    static void RemoveEffect(EffectSetting* apEffect);
};

// src: PC_PDB_2019 (class and member names); reasoned layout
class TESDataHandler {
public:
    void ReleaseForm(TESForm* apForm);
    void RemoveAddonNode(BGSAddonNode* apAddonNode);

    uint8_t unk00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArray[0x9f];
    uint8_t unkF50[0xf58 - (0x68 + 0x9f * 0x18)];
    NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> kInteriorCells;
};

// src: PC_PDB_2019 0x14010ec30
void TESDataHandler::ReleaseForm(TESForm* pKill)
{
    if (!pKill) {
        return;
    }

    ScopedMemoryContext kContext(0x62);
    TESForm* const pForm = pKill;
    bool bRemoveFromArray = true;

    switch (pForm->cFormType) {
    case 0x3f:
    {
        ScopedMemoryContext kCellContext(0x67);
        TESObjectCELL* pCell = dynamic_cast<TESObjectCELL*>(pForm);
        if (pCell) {
            if (pCell->cCellFlags & 1) {
                for (int i = 0; i < kInteriorCells.m_usSize; ++i) {
                    if (kInteriorCells.m_pBase[i] == pCell) {
                        pKill = nullptr;
                        kInteriorCells.SetAt(i, reinterpret_cast<TESObjectCELL* const&>(pKill));
                        kInteriorCells.Compact();
                        break;
                    }
                }
            } else if (pCell->pWorldSpace) {
                pCell->pWorldSpace->ReleaseCell(pCell);
            }
        }
        bRemoveFromArray = false;
        break;
    }
    case 0x4a:
    {
        ScopedMemoryContext kWorldContext(0x67);
        RemoveFirstEqual(pFormArray[0x4a], pKill);
        bRemoveFromArray = false;
        break;
    }
    case 0x4f:
    {
        TESTopicInfo* pInfo = dynamic_cast<TESTopicInfo*>(pForm);
        if (pInfo && pInfo->pParentTopic) {
            pInfo->RemoveInfoFromTopic(pInfo->pParentTopic);
        }
        bRemoveFromArray = false;
        break;
    }
    case 0x15:
        EffectSettingCollection::RemoveEffect(static_cast<EffectSetting*>(pForm));
        break;
    case 0x61:
        RemoveAddonNode(dynamic_cast<BGSAddonNode*>(pForm));
        break;
    case 0x40:
    case 0x4b:
    case 0x4c:
    case 0x51:
    case 0x64:
        bRemoveFromArray = false;
        break;
    default:
        break;
    }

    if (bRemoveFromArray) {
        RemoveFirstEqual(pFormArray[pForm->cFormType], pKill);
    }
}
}   // namespace ns_TESDataHandler_ReleaseForm

// @f4 0x1401128f0  shared/fileio/TESDataHandler.cpp:2045
namespace ns_TESDataHandler_AddAddonNode {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};


template <class T, class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    unsigned int AddFirstEmpty(const T& arElement);
    void SetSize(unsigned int uiSize);

    __forceinline void SetAt(unsigned int uiIndex, T aElement)
    {
        if (uiIndex >= m_usMaxSize)
            SetSize(m_usGrowBy + uiIndex);
        if (uiIndex >= m_usSize)
        {
            m_usSize = uiIndex + 1;
            ++m_usESize;
        }
        else if (!m_pBase[uiIndex])
        {
            ++m_usESize;
        }
        m_pBase[uiIndex] = aElement;
    }

    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    uint64_t uiUnknown08;   // meaning unknown (not used here)
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};


class BGSAddonNode : public TESBoundObject, public BGSModelMaterialSwap
{
public:
    unsigned int iIndex;
};

class TESObjectList;
struct BGSHotloadCompletedEvent;


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddAddonNode(BGSAddonNode* apAddonNode);

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
};

// src: PC_PDB_2019 0x1401128f0
void TESDataHandler::AddAddonNode(BGSAddonNode* apAddonNode)
{
    if (!apAddonNode)
        return;

    MemoryContextScope kContext(0x62);
    unsigned int& riIndex = apAddonNode->iIndex;
    unsigned int uiIndex = riIndex;
    if ((uiIndex < arrayAddonNodes.m_usSize && arrayAddonNodes.m_pBase[uiIndex] && arrayAddonNodes.m_pBase[uiIndex] != apAddonNode) || uiIndex == 0xFFFFFFFF)
        riIndex = arrayAddonNodes.AddFirstEmpty(apAddonNode);
    else
        arrayAddonNodes.SetAt(uiIndex, apAddonNode);
}
}   // namespace ns_TESDataHandler_AddAddonNode

// @f4 0x140112bb0  shared/fileio/TESDataHandler.cpp:1539
namespace ns_TESDataHandler_NewCell {
// src: PC_PDB_2019 0x140112bb0
// Shared/FileIO/TESDataHandler.cpp

class TESObjectList;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* apThis, unsigned __int64 auiSize, unsigned int auiAlignment, bool abClear);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// The memory context a new cell is created in.
const uint32_t kContextCellCreate = 0x67;

// Creating a new cell clears the flag bit that says the cell came from a file.
const unsigned short kCellFlagsMask = 0xFFFD;

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};


template <class T, class ALLOC>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int auiSize);

    void SetAt(unsigned int auiIndex, T const& arValue)
    {
        if (auiIndex >= m_usMaxSize)
            SetSize(auiIndex + m_usIncrease);

        if (auiIndex >= m_usSize)
        {
            m_usSize = static_cast<unsigned short>(auiIndex + 1);
            ++m_usUsed;
        }
        else if (!m_pBase[auiIndex])
        {
            ++m_usUsed;
        }

        m_pBase[auiIndex] = arValue;
    }

    T* m_pBase;                   // +0x08
    unsigned short m_usMaxSize;   // +0x10
    unsigned short m_usSize;      // +0x12
    unsigned short m_usUsed;      // +0x14
    unsigned short m_usIncrease;  // +0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

struct CellReferenceArray
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct WaterUpdateSet
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class TESObjectCELL
{
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual void SetAltered(bool abAltered);          // +0x148
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetEditorID(const char* apName);     // +0x1D8

    TESObjectCELL();

    void SetInterior(bool abInterior);
    void CreateCellData();

    uint64_t SourceFiles_pArray;                    // +0x08
    uint64_t unk10;                    // +0x10
    uint64_t unk18;                    // +0x18
    uint64_t unk20;                    // +0x20
    uint64_t strFullName_StringData_pData;                    // +0x28
    BSSpinLock GrassCreateLock;        // +0x30
    BSSpinLock GrassTaskLock;          // +0x38
    unsigned short sCellFlags;         // +0x40
    unsigned short sCellGameFlags;     // +0x42
    unsigned char cCellState;          // +0x44
    bool bAutoWaterLoaded;             // +0x45
    bool bCellDetached;                // +0x46
    unsigned char unk47;               // +0x47
    uint64_t spExtraList_pPtr;                    // +0x48
    uint64_t pCellDataInterior;                    // +0x50
    uint64_t pCellLand;                    // +0x58
    float fWaterHeight;                // +0x60
    unsigned int unk64;                // +0x64
    uint64_t pNavMeshes;                    // +0x68
    CellReferenceArray ReferencesA;    // +0x70
    uint64_t spAutoWater_pPtr;                    // +0x88
    WaterUpdateSet WaterSet;           // +0x90
    BSSpinLock kSpinLock;              // +0xC0
    uint64_t unkC8;                    // +0xC8
    uint64_t pLoadedData;                    // +0xD0
    uint64_t pLightingTemplate;                    // +0xD8
    uint64_t hVisibilityData_pEntry;                    // +0xE0
    unsigned int RootVisibilityCellID; // +0xE8
    unsigned short usVisCalcDate;      // +0xEC
    unsigned short usPreCombineDate;   // +0xEE
};

class TESDataHandler
{
public:
    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    TESObjectList* pObjectList;           // +0x60
    CellReferenceArray pFormArrayA[159];  // +0x68
    TESRegionList* pRegionList;           // +0xF50
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;  // +0xF58

    TESObjectCELL* NewCell(const char* apName);
};

TESObjectCELL* TESDataHandler::NewCell(const char* apName)
{
    BSMemoryContext context(kContextCellCreate);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(TESObjectCELL), 0, false);
    TESObjectCELL* pCell = pMemory ? new (pMemory) TESObjectCELL() : 0;

    pCell->SetEditorID(apName);
    pCell->SetInterior(true);
    pCell->sCellFlags &= kCellFlagsMask;
    pCell->CreateCellData();

    unsigned int uiIndex = arrayInteriorCells.m_usSize;
    arrayInteriorCells.SetAt(uiIndex, pCell);

    pCell->SetAltered(true);
    return pCell;
}
}   // namespace ns_TESDataHandler_NewCell

// @f4 0x140112fb0  shared/fileio/TESDataHandler.cpp:2448
namespace ns_TESDataHandler_GetExtCellDataFromFileByEditorID {
// src: PC_PDB_2019 0x140112fb0 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, member and method names, layouts)

class TESWorldSpace;

extern uint32_t formEnumString_2_iFormString; // GRUP
extern uint32_t formEnumString_74_iFormString; // WRLD
extern uint32_t formEnumString_63_iFormString; // CELL

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID); // TESForm::GetFormByNumericID
ENUM_FORM_ID TESForm_GetFormTypeFromFormString(unsigned int auiFormString); // TESForm::GetFormTypeFromFormString

struct AutoMemContext
{
    AutoMemContext(uint32_t uiContext) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = uiContext;
    }
    ~AutoMemContext()
    {
        etMemContextS = uiPreviousContext;
    }
    uint32_t uiPreviousContext;
};

struct FORM
{
    uint32_t uiFormType;
    uint32_t uiLength;
    uint32_t uiLabel;
    uint32_t uiFormID;
    uint32_t uiVersionControl;
    uint16_t usFormVersion;
    uint16_t usVCVersion;
};

struct FORM_GROUP
{
    uint32_t uiFormType;
    uint32_t uiGroupLength;
    uint32_t uiLabel;
    uint32_t uiGroupType;
    uint32_t uiStamp;
    uint32_t uiUnknown;
};

struct EXTERIOR_DATA_PERSIST
{
    int iCellX;
    int iCellY;
    uint32_t uiFlags;
};

class NiFile
{
public:
    enum OpenMode
    {
        kRead = 0
    };
};

class TESFile
{
public:
    bool OpenTES(NiFile::OpenMode aeMode, bool abLock);
    bool CloseTES(bool abForce);
    TESFile* GetIndexFile(unsigned int auiIndex);
    bool NextGroup();
    bool NextForm(bool abSkipIgnored);
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(char* apData);
    bool GetChunkData(void* apData, unsigned int auiSize);
    void AdjustFormIDFileIndex(unsigned int& auiFormID) const;
    bool GetOptimizedFile() const;

    uint8_t unknown000[0x29c];
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned int m_actualChunkSize;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }
        T* pEntry;
    };
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(data) + size); }
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(data)[uiIndex]; }
};

struct TESFileCollection
{
    BSTArray<TESFile*> Files;
    BSTArray<TESFile*> SmallFiles;

    TESFile* GetFile(uint32_t auiIndex)
    {
        TESFile* pFile = 0;
        if (auiIndex < Files.size)
            pFile = Files[auiIndex];
        return pFile;
    }
};

class TESWorldSpace : public TESForm
{
public:
    bool GetExtCellDataFromFileByEditorID(const char* apCellID, int& aiOutX, int& aiOutY);

    uint8_t unknown020[0x2d0 - sizeof(TESForm)];
};

bool GetExecutableDirectory(char* apPath, unsigned __int64 auiSize);

namespace NiPath
{
    void RemoveDotDots(char* apPath);
}

struct FixedStringBuffer260
{
    FixedStringBuffer260() : pString(0), uiLength(0) {}

    char acBuffer[0x108];
    char* pString;
    unsigned int uiLength;
};

int FormatFixedString260(FixedStringBuffer260* apBuffer, const char* apFormat, ...);

TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);

class BSFile
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, unsigned __int64 auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual bool Open(bool abWrite, bool abAppend);
    virtual unsigned __int64 GetLine(char* apBuffer, unsigned __int64 auiMaxBytes, wchar_t acMark);
    void Close();

    uint8_t data008[0x1a8];
};

namespace
{
    // Looks the cell up in the COCInfo.dat table next to the executable.
    // @f4-second-body 0x14011e020
    bool RunCOCInfoLookUp(const char* apCellID, int& aiOutX, int& aiOutY, TESWorldSpace*& apWorld)
    {
        bool bOpened = false;
        char acPath[260] = "";
        GetExecutableDirectory(acPath, 260);
        NiPath::RemoveDotDots(acPath);
        FixedStringBuffer260 kFileName;
        FormatFixedString260(&kFileName, "%sCOCInfo.dat", acPath);
        BSFile kFile(kFileName.pString ? kFileName.pString : "", NiFile::kRead, 0x2800, false);
        if (kFile.Open(false, false))
        {
            bOpened = true;
            while (!apWorld)
            {
                char acLine[0x400];
                if (!kFile.GetLine(acLine, 0x400, L'\n'))
                    break;
                char* pWorldID = strchr(acLine, '\t');
                if (pWorldID)
                {
                    *pWorldID = '\0';
                    char* pX = strchr(pWorldID + 1, '\t');
                    if (pX)
                    {
                        *pX = '\0';
                        char* pY = strchr(pX + 1, '\t');
                        if (pY)
                        {
                            *pY = '\0';
                            if (_stricmp(acLine, apCellID) == 0)
                            {
                                TESForm* pForm = TESForm_GetFormByEditorID_char(pWorldID + 1);
                                if (pForm && pForm->cFormType == 0x4a)
                                {
                                    apWorld = static_cast<TESWorldSpace*>(pForm);
                                    aiOutX = atoi(pX + 1);
                                    aiOutY = atoi(pY + 1);
                                }
                            }
                        }
                    }
                }
            }
            kFile.Close();
        }
        return bOpened;
    }
}

class TESDataHandler
{
public:
    TESWorldSpace* GetExtCellDataFromFileByEditorID(const char* apCellID, int& aiOutX, int& aiOutY);

    uint8_t unknown000[0x68];
    BSTArray<TESForm*> pFormArrayA[159];
    uint8_t unknownF50[0xfc0 - 0xf50];
    TESFileCollection CompiledFileCollection;
    uint8_t unknownFF0[0x1020 - 0xff0];
};

// src: PC_PDB_2019 0x140112fb0
TESWorldSpace* TESDataHandler::GetExtCellDataFromFileByEditorID(const char* apCellID, int& aiOutX, int& aiOutY)
{
    AutoMemContext kMemCtx(0x61);

    TESWorldSpace* pcellworld = 0;
    bool bContinueSearch = true; // Q14: whether the file search runs, kept for the bytes (the PDB lists no such local)
    unsigned int uiStartFile = 0; // first compiled file to search; read at several uses

    if (CompiledFileCollection.Files.size != 0 && CompiledFileCollection.GetFile(0)->GetOptimizedFile())
    {
        bContinueSearch = !RunCOCInfoLookUp(apCellID, aiOutX, aiOutY, pcellworld);
        if (!pcellworld && CompiledFileCollection.Files.size > 1)
        {
            uiStartFile = 1;
            bContinueSearch = true;
        }
    }

    if (bContinueSearch)
    {
        aiOutX = 0;
        aiOutY = 0;
        if (apCellID && apCellID[0] != '\0')
        {
            bool bHasOptimized = false; // Q14: whether any compiled file is optimized, kept for the bytes (the PDB lists no such local)
            for (unsigned int uiIndex = uiStartFile; uiIndex < CompiledFileCollection.Files.size; ++uiIndex)
            {
                TESFile* pFile = CompiledFileCollection.GetFile(uiIndex);
                if (pFile && pFile->GetOptimizedFile())
                {
                    bHasOptimized = true;
                    break;
                }
            }

            if (bHasOptimized)
            {
                for (BSTArray<TESForm*>::iterator it = pFormArrayA[74].begin(), itEnd = pFormArrayA[74].end(); it != itEnd; ++it)
                {
                    TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(*it);
                    if (pWorld->GetExtCellDataFromFileByEditorID(apCellID, aiOutX, aiOutY))
                    {
                        pcellworld = pWorld;
                        if (pcellworld)
                            break;
                    }
                }
            }
            else
            {
                for (unsigned int uiFileIndex = uiStartFile; uiFileIndex < CompiledFileCollection.Files.size; ++uiFileIndex)
                {
                    TESFile* pFile = CompiledFileCollection.GetFile(uiFileIndex);
                    if (pFile && pFile->OpenTES(NiFile::kRead, false))
                    {
                        bool bFound = false; // whether the target group or cell was found in this file; read at several uses
                        FORM* pForm = &pFile->m_currentform;
                        while (pForm && !bFound)
                        {
                            bool bNext;
                            if (pForm->uiFormType == formEnumString_2_iFormString)
                            {
                                FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
                                if (pGroup->uiGroupType == 0 && pGroup->uiLabel == formEnumString_74_iFormString)
                                {
                                    bFound = true;
                                    bNext = pFile->NextForm(true);
                                }
                                else
                                {
                                    bNext = pFile->NextGroup();
                                }
                            }
                            else
                            {
                                bNext = pFile->NextForm(true);
                            }
                            if (!bNext)
                                break;
                            pForm = &pFile->m_currentform;
                        }

                        if (bFound)
                        {
                            bFound = false;
                            pForm = &pFile->m_currentform;
                            while (pForm && !bFound)
                            {
                                bool bNext = false;
                                if (pForm->uiFormType == formEnumString_74_iFormString)
                                {
                                    unsigned int iformID = pForm->uiFormID;
                                    unsigned int uiFileIndexByte = iformID >> 24;
                                    TESFile* pIndexFile = pFile->GetIndexFile(uiFileIndexByte + 1);
                                    if (!pIndexFile)
                                        pIndexFile = pFile;
                                    pIndexFile->AdjustFormIDFileIndex(iformID);
                                    pcellworld = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(iformID));
                                    bNext = pFile->NextForm(true);
                                }
                                else if (pForm->uiFormType == formEnumString_63_iFormString)
                                {
                                    CHUNK_ID eChunk = pFile->GetTESChunk();
                                    if (eChunk == EDID_ID) // EDID
                                    {
                                        int iSize = static_cast<int>(pFile->m_actualChunkSize) + 1;
                                        MemoryManager::AutoScrapBuffer fileIDB(iSize, 8);
                                        char* pcBuffer = static_cast<char*>(fileIDB.pPtr);
                                        memset(pcBuffer, 0, iSize);
                                        pFile->GetChunkData(pcBuffer);
                                        if (_stricmp(pcBuffer, apCellID) == 0)
                                        {
                                            bFound = true;
                                            while (eChunk != NO_CHUNK)
                                            {
                                                if (eChunk == XCLC_ID) // XCLC
                                                {
                                                    EXTERIOR_DATA_PERSIST data;
                                                    memset(&data, 0, sizeof(data));
                                                    pFile->GetChunkData(&data, sizeof(data));
                                                    aiOutX = data.iCellX;
                                                    aiOutY = data.iCellY;
                                                    break;
                                                }
                                                if (!pFile->NextChunk())
                                                    break;
                                                eChunk = pFile->GetTESChunk();
                                            }
                                        }
                                    }
                                    bNext = pFile->NextForm(true);
                                }
                                else if (pForm->uiFormType == formEnumString_2_iFormString)
                                {
                                    FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
                                    switch (pGroup->uiGroupType)
                                    {
                                    case 0:
                                        if (pGroup->uiLabel == formEnumString_74_iFormString)
                                        {
                                            bNext = pFile->NextForm(true);
                                        }
                                        else
                                        {
                                            TESForm_GetFormTypeFromFormString(pGroup->uiLabel);
                                            bNext = false;
                                        }
                                        break;
                                    case 1:
                                    case 4:
                                    case 5:
                                        bNext = pFile->NextForm(true);
                                        break;
                                    case 6:
                                        bNext = pFile->NextGroup();
                                        break;
                                    default:
                                        bNext = false;
                                        break;
                                    }
                                }
                                else
                                {
                                    bNext = false;
                                }

                                if (!bNext)
                                    break;
                                pForm = &pFile->m_currentform;
                            }
                        }

                        pFile->CloseTES(false);
                        if (bFound)
                            break;
                        pcellworld = 0;
                    }
                }
            }
        }
    }

    return pcellworld;
}
}   // namespace ns_TESDataHandler_GetExtCellDataFromFileByEditorID

// @f4 0x140113520  shared/fileio/TESDataHandler.cpp:2702
namespace ns_TESDataHandler_RunCellEditorIDLookUp {
// src: RTTI (TESDataHandler, TESFile), string "%sCOCInfo.dat". Lists the cells for the
// "center on cell" list: first the lines of COCInfo.dat beside the exe, else (or also
// when asked) the editor IDs of every cell record found in the plugin files.

extern const char str_empty[];

class FixedStringBuffer260
{
public:
    char buffer[0x108];
    const char* text;
    uint32_t length;

    FixedStringBuffer260() : text(0), length(0) {}
    const char* c_str() const { return text ? text : str_empty; }
};

int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);
bool GetExecutableDirectory(char* out, size_t size);
void NiPath_RemoveDotDots(char* path);

class BSFile_TESDataHandler_RunCellEditorIDLookUp
{
public:
    BSFile_TESDataHandler_RunCellEditorIDLookUp(const char* path, uint32_t mode, uint32_t bufferSize, bool flag) { BSFile_ctor_char(path, mode, bufferSize, flag); }
    ~BSFile_TESDataHandler_RunCellEditorIDLookUp() { BSFile_dtor(); }
    void BSFile_ctor_char(const char* path, uint32_t mode, uint32_t bufferSize, bool flag);
    void BSFile_dtor();
    bool BSFile_Open(void* a, void* b);
    void* BSFile_GetLine(char* out, uint32_t size, uint32_t delimiter);
    void BSFile_Close();

    uint8_t data[0x1b0];
};

struct AutoScrapBuffer
{
    char* pPtr;
};

struct FORM
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iFormID;
};

struct TESFile
{
    uint8_t unk000[0x70];
    char filename[0x22c];        // +0x70
    FORM current;        // +0x29c
    uint8_t unk2ac[0x2b8 - 0x2ac];
    uint32_t chunkSize;          // +0x2b8

    FORM* GetCurrent() { return &current; }
};

extern uint32_t formEnumString_2_iFormString;
extern uint32_t formEnumString_74_iFormString;
extern uint32_t formEnumString_63_iFormString;

bool TESFile_GetOptimizedFile(TESFile* file);
bool TESFile_OpenTES(TESFile* file, void* a, void* b);
bool TESFile_CloseTES(TESFile* file, void* a);
bool TESFile_NextGroup(TESFile* file);
bool TESFile_NextForm(TESFile* file, bool a);
TESFile* TESFile_GetIndexFile(TESFile* file, uint32_t index);
void TESFile_AdjustFormIDFileIndex(TESFile* file, uint32_t* formID);
uint32_t TESFile_GetTESChunk(TESFile* file);
bool TESFile_GetChunkData_char(TESFile* file, char* out);
void MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, size_t size, uint32_t align);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void TESForm_GetFormTypeFromFormString(uint32_t type);

class TESDataHandler_RunCellEditorIDLookUp_
{
public:
    struct FileArray
    {
        TESFile** data;
        uint32_t capacity;
        uint32_t pad0c;
        uint32_t size;

        TESFile* GetAt(uint32_t index) const
        {
            TESFile* result = 0;
            if (index < size)
                result = data[index];
            return result;
        }
    };

    uint8_t unk000[0xfc0];
    FileArray files;                 // +0xfc0
    uint32_t filesSize() const { return files.size; }

    TESFile* GetFile(uint32_t index) { return files.GetAt(index); }
    void ListCells(std::function<void(const char*, const char*)>& callback, bool scanFiles);
};

void TESDataHandler_RunCellEditorIDLookUp_::ListCells(std::function<void(const char*, const char*)>& arFunc, bool abComplete)
{
    if (!filesSize() || TESFile_GetOptimizedFile(GetFile(0)))
    {
        char PathA[0x104] = {0};
        GetExecutableDirectory(PathA, sizeof(PathA));
        NiPath_RemoveDotDots(PathA);
        FixedStringBuffer260 datFile;
        FormatFixedString260(&datFile, "%sCOCInfo.dat", PathA);
        BSFile_TESDataHandler_RunCellEditorIDLookUp file(datFile.c_str(), 0, 0x2800, false);
        if (file.BSFile_Open(0, 0))
        {
            abComplete = false;
            char pline[0x400];
            while (file.BSFile_GetLine(pline, 0x400, '\n'))
            {
                char* tab = strchr(pline, '\t');
                if (tab)
                    *tab = 0;
                arFunc(pline, 0);
            }
            file.BSFile_Close();
        }
    }

    if (!abComplete)
        return;

    for (uint32_t i = 0; i < filesSize(); ++i)
    {
        TESFile* file = GetFile(i);
        if (!file || !TESFile_OpenTES(file, 0, 0))
            continue;

        bool found = false;
        FORM* header;
        while ((header = file->GetCurrent()) != 0 && !found)
        {
            bool ok;
            if (header->form == formEnumString_2_iFormString)
            {
                if (header->iFormID == 0 && header->flags == formEnumString_74_iFormString)
                {
                    found = true;
                    ok = TESFile_NextForm(file, found);
                }
                else
                    ok = TESFile_NextGroup(file);
            }
            else
                ok = TESFile_NextForm(file, true);
            if (!ok)
                break;
        }

        if (!found)
            continue;

        while ((header = file->GetCurrent()) != 0)
        {
            bool ok;
            uint32_t type = header->form;
            if (type == formEnumString_74_iFormString)
            {
                uint32_t iformID = header->iFormID;
                TESFile* owner = TESFile_GetIndexFile(file, (iformID >> 24) + 1);
                if (!owner)
                    owner = file;
                TESFile_AdjustFormIDFileIndex(owner, &iformID);
                ok = TESFile_NextForm(file, true);
            }
            else if (type == formEnumString_63_iFormString)
            {
                if (TESFile_GetTESChunk(file) == 0x44494445)
                {
                    int size = file->chunkSize + 1;
                    AutoScrapBuffer pfileIDB;
                    MemoryManager_AutoScrapBuffer_ctor_uint64(&pfileIDB, size, 8);
                    char* text = pfileIDB.pPtr;
                    memset(text, 0, size);
                    TESFile_GetChunkData_char(file, text);
                    arFunc(text, file->filename);
                    MemoryManager_AutoScrapBuffer_dtor(&pfileIDB);
                }
                ok = TESFile_NextForm(file, true);
            }
            else if (type == formEnumString_2_iFormString)
            {
                switch (header->iFormID)
                {
                case 0:
                    if (header->flags != formEnumString_74_iFormString)
                    {
                        TESForm_GetFormTypeFromFormString(header->flags);
                        goto next;
                    }
                    ok = TESFile_NextForm(file, true);
                    break;
                case 1:
                case 4:
                case 5:
                    ok = TESFile_NextForm(file, true);
                    break;
                case 6:
                    ok = TESFile_NextGroup(file);
                    break;
                default:
                    goto next;
                }
            }
            else
                break;
            if (!ok)
                break;
        }
next:
        TESFile_CloseTES(file, 0);
    }
}
}   // namespace ns_TESDataHandler_RunCellEditorIDLookUp

// @f4 0x140113b30  shared/fileio/TESDataHandler.cpp:2902
namespace ns_TESDataHandler_UnloadCell_TESObjectCELL {
// src: RTTI for TES. LoadCell is named for its cell state changes.
class TESObjectCELL;
class TES {
public:
    void LoadCell(TESObjectCELL* cell);
};
class TESWorldSpace;  // src: RTTI

// src: RTTI for TESObjectCELL. The two state bytes track completion of cell loading.
class TESObjectCELL {
public:
    enum CellFlag {
        kInterior = 1
    };

    std::aligned_storage<0x10, 8>::type formIdentity;
    enum FormFlagBit {
        kDeletedBit = 5,
        kSkipWorldUpdateBit = 13
    };
    uint32_t formFlags;
    std::aligned_storage<0x1C, 4>::type formAndName;
    BSSpinLock cellLock;
    uint64_t cellStateData;
    uint32_t cellFlags;
    bool loaded;
    bool loading;
    std::aligned_storage<0x82, 2>::type cellData;
    TESWorldSpace* worldSpace;
};

// src: reasoned names based on their use during cell loading.
struct ExteriorCellServices {
    std::aligned_storage<0x18, 8>::type serviceState;
    void* loadManager;
};

struct CellLoadSettings {
    std::aligned_storage<0x360, 8>::type settingsState;
    uint32_t flags;
    enum FlagBit {
        kThreadLoadFlagBit = 1
    };
};

struct CellLoadState {
    std::aligned_storage<0x100D, 1>::type loadState;
    bool deferLoadUpdate;
};

struct CellExtraDataQuery {
    bool* keepExtraData;
};

extern bool BSTaskThread_sDoPauseSleep;
extern ExteriorCellServices* tes_2;
extern CellLoadSettings* pSaveLoadGame;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern CellLoadState* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

// src: reasoned name for the thread memory context saved during cell loading.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = previousContext;
    }

private:
    uint32_t previousContext;
};

void GridCellArray_ReleaseCell(void* manager);
void TESObjectCELL_Detach(TESObjectCELL* cell, bool load, bool initialize);
void ProcessLists_RemoveTempEffectsForCell(void* manager, TESObjectCELL* cell);
void ProcessLists_CleanUpHandleListsAndMaps(void* manager);
void* TESObjectCELL_GetLand(TESObjectCELL* cell);
void TESObjectLAND_UnLoadVertices(void* cellData);
void TESObjectCELL_ClearWaterObjects(TESObjectCELL* cell);
void TESObjectCELL_ClearReference3D(TESObjectCELL* cell);
void TESObjectCELL_ForEachReference_lambda_4760523d(TESObjectCELL* cell, CellExtraDataQuery* query);
bool HasLockedExtraDataType9(void* object);
void TESObjectCELL_SetLowestProcessToMiddleLow(TESObjectCELL* cell, bool preserve);
void TESObjectCELL_ChangeProcessLevel(TESObjectCELL* cell, bool useThreadLoadFlag, bool defer);
void TESObjectCELL_UnLoadAllTempData(TESObjectCELL* cell);
void TESObjectCELL_Clear3D(TESObjectCELL* cell);
void TESWorldSpace_UnLoadCell(TESWorldSpace* worldSpace, TESObjectCELL* cell);

void TES::LoadCell(TESObjectCELL* cell)
{
    if (!cell) {
        return;
    }
    const bool deleted = (static_cast<uint8_t>(cell->formFlags >> TESObjectCELL::kDeletedBit) & 1) != 0;
    if (deleted) {
        return;
    }

    BSTaskThread_sDoPauseSleep = true;
    {
        const uint32_t cellMemoryContext = 103;
        const ScopedMemoryContext memoryContext(cellMemoryContext);

        if (!(cell->cellFlags & TESObjectCELL::kInterior)) {
            GridCellArray_ReleaseCell(tes_2->loadManager);
        }

        bool clearThreadLoadFlag = false;
        const uint32_t threadLoadFlag = 1;
        if ((static_cast<uint8_t>(pSaveLoadGame->flags >> CellLoadSettings::kThreadLoadFlagBit) & 1)) {
            clearThreadLoadFlag = (BGSSaveLoadGame_iThreadSpecificFlags & threadLoadFlag) == 0;
            BGSSaveLoadGame_iThreadSpecificFlags |= threadLoadFlag;
        }

        TESObjectCELL_Detach(cell, true, true);
        ProcessLists_RemoveTempEffectsForCell(BSTSingletonSDMBase_pinstanceS_ProcessLists, cell);
        ProcessLists_CleanUpHandleListsAndMaps(BSTSingletonSDMBase_pinstanceS_ProcessLists);

        cell->loaded = true;
        if (!(cell->cellFlags & TESObjectCELL::kInterior) &&
            !(static_cast<uint8_t>(cell->formFlags >> TESObjectCELL::kSkipWorldUpdateBit) & 1)) {
            TESObjectLAND_UnLoadVertices(TESObjectCELL_GetLand(cell));
        }

        TESObjectCELL_ClearWaterObjects(cell);
        TESObjectCELL_ClearReference3D(cell);

        bool keepExtraData = false;
        CellExtraDataQuery query = { &keepExtraData };
        TESObjectCELL_ForEachReference_lambda_4760523d(cell, &query);
        if (!keepExtraData) {
            while (HasLockedExtraDataType9(cell)) {
                TESObjectCELL_SetLowestProcessToMiddleLow(cell, false);
            }
        }

        if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->deferLoadUpdate) {
            TESObjectCELL_ChangeProcessLevel(cell, (static_cast<uint8_t>(pSaveLoadGame->flags >> CellLoadSettings::kThreadLoadFlagBit) & 1) != 0, false);
        }

        TESObjectCELL_UnLoadAllTempData(cell);
        TESObjectCELL_Clear3D(cell);

        cell->loading = false;
        if (!(cell->cellFlags & TESObjectCELL::kInterior) &&
            !(static_cast<uint8_t>(cell->formFlags >> TESObjectCELL::kSkipWorldUpdateBit) & 1)) {
            TESWorldSpace_UnLoadCell(cell->worldSpace, cell);
        }

        if ((static_cast<uint8_t>(pSaveLoadGame->flags >> CellLoadSettings::kThreadLoadFlagBit) & 1)) {
            if (!clearThreadLoadFlag) {
                BGSSaveLoadGame_iThreadSpecificFlags |= threadLoadFlag;
            } else {
                BGSSaveLoadGame_iThreadSpecificFlags &= ~threadLoadFlag;
            }
        }

    }
    BSTaskThread_sDoPauseSleep = false;
}
}   // namespace ns_TESDataHandler_UnloadCell_TESObjectCELL

// @f4 0x1401140b0  shared/fileio/TESDataHandler.cpp:8571
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS16")
#pragma push_macro("SLOTS2")
#pragma push_macro("SLOTS32")
#pragma push_macro("SLOTS4")
#pragma push_macro("SLOTS64")
#pragma push_macro("SLOTS8")
namespace ns_TESDataHandler_CreateReferenceAtLocation {
class Actor;
class AIProcess;
class BGSPrimitive;
class BSExtraData;
class NiAVObject;
class TESForm;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TBO_InstanceData;
class TESContainer;


class __declspec(align(16)) NiMatrix3 {
    struct Row {
        float x, y, z, w;

        Row& operator=(const Row& row)
        {
            Set(row.x, row.y, row.z, row.w);
            return *this;
        }

        void Set(float newX, float newY, float newZ, float newW)
        {
            x = newX;
            y = newY;
            z = newZ;
            w = newW;
        }
    };

public:
    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int i = 0; i < 3; ++i)
            rows[i] = matrix.rows[i];
        return *this;
    }

private:
    Row rows[3];
};

class NiCamera;
class NiUpdateData {
public:
    NiUpdateData() : deltaTime(0.0f), updateContext(nullptr), controllerContext(nullptr), flags(0) {}

private:
    float deltaTime;
    NiCamera* updateContext;
    void* controllerContext;
    uint32_t flags;
};

class NiAVObject {
public:
    static void* operator new(size_t size) throw();
    void Update(NiUpdateData& update);

    NiMatrix3& LocalRotate() { return localRotate; }
    NiPoint3& LocalTranslate() { return localTranslate; }

private:
    unsigned char objectState[0x30];
    NiMatrix3 localRotate;
    NiPoint3 localTranslate;
    float localScale;
    unsigned char sceneState[0x120 - 0x70];
};

class BSFadeNode : public NiAVObject {
public:
    BSFadeNode();

private:
    unsigned char nodeState[0x1c0 - sizeof(NiAVObject)];
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(uint32_t rawValue) : value(rawValue) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(uint32_t value) : Handle(value) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class ExtraDataList {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();
    TESForm* GetStartingWorldOrCell();
    void SetStartingWorldOrCellForRef(TESObjectREFR* reference);
    void SetPortalLinkedRoomRef(int index, ObjectRefHandle room);
    BSExtraData* AddExtra(BSExtraData* extra);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* base, bool initialize);
    bool HasExtraData() const { return head != nullptr; }

private:
    long refCount;
    BSExtraData* head;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { object->IncRefCount(); }
    template <class T> static void Release(T* object) { object->DecRefCount(); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object)
    {
        if (object)
            RefCount::Acquire(object);
    }

    ~BSTSmartPointer()
    {
        if (object)
            RefCount::Release(object);
    }

    const BSTSmartPointer& operator=(T* object);
    operator bool() const { return object != nullptr; }
    T* operator->() const { return object; }

private:
    T* object;
};

typedef BSTSmartPointer<ExtraDataList> ExtraDataPtr;

void* AllocateDefaultAlignedBytes(size_t size);

enum EXTRA_DATA_TYPE : uint8_t { kExtraPrimitive = 0x67 };

class BSExtraData {
public:
    virtual ~BSExtraData();

protected:
    explicit BSExtraData(EXTRA_DATA_TYPE type) : next(nullptr), flags(0), type(type) {}

private:
    BSExtraData* next;
    uint16_t flags;
    EXTRA_DATA_TYPE type;
};

class ExtraPrimitive : public BSExtraData {
public:
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }

    explicit ExtraPrimitive(BGSPrimitive* primitive) : BSExtraData(kExtraPrimitive), primitive(primitive) {}
    virtual ~ExtraPrimitive();

private:
    BGSPrimitive* primitive;
};

enum ENUM_FORM_ID : uint8_t {
    kLight = 0x22,
    kNPC = 0x2d,
    kProjectile = 0x33,
    kHazard = 0x34,
    kActorReference = 0x41,
    kExplosion = 0x5a,
};

// These stand in for unrelated virtual functions preceding the operations used here.
#define SLOT(p) virtual void Reserved##p();
#define SLOTS2(p) SLOT(p##a) SLOT(p##b)
#define SLOTS4(p) SLOTS2(p##a) SLOTS2(p##b)
#define SLOTS8(p) SLOTS4(p##a) SLOTS4(p##b)
#define SLOTS16(p) SLOTS8(p##a) SLOTS8(p##b)
#define SLOTS32(p) SLOTS16(p##a) SLOTS16(p##b)
#define SLOTS64(p) SLOTS32(p##a) SLOTS32(p##b)

class TESFileArray;
class TESForm {
public:
    SLOTS8(A) SLOTS4(B) SLOT(C)
    virtual bool AddChange(int flags);

    bool IsCreated() const;
    void SetFireOff(bool off);
    void SetDestructible(bool destructible);
    void SetDisabled(bool disabled);
    void SetInGameFormFlags(unsigned short flags, bool set);
    void SetTemporary();

    ENUM_FORM_ID GetFormType() const { return formType; }
    uint32_t GetFormID() const { return formID; }
    void SetFormFlags(uint32_t flags) { formFlags |= flags; }
    void ClearFormFlags(uint32_t flags) { formFlags &= ~flags; }

private:
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

class TESBoundObject : public TESForm {};

class TESObjectLIGH : public TESBoundObject {
public:
    bool IsInitiallyOff() const { return (lightFlags >> 5) & 1; }

private:
    unsigned char lightComponents[0x154 - sizeof(TESBoundObject)];
    uint32_t lightFlags;
};

class TESActorBaseData {
public:
    bool GetUsesLeveledTemplate(unsigned int mask) const;
    void CalcTemplateForRef(TESObjectREFR* reference, bool loading);
    bool IgnoresStealthMeter() const { return (actorFlags >> 6) & 1; }

private:
    void* componentVtable;
    uint32_t actorFlags;
};

class TESActorBase : public TESBoundObject {
    unsigned char boundObjectState[0x68 - sizeof(TESBoundObject)];

public:
    TESActorBaseData actorData;
};

class TESNPC : public TESActorBase {};

class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return cellFlags & 1; }
    void RemoveReference(TESObjectREFR* reference);
    void AddReference(TESObjectREFR* reference, bool loading);

private:
    unsigned char cellComponents[0x40 - sizeof(TESForm)];
    uint16_t cellFlags;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetCellFromKey(unsigned int key) const;
    void AddToSky(TESObjectREFR* reference);
    void AddPersistentRef(TESObjectREFR* reference);
};

class TESObjectREFR : public TESForm {
public:
    SLOTS64(D) SLOTS8(E)
    virtual void SetSkyStaticRef(bool skyStatic);
    SLOTS16(F) SLOTS4(G)
    virtual void SetStartingPosition(const NiPoint3& position);
    SLOTS16(H) SLOTS8(I) SLOTS4(J)
    virtual void Set3D(NiAVObject* object, bool update);
    SLOTS2(K) SLOT(L)
    virtual NiAVObject* Get3D() const;
    SLOTS16(M) SLOTS8(N) SLOTS4(O) SLOT(P)
    virtual void SetObjectReference(TESBoundObject* base);
    SLOTS16(Q) SLOTS4(R)
    virtual void SetParentCell(TESObjectCELL* cell);

    static void* operator new(size_t size) throw();
    TESObjectREFR();
    explicit TESObjectREFR(ExtraDataPtr extra);
    TESForm* GetSpace() const;
    bool GetPermanentlyPersistent() const;
    void SetRefPersists(bool persistent);
    bool MustRefPersist(bool checkBase);
    void SetExtra(ExtraDataPtr extra);
    bool MustBeVisibleDistant();
    void SetVisibleDistant(bool visible);
    void SetLocationOnReference(const NiPoint3& position);
    void SetAngleOnReference(const NiPoint3& angles);
    void CalcLooseModRank();
    void UpdateCachedAttractFormFlag();
    void InitScripts();
    bool IsLeveledCreature() const;
    bool InitInventoryIfRequired(bool reset);
    void SetDroppedRef(bool dropped);
    bool IsSkyStaticRef() const;
    NiMatrix3& GetOrientation(NiMatrix3& result) const;
    bool IsFlightAvoidanceArea() const;

    TESObjectCELL* GetParentCell() const { return parentCell; }
    TESBoundObject* GetObjectReference() const { return objectReference; }
    const NiPoint3& GetLocation() const { return location; }
    ExtraDataList* GetExtraDataList() const { return extraList.operator->(); }

private:
    unsigned char referenceInterfaces[0xb8 - sizeof(TESForm)];
    TESObjectCELL* parentCell;
    NiPoint3 angles;
    float anglePadding;
    NiPoint3 location;
    float locationPadding;
    TESBoundObject* objectReference;
    unsigned char referenceState[0x100 - 0xe8];
    ExtraDataPtr extraList;
    unsigned char referenceTail[0x110 - 0x108];
};

class Actor : public TESObjectREFR {
public:
    SLOTS64(S) SLOTS4(T)
    virtual void SetActorStartingPosition();
    SLOTS8(U) SLOTS4(V) SLOTS2(W) SLOT(X)
    virtual void InitMovementController();

    explicit Actor(bool initialize);
    Actor(ExtraDataPtr extra, bool initialize);
    TESActorBase* GetActorBase() const;
    TESNPC* GetNPC() const;
    void CalculateGuard();
    void CalculateMount();
    void SetNotShowOnStealthMeter(bool hidden);
    bool ShouldCutNavmesh() const;
    bool HasEditorLocation();
    AIProcess* GetCurrentProcess() const { return currentProcess; }

private:
    unsigned char actorState[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
    unsigned char actorTail[0x490 - 0x308];
};

#undef SLOTS64
#undef SLOTS32
#undef SLOTS16
#undef SLOTS8
#undef SLOTS4
#undef SLOTS2
#undef SLOT

static_assert(sizeof(TESForm) == 0x20, "form size");
static_assert(sizeof(TESObjectREFR) == 0x110, "reference size");
static_assert(sizeof(Actor) == 0x490, "actor size");
static_assert(sizeof(ExtraPrimitive) == 0x20, "primitive extra size");
static_assert(sizeof(BSFadeNode) == 0x1c0, "fade node size");

struct INSTANCE_FILTER {
    bool IsEmpty() const { return !level && !minimumRank && !maximumRank && !keywordCount; }

    uint32_t level;
    uint8_t minimumRank;
    uint8_t maximumRank;
    unsigned char filterData[0x20 - 6];
    uint32_t keywordCount;
};

namespace BGSMod {
namespace Template {
class Items {
public:
    static bool CreateInstanceDataForReference(TESObjectREFR* reference, const INSTANCE_FILTER* filter, bool useDefault);
};
}
}

struct NEW_REFR_DATA {
    virtual void OnReferenceCreated(TESObjectREFR* reference);

    NiPoint3 position;
    NiPoint3 rotation;
    TESBoundObject* baseObject;
    TESObjectCELL* cell;
    TESWorldSpace* worldSpace;
    TESObjectREFR* existingReference;
    BGSPrimitive* primitive;
    uint64_t portalLinkedRoom;
    ExtraDataPtr extraList;
    const INSTANCE_FILTER* instanceFilter;
    BSExtraData* instanceExtra;
    bool requestOptions[2];
    bool forcePersistent;
    bool clearCreationFlag;
    bool initScripts;
    bool initiallyDisabled;
};

class TESDataHandler {
public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA& data);
    ObjectRefHandle CreateProjectileAtLocation(TESBoundObject* base, const NiPoint3& position, const NiPoint3& rotation,
                                                TESObjectCELL* cell, TESWorldSpace* worldSpace);
    ObjectRefHandle CreateHazardAtLocation(TESBoundObject* base, const NiPoint3& position, TESObjectCELL* cell,
                                           TESWorldSpace* worldSpace, bool forcePersistent);
    ObjectRefHandle CreateExplosionAtLocation(TESBoundObject* base, const NiPoint3& position, const NiPoint3& rotation,
                                               TESObjectCELL* cell, TESWorldSpace* worldSpace);
};

class BGSDestructibleObjectForm {
public:
    static bool IsDestructible(TESForm* base);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool ignoreBuffered);
};


class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* form, BGSChangeFlags flags);
};

enum RESET_3D_FLAGS { kUpdatePlacement3D = 0x41 };

class AIProcess {
public:
    void Set3DUpdateFlag(RESET_3D_FLAGS flags);
};

class bhkNPCollisionObject {
public:
    static void ResetSim(NiAVObject* object, bool reset);
};

enum MEM_CONTEXT { kReferenceMemoryContext = 0x64, kActorMemoryContext = 0x65 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
struct SaveLoadControlFlags {
    uint32_t flags;

    bool IsRestoringReferences() const volatile { return (flags >> 3) & 1; }
};
extern __declspec(thread) volatile SaveLoadControlFlags BGSSaveLoadGame_iThreadSpecificFlags;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

extern TESBoundObject* pPortalMarker; // Portal marker base.
extern TESBoundObject* pBoundMarker;
extern TESBoundObject* pPlaneMarker;
extern TESBoundObject* pDoorMarker;
extern TESBoundObject* pTravelMarker;
extern TESBoundObject* pXMarker;
extern TESBoundObject* pXMarkerHeading;
extern TESBoundObject* pMapMarker;
extern TESBoundObject* pSplineEndpointMarker; // Workshop wire base.
extern TES* tes_2;
extern BGSSaveLoadGame* pSaveLoadGame;
extern const NiPoint3 NiPoint3_ZERO; // Zero position.

extern "C" bool TESObjectREFR_GetRefPersists(TESObjectREFR* reference); // Query the persistent-reference flag.
extern "C" void TESForm_SetObstacle(TESForm* form, bool obstacle); // Set the navmesh obstacle flag.
extern "C" TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* reference); // Query the container component.

inline Actor* AsActor(TESObjectREFR* reference)
{
    return reference->GetFormType() == kActorReference ? static_cast<Actor*>(reference) : nullptr;
}

// src: shared game symbol, WorldToCellCoord.
inline float FloorWorldCoordinate(float value)
{
    const float integral = static_cast<float>(static_cast<int>(value));
    return value - integral >= 0.0f ? integral : integral - 1.0f;
}

inline int WorldToCellCoord(float value)
{
    return static_cast<int>(FloorWorldCoordinate(value)) >> 12;
}

inline unsigned int CellKey(int16_t x, int16_t y)
{
    return (static_cast<uint32_t>(x) << 16) | static_cast<uint16_t>(y);
}

// src: shared game symbol, CreateReferenceAtLocation.
ObjectRefHandle TESDataHandler::CreateReferenceAtLocation(NEW_REFR_DATA& arData)
{
    AutoMemContext memoryContext(kReferenceMemoryContext);
    TESObjectREFR* reference = nullptr;
    if (arData.cell && !arData.cell->IsInterior())
        arData.cell = nullptr;

    TESObjectCELL* cell = arData.cell;
    if (cell)
        arData.worldSpace = nullptr;

    if (arData.baseObject && (cell || arData.worldSpace)) {
        if (TESWorldSpace* worldSpace = arData.worldSpace) {
            const int x = WorldToCellCoord(arData.position.x);
            const int y = WorldToCellCoord(arData.position.y);
            cell = worldSpace->GetCellFromKey(CellKey(static_cast<int16_t>(x), static_cast<int16_t>(y)));
        }

        bool persistent;
        if (TESObjectREFR* existingReference = arData.existingReference) {
            if (!BGSSaveLoadGame_iThreadSpecificFlags.IsRestoringReferences()) {
                TESForm* oldSpace = existingReference->GetSpace();
                if (oldSpace && !AsActor(arData.existingReference) && !arData.existingReference->GetExtraDataList()->GetStartingWorldOrCell()) {
                    TESForm* newSpace = arData.cell ? static_cast<TESForm*>(arData.cell) : arData.worldSpace;
                    if (oldSpace != newSpace)
                        arData.existingReference->GetExtraDataList()->SetStartingWorldOrCellForRef(arData.existingReference);
                }
                TESObjectCELL* previousCell = arData.existingReference->GetParentCell();
                if (previousCell && cell != previousCell && !arData.existingReference->GetPermanentlyPersistent())
                    arData.existingReference->AddChange(8);
            }

            persistent = TESObjectREFR_GetRefPersists(arData.existingReference);
            arData.existingReference->SetRefPersists(false);
            if (TESObjectCELL* previousCell = arData.existingReference->GetParentCell())
                previousCell->RemoveReference(arData.existingReference);
            reference = arData.existingReference;
            if (!reference->GetObjectReference())
                reference->SetObjectReference(arData.baseObject);
            if (arData.forcePersistent || reference->MustRefPersist(true))
                persistent = true;
        } else {
            switch (arData.baseObject->GetFormType()) {
            case kNPC: {
                AutoMemContext actorMemoryContext(kActorMemoryContext);
                if (!arData.extraList) {
                    reference = new Actor(true);
                } else {
                    reference = new Actor(arData.extraList, true);
                    arData.extraList = nullptr;
                }
                arData.rotation.x = arData.rotation.y = 0.0f;
                break;
            }
            case kProjectile:
                return CreateProjectileAtLocation(arData.baseObject, arData.position, arData.rotation, arData.cell, arData.worldSpace);
            case kHazard:
                return CreateHazardAtLocation(arData.baseObject, arData.position, arData.cell, arData.worldSpace, arData.forcePersistent);
            case kExplosion:
                return CreateExplosionAtLocation(arData.baseObject, arData.position, arData.rotation, arData.cell, arData.worldSpace);
            default:
                if (!arData.extraList) {
                    reference = new TESObjectREFR;
                } else {
                    reference = new TESObjectREFR(arData.extraList);
                    arData.extraList = nullptr;
                }
                break;
            }

            if (arData.extraList)
                reference->SetExtra(arData.extraList);
            ObjectRefHandleManager::CreateHandle(reference);
            if (arData.baseObject == pPortalMarker && arData.portalLinkedRoom)
                reference->GetExtraDataList()->SetPortalLinkedRoomRef(0, ObjectRefHandle(static_cast<uint32_t>(arData.portalLinkedRoom)));
            reference->SetObjectReference(arData.baseObject);
            if (arData.primitive)
                reference->GetExtraDataList()->AddExtra(new ExtraPrimitive(arData.primitive));
            if (reference->MustBeVisibleDistant())
                reference->SetVisibleDistant(true);
            persistent = arData.forcePersistent || reference->MustRefPersist(true);
            if (arData.baseObject->GetFormType() == kLight) {
                reference->SetFireOff(static_cast<TESObjectLIGH*>(arData.baseObject)->IsInitiallyOff());
                reference->SetFormFlags(0x100);
            }
        }

        reference->SetLocationOnReference(arData.position);
        reference->SetAngleOnReference(arData.rotation);
        if (Actor* actor = AsActor(reference)) {
            if (!actor->GetActorBase()->IsCreated() && actor->GetActorBase()->actorData.GetUsesLeveledTemplate(~0u)) {
                actor->SetParentCell(cell);
                actor->GetActorBase()->actorData.CalcTemplateForRef(actor, false);
                actor->SetParentCell(nullptr);
            } else {
                actor->CalculateGuard();
                actor->CalculateMount();
                actor->SetNotShowOnStealthMeter(actor->GetNPC() && actor->GetNPC()->actorData.IgnoresStealthMeter());
            }
            if (actor->ShouldCutNavmesh())
                TESForm_SetObstacle(actor, true);
            actor->InitMovementController();
        }
        if (reference->GetFormID() >= 0xff000000)
            reference->AddChange(0);
        if (BGSDestructibleObjectForm::IsDestructible(reference->GetObjectReference()))
            reference->SetDestructible(true);
        if (arData.instanceExtra) {
            reference->GetExtraDataList()->AddExtra(arData.instanceExtra);
        } else {
            const INSTANCE_FILTER* filter = arData.instanceFilter;
            BGSMod::Template::Items::CreateInstanceDataForReference(reference, filter, !filter || filter->IsEmpty());
        }
        reference->GetExtraDataList()->CreateInstanceData(reference->GetObjectReference(), true);
        reference->CalcLooseModRank();
        reference->UpdateCachedAttractFormFlag();
        if (arData.initScripts)
            reference->InitScripts();
        if (arData.initiallyDisabled)
            reference->SetDisabled(true);
        arData.OnReferenceCreated(reference);

        if (!cell) {
            reference->Set3D(nullptr, true);
            reference->SetRefPersists(true);
            if (!arData.existingReference)
                reference->SetInGameFormFlags(0x40, true);
            arData.worldSpace->AddPersistentRef(reference);
            if (!reference->IsLeveledCreature() && TESObjectREFR_HasContainer(reference))
                reference->InitInventoryIfRequired(false);
        } else {
            if (tes_2->IsCellLoaded(cell, false)) {
                TESBoundObject* base = arData.baseObject;
                if (base == pBoundMarker || base == pPlaneMarker || base == pDoorMarker || base == pTravelMarker ||
                    base == pXMarker || base == pXMarkerHeading || base == pMapMarker)
                    reference->Set3D(new BSFadeNode, true);
            }
            reference->SetParentCell(cell);
            if (TESObjectREFR_HasContainer(reference))
                reference->InitInventoryIfRequired(false);
            reference->SetParentCell(nullptr);
            reference->SetDroppedRef(true);
            cell->AddReference(reference, false);
            if (reference->IsSkyStaticRef()) {
                reference->SetSkyStaticRef(true);
                if (!arData.existingReference)
                    reference->SetInGameFormFlags(0x40, true);
            } else {
                reference->SetRefPersists(persistent);
                if (persistent && !arData.existingReference)
                    reference->SetInGameFormFlags(0x40, true);
            }

            if (NiAVObject* object = reference->Get3D()) {
                object->LocalTranslate() = reference->GetLocation();
                NiMatrix3 rot;
                object->LocalRotate() = reference->GetOrientation(rot);
                bhkNPCollisionObject::ResetSim(object, true);
                NiUpdateData UpdateData;
                object->Update(UpdateData);
                if (Actor* actor = AsActor(reference)) {
                    BGSChangeFlags changes = {0x08000020};
                    if (actor->GetCurrentProcess() && !pSaveLoadGame->GetChange(reference, changes))
                        actor->GetCurrentProcess()->Set3DUpdateFlag(kUpdatePlacement3D);
                }
            }
        }

        if (reference->IsFlightAvoidanceArea() && arData.worldSpace) {
            reference->SetFormFlags(0x2000);
            reference->SetSkyStaticRef(true);
            arData.worldSpace->AddToSky(reference);
        }
        reference->SetStartingPosition(NiPoint3_ZERO);
        if (Actor* actor = AsActor(reference)) {
            if (!actor->HasEditorLocation())
                actor->SetActorStartingPosition();
            actor->InitMovementController();
        }
    }

    if (!arData.existingReference && reference && arData.clearCreationFlag)
        reference->ClearFormFlags(0x200000);
    if (arData.baseObject == pSplineEndpointMarker && reference)
        reference->SetTemporary();
    if (reference && reference->GetExtraDataList()->HasExtraData())
        reference->AddChange(0x400);
    return ObjectRefHandleManager::CreateHandle(reference);
}
}   // namespace ns_TESDataHandler_CreateReferenceAtLocation
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS16")
#pragma pop_macro("SLOTS2")
#pragma pop_macro("SLOTS32")
#pragma pop_macro("SLOTS4")
#pragma pop_macro("SLOTS64")
#pragma pop_macro("SLOTS8")

// @f4 0x140114e60  shared/fileio/TESDataHandler.cpp:8995
namespace ns_TESDataHandler_CreateProjectileAtLocation {
class TESBoundObject {
public:
    char formData[0x1a];
    unsigned char formType;
};
class BGSProjectile : public TESBoundObject {};
class TESWorldSpace;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;
    void DecRefCount() {
        unsigned remaining = _InterlockedDecrement(&uiRefCount);
        if (remaining == 0)
            delete this;
    }
};
struct WeaponInstance {
    void* object;
    TBO_InstanceData* instance;
    ~WeaponInstance() {
        TBO_InstanceData* old = instance;
        if (old)
            old->DecRefCount();
    }
};
class ProjectileLaunchData {
public:
    ProjectileLaunchData();
    NiPoint3 origin, contactNormal;
    BGSProjectile* projectileBase;
    TESObjectREFR* shooter;
    class CombatController* shooterCombatController;
    WeaponInstance fromWeapon;
    class TESAmmo* fromAmmo;
    unsigned equipIndex;
    float zAngle, xAngle, yAngle;
    TESObjectREFR* homingTarget;
    TESObjectCELL* parentCell;
    class MagicItem* spell;
    int castingSource;
    class AlchemyItem* poison;
    int area;
    float power, scale, coneOfFireRadiusMult;
    int targetLimb;
    bool alwaysHit, noDamageOutsideCombat, autoAim, useOrigin, deferInitialization, tracer,
         forceConeOfFire, intentionalMiss, allow3D, penetrates, ignoreNearCollisions;
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template<int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned value;
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
};
template<class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public H {};
class Projectile {
public:
    static BSPointerHandle<Projectile> Launch(const ProjectileLaunchData&);
};
extern TESObjectCELL* TESWorldSpace_GetCellFromKey(TESWorldSpace const*, unsigned);
static inline float FloorToFloat(float value) {
    float t = static_cast<float>(static_cast<int>(value));
    return value - t >= 0.0f ? t : t - 1.0f;
}
class TESDataHandler {
public:
    BSPointerHandle<TESObjectREFR> CreateProjectileAtLocation(TESBoundObject*, const NiPoint3&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*);
};

// src: PC_PDB_2019 0x140114e60
BSPointerHandle<TESObjectREFR> TESDataHandler::CreateProjectileAtLocation(
        TESBoundObject* apObject, const NiPoint3& aLocation, const NiPoint3& aDirection,
        TESObjectCELL* apInterior, TESWorldSpace* apWorld) {
    BSPointerHandle<TESObjectREFR> result;
    if (apObject && apObject->formType == 0x33) {
        TESObjectCELL* cell;
        if (apWorld) {
            short x = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.x)) >> 12);
            short y = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.y)) >> 12);
            cell = TESWorldSpace_GetCellFromKey(apWorld, (static_cast<unsigned>(x) << 16) | static_cast<unsigned short>(y));
        } else {
            cell = apInterior;
        }
        if (cell) {
            ProjectileLaunchData data;
            data.origin = aLocation;
            data.projectileBase = static_cast<BGSProjectile*>(apObject);
            data.xAngle = aDirection.x;
            data.zAngle = aDirection.z;
            data.parentCell = cell;
            result.value = Projectile::Launch(data).value;
        }
    }
    return result;
}
}   // namespace ns_TESDataHandler_CreateProjectileAtLocation

// @f4 0x140115440  shared/fileio/TESDataHandler.cpp:3571
namespace ns_TESDataHandler_RemoveListFile {
class TESFile {
public:
  ~TESFile();
  static void operator delete(void *p);
};
typedef BSSimpleList<TESFile *> FileList;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
inline void TESFile::operator delete(void *p) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
extern void BSSimpleList_TESFile_RemoveAll(FileList *, void *, void *);
struct FileArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct TESFileCollection {
  FileArray files, smallFiles;
  bool Remove(TESFile *file);
};
extern bool RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(FileArray &, TESFile *const &);
inline bool TESFileCollection::Remove(TESFile *file) {
  if (RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(files, file))
    return true;
  return RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(smallFiles, file);
}
extern __declspec(thread) unsigned etMemContextS;
class TESDataHandler {
  void*unk0;void*unk8;void*unk10;void*unk18;void*unk20;void*unk28;void*unk30;void*unk38;void*unk40;void*unk48;void*unk50;void*unk58;void*unk60;void*unk68;void*unk70;void*unk78;void*unk80;void*unk88;void*unk90;void*unk98;void*unka0;void*unka8;void*unkb0;void*unkb8;void*unkc0;void*unkc8;void*unkd0;void*unkd8;void*unke0;void*unke8;void*unkf0;void*unkf8;void*unk100;void*unk108;void*unk110;void*unk118;void*unk120;void*unk128;void*unk130;void*unk138;void*unk140;void*unk148;void*unk150;void*unk158;void*unk160;void*unk168;void*unk170;void*unk178;void*unk180;void*unk188;void*unk190;void*unk198;void*unk1a0;void*unk1a8;void*unk1b0;void*unk1b8;void*unk1c0;void*unk1c8;void*unk1d0;void*unk1d8;void*unk1e0;void*unk1e8;void*unk1f0;void*unk1f8;void*unk200;void*unk208;void*unk210;void*unk218;void*unk220;void*unk228;void*unk230;void*unk238;void*unk240;void*unk248;void*unk250;void*unk258;void*unk260;void*unk268;void*unk270;void*unk278;void*unk280;void*unk288;void*unk290;void*unk298;void*unk2a0;void*unk2a8;void*unk2b0;void*unk2b8;void*unk2c0;void*unk2c8;void*unk2d0;void*unk2d8;void*unk2e0;void*unk2e8;void*unk2f0;void*unk2f8;void*unk300;void*unk308;void*unk310;void*unk318;void*unk320;void*unk328;void*unk330;void*unk338;void*unk340;void*unk348;void*unk350;void*unk358;void*unk360;void*unk368;void*unk370;void*unk378;void*unk380;void*unk388;void*unk390;void*unk398;void*unk3a0;void*unk3a8;void*unk3b0;void*unk3b8;void*unk3c0;void*unk3c8;void*unk3d0;void*unk3d8;void*unk3e0;void*unk3e8;void*unk3f0;void*unk3f8;void*unk400;void*unk408;void*unk410;void*unk418;void*unk420;void*unk428;void*unk430;void*unk438;void*unk440;void*unk448;void*unk450;void*unk458;void*unk460;void*unk468;void*unk470;void*unk478;void*unk480;void*unk488;void*unk490;void*unk498;void*unk4a0;void*unk4a8;void*unk4b0;void*unk4b8;void*unk4c0;void*unk4c8;void*unk4d0;void*unk4d8;void*unk4e0;void*unk4e8;void*unk4f0;void*unk4f8;void*unk500;void*unk508;void*unk510;void*unk518;void*unk520;void*unk528;void*unk530;void*unk538;void*unk540;void*unk548;void*unk550;void*unk558;void*unk560;void*unk568;void*unk570;void*unk578;void*unk580;void*unk588;void*unk590;void*unk598;void*unk5a0;void*unk5a8;void*unk5b0;void*unk5b8;void*unk5c0;void*unk5c8;void*unk5d0;void*unk5d8;void*unk5e0;void*unk5e8;void*unk5f0;void*unk5f8;void*unk600;void*unk608;void*unk610;void*unk618;void*unk620;void*unk628;void*unk630;void*unk638;void*unk640;void*unk648;void*unk650;void*unk658;void*unk660;void*unk668;void*unk670;void*unk678;void*unk680;void*unk688;void*unk690;void*unk698;void*unk6a0;void*unk6a8;void*unk6b0;void*unk6b8;void*unk6c0;void*unk6c8;void*unk6d0;void*unk6d8;void*unk6e0;void*unk6e8;void*unk6f0;void*unk6f8;void*unk700;void*unk708;void*unk710;void*unk718;void*unk720;void*unk728;void*unk730;void*unk738;void*unk740;void*unk748;void*unk750;void*unk758;void*unk760;void*unk768;void*unk770;void*unk778;void*unk780;void*unk788;void*unk790;void*unk798;void*unk7a0;void*unk7a8;void*unk7b0;void*unk7b8;void*unk7c0;void*unk7c8;void*unk7d0;void*unk7d8;void*unk7e0;void*unk7e8;void*unk7f0;void*unk7f8;void*unk800;void*unk808;void*unk810;void*unk818;void*unk820;void*unk828;void*unk830;void*unk838;void*unk840;void*unk848;void*unk850;void*unk858;void*unk860;void*unk868;void*unk870;void*unk878;void*unk880;void*unk888;void*unk890;void*unk898;void*unk8a0;void*unk8a8;void*unk8b0;void*unk8b8;void*unk8c0;void*unk8c8;void*unk8d0;void*unk8d8;void*unk8e0;void*unk8e8;void*unk8f0;void*unk8f8;void*unk900;void*unk908;void*unk910;void*unk918;void*unk920;void*unk928;void*unk930;void*unk938;void*unk940;void*unk948;void*unk950;void*unk958;void*unk960;void*unk968;void*unk970;void*unk978;void*unk980;void*unk988;void*unk990;void*unk998;void*unk9a0;void*unk9a8;void*unk9b0;void*unk9b8;void*unk9c0;void*unk9c8;void*unk9d0;void*unk9d8;void*unk9e0;void*unk9e8;void*unk9f0;void*unk9f8;void*unka00;void*unka08;void*unka10;void*unka18;void*unka20;void*unka28;void*unka30;void*unka38;void*unka40;void*unka48;void*unka50;void*unka58;void*unka60;void*unka68;void*unka70;void*unka78;void*unka80;void*unka88;void*unka90;void*unka98;void*unkaa0;void*unkaa8;void*unkab0;void*unkab8;void*unkac0;void*unkac8;void*unkad0;void*unkad8;void*unkae0;void*unkae8;void*unkaf0;void*unkaf8;void*unkb00;void*unkb08;void*unkb10;void*unkb18;void*unkb20;void*unkb28;void*unkb30;void*unkb38;void*unkb40;void*unkb48;void*unkb50;void*unkb58;void*unkb60;void*unkb68;void*unkb70;void*unkb78;void*unkb80;void*unkb88;void*unkb90;void*unkb98;void*unkba0;void*unkba8;void*unkbb0;void*unkbb8;void*unkbc0;void*unkbc8;void*unkbd0;void*unkbd8;void*unkbe0;void*unkbe8;void*unkbf0;void*unkbf8;void*unkc00;void*unkc08;void*unkc10;void*unkc18;void*unkc20;void*unkc28;void*unkc30;void*unkc38;void*unkc40;void*unkc48;void*unkc50;void*unkc58;void*unkc60;void*unkc68;void*unkc70;void*unkc78;void*unkc80;void*unkc88;void*unkc90;void*unkc98;void*unkca0;void*unkca8;void*unkcb0;void*unkcb8;void*unkcc0;void*unkcc8;void*unkcd0;void*unkcd8;void*unkce0;void*unkce8;void*unkcf0;void*unkcf8;void*unkd00;void*unkd08;void*unkd10;void*unkd18;void*unkd20;void*unkd28;void*unkd30;void*unkd38;void*unkd40;void*unkd48;void*unkd50;void*unkd58;void*unkd60;void*unkd68;void*unkd70;void*unkd78;void*unkd80;void*unkd88;void*unkd90;void*unkd98;void*unkda0;void*unkda8;void*unkdb0;void*unkdb8;void*unkdc0;void*unkdc8;void*unkdd0;void*unkdd8;void*unkde0;void*unkde8;void*unkdf0;void*unkdf8;void*unke00;void*unke08;void*unke10;void*unke18;void*unke20;void*unke28;void*unke30;void*unke38;void*unke40;void*unke48;void*unke50;void*unke58;void*unke60;void*unke68;void*unke70;void*unke78;void*unke80;void*unke88;void*unke90;void*unke98;void*unkea0;void*unkea8;void*unkeb0;void*unkeb8;void*unkec0;void*unkec8;void*unked0;void*unked8;void*unkee0;void*unkee8;void*unkef0;void*unkef8;void*unkf00;void*unkf08;void*unkf10;void*unkf18;void*unkf20;void*unkf28;void*unkf30;void*unkf38;void*unkf40;void*unkf48;void*unkf50;void*unkf58;void*unkf60;void*unkf68;void*unkf70;void*unkf78;void*unkf80;void*unkf88;void*unkf90;void*unkf98;void*unkfa0;void*unkfa8;
  FileList listFiles;
  TESFileCollection CompiledFileCollection;

public:
  bool RemoveListFile(TESFile *apFile);
};
struct FileContext {
  unsigned previous;
  FileContext() : previous(etMemContextS) { etMemContextS = 97; }
  ~FileContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x140115440
bool TESDataHandler::RemoveListFile(TESFile *apFile) {
  FileContext context;
  FileList *prev = 0;
  FileList *node = &listFiles;
  while (node ? node->m_item != 0 : false) {
    TESFile *item = node->m_item;
    if (apFile == item) {
      FileList *next = node->m_pkNext;
      if (!node->m_pkNext && prev) {
        if (apFile) {
          FileList *firstNext = prev->m_pkNext;
          if (firstNext || prev->m_item) {
            FileList *current = prev, *before = prev;
            for (; current; before = current, current = current->m_pkNext) {
              if (current->m_item != apFile)
                continue;
              if (current == prev) {
                if (firstNext) {
                  prev->m_pkNext = firstNext->m_pkNext;
                  prev->m_item = firstNext->m_item;
                  firstNext->m_pkNext = 0;
                  BSSimpleList_TESFile_RemoveAll(firstNext, 0, 0);
                  if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, firstNext, false);
                } else
                  prev->m_item = 0;
              } else {
                before->m_pkNext = current->m_pkNext;
                current->m_pkNext = 0;
                BSSimpleList_TESFile_RemoveAll(current, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                  MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, current, false);
              }
              break;
            }
          }
        }
      } else if (node->m_pkNext) {
        node->m_pkNext = next->m_pkNext;
        node->m_item = next->m_item;
        next->m_pkNext = 0;
        BSSimpleList_TESFile_RemoveAll(next, 0, 0);
        if (MemoryManager_Instance_uiinitFence != 2)
          MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, next, false);
      } else
        node->m_item = 0;

      CompiledFileCollection.Remove(apFile);
      delete (item ? apFile : apFile);

      return true;
    }
    prev = node;
    node = node->m_pkNext;
  }

  return false;
}
}   // namespace ns_TESDataHandler_RemoveListFile

// @f4 0x140115990  shared/fileio/TESDataHandler.cpp:3063
namespace ns_TESDataHandler_BuildFileList {
extern __declspec(thread) unsigned etMemContextS;
extern const char BSSystemDir_cSep;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

template <class T, int N, class Pol> class BSStringT {
public:
  T storage[N];
  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  int SPrintF(const char *, ...);
  const char *c_str() const { return pString ? pString : ""; }
};

struct FixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator {
    BSFixedString *current;
    iterator(BSFixedString *p) : current(p) {}
    BSFixedString *operator->() const { return current; }
    iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const iterator &other) const {
      return current != other.current;
    }
  };
  iterator begin() { return !size ? 0 : static_cast<BSFixedString *>(data); }
  iterator end() {
    return !size ? 0 : static_cast<BSFixedString *>(data) + size;
  }
};

class BSSystemUtility {
public:
  static BSSystemUtility &QInstance();
};

class BSGameDataSystemUtility {
public:
  virtual ~BSGameDataSystemUtility();
  static BSGameDataSystemUtility &QInstance();
  char platformState[0x444];
  char cRootPath[0x27c];
  FixedStringArray DLCPackages;
};

class NiFile {
public:
  enum OpenMode { READ_ONLY };
};

class BSSystemFile {
public:
  enum AccessMode { Read };
  enum OpenMode { OpenExisting };
  unsigned uiFlags;
  void *hFile;
  BSSystemFile(const char *, AccessMode, OpenMode, bool, unsigned __int64,
               bool);
  ~BSSystemFile();
};

enum TES_RETURN_CODE { TES_OK };

class TESFile {
public:
  char headerState[0x70];
  char m_Filename[260];
  char m_Path[260];
  char bufferAndFormState[0x3c0 - 0x278];
  TESFile(const char *, const char *, unsigned, NiFile::OpenMode, TESFile *);
  ~TESFile();
  TES_RETURN_CODE LoadTESInfo(TESFile *);
  bool CloseTES(bool);
  void SetChecked(bool);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};

typedef BSSimpleList<TESFile *> FileListNode;
extern void BSSimpleList_TESFile_RemoveAll(FileListNode *self,
                          void (*apDeallocateFn)(FileListNode *, void *),
                          void *apArg);

struct FileNode : FileListNode {
  FileNode(TESFile *file) {
    m_item = file;
    m_pkNext = 0;
  }
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};

__forceinline void DeleteNode(FileListNode *node) {
  BSSimpleList_TESFile_RemoveAll(node, 0, 0);
  MemoryManager::Instance().Deallocate(node, false);
}

__forceinline void RemoveHead(FileListNode *list) {
  FileListNode *next = list->m_pkNext;
  if (next) {
    list->m_pkNext = next->m_pkNext;
    list->m_item = next->m_item;
    next->m_pkNext = 0;
    DeleteNode(next);
  } else {
    list->m_item = 0;
  }
}

__forceinline void Remove(FileListNode *list, TESFile *file) {
  if (!file || (!list->m_pkNext && !list->m_item))
    return;
  FileListNode *node = list;
  FileListNode *prev = list;
  for (; node; prev = node, node = node->m_pkNext) {
    if (node->m_item == file) {
      if (node == list) {
        RemoveHead(list);
      } else {
        prev->m_pkNext = node->m_pkNext;
        node->m_pkNext = 0;
        DeleteNode(node);
      }
      return;
    }
  }
}

__forceinline void AddTail(FileListNode *node, TESFile *file) {
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item)
    node->m_pkNext = new FileNode(file);
  else
    node->m_item = file;
}

__forceinline TESFile *FindFile(FileListNode *list, const char *filename) {
  for (FileListNode *node = list; node && node->m_item; node = node->m_pkNext) {
    TESFile *pFile = node->m_item;
    if (!_stricmp(filename, pFile->m_Filename))
      return pFile;
  }
  return 0;
}

__forceinline void CopyPath(char *dest, const char *const &path) {
  const char *source = path;
  for (int ch = *source++; ch; ch = *source++) {
    if (ch == '\\' || ch == '/')
      ch = BSSystemDir_cSep;
    *dest++ = static_cast<char>(ch);
  }
  *dest = 0;
}

class TESDataHandler;
struct TESDataHandlerPostBuildFileListEvent {
  TESDataHandler *pDataHandler;
};
template <class Event> class BSTEventSource {
public:
  void Notify(const Event &);
};
extern BSTEventSource<TESDataHandlerPostBuildFileListEvent> *BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;

class TESDataHandler {
public:
  char formState[0xfb0];
  FileListNode listFiles;
  bool BuildFileList(const char *);
  void FindAndInsertFiles(const char *);
  bool SortAndLoadPluginsFromPluginsFile(bool);
};

// src: PC_PDB_2019 0x140115990
bool TESDataHandler::BuildFileList(const char *pdirectory) {
  MemoryContext context(0x61);
  char pPath[260];
  char szFileName[260];
  CopyPath(pPath, pdirectory);

  FileListNode *node = &listFiles;
  while (node) {
    TESFile *pFile = node->m_item;
    if (pFile) {
      if (pFile->LoadTESInfo(0) != TES_OK)
        RemoveHead(node);
      else
        node = node->m_pkNext;
      pFile->CloseTES(false);
    } else {
      node = node->m_pkNext;
    }
  }

  FindAndInsertFiles(pPath);

  BSSystemUtility::QInstance();
  FixedStringArray &packages = BSGameDataSystemUtility::QInstance().DLCPackages;
  FixedStringArray::iterator it = packages.begin();
  FixedStringArray::iterator itEnd = packages.end();
  for (; it != itEnd; ++it) {
    char pdlcFilename[260];
    char pdlcDirectory[260];
    char pextension[260];
    const char *pdlcPath = it->QString();
    _splitpath_s(pdlcPath, 0, 0, pdlcDirectory, 260, pdlcFilename, 260,
                 pextension, 260);
    strcat_s(pdlcFilename, 260, pextension);
    TESFile *pFile = FindFile(&listFiles, pdlcFilename);
    if (pFile) {
      pFile->CloseTES(false);
      pFile->SetChecked(true);
    } else {
      pFile = new TESFile(pdlcDirectory, pdlcFilename, 0x800,
                          NiFile::READ_ONLY, 0);
      if (pFile) {
        pFile->CloseTES(false);
        pFile->SetChecked(true);
        AddTail(&listFiles, pFile);
      }
    }
  }

  BSStringT<char, 260, FixedLengthMemoryManagementPol> strModsDataFilepath;
  strModsDataFilepath.SPrintF("%sdata/",
                              BSGameDataSystemUtility::QInstance().cRootPath);
  FindAndInsertFiles(strModsDataFilepath.c_str());

  node = &listFiles;
  FileListNode *prev = 0;
  while (node && node->m_item) {
    TESFile *pFile = node->m_item;
    CopyPath(szFileName, pFile->m_Path);
    strcat_s(szFileName, 260, pFile->m_Filename);
    BSSystemFile file(szFileName, BSSystemFile::Read,
                      BSSystemFile::OpenExisting, false, 0, false);
    if (file.uiFlags & 0x3fffffff) {
      if (node->m_pkNext || !prev) {
        RemoveHead(node);
      } else {
        Remove(prev, pFile);
        node = prev->m_pkNext;
      }
      delete pFile;
    } else {
      prev = node;
      node = node->m_pkNext;
    }
  }

  SortAndLoadPluginsFromPluginsFile(true);

  for (node = &listFiles; node && node->m_item; node = node->m_pkNext)
    node->m_item->CloseTES(false);

  {
    TESDataHandlerPostBuildFileListEvent event;
    event.pDataHandler = this;
    BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource->Notify(event);
  }
  return true;
}
}   // namespace ns_TESDataHandler_BuildFileList

// @f4 0x140116c20  shared/fileio/TESDataHandler.cpp:3841
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESDataHandler_CompileFiles {
#define BSTARRAY_SPECIAL_MEMBERS

enum TES_RETURN_CODE : int;
enum MEM_CONTEXT : int { MC_GAME_MASTERFILE = 0x61 };

class TESWorldSpace;
class TESFile;
class NiFile
{
public:
    enum OpenMode : int { OpenMode0 = 0 };
};

bool TESFile_GetActive(TESFile* file); // TESFile::GetActive


class TESFile
{
public:
    TES_RETURN_CODE LoadTESInfo(TESFile* pFile);
    bool GenIndexTable(BSSimpleList<TESFile*>* pList, bool bGen);
    bool GetChecked() const;
    bool SetDependenciesChecked();
    bool GetMaster() const;
    bool MastersChanged();
    bool GetSmallFile() const;
    void SetCompileIndex(unsigned char index);
    unsigned char GetCompileIndex();
    bool OpenTES(NiFile::OpenMode mode, bool bOpen);

    uint8_t unknown000[0x70];
    char m_Filename[260];
    uint8_t unknown174[0x328 - 0x174];
    FILE_HEADER fileHeaderInfo;
    uint8_t unknown334[0x370 - 0x334];
    unsigned char cCompileIndex;
    uint8_t unknown371[1];
    unsigned short sSmallFileCompileIndex;
};

class TESFileArray
{
public:
    ~TESFileArray();
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    uint32_t Add(TESFile* const& file)
    {
        const uint32_t capacity = allocator.capacity;
        const uint32_t index = elements.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), capacity, sizeof(TESFile*));
        if (index != UINT32_MAX) {
            TESFile** slot = static_cast<TESFile**>(allocator.data) + index;
            if (slot)
                *slot = file;
        }
        return index;
    }

    struct Iterator
    {
        TESFile** p;
        Iterator(TESFile** ap) : p(ap) {}
        TESFile* operator*() const { return *p; }
        Iterator& operator++() { ++p; return *this; }
        bool operator!=(const Iterator& other) const { return p != other.p; }
    };
    Iterator begin() const { return Iterator(elements.size == 0 ? (TESFile**)0 : (TESFile**)allocator.data); }
    Iterator end() const { return Iterator(elements.size == 0 ? (TESFile**)0 : (TESFile**)allocator.data + elements.size); }
};

class TESFileCollection
{
public:
    ~TESFileCollection();
    bool IsInCollection(TESFile* pFile) const;
    unsigned int AddNormalFile(TESFile* pFile);
    unsigned int AddSmallFile(TESFile* pFile);

    TESFileArray FileA;
    TESFileArray SmallFileA;
};

class TES
{
public:
    void ClearAllCells(bool bClearInterior, bool bClearExterior);
    void InitVars();

    uint8_t unknown000[0x58];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xD8 - 0x60];
    TESWorldSpace* pWorldSpace;
};

extern TES* tes;
extern __declspec(thread) bool TESDataHandler_bSaveLoad; // thread-local flag set at entry and cleared on both exits
extern bool TESForm_bFormIDsBashed;
static unsigned int iTotalForms; // iTotalForms: file-static of this unit in the PDB
extern unsigned int iFormsLoaded;

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }
    void Enter(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS;
        etMemContextS = memContext;
    }
    void Leave()
    {
        etMemContextS = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};

class TESDataHandler
{
public:
    bool CompileFiles(bool abDownloadedContentOnly);
    ~TESDataHandler();
    void GenerateDefaultObjects();
    void InitAllForms();
    void SetMasterFileLargeBuffer(int iSize);
    static void RegisterAdditionalArchivesForFile(const char* pFilename, unsigned int uiIndex);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;
    class TESObjectList* pObjectList;
    TESFileArray pFormArrayA[159];
    class TESRegionList* pRegionList;
    struct NiArrayStorage {
        void* vtable;
        void* data;
        uint16_t capacity, freeIndex, size, growBy;
    };
    NiArrayStorage arrayInteriorCells;
    NiArrayStorage arrayAddonNodes;
    struct FormList {
        void* head;
        void* tail;
        unsigned int count;
    } listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
    TESFileArray ReleasedFormIDArray;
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
    class TESRegionDataManager* pRegionDataManager;
};

struct LoadOrderCallback
{
    TESDataHandler* pDataHandler;
    bool* pInitialLoad;

    LoadOrderCallback(TESDataHandler* dataHandler, bool* initialLoad) : pDataHandler(dataHandler), pInitialLoad(initialLoad) {}
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
// PDB name: TESDataHandler::ForEachCompiledFileInLoadOrder<lambda> (param arFunc), a member template taking a
// lambda that captures this and initialload. The lambda's generated name cannot be reproduced, so the callee is
// declared by address and the closure is spelled as a struct with the same two captures.
void TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_e042c936(TESDataHandler* pDataHandler, const LoadOrderCallback& callback);

// src: PC_PDB_2019 0x140116c20
bool TESDataHandler::CompileFiles(bool abDownloadedContentOnly)
{
    AutoMemContext memContext(MC_GAME_MASTERFILE, true, __FILE__, __LINE__);
    TESDataHandler_bSaveLoad = true;

    tes->ClearAllCells(false, false);
    if (!abDownloadedContentOnly)
        tes->pWorldSpace = 0;
    tes->pInteriorCell = 0;
    tes->InitVars();

    TESForm_bFormIDsBashed = false;
    BSSimpleList<TESFile*>* node = &listFiles;

    TESFile* file = 0;
    if (bSaveLoadGame)
    {
        pActiveFile->LoadTESInfo(0);
        pActiveFile->GenIndexTable(&listFiles, true);
    }

    while (node && node->m_item)
    {
        file = node->m_item;
        if (file->GetChecked())
        {
            if (!file->SetDependenciesChecked())
            {
                GenerateDefaultObjects();
                TESDataHandler_bSaveLoad = false;
                return false;
            }
        }
        node = node->m_pkNext;
    }

    node = &listFiles;
    while (node && node->m_item)
    {
        file = node->m_item;
        if (file->GetChecked())
        {
            if (!file->GetMaster() && !bMasterSave)
                file->MastersChanged();
            if (TESFile_GetActive(file))
            {
                pActiveFile = file;
                node = node->m_pkNext;
                continue;
            }
            if (!CompiledFileCollection.IsInCollection(file))
            {
                if (file->GetSmallFile())
                {
                    uint32_t index = CompiledFileCollection.SmallFileA.Add(file);
                    file->SetCompileIndex(0xFE);
                    file->sSmallFileCompileIndex = (unsigned short)index;
                }
                else
                {
                    uint32_t index = CompiledFileCollection.FileA.Add(file);
                    file->SetCompileIndex((unsigned char)index);
                    file->sSmallFileCompileIndex = 0;
                }
            }
            RegisterAdditionalArchivesForFile(file->m_Filename, file->GetCompileIndex());
        }
        node = node->m_pkNext;
    }

    iNextID = 0xFF000800;
    TESFile* activeFile = pActiveFile;
    if (activeFile)
    {
        if (!CompiledFileCollection.IsInCollection(activeFile))
        {
            if (activeFile->GetSmallFile())
            {
                uint32_t index = CompiledFileCollection.AddSmallFile(activeFile);
                activeFile->SetCompileIndex(0xFE);
                activeFile->sSmallFileCompileIndex = (unsigned short)index;
            }
            else
            {
                uint32_t index = CompiledFileCollection.AddNormalFile(activeFile);
                activeFile->SetCompileIndex((unsigned char)index);
                activeFile->sSmallFileCompileIndex = 0;
            }
        }
        // The binary reads the last list entry here, not the active file.
        RegisterAdditionalArchivesForFile(file->m_Filename, file->GetCompileIndex());
    }
    iTotalForms = 0;
    for (TESFile* openFile : CompiledFileCollection.FileA)
    {
        if (openFile->OpenTES((NiFile::OpenMode)0, false))
            iTotalForms += openFile->fileHeaderInfo.iFormCount;
    }
    for (TESFile* openFile : CompiledFileCollection.SmallFileA)
    {
        if (openFile->OpenTES((NiFile::OpenMode)0, false))
            iTotalForms += openFile->fileHeaderInfo.iFormCount;
    }

    bLoadingFiles = true;
    if (!abDownloadedContentOnly)
        GenerateDefaultObjects();
    iFormsLoaded = 0;
    SetMasterFileLargeBuffer(-3);

    bool initialload = true;
    TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_e042c936(this, LoadOrderCallback(this, &initialload));

    BSTSingletonSDMBase_pinstanceS_TESDataHandler->SetMasterFileLargeBuffer(-1);
    bLoadingFiles = false;
    InitAllForms();
    TESDataHandler_bSaveLoad = false;
    return true;
}
}   // namespace ns_TESDataHandler_CompileFiles
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1401170b0  shared/fileio/TESDataHandler.cpp:793
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESDataHandler_ClearData {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSAddonNode;
class NavMeshInfoMap;
class TESFile;
class TESObjectList;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue);
}

// The thread's memory context tag.
extern __declspec(thread) unsigned int etMemContextS;

// Sets the memory context for a scope and puts the old one back after it.
struct MemoryContextScope {
  unsigned int uiPrevious;
  explicit MemoryContextScope(unsigned int auiContext)
      : uiPrevious(etMemContextS) {
    etMemContextS = auiContext;
  }
  ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

// The script machine is used through its table alone here: the release in
// the listing calls slot 0 with no null test, which a delete expression
// would add.
struct IVirtualMachine {
  struct VTable {
    void *(*Delete)(IVirtualMachine *, unsigned int);
    void *pad[52];
    void *(*GetObjectBindPolicy)(IVirtualMachine *);
  };
  VTable *pVTable;
  volatile long iRefCount;
};

struct VirtualMachinePointer {
  IVirtualMachine *pMachine;
  VirtualMachinePointer(const VirtualMachinePointer &arOther) : pMachine(0) {
    if (arOther.pMachine) {
      pMachine = arOther.pMachine;
      _InterlockedIncrement(&pMachine->iRefCount);
    }
  }
  ~VirtualMachinePointer() {
    if (_InterlockedDecrement(&pMachine->iRefCount) == 0)
      pMachine->pVTable->Delete(pMachine, 1);
  }
  IVirtualMachine *operator->() const { return pMachine; }
};

struct GameVM {
  char pad[0xb0];
  VirtualMachinePointer spVM;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Reset() {
    T *pold = m_pObject;
    if (pold) {
      m_pObject = 0;
      pold->DecRefCount();
    }
  }
};


class PlayerCharacter : public TESForm, public BSHandleRefObject {
public:
  void RemovePlayerMapMarker();
};

class TESWorldSpace;
class TES {
public:
  char pad0[0xa0];
  BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listModifiers;
  char pad1[0x28];
  TESWorldSpace* pPendingCell;
  void ClearAllCells(bool abBufferedonly, bool abDoNotSetInterior);
  void ClearTransitionCells();
  NavMeshInfoMap *GetNavMeshInfoMap();
  void SetNavMeshInfoMap(NavMeshInfoMap *apNavMeshInfoMap);
};

// The engine's primitive array (base pointer, capacity, used size, count of
// set entries, growth step).
template <class T> class NiTPrimitiveArray {
public:
  virtual ~NiTPrimitiveArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  void SetSize(unsigned short usMaxSize);
  void RemoveAll() {
    for (unsigned short i = 0; i < m_usSize; i++)
      m_pBase[i] = T(0);
    m_usSize = 0;
    m_usESize = 0;
  }
};

extern void NiFree_NiMemoryDefines(void *pvMem); // releases an array block

template <class T>
inline void NiTPrimitiveArray<T>::SetSize(unsigned short usMaxSize) {
  if (usMaxSize == m_usMaxSize)
    return;
  unsigned short i;
  if (usMaxSize < m_usSize) {
    for (i = usMaxSize; i < m_usSize; i++) {
      if (m_pBase[i] != T(0)) {
        m_pBase[i] = T(0);
        m_usESize--;
      }
    }
    m_usSize = usMaxSize;
  }
  T *pSaveBase = m_pBase;
  m_usMaxSize = usMaxSize;
  m_pBase = 0;
  NiFree_NiMemoryDefines(pSaveBase);
}

template <class T>
class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(data); }
  T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
  void Add(const T &arValue) {
    unsigned int i;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
      i = AddUninitialized(functor, capacity, sizeof(T));
    }
    if (i != ~0u)
      new (&(*this)[i]) T(arValue);
  }
};

// The scatter table that maps form IDs to forms.
class FormMap {
public:
  struct Entry {
    unsigned int key;
    TESForm *value;
    Entry *next;
  };
  struct iterator {
    Entry *pEntry;
    Entry *pEnd;
    iterator() : pEntry(0), pEnd(0) {}
    bool IsFree() const { return pEntry < pEnd && !pEntry->next; }
    void SkipFree() {
      while (IsFree())
        ++pEntry;
    }
    iterator &operator++() {
      do
        ++pEntry;
      while (IsFree());
      return *this;
    }
    bool operator!=(const iterator &arOther) const {
      return pEntry != arOther.pEntry;
    }
  };
  void *pPolicy;
  unsigned int uiTraits;
  unsigned int uiCapacity;
  unsigned int uiFreeCount;
  unsigned int uiLastFree;
  Entry *pSentinel;
  void *pAllocator;
  Entry *pEntries;

  iterator begin() {
    iterator it;
    if (pEntries) {
      it.pEntry = pEntries;
      it.pEnd = pEntries + uiCapacity;
      it.SkipFree();
    }
    return it;
  }
  iterator end() {
    iterator it;
    it.pEntry = pEntries ? pEntries + uiCapacity : 0;
    return it;
  }
  // Frees the entry under the iterator and leaves the iterator on the next
  // used one. An entry with a successor takes the successor's place.
  // __forceinline: the game expands the removal inside the loop; without it
  // the compiler keeps it as a call.
  __forceinline void erase(iterator &arIt) {
    Entry *pentry = arIt.pEntry;
    if (pentry) {
      Entry *pnext = pentry->next;
      if (pnext) {
        Entry *pfreed;
        if (pnext == pSentinel) {
          unsigned int hash;
          BSCRC32::GenerateCRC(hash, pentry->key, 0);
          Entry *pprev = &pEntries[hash & (uiCapacity - 1)];
          if (pprev != pentry) {
            while (pprev->next != pentry)
              pprev = pprev->next;
            pprev->next = pSentinel;
          }
          pfreed = pentry;
          ++arIt.pEntry;
        } else {
          pentry->key = pnext->key;
          pentry->value = pnext->value;
          pentry->next = pnext->next;
          pfreed = pnext;
          if (pnext < pentry)
            ++arIt.pEntry;
        }
        pfreed->next = 0;
        ++uiFreeCount;
      }
      arIt.SkipFree();
    }
  }
};

// Forms of type 98 keep a "created in game" bit at the top of this word.
class TemporaryFlagForm : public TESForm {
public:
  char pad[0x14c];
  unsigned int uiOtherFlags : 31;
  unsigned int bTemporary : 1;
};

class BGSDefaultObjectManager : public TESForm {
public:
  void ClearAllData();
};


class ProjectileManager;
class MultiCellVisibilityData;

struct MainState {
  char pad[0x26];
  bool bKeepCreatedObjects;
  char pad1[2];
  bool bKeepIdleForms;
};

struct PlayerRegionState {
  virtual ~PlayerRegionState();
};

struct NamedEntry {
  char pad[0x20];
  void *pCached;
};

struct TESFileCollection {
  FormArray<TESFile *> files;
  FormArray<TESFile *> smallFiles;
};

class TESDataHandler {
public:
  char eventSource[0x60];
  TESObjectList *pObjectList;
  FormArray<TESForm *> pFormArrayA[159];
  TESRegionList *pRegionList;
  NiTPrimitiveArray<TESForm *> arrayInteriorCells;
  NiTPrimitiveArray<BGSAddonNode *> arrayAddonNodes;
  char listBadForms[0x18];
  unsigned int iNextID;
  TESFile *pActiveFile;
  BSSimpleList<TESFile *> listFiles;
  TESFileCollection CompiledFileCollection;
  FormArray<unsigned int> ReleasedFormIDArray;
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
  TESRegionDataManager *pRegionDataManager;

  bool ClearData();
  void ClearBarterContainer();
  void CleanUpBadForms();
};

extern void BSScript_ObjectBindPolicy_ClearAllDiskLoadedBoundInfo(void *self); // clears the disk-loaded bound info
extern void TaskQueueInterface_ForceFlushQueues(TaskQueueInterface *self); // flushes the queues
extern void BSSimpleList_NiPointer_ImageSpaceModifierInstance_RemoveAll(void *self, void *apDeallocateFn, void *apArg);
extern void BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData(MultiCellVisibilityData *self);
extern void DeferredDeleter_DeleteAll(); // deferred deleter: delete all
extern void TESQuest_DestroyAliasTestCharacter(); // quest: destroy the alias test character
extern void TESQuest_ClearConditionalAliasStateData(); // quest: clear conditional alias state
extern void TESNPC_FreeDefaultNPC(); // actor base: free the default
extern void BGSTextureSet_ClearNullTextureSet(); // texture set: clear the null set
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern void Projectile_Manager_ForceCleanup(ProjectileManager *self);
extern void NiObjectGarbage_ClearAll(bool abTryLock); // object garbage: clear all
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(const ObjectRefHandle &aHandle); // destroys it
extern void BGSRelationship_ClearRelationshipMap(); // clears the relationship map
extern void BGSCreatedObjectManager_dtor(BGSCreatedObjectManager *self); // its destructor
extern void BGSCreatedObjectManager_ClearAllData(BGSCreatedObjectManager *self); // clears its data
extern void BGSLocation_KillSDM(); // location: release the static data
extern Sky *Sky_GetInstance();
extern void Sky_ResetWeather(Sky *self); // resets the weather
extern void TESRegionList_Clear(TESRegionList *self); // clears the list
extern void NavMeshObstacleManager_ClearAllObstacles(NavMeshObstacleManager *self); // clears obstacles
extern NavMeshObstacleCoverManager &BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance();
extern BGSObjectVisibilityManager &BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
extern void TESIdleManager_DestroyRootIdleArrayForms(TESIdleManager *self); // root idle arrays and forms
extern void TESIdleManager_DestroyRootIdleArrays(TESIdleManager *self); // root idle arrays
extern void BGSCameraPathManager_DestroyRootPathArrayForms(BGSCameraPathManager *self);
extern void EffectSettingCollection_Reset(); // effect settings: reset
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern void ActorValue_FreeActorValues(ActorValue *self); // frees the actor values
extern void BGSStoryManager_ClearData(BGSStoryManager *self); // clears its data
extern void BGSDestructibleObjectForm_KillSDM(); // destructible data: release the static data
extern void TESObjectACTI_ClearStaticData(); // activator: clear static data
extern void TESNPC_ClearStaticData(); // actor base: clear static data
extern void BGSKeyword_ClearTypedKeywordArrays(); // keyword: clear the typed arrays
extern void BSLensFlareRenderData_ClearTextures(BSLensFlareRenderData *self); // clears textures
extern void TESFile_RemoveFromOwnedIDMap(TESFile *self); // leaves the owned-ID map
extern void TESFile_ClearCompileIndex(TESFile *self); // clears the compile index
extern void BSMaterialDB_ClearCache(); // material cache: clear
extern void TESFullName_ClearSparseFullNames(); // full names: clear the sparse ones

extern GameVM *BSTSingletonSDMBase_pinstanceS_GameVM;
extern bool TaskQueueInterface_bActive;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern TES *tes_2;
extern MultiCellVisibilityData *BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern NiPointer<PlayerCharacter> pPlayer_2;
extern ObjectRefHandle hPlayer_2; // the player's handle
extern void *BGSEncounterZone_pNoZone;
extern void *pDefaultWater;
extern FormArray<NamedEntry *> *BGSDefaultObject_pAllObjectsA;
extern ProjectileManager *BSTSingletonSDMBase_pinstanceS_Projectile;
extern PlayerRegionState *BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern MainState *appMain;
extern BGSCreatedObjectManager *BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern NavMeshObstacleManager *BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern TESIdleManager *BSTSingletonSDMBase_pinstanceS_TESIdleManager;
extern BGSCameraPathManager *pCameraPathManager;
extern BGSStoryManager *BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern BSLensFlareRenderData *BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
extern FormMap *TESForm_pAllForms;
extern void *BGSImpactDataSet_pDefaultImpactDataSet;
// Cached default forms, cleared one by one in the listing's order.
extern void *pDoorMarker;
extern void *pBoundMarker;
extern void *pPlaneMarker;
extern void *pRoomMarker;
extern void *pPortalMarker;
extern void *pCollisionMarker;
extern void *pXMarker;
extern void *pXMarkerHeading;
extern void *pMapMarker;
extern void *pTravelMarker;
extern void *pNorthMarker;
extern void *pJailMarker;
extern void *pTempleMarker;
extern void *pHolyMarker;
extern void *pLockpick;
extern void *pHorseMarker;
extern void *pWaterCurrentMarker;
extern void *pCellWaterCurrentMarker;
extern void *pSplineEndpointMarker;
extern void *pLODClipVolume;

bool TESDataHandler::ClearData() {
  MemoryContextScope scope(0x62);
  bClearingData = true;
  {
    MemoryContextScope vmScope(0x12);
    VirtualMachinePointer spVM(BSTSingletonSDMBase_pinstanceS_GameVM->spVM);
    BSScript_ObjectBindPolicy_ClearAllDiskLoadedBoundInfo(spVM->pVTable->GetObjectBindPolicy(spVM.pMachine));
  }
  bool bsaved = TaskQueueInterface_bActive;
  TaskQueueInterface_ForceFlushQueues(TaskQueueInterface_pInstance);
  TaskQueueInterface_bActive = false;
  ClearBarterContainer();
  CleanUpBadForms();
  {
    MemoryContextScope tesScope(0x56);
    tes_2->ClearAllCells(false, false);
    tes_2->pPendingCell = 0;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > &list =
        tes_2->listModifiers;
    while (list.m_pkNext) {
      BSSimpleList<NiPointer<ImageSpaceModifierInstance> > *pnext =
          list.m_pkNext->m_pkNext;
      list.m_pkNext->m_pkNext = 0;
      BSSimpleList<NiPointer<ImageSpaceModifierInstance> > *pnode =
          list.m_pkNext;
      if (pnode) {
        BSSimpleList_NiPointer_ImageSpaceModifierInstance_RemoveAll(pnode, 0, 0);
        pnode->m_item.~NiPointer<ImageSpaceModifierInstance>();
        MemoryManager::Instance().Deallocate(pnode, false);
      }
      list.m_pkNext = pnext;
    }
    list.m_item.Reset();
    tes_2->ClearTransitionCells();
    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData)
      BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData);
  }
  DeferredDeleter_DeleteAll();
  pPlayer_2.m_pObject->RemovePlayerMapMarker();
  TESQuest_DestroyAliasTestCharacter();
  TESQuest_ClearConditionalAliasStateData();
  TESNPC_FreeDefaultNPC();
  BGSTextureSet_ClearNullTextureSet();
  BGSEncounterZone_pNoZone = 0;
  pDefaultWater = 0;

  int icellCount = arrayInteriorCells.GetSize();
  for (int i = 0; i < icellCount; i++)
    delete arrayInteriorCells.m_pBase[i];
  arrayInteriorCells.SetSize(0);

  FormArray<TESForm *> &cells = pFormArrayA[74];
  {
    // The listing keeps a copy of this iterator in memory, written once
    // before the loop and once after it. A reference to the iterator gives
    // that copy, and starting it from a plain pointer keeps it to those two
    // writes, which is what puts its slot above the saved context pointer.
    TESForm **pfirst = cells.begin();
    TESForm **it = pfirst;
    TESForm **const &rit = it;
    for (TESForm **pend = cells.end(); rit != pend; ++it)
      delete *it;
  }
  cells.clear();

  BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().InitializeData();
  if (BGSDefaultObject_pAllObjectsA) {
    for (unsigned int i = 0; i < BGSDefaultObject_pAllObjectsA->size; i++)
      (*BGSDefaultObject_pAllObjectsA)[i]->pCached = 0;
  }
  if (BSTSingletonSDMBase_pinstanceS_Projectile)
    Projectile_Manager_ForceCleanup(BSTSingletonSDMBase_pinstanceS_Projectile);
  DeferredDeleter_DeleteAll();
  NiObjectGarbage_ClearAll(false);
  if (BSTSingletonSDMBase_pinstanceS_PlayerRegionState) {
    BSTSingletonSDMBase_pinstanceS_PlayerRegionState->~PlayerRegionState();
    BSTSingletonSDMBase_pinstanceS_PlayerRegionState = 0;
  }
  BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(ObjectRefHandle(hPlayer_2));
  pPlayer_2.Reset();
  if (!appMain->bKeepCreatedObjects) {
    if (BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager) {
      BGSCreatedObjectManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager);
      BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager = 0;
    }
  } else {
    BGSRelationship_ClearRelationshipMap();
    BGSCreatedObjectManager_ClearAllData(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager);
  }
  BGSLocation_KillSDM();
  arrayAddonNodes.RemoveAll();
  Sky_ResetWeather(Sky_GetInstance());
  TESRegionList_Clear(pRegionList);
  if (BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager)
    NavMeshObstacleManager_ClearAllObstacles(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager);
  BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance().ClearData();
  BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance().ClearData();
  if (tes_2->GetNavMeshInfoMap())
    tes_2->SetNavMeshInfoMap(0);
  if (appMain && appMain->bKeepIdleForms)
    TESIdleManager_DestroyRootIdleArrayForms(BSTSingletonSDMBase_pinstanceS_TESIdleManager);
  else
    TESIdleManager_DestroyRootIdleArrays(BSTSingletonSDMBase_pinstanceS_TESIdleManager);
  BGSCameraPathManager_DestroyRootPathArrayForms(pCameraPathManager);
  EffectSettingCollection_Reset();
  ActorValue_FreeActorValues(&BSTSingletonImplicit_ActorValue_QInstance());
  BGSStoryManager_ClearData(BSTSingletonSDMBase_pinstanceS_BGSStoryManager);
  BGSDestructibleObjectForm_KillSDM();
  BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().ClearAllData();
  TESObjectACTI_ClearStaticData();
  TESNPC_ClearStaticData();
  BGSKeyword_ClearTypedKeywordArrays();
  if (BSImagespaceShaderLensFlare_pSolarLensFlare_DO) {
    BSLensFlareRenderData_ClearTextures(BSImagespaceShaderLensFlare_pSolarLensFlare_DO);
    BSImagespaceShaderLensFlare_pSolarLensFlare_DO = 0;
  }

  for (int itype = 0; itype < 159; itype++) {
    FormArray<TESForm *> &forms = pFormArrayA[itype];
    switch (itype) {
    case 3:
    case 21:
    case 61:
    case 78:
    case 111:
    case 119:
    case 126:
      if (forms.size)
        forms.clear();
      break;
    case 98:
      if (pFormArrayA[98].size) {
        for (unsigned int i = 0; i < pFormArrayA[98].size; i++) {
          TESForm *&rpform = pFormArrayA[98][i];
          if (rpform &&
              static_cast<bool>(
                  static_cast<TemporaryFlagForm *>(rpform)->bTemporary))
            rpform = 0;
        }
        FormArray<TESForm *> &temporary = pFormArrayA[98];
        for (TESForm **it = temporary.begin(), **pend = temporary.end();
             it != pend; ++it)
          delete *it;
        temporary.clear();
      }
    default:
      if (forms.size) {
        TESForm **it = forms.begin();
        for (TESForm **pend = it + forms.size; it != pend; ++it)
          delete *it;
        forms.clear();
      }
      break;
    }
  }

  if (TESForm_pAllForms) {
    BSScrapArray<TESForm *> clearformsA;
    TESForm *pform = 0;
    FormMap::iterator it = TESForm_pAllForms->begin();
    for (;;) {
      // The map pointer is read once per pass, as the listing does.
      FormMap *pmap = TESForm_pAllForms;
      if (!(it != pmap->end()))
        break;
      if (it.pEntry)
        pform = it.pEntry->value;
      if (pform) {
        pmap->erase(it);
        switch (pform->cFormType) {
        case 3:
        case 110:
        case 111:
        case 154:
        case 158:
          clearformsA.Add(pform);
          break;
        case 98:
          if (static_cast<bool>(
                  static_cast<TemporaryFlagForm *>(pform)->bTemporary)) {
            pform->SetFormEditorID(0);
            clearformsA.Add(pform);
          }
          break;
        }
      } else
        ++it;
    }
    for (unsigned int i = 0; i < clearformsA.size; i++) {
      TESForm *pclear = clearformsA[i];
      pclear->SourceFiles.pArray = 0;
      pclear->SetFormID(0, true);
    }
  }

  TESFileCollection &collection = CompiledFileCollection;
  for (TESFile **it = collection.files.begin(),
               **pend = collection.files.end();
       it != pend; ++it) {
    TESFile *pfile = *it;
    if (pfile) {
      TESFile_RemoveFromOwnedIDMap(pfile);
      TESFile_ClearCompileIndex(pfile);
    }
  }
  for (TESFile **it = collection.smallFiles.begin(),
               **pend = collection.smallFiles.end();
       it != pend; ++it) {
    TESFile *pfile = *it;
    if (pfile) {
      TESFile_RemoveFromOwnedIDMap(pfile);
      TESFile_ClearCompileIndex(pfile);
    }
  }
  collection.files.clear();
  collection.smallFiles.clear();
  if (!bSaveLoadGame && pActiveFile)
    iNextID = 0x800;
  BSMaterialDB_ClearCache();
  TESFullName_ClearSparseFullNames();
  etMemContextS = 0x4b;
  BGSImpactDataSet_pDefaultImpactDataSet = 0;
  NavMeshObstacleManager_ClearAllObstacles(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager);
  pDoorMarker = 0;
  TaskQueueInterface_bActive = bsaved;
  pMapMarker = 0;
  pBoundMarker = 0;
  pPlaneMarker = 0;
  pRoomMarker = 0;
  pPortalMarker = 0;
  pCollisionMarker = 0;
  pXMarker = 0;
  pXMarkerHeading = 0;
  pTravelMarker = 0;
  pNorthMarker = 0;
  pJailMarker = 0;
  pTempleMarker = 0;
  pHolyMarker = 0;
  pLockpick = 0;
  pHorseMarker = 0;
  pWaterCurrentMarker = 0;
  pCellWaterCurrentMarker = 0;
  pSplineEndpointMarker = 0;
  pLODClipVolume = 0;
  bClearingData = false;
  return true;
}
}   // namespace ns_TESDataHandler_ClearData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1401189d0  shared/fileio/TESDataHandler.cpp:11382
namespace ns_TESDataHandler_AddDownloadedContentToFileList {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// BSFixedString::QString (pdb name; the shared header does not declare it yet).
const char* BSFixedString_QString(const BSFixedString* apString);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* p) { pItem = p; }
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& r) const { return pItem != r.pItem; }
        const T* pItem;
    };
    const_iterator begin() const { return !size ? 0 : (const T*)data; }
    const_iterator end() const { return !size ? 0 : (const T*)data + size; }
};

namespace NiFile
{
    enum OpenMode
    {
        READ_ONLY = 0
    };
}

class TESFile
{
public:
    TESFile(const char* apPath, const char* apFilename, unsigned int auiBufferSize, NiFile::OpenMode aeMode,
            TESFile* apParent);

    bool CloseTES(bool abForce);
    void SetChecked(bool abChecked);

    char cUnknown00[0x70];  // not used here
    char m_Filename[260];
    char cUnknown174[0x24c];  // not used here
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
};

class BSGameDataSystemUtility
{
public:
    static BSGameDataSystemUtility& QInstance();

    char cUnknown00[0x6c8];  // not used here
    BSTArray<BSFixedString, BSTArrayHeapAllocator> DLCMasterFiles;
};

class TESDataHandler
{
public:
    void AddDownloadedContentToFileList();

    char cUnknown00[0xfb0];  // not used here
    BSSimpleList<TESFile*> listFiles;
};

// src: PC_PDB_2019 0x1401189d0
void TESDataHandler::AddDownloadedContentToFileList()
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(0x61), false, 0, 0);
    BSSystemUtility::QInstance();
    const BSTArray<BSFixedString, BSTArrayHeapAllocator>& rDLCFiles = BSGameDataSystemUtility::QInstance().DLCMasterFiles;
    for (BSTArray<BSFixedString, BSTArrayHeapAllocator>::const_iterator it = rDLCFiles.begin(), e = rDLCFiles.end(); it != e; ++it)
    {
        char pdlcFilename[260];
        char pdlcDirectory[260];
        char pextension[260];
        const char* pPath = BSFixedString_QString(&*it);
        _splitpath_s(pPath, 0, 0, pdlcDirectory, 260, pdlcFilename, 260, pextension, 260);
        strcat_s(pdlcFilename, 260, pextension);

        TESFile* pfile = 0;
        for (BSSimpleList<TESFile*>* pNode = &listFiles; pNode && pNode->m_item; pNode = pNode->m_pkNext)
        {
            TESFile* pitem = pNode->m_item;
            if (!_stricmp(pdlcFilename, pitem->m_Filename))
            {
                pfile = pitem;
                break;
            }
        }

        if (!pfile)
        {
            pfile = new (MemoryManager::Instance().Allocate(sizeof(TESFile), 0, false)) TESFile(pdlcDirectory, pdlcFilename, 0x800, NiFile::READ_ONLY, 0);
            if (pfile)
            {
                pfile->CloseTES(false);
                pfile->SetChecked(true);
                BSSimpleList<TESFile*>* pLast = &listFiles;
                while (pLast->m_pkNext)
                    pLast = pLast->m_pkNext;
                if (pLast->m_item)
                {
                    BSSimpleList<TESFile*>* pNode = (BSSimpleList<TESFile*>*)MemoryManager::Instance().Allocate(sizeof(BSSimpleList<TESFile*>), 0, false);
                    // BSSimpleList::AddTail: the new node holds the file and ends the list.
                    pLast->m_pkNext = pNode ? (pNode->m_item = pfile, pNode->m_pkNext = 0, pNode) : 0;
                }
                else
                {
                    pLast->m_item = pfile;
                }
            }
        }
        else
        {
            pfile->CloseTES(false);
            pfile->SetChecked(true);
        }
    }
}
}   // namespace ns_TESDataHandler_AddDownloadedContentToFileList

// @f4 0x140119e10  shared/fileio/TESDataHandler.cpp:6884
namespace ns_TESDataHandler_CreateFormOfType {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
};


class IFormFactory
{
public:
    virtual void Slot0();
    virtual TESForm* CreateForm();
    static IFormFactory* GetFormFactory(unsigned char aType) throw();
};


class TESDataHandler
{
public:
    static TESForm* CreateFormOfType(ENUM_FORM_ID aType);
};

// src: PC_PDB_2019 0x140119e10
TESForm* TESDataHandler::CreateFormOfType(ENUM_FORM_ID aType)
{
    ScopedMemoryContext scope(0x62);
    TESForm* result = 0;
    IFormFactory* factory = IFormFactory::GetFormFactory((unsigned char)aType);
    if (factory)
        result = factory->CreateForm();
    return result;
}
}   // namespace ns_TESDataHandler_CreateFormOfType

// @f4 0x140119fe0  shared/fileio/TESDataHandler.cpp:11170
namespace ns_TESDataHandler_CreateBarterContainer {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};


template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class TESForm;
class TESBoundObject;

class TESForm
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk458();
    virtual void Unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk508();
    virtual void Unk510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void SetNoRespawn(bool abNoRespawn);
    void SetTemporary();
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
    TESObjectREFR();
    void CopyInventoryList(TESObjectREFR* apTarget, bool abA, bool abB) const;
    BSPointerHandle<TESObjectREFR> GetHandle();
    void SetItemOriginalReference(BSPointerHandle<TESObjectREFR> ahRef, bool abFlag, TESForm* apForm);
    bool GetRefRespawns() const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
    void IncRefCount() { BSHandleRefObject::IncRefCount(); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }
    uint8_t unk30[0x88];
    TESObjectCELL* pParentCell;
    uint8_t unkc0[0x10];
    NiPoint3 kLocation;
    uint8_t unkdc[0x34];
};

class BGSListForm
{
public:
    uint32_t QSizeOfArray() const;
    TESForm* GetItemAtFormListIndex(uint32_t auiIndex);
};

class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;
    TESForm* GetLocCell() const;
};

class TESFaction
{
public:
    bool TryResetVendorContainer();
    uint8_t unk00[0xac];
    uint32_t uiVendorRadius;
    uint8_t unkb0[8];
    PackageLocation* pVendorLocation;
    uint8_t unkc0[0x10];
    TESObjectREFR* pVendorContainer;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unk110[0x220];
    TESFaction* pVendorFaction;
};


extern NiPointer<TESObjectREFR> TESDataHandler_spBarterContainer;
extern TESBoundObject* pDefLootBag;
extern BGSListForm* VendorKeywordLinkedRefFormList_pForm;
extern float real_461c4000;

class TESDataHandler
{
public:
    void ClearBarterContainer();
    void EnumReferencesCloseToPoint(TESObjectCELL* apCell, const NiPoint3& arPos, float afRadius, const NiPoint3& arPos2, float afRadius2, bool (*apFunc)(TESObjectREFR*, __int64), __int64 aiData);
    void EnumReferencesCloseToRef(TESObjectREFR* apRef, float afRadius, const NiPoint3& arPos, float afRadius2, bool (*apFunc)(TESObjectREFR*, __int64), __int64 aiData);
    static bool FillBarterContainer(TESObjectREFR* apRef, __int64 aiData);
    BSPointerHandle<TESObjectREFR> CreateBarterContainer(TESObjectREFR* apVendor);
};

// src: PC_PDB_2019 0x140119fe0 (Shared/FileIO/TESDataHandler.cpp)
BSPointerHandle<TESObjectREFR> TESDataHandler::CreateBarterContainer(TESObjectREFR* apVendor)
{
    MemoryContextScope scope(0x5f);
    ClearBarterContainer();
    TESDataHandler_spBarterContainer = new TESObjectREFR;
    TESDataHandler_spBarterContainer->SetTemporary();
    TESDataHandler_spBarterContainer->SetObjectReference(pDefLootBag);
    apVendor->CopyInventoryList(TESDataHandler_spBarterContainer, true, false);
    TESDataHandler_spBarterContainer->SetItemOriginalReference(apVendor->GetHandle(), false, 0);
    Actor* pActor = apVendor->cFormType == 0x41 ? static_cast<Actor*>(apVendor) : 0;
    if (pActor)
    {
        TESFaction* pFaction = pActor->pVendorFaction;
        if (pFaction)
        {
            TESObjectREFR* pContainer = pFaction->pVendorContainer;
            BGSListForm* pList = VendorKeywordLinkedRefFormList_pForm;
            uint32_t uiCount = 0;
            uint32_t uiIndex = 0;
            if (pList)
            {
                uiCount = pList->QSizeOfArray();
                if (!pContainer && uiCount)
                {
                    BGSKeyword* pKeyword = (BGSKeyword*)pList->GetItemAtFormListIndex(0);
                    if (pKeyword)
                        pContainer = pActor->GetLinkedRef(pKeyword);
                    uiIndex = 1;
                }
            }
            bool bReset = pFaction->TryResetVendorContainer();
            for (;;)
            {
                if (pContainer)
                {
                    if (bReset && pContainer != pFaction->pVendorContainer)
                        pContainer->SetNoRespawn(!pContainer->GetRefRespawns());
                    pContainer->CopyInventoryList(TESDataHandler_spBarterContainer, false, true);
                    TESDataHandler_spBarterContainer->SetItemOriginalReference(pContainer->GetHandle(), false, 0);
                }
                if (!pList || uiIndex >= uiCount)
                    break;
                BGSKeyword* pKeyword = (BGSKeyword*)pList->GetItemAtFormListIndex(uiIndex);
                pContainer = pKeyword ? pActor->GetLinkedRef(pKeyword) : 0;
                ++uiIndex;
            }
            if (pFaction->pVendorLocation)
            {
                TESObjectREFR* pRef = pFaction->pVendorLocation->GetLocReference();
                if (pFaction->pVendorLocation->GetLocCell())
                    EnumReferencesCloseToRef(apVendor, real_461c4000, apVendor->kLocation, real_461c4000, FillBarterContainer, (__int64)apVendor);
                else if (pRef)
                {
                    float fRadius = (float)pFaction->uiVendorRadius;
                    EnumReferencesCloseToPoint(pRef->pParentCell, pRef->kLocation, fRadius, pRef->kLocation, fRadius, FillBarterContainer, (__int64)apVendor);
                }
            }
        }
    }
    return TESDataHandler_spBarterContainer->GetHandle();
}
}   // namespace ns_TESDataHandler_CreateBarterContainer

// @f4 0x14011a350  shared/fileio/TESDataHandler.cpp:11342
namespace ns_TESDataHandler_ClearBarterContainer {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H handle;
};


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(const BSPointerHandle<T>& h);
};


class TESObjectREFR
{
public:
    char pad[0x20];
    BSHandleRefObject handleRef;
    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern TESObjectREFR* TESDataHandler_spBarterContainer;

struct ContextGuard
{
    uint32_t prev;
    ContextGuard(uint32_t c) : prev(etMemContextS) { etMemContextS = c; }
    ~ContextGuard() { etMemContextS = prev; }
};

class TESDataHandler
{
public:
    void ClearBarterContainer();
};

// src: PC_PDB_2019 0x14011a350
void TESDataHandler::ClearBarterContainer()
{
    ContextGuard g(0x5f);
    if (TESDataHandler_spBarterContainer)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(TESDataHandler_spBarterContainer->GetHandle());
        TESObjectREFR* r = TESDataHandler_spBarterContainer;
        if (r)
        {
            TESDataHandler_spBarterContainer = 0;
            r->handleRef.DecRefCount();
        }
    }
}
}   // namespace ns_TESDataHandler_ClearBarterContainer

// @f4 0x14011a3e0  shared/fileio/TESDataHandler.cpp:11293
namespace ns_TESDataHandler_FillBarterContainer {
class TESContainer;
class TESFaction;
class TESObjectREFR;
struct INSTANCE_FILTER;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;         // the null handle value
extern TESObjectREFR* TESDataHandler_spBarterContainer;   // the reference whose container the barter items are gathered into

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult {
    STOP = 0,
    CONTINUE = 1
};
}

// src: reasoned names (form types)
enum {
    ARMO_ID = 29,
    BOOK_ID = 30,
    CONT_ID = 31,
    INGR_ID = 33,
    LIGH_ID = 34,
    MISC_ID = 35,
    WEAP_ID = 43,
    AMMO_ID = 44,
    KEYM_ID = 47,
    ALCH_ID = 48
};

template <uint32_t BITS, uint32_t SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};


class BSIntrusiveRefCounted {
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(NULL) {}

    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (pPtr != NULL) {
            pPtr->IncRefCount();
        }
    }

    ~BSTSmartPointer() {
        T* pObject = pPtr;
        if (pObject && pObject->DecRefCount() == 0)
            delete pObject;
    }

    const BSTSmartPointer& operator=(T* apObject);

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T, class RefCountPolicy>
const BSTSmartPointer<T, RefCountPolicy>& BSTSmartPointer<T, RefCountPolicy>::operator=(T* apObject) {
    if (pPtr != apObject) {
        T* pOld = pPtr;
        if (pOld && pOld->DecRefCount() == 0)
            delete pOld;
        pPtr = apObject;
        if (pPtr != NULL) {
            pPtr->IncRefCount();
        }
    }
    return *this;
}

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    ExtraDataList();
    ~ExtraDataList();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void DuplicateExtraListForContainer(ExtraDataList* apSource);
    void SetOriginalReferenceExtra(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    short GetCount() const;
    void RemoveOwnership();

    unsigned char unk004[0x24];
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();
};

// src: PC_PDB_2019 (class name: BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BarterFindFunctor>)
class BarterFindFunctor {
public:
    explicit BarterFindFunctor(TESObjectREFR* apRef)
        : pRef(apRef)
        , bFound(false)
        , hRef() {}

    TESObjectREFR* pRef;
    bool bFound;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
};

// The captures of the lambda TESObjectREFR::ForEachInventoryItem hands to TESContainer::ForEachContainerObject
// (the scratch item, then the caller's functor).
struct lambda_b1ab4beb7a5f150caef5d692df6a2650 {
    lambda_b1ab4beb7a5f150caef5d692df6a2650(BGSInventoryItem& aScratch, BarterFindFunctor& aFunctor)
        : rScratch(aScratch)
        , rFunctor(aFunctor) {}

    BGSInventoryItem& rScratch;
    BarterFindFunctor& rFunctor;
};

class TESContainer {
public:
    // TESContainer::ForEachContainerObject<lambda_b1ab4beb7a5f150caef5d692df6a2650> (named in the map; called by its
    // address name)
    BSContainer::ForEachResult ForEachContainerObject(const lambda_b1ab4beb7a5f150caef5d692df6a2650& arFunctor);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor) const;
};


// Holds a lock for reading for its scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { arLock.LockForRead(); }

    ~BSAutoReadLock() {
        if (pLock != NULL) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

class BGSInventoryList {
public:
    unsigned char unk00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;   // 0x58
    float fCachedWeight;                                       // 0x70
    unsigned int hOwner;                                       // 0x74
    BSReadWriteLock rwLock;                                    // 0x78
};

// Only the member this function reads is placed.
class TESFaction : public TESForm {
public:
    unsigned char unk020[0xb0];
    TESObjectREFR* pMerchantContainer;   // 0xd0
};

class TESBoundObject : public TESForm {};

class TESObjectREFR : public TESForm {
public:
    void AddInventoryItem(
        TESBoundObject* apObject,
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra,
        unsigned int auiCount,
        TESObjectREFR* apOldOwner,
        const INSTANCE_FILTER* apFilter,
        const TESObjectREFR* apTransferTarget);
    void CopyInventoryList(TESObjectREFR* apDest, bool abCopyFlags, bool abUnknown) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    TESFaction* GetOwnerAsFaction();     // TESObjectREFR::GetOwnerAsFaction
    TESContainer* HasContainer();   // TESObjectREFR::HasContainer

    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    unsigned char unk020[0xc0];
    TESBoundObject* pObjectReference;   // 0xe0 (data.objectReference)
    unsigned char unk0e8[0x10];
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned char unk108[0x8];
};

// Only the member this function reads is placed.
class Actor : public TESObjectREFR {
public:
    unsigned char unk110[0x220];
    TESFaction* pVendorFaction;   // 0x330
};

class TESDataHandler {
public:
    // src: reasoned name (the reference the barter items are gathered into)
    static TESObjectREFR* GetBarterContainer() { return TESDataHandler_spBarterContainer; }

    static bool FillBarterContainer(TESObjectREFR* apRef, __int64 aiFilterData);
};

// src: PC_PDB_2019 0x14011a3e0
bool TESDataHandler::FillBarterContainer(TESObjectREFR* apRef, __int64 aiFilterData) {
    if (aiFilterData != 0 && apRef != NULL) {
        if (!static_cast<bool>((apRef->iFormFlags >> 5) & 1u) &&
            !static_cast<bool>((apRef->iFormFlags >> 14) & 1u) &&
            !static_cast<bool>((apRef->iFormFlags >> 11) & 1u)) {
            TESFaction* pVendorFaction = reinterpret_cast<Actor*>(aiFilterData)->pVendorFaction;
            if (pVendorFaction != NULL &&
                apRef->GetOwnerAsFaction() == pVendorFaction &&
                apRef != pVendorFaction->pMerchantContainer) {
                BarterFindFunctor findRef(apRef);
                TESObjectREFR* pBarterCont = GetBarterContainer();
                BGSInventoryList* pInv = pBarterCont->pInventoryList;
                if (pInv != NULL) {
                    BSAutoReadLock lock(pInv->rwLock);
                    pInv->data.ForEach(findRef);
                } else {
                    TESContainer* pCont = pBarterCont->HasContainer();
                    if (pCont != NULL) {
                        pCont->ForEachContainerObject(lambda_b1ab4beb7a5f150caef5d692df6a2650(BGSInventoryItem::GetScratchItem(), findRef));
                    }
                }

                if (!findRef.bFound) {
                    switch (apRef->pObjectReference->cFormType) {
                    case ARMO_ID:
                    case BOOK_ID:
                    case INGR_ID:
                    case LIGH_ID:
                    case MISC_ID:
                    case WEAP_ID:
                    case AMMO_ID:
                    case KEYM_ID:
                    case ALCH_ID:
                    case 143: {
                        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spnewExtra;
                        spnewExtra = new ExtraDataList();
                        spnewExtra->DuplicateExtraListForContainer(apRef->spExtraList);
                        spnewExtra->SetOriginalReferenceExtra(apRef->GetHandle());
                        spnewExtra->RemoveOwnership();
                        // Q14: the base object and the barter container are read through the
                        // inline accessors (the game reads all three after the smart-pointer argument's copy has begun).
                        GetBarterContainer()->AddInventoryItem(apRef->GetObjectReference(), spnewExtra,
                                                               apRef->spExtraList->GetCount(), NULL, NULL, NULL);
                        break;
                    }
                    case CONT_ID:
                        apRef->CopyInventoryList(GetBarterContainer(), true, true);
                        break;
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace ns_TESDataHandler_FillBarterContainer

// @f4 0x14011a6f0  shared/fileio/TESDataHandler.cpp:11435
namespace ns_TESDataHandler_CloseRegisteredArchive {
// The spin-then-sleep wait of the engine's spin locks (as in the verified 0x1427af460).
struct SpinWait
{
    unsigned int uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes; Lock/Unlock as in the verified 0x1427af460)
struct BSNonReentrantSpinLock
{
    void Lock()
    {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    long uiLock;   // 0x00
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual void DoOpen();
    virtual void DoClose();

    long QFlags() const { return lFlags; }

    void Close()
    {
        long current;
        do
        {
            current = lFlags;
        } while (_InterlockedCompareExchange(&lFlags, current & ~0xE, current) != current);
        DoClose();
    }

    void IncRef()
    {
        long current = lFlags;
        long previous;
        do
        {
            previous = current;
            current = _InterlockedCompareExchange(&lFlags, previous + RefCountStep, previous);
        } while (current != previous);
    }

    void DecRef()
    {
        long current = lFlags;
        long previous;
        long updated;
        do
        {
            previous = current;
            updated = previous - RefCountStep;
            current = _InterlockedCompareExchange(&lFlags, updated, previous);
        } while (current != previous);
        if (!(updated & RefCountMask))
            delete this;
    }

private:
    static const unsigned long RefCountStep = 0x1000;
    static const unsigned long RefCountMask = 0xfffff000;
    unsigned int uiTotalSize;
    long lFlags;
};
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPointer(0) {}
    ~BSTSmartPointer()
    {
        if (pPointer)
            pPointer->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPointer;
        T* pOld = pPointer;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRef();
            pPointer = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pPointer; }

    T* pPointer;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};
template <class E>
struct BSTScatterTableHeapAllocator
{
    unsigned __int64 uiPad;
    E* pEntries;
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class Storage, class Hash, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
    typedef Hash hasher;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::hasher
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(value_type& arValue) : pValueStore(&arValue) {}
        bool operator()(const value_type& arValue)
        {
            *pValueStore = arValue;
            return true;
        }

        value_type* pValueStore;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor);

    static void DestructEntry(entry_type* apEntry);

    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue,
                                                        const key_type& arKey, F& arFunctor)
{
    entry_type* pPrevious;
    bool bRemoved = false;
    if (apTable)
    {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext)
        {
            pPrevious = 0;
            do
            {
                if (pEntry->Key.pData == arKey.pData && arFunctor(pEntry->Value))
                {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pTerminator)
                    {
                        if (pPrevious)
                            pPrevious->pNext = pTerminator;
                        DestructEntry(pEntry);
                    }
                    else
                    {
                        DestructEntry(pEntry);
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                }
                else
                {
                    pPrevious = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // src: reasoned name (removes the key's entry and hands its value out)
    bool RemoveAt(const typename Kernel::key_type& akKey, typename Kernel::value_type& arValue)
    {
        const unsigned int uiHash = (*this)(akKey);
        typename Kernel::AlwaysMatchExtractValueFunctor kExtract(arValue);
        return Kernel::ConditionalRemoveAt(Allocator.pEntries, uiHash, akKey, kExtract);
    }

    typename Traits::allocator_type Allocator;   // 0x18
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;
typedef BSTScatterTableEntry<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage> StreamEntry;
typedef BSTScatterTableTraits<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<StreamEntry>, 8>
    StreamTraits;

extern BSTScatterTable<StreamTraits> RegisteredPluginArchiveStreams_at_8;   // the registered archive streams
extern BSNonReentrantSpinLock RegisteredPluginArchiveLock;         // their lock

class TESDataHandler
{
public:
    void CloseRegisteredArchive(const BSFixedString& aFileName);
};

// src: PC_PDB_2019 0x14011a6f0
void TESDataHandler::CloseRegisteredArchive(const BSFixedString& aFileName)
{
    BSAutoLock<BSNonReentrantSpinLock> kLock(RegisteredPluginArchiveLock);
    StreamPointer stream;
    // The table's address is tested before the loop; without this test the
    // compiler packs the stack slots differently.
    if (&RegisteredPluginArchiveStreams_at_8)
    {
        while (RegisteredPluginArchiveStreams_at_8.RemoveAt(aFileName, stream) && (stream->QFlags() & 8) != 0)
        {
            stream->Close();
        }
    }
}
}   // namespace ns_TESDataHandler_CloseRegisteredArchive

// @f4 0x14011a850  shared/fileio/TESDataHandler.cpp:11448
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_TESDataHandler_CloseAllRegisteredArchives {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class BSNonReentrantSpinLock, member uiLock, the methods Lock and Unlock with their bodies, the size, 0x4)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;

        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }

        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    unsigned int uiLock;   // 0x0
};

// src: PDB 1.10.155 (the function GenerateCRC and its parameters)
namespace BSCRC32 { void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiInit); }

// src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
namespace BSCRC32
{
    template <class TKeyData>
    unsigned int CRC(const TKeyData& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class TKeyData>
    unsigned int CRC(const TKeyData& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(TKeyData)>());
    }
}


namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    struct Info;
    enum SeekMode;

    // src: PDB 1.10.155 (the destructor in slot 0, virtual slots 1 to 4, IncRef, DecRef, Close, QFlags, OrUserFlags and AndUserFlags with their parameters, members; the size, 0x10)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info& arInfo);

        unsigned int IncRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags + 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(&uiFlags, uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int DecRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags - 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(&uiFlags, uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int QFlags() const { return uiFlags; }

        void OrUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(&uiFlags, uiOldFlags | auiMask, uiOldFlags) != uiOldFlags);
        }

        void AndUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(&uiFlags, uiOldFlags & auiMask, uiOldFlags) != uiOldFlags);
        }

        void Close()
        {
            AndUserFlags(0xfffffff1);
            DoClose();
        }

        unsigned int uiTotalSize;   // 0x8
        unsigned int uiFlags;       // 0xc
    };

    class Stream;
}

// src: PDB 1.10.155 (class template, Acquire and Release with their parameter)
template <class TManaged>
struct BSTSmartPointerIntrusiveRefCount
{
    static TManaged* Acquire(TManaged* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(TManaged* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the default constructor, the destructor, the copy assignment, the dereference; the size, 0x8)
template <class TManaged, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<TManaged>::Release(pPtr); }

    TManaged* operator->() const { return pPtr; }
    TManaged& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            TManaged* pOldPtr = pPtr;
            pPtr = RefCountPolicy<TManaged>::Acquire(aRhs.pPtr);
            RefCountPolicy<TManaged>::Release(pOldPtr);
        }
        return *this;
    }

    TManaged* pPtr;   // 0x0
};

namespace BSResource
{
    // src: PDB 1.10.155 (base, the destructor in slot 0, virtual slots 5 to 19; the size, 0x10)
    class Stream : public StreamBase
    {
    public:
        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arClone) const = 0;
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiBytesRead) const = 0;
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiBytesRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiBytesWritten) const = 0;
        virtual ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& aruiNewPosition) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64 auiOffset, unsigned __int64 auiSize, unsigned int auiTag) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned int auiTag,
                                                       volatile unsigned int* apuiUserTag, unsigned int& aruiTag, BSEventFlag* apEvent) const;
        virtual ErrorCode DoWaitTags(volatile unsigned int* apuiTag, unsigned int auiTagCount, BSEventFlag* apEvent) const;
        virtual ErrorCode DoPrefetchAll(unsigned int auiTag) const;
        virtual bool DoGetName(BSFixedString& arResult) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<class AsyncStream, BSTSmartPointerIntrusiveRefCount>& arAsyncStream) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<class ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>& arOp, const char* apName) const;
        virtual bool DoGetIsFromArchive() const;
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookupKey>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookupKey& arKey) const { return BSCRC32::CRC(arKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue; the size, 0x10)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

    TLookupKey Key;         // 0x0
    TMappedValue Value;     // 0x8
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, destructor, operator=, QKey, QValue; the size, 0x18)
template <class TLookupKey, class TMappedValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookupKey, TMappedValue>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const BSTScatterTableEntry& operator=(const BSTScatterTableEntry& arRhs)
    {
        this->Key = arRhs.Key;
        this->Value = arRhs.Value;
        pNext = arRhs.pNext;
        return *this;
    }

    const TLookupKey& QKey() const { return TStorage<TLookupKey, TMappedValue>::QKey(); }
    const TMappedValue& QValue() const { return TStorage<TLookupKey, TMappedValue>::QValue(); }

    BSTScatterTableEntry* pNext;   // 0x10
};


// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookupKey, class TMappedValue, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookupKey KeyType;
    typedef TMappedValue ValueType;
    typedef BSTScatterTableEntry<TLookupKey, TMappedValue, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTableTraits>
class BSTScatterTableKernel : public TTableTraits, public TTableTraits::HashPolicyType
{
public:
    typedef typename TTableTraits::KeyType KeyType;
    typedef typename TTableTraits::ValueType ValueType;
    typedef typename TTableTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHash) const { return &apTable[HashToIndex(auiHash)]; }
    static void DestructEntry(EntryType* apEntry) { apEntry->~EntryType(); }

protected:
    unsigned int uiSize;        // 0x4
    unsigned int uiFree;        // 0x8
    unsigned int uiLastFree;    // 0xc
    EntryType* pTerminator;     // 0x10
};

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTableTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTableTraits>, public BSTScatterTableHeapAllocator<typename TTableTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTableTraits> KernelType;
    typedef typename TTableTraits::KeyType KeyType;
    typedef typename TTableTraits::ValueType ValueType;
    typedef typename TTableTraits::EntryType EntryType;

    // src: PDB 1.10.155 (struct BSTScatterTableBase::ConstIterator)
    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arRhs) : pCurr(arRhs.pCurr), pEnd(arRhs.pEnd) {}
        ~ConstIterator() {}

        static bool IsEndOrValid(const EntryType* apCurr, const EntryType* apEnd) { return apCurr >= apEnd || apCurr->pNext != 0; }
        bool operator!=(const ConstIterator& arRhs) const { return pCurr != arRhs.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }

        EntryType* pCurr;             // 0x0
        const EntryType* pEnd;        // 0x8
    };

    // src: PDB 1.10.155 (struct BSTScatterTableBase::Iterator)
    struct Iterator : public ConstIterator
    {
        Iterator() : ConstIterator() {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}
        Iterator(const Iterator& arRhs) : ConstIterator(arRhs) {}

        const Iterator& operator=(const Iterator& arRhs)
        {
            pCurr = arRhs.pCurr;
            pEnd = arRhs.pEnd;
            return *this;
        }

        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

protected:
    Iterator BeginImpl()
    {
        EntryType* pCurr = 0;
        const EntryType* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + this->uiSize;
            pCurr = pTable;
            while (!ConstIterator::IsEndOrValid(pCurr, pEnd))
                ++pCurr;
        }
        return Iterator(pCurr, pEnd);
    }

    Iterator EndImpl()
    {
        EntryType* pEnd = pTable ? pTable + this->uiSize : 0;
        return Iterator(pEnd, pEnd);
    }

    Iterator RemoveAtImpl(const Iterator& aWhere)
    {
        EntryType* pEntry = aWhere.pCurr;
        if (pEntry)
        {
            EntryType* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pTerminator)
                {
                    EntryType* pPrev = const_cast<EntryType*>(this->HashToEntry(pTable, this->Hash(pEntry->QKey())));
                    if (pPrev != pEntry)
                    {
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = this->pTerminator;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    *pEntry = *pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                KernelType::DestructEntry(pNext);
                ++this->uiFree;
            }
            while (!ConstIterator::IsEndOrValid(pEntry, aWhere.pEnd))
                ++pEntry;
        }
        return Iterator(pEntry, aWhere.pEnd);
    }

    EntryType* pTable;   // 0x20
};

// src: PDB 1.10.155 (class template BSTScatterTable)
template <class TLookupKey, class TMappedValue, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookupKey, TMappedValue, TStorage, THashPolicy<TLookupKey>, TAllocator<BSTScatterTableEntry<TLookupKey, TMappedValue, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable)
template <class TLookupKey, class TMappedValue>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookupKey, TMappedValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the size, 0x1; typedef names are ours)
template <class TLookupKey, class TMappedValue, class TTableType>
struct BSTHashMapTraits
{
    typedef TLookupKey KeyType;
    typedef TMappedValue ValueType;
    typedef TTableType TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, Begin, End and RemoveAt by iterator; the size, 0x30)
template <class TTableTraits>
class BSTHashMapBase : public TTableTraits, private TTableTraits::TableType
{
public:
    typedef typename TTableTraits::TableType TableType;
    typedef typename TableType::Iterator Iterator;

    Iterator Begin() { return this->BeginImpl(); }
    Iterator End() { return this->EndImpl(); }
    Iterator RemoveAt(const Iterator& aWhere) { return this->RemoveAtImpl(aWhere); }
};

// src: PDB 1.10.155 (class template BSTHashMap; the size, 0x30)
template <class TLookupKey, class TMappedValue, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookupKey, TMappedValue, TTable<TLookupKey, TMappedValue> > >
{
};

// a .data lock with no name in the shared map: the registered-archive lock (src: PDB 1.10.155)
extern BSNonReentrantSpinLock RegisteredPluginArchiveLock;

// a .data scatter table with no name in the shared map: the registered archives (src: PDB 1.10.155)
extern BSTHashMap<BSFixedString, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegisteredPluginArchiveStreams;

// src: PDB 1.10.155 (class TESDataHandler, the method CloseAllRegisteredArchives)
class TESDataHandler
{
public:
    void CloseAllRegisteredArchives();
};

// src: PC_PDB_2019 0x14011a850
void TESDataHandler::CloseAllRegisteredArchives()
{
    RegisteredPluginArchiveLock.Lock();
    {
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream; // the current entry's stream, held across iterations (the assignment compares against the previous iteration's stream); 714 B with it, 626 B with a fresh temporary in each iteration

    typedef BSTHashMap<BSFixedString, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>::Iterator ArchiveIterator;

    for (ArchiveIterator iter = RegisteredPluginArchiveStreams.Begin(); iter != RegisteredPluginArchiveStreams.End(); iter = RegisteredPluginArchiveStreams.RemoveAt(iter))
    {
        if (iter.pCurr)
            spStream = iter.pCurr->QValue();

        if ((spStream->QFlags() & 8) != 0)
            spStream->Close();
    }
    }
    RegisteredPluginArchiveLock.Unlock();
}
}   // namespace ns_TESDataHandler_CloseAllRegisteredArchives
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x14011af30  shared/fileio/TESDataHandler.cpp:6845
namespace ns_TESDataHandler_CollectFiles {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A case-sensitive pooled string.  src: f4decomp_symbols.json (BSFixedStringCS)
class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apString);
    BSFixedStringCS(BSFixedStringCS&& arString);
    ~BSFixedStringCS();

    const char* pString;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<BSFixedStringCS>.  src: PC_PDB_2019 0x14011af30 (parameter type)
class Unknown_Names : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        BSFixedStringCS* item = static_cast<BSFixedStringCS*>(pBuffer);
        if (item) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedStringCS();
                ++item;
            }
            Deallocate();
            size = 0;
        }
    }

    void Add(BSFixedStringCS&& arName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(BSFixedStringCS));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<BSFixedStringCS*>(pBuffer) + index) BSFixedStringCS(static_cast<BSFixedStringCS&&>(arName));
    }
};

uint32_t MaskDwordAt334By1(const uint32_t* apValue);

// A hash map of files.  src: PC_PDB_2019 (BSTHashMap<unsigned int,TESFile *,BSTDefaultScatterTable>, 48 bytes)
struct Unknown_FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    void* unk20;
    void* unk28;
};

// A record header.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown_Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// File times and size.  src: PC_PDB_2019 (BSSystemFile::Info, 32 bytes)
struct Unknown_FileInfo {
    uint64_t accessTime;
    uint64_t modifyTime;
    uint64_t createTime;
    uint64_t fileSize;
};

// A plugin header.  src: PC_PDB_2019 (FILE_HEADER, 12 bytes)
struct Unknown_FileHeader {
    float fVersion;
    uint32_t iFormCount;
    uint32_t iNextObjectID;
};

// A plugin file.  src: PC_PDB_2019 (TESFile)
class BSFile;
class TESFile {
public:
    int32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown_FileMap ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown_Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
    uint32_t m_filesize;
    uint32_t m_fileoffset;
    uint32_t m_formoffset;
    uint32_t m_chunkoffset;
    Unknown_Form m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
    BSSimpleList<void*> m_grouplist;
    bool bHasGroups;
    Unknown_FileInfo m_FileInfo;
    Unknown_FileHeader fileHeaderInfo;
    uint32_t m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<void*> listMastersData;
    uint32_t iMasterCount;
};

// A BSTArray of pointers on the heap allocator.
struct Unknown_PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The event source the data handler starts with.  src: PC_PDB_2019 (BSTEventSource<BGSHotloadCompletedEvent>)
class Unknown_EventSource {
public:
    BSSpinLock lock;
    Unknown_PointerArray sinks;
    Unknown_PointerArray pendingRegisters;
    Unknown_PointerArray pendingUnregisters;
    int8_t notifying;
};

// The singleton base.  src: PC_PDB_2019 (BSTSingletonSDM<TESDataHandler,BSTSingletonSDMOpStaticBuffer>)
struct Unknown_Singleton {
};

// A primitive array.  src: PC_PDB_2019 (NiTPrimitiveArray, 24 bytes)
struct Unknown_PrimitiveArray {
    void* vtable;
    void* pBase;
    uint16_t usMaxSize;
    uint16_t usSize;
    uint16_t usESize;
    uint16_t usGrowBy;
};

// A pointer list.  src: PC_PDB_2019 (NiTList<TESForm *>, 24 bytes)
struct Unknown_List {
    void* pHead;
    void* pTail;
    uint32_t uiCount;
};

// The game's data: forms and plugin files.  src: PC_PDB_2019 (TESDataHandler)
class TESRegionList;
class TESDataHandler {
public:
    void CollectFiles(Unknown_Names& arFileA, bool abMasterOnly, bool abDependentOnly);

    Unknown_EventSource hotloadEvents;
    Unknown_Singleton singleton;
    void* pObjectList;
    Unknown_PointerArray pFormArrayA[159];
    TESRegionList* pRegionList;
    Unknown_PrimitiveArray arrayInteriorCells;
    Unknown_PrimitiveArray arrayAddonNodes;
    Unknown_List listBadForms;
    uint32_t iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
};


// Fills the array with the names of the loaded files, optionally only masters and only files with dependents.
// src: PC_PDB_2019 0x14011af30
void TESDataHandler::CollectFiles(Unknown_Names& arFileA, bool abMasterOnly, bool abDependentOnly)
{
    arFileA.Clear();
    BSSimpleList<TESFile*>* node = &listFiles;
    while (node) {
        if (!node->m_pkNext && !node->m_item) {
            break;
        }
        TESFile* file = node->m_item;
        node = node->m_pkNext;
        if (abMasterOnly && !static_cast<uint8_t>(MaskDwordAt334By1(reinterpret_cast<const uint32_t*>(file)))) {
            continue;
        }
        if (abDependentOnly && file->iMasterCount == 0) {
            continue;
        }
        arFileA.Add(BSFixedStringCS(file->m_Filename));
    }
}
}   // namespace ns_TESDataHandler_CollectFiles

// @f4 0x14011d180  shared/fileio/TESDataHandler.cpp:11509
namespace ns_TESDataHandler_RegisterBaseArchivesForFile {
extern const char str_empty[];
class BSFixedString {
public:
    const char *data;
    BSFixedString(const char *);
    BSFixedString &operator=(const char *);
    ~BSFixedString();
};
extern bool FilePathUtilities_SplitExt(const char *, BSStaticStringT<260> &, BSStaticStringT<260> &);
extern const char *TESDataHandler_pMainArchiveSuffixC, *TESDataHandler_pTexturesArchivesSuffixC;
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, const char *, unsigned);
extern void BSResource_RegisterArchive(const char *, void *, bool);
struct ArchiveSlot {
    BSFixedString name;
    void *stream;
    ArchiveSlot *next;
};
extern ArchiveSlot *RegisteredPluginArchiveStreams_pTable, *RegisteredPluginArchiveStreams_pTerminator;
extern unsigned RegisteredPluginArchiveStreams_uiSize;
static inline bool IsArchiveRegistered(const BSFixedString &name) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, name.data, 0);
    if (RegisteredPluginArchiveStreams_pTable) {
        ArchiveSlot *slot = RegisteredPluginArchiveStreams_pTable + ((RegisteredPluginArchiveStreams_uiSize - 1) & hash);
        if (slot && slot->next) {
            do {
                if (slot->name.data == name.data)
                    return true;
                slot = slot->next;
            } while (slot && slot != RegisteredPluginArchiveStreams_pTerminator);
        }
    }
    return false;
}
namespace BSResource { namespace Archive2 { class RegisteredEvent; } }
enum BSEventNotifyControl { kContinue, kStop };
class TESDataHandler {
public:
    struct ArchiveRegistrationListener {
        virtual ~ArchiveRegistrationListener() {}
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &,
                               BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
    };
    static void RegisterBaseArchivesForFile(const char *);
};
extern void BSResource_RegisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener *);
extern void BSResource_UnregisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener *);

// src: PC_PDB_2019 0x14011d180
void TESDataHandler::RegisterBaseArchivesForFile(const char *apPluginName) {
    BSStaticStringT<260> pluginBaseName, pluginExt;
    FilePathUtilities_SplitExt(apPluginName, pluginBaseName, pluginExt);
    if (!_stricmp(pluginExt.c_str(), ".ESP") || !_stricmp(pluginExt.c_str(), ".ESM") ||
        !_stricmp(pluginExt.c_str(), ".ESL")) {
        ArchiveRegistrationListener registrationListener;
        BSResource_RegisterArchive2RegisteredEvent(&registrationListener);
        char ppattern[260] = {};
        FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pMainArchiveSuffixC);
        BSFixedString strPattern(ppattern);
        if (!IsArchiveRegistered(strPattern))
            BSResource_RegisterArchive(ppattern, 0, false);
        FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pTexturesArchivesSuffixC);
        strPattern = ppattern;
        if (!IsArchiveRegistered(strPattern))
            BSResource_RegisterArchive(ppattern, 0, false);
        BSResource_UnregisterArchive2RegisteredEvent(&registrationListener);
    }
}
}   // namespace ns_TESDataHandler_RegisterBaseArchivesForFile

// @f4 0x14011dd10  shared/fileio/TESDataHandler.cpp:1786
namespace ns_LoadInStartsEnabledQuestsForFile {
enum TES_RETURN_CODE : int;
class BSFile;
class TESBitArrayFile;

// src: PC_PDB_2019, with the hash table storage fields inferred from its insertion calls.
template <class Entry>
struct ScatterTableStorage {
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    Entry* end;
    void* allocator;
    Entry* entries;
    unsigned int allocationSize;
};

struct ThreadSafeFileEntry;

// src: PC_PDB_2019
class TESFile {
public:
    TES_RETURN_CODE m_lastError;
    TESFile* pThreadSafeParent;
    ScatterTableStorage<ThreadSafeFileEntry> ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() { Detach(); }

    T* operator->() const { return ptr; }
    T* Get() const { return ptr; }

private:
    void Detach()
    {
        T* object = ptr;
        if (object)
            RefCountPolicy::Release(object);
    }

    T* ptr;
};

namespace BSResource {

// src: PC_PDB_2019
enum ErrorCode {
    kSuccess = 0
};

class Location;

// src: PC_PDB_2019 virtual names and reasoned stream flags.
class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual void DoGetName(void*) const;
    virtual void DoClone(BSTSmartPointer<Stream>&) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t size, uint64_t& bytesRead) const;

    ErrorCode Open()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous | kOpenFlags, previous) != previous);
        return DoOpen();
    }

    void Close()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous & ~kOpenFlags, previous) != previous);
        DoClose();
    }

    ErrorCode Read(void* buffer, uint64_t size, uint64_t& bytesRead) const
    {
        if (!(flags & kWriteAccess))
            return DoRead(buffer, size, bytesRead);
        return static_cast<ErrorCode>(1);
    }

    unsigned int DecRef()
    {
        long oldFlags = flags;
        long expectedFlags;
        long newFlags;
        do {
            expectedFlags = oldFlags;
            newFlags = expectedFlags - kRefCountIncrement;
            oldFlags = _InterlockedCompareExchange(&flags, newFlags, expectedFlags);
        } while (oldFlags != expectedFlags);

        return static_cast<unsigned long>(newFlags) >> kRefCountShift;
    }

    unsigned int totalSize;

private:
    enum {
        kWriteAccess = 1,
        kOpenFlags = 0xe,
        kRefCountShift = 12,
        kRefCountIncrement = 1 << kRefCountShift
    };
    long flags;
};

ErrorCode GetOrCreateStream(const char* filename, BSTSmartPointer<Stream>& stream,
                            bool writable, Location* location);

}

// src: PC_PDB_2019
int BSsprintf(char* buffer, size_t length, const char* format, ...);
char* BSstristr(char* text, const char* fragment);
void TESForm_AddCompileIndex(unsigned int& formID, TESFile* file);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: reasoned names for the starts-enabled quest table and its insertion arguments.
struct QuestEntry;

struct StartsEnabledQuestTable : ScatterTableStorage<QuestEntry> {
    void SetAt(const unsigned int& formID, const bool& enabled)
    {
        NoOpPreviousValueFunctor previousValue;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, formID, 0);
        const unsigned int hash = crc;  // Q14: Keep the hash value across retries.
        if (!BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(this, entries, hash, &formID, &enabled, &previousValue)) {
            do {
                BSTScatterTableBase_Rehash_uint_bool(this);
            } while (!BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(this, entries, hash, &formID, &enabled, &previousValue));
        }
    }

private:
    static bool BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(StartsEnabledQuestTable* table, QuestEntry* entries, unsigned int hash,
                              const unsigned int* formID, const bool* enabled,
                              NoOpPreviousValueFunctor* previousValue);
    static void BSTScatterTableBase_Rehash_uint_bool(StartsEnabledQuestTable* table);
};

extern StartsEnabledQuestTable StartsEnabledQuestsMap_at_8;
extern const char str_empty_2[];

namespace {

// src: PC_PDB_2019 0x14011dd10
void LoadInStartsEnabledQuestsForFile(TESFile* apFile)
{
    char pfile[260];
    if (apFile)
        BSsprintf(pfile, sizeof(pfile), apFile->m_Filename);

    char* extension = BSstristr(pfile, str_empty_2);
    if (extension)
        *extension = '\0';

    char pfilename[260];
    BSsprintf(pfilename, sizeof(pfilename), "SEQ\\%s.SEQ", pfile);
    BSTSmartPointer<BSResource::Stream> spstream;
    BSResource::GetOrCreateStream(pfilename, spstream, false, 0);
    if (BSResource::Stream* stream = spstream.Get()) {
        if (stream->Open() != BSResource::kSuccess)
            return;

        unsigned int size = spstream->totalSize;
        if (size) {
            uint64_t uiread;
            MemoryManager::AutoScrapBuffer buff(size, 8);
            unsigned int* formIDs = static_cast<unsigned int*>(buff.pPtr);
            uiread = 0;
            spstream->Read(formIDs, size, uiread);
            if (uiread == size) {
                if (unsigned int count = size / sizeof(*formIDs)) {
                    const bool enabled = true;
                    for (unsigned int i = 0; i < count; ++i) {
                        TESForm_AddCompileIndex(formIDs[i], apFile);
                        StartsEnabledQuestsMap_at_8.SetAt(formIDs[i], enabled);
                    }
                }
            }
        }
        spstream->Close();
    }
}

}
}   // namespace ns_LoadInStartsEnabledQuestsForFile

// @f4 0x14011e020  shared/fileio/TESDataHandler.cpp:2381
namespace ns_RunCOCInfoLookUp {
class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0x12];
    uint8_t formType; // +0x1A
};

class TESWorldSpace : public TESForm {};

class NiPath
{
public:
    static bool GetExecutableDirectory(char* apOut, size_t auiSize);
    static void RemoveDotDots(char* apPath);
};


class FixedLengthMemoryManagementPol
{
public:
    char buf[0x104];
    uint32_t pad104;
};

template <>
class BSStringT<char, 260, FixedLengthMemoryManagementPol> : public FixedLengthMemoryManagementPol
{
public:
    const char* pData; // +0x108
    uint32_t unk110;   // +0x110
    BSStringT() : pData(0), unk110(0) {}
    int SPrintF(const char* apFmt, ...);
};

class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY = 0
    };
};

class BSFile
{
public:
    uint8_t pad0[0x1a8];
    BSFile(const char* apPath, NiFile::OpenMode aeMode, size_t auiSize, bool abText);
    virtual ~BSFile();
    virtual bool Open(bool ab1, bool ab2);
    virtual size_t GetLine(char* apBuf, size_t auiMax, wchar_t awcDelim);
    void Close();
};

extern "C" TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);
extern "C" const char str_empty;

namespace
{
    // src: PC_PDB_2019 0x14011e020
    bool RunCOCInfoLookUp(const char* apCellID, int& aiOutX, int& aiOutY, TESWorldSpace*& apOutWorldSpace)
    {
        bool bFound = false;
        char path[260];
        path[0] = 0;
        memset(path + 1, 0, sizeof(path) - 1);
        NiPath::GetExecutableDirectory(path, sizeof(path));
        NiPath::RemoveDotDots(path);

        BSStringT<char, 260, FixedLengthMemoryManagementPol> datFile;
        datFile.SPrintF("%sCOCInfo.dat", path);

        BSFile file(datFile.pData ? datFile.pData : &str_empty, NiFile::READ_ONLY, 0x2800, false);
        if (file.Open(false, false))
        {
            bFound = true;
            char pline[1024];
            while (!apOutWorldSpace && file.GetLine(pline, sizeof(pline), L'\n'))
            {
                char* t1 = strchr(pline, '\t');
                if (t1)
                {
                    *t1++ = 0;
                    char* t2 = strchr(t1, '\t');
                    if (t2)
                    {
                        *t2++ = 0;
                        char* t3 = strchr(t2, '\t');
                        if (t3)
                        {
                            *t3++ = 0;
                            if (_stricmp(pline, apCellID) == 0)
                            {
                                TESForm* form = TESForm_GetFormByEditorID_char(t1);
                                if (form && form->formType == 0x4a)
                                {
                                    apOutWorldSpace = static_cast<TESWorldSpace*>(form);
                                    aiOutX = atoi(t2);
                                    aiOutY = atoi(t3);
                                }
                            }
                        }
                    }
                }
            }
            file.Close();
        }
        return bFound;
    }
}

void* g_keepRunCOCInfoLookUp = (void*)&RunCOCInfoLookUp;
}   // namespace ns_RunCOCInfoLookUp

// @f4 0x14011e2b0  shared/fileio/TESDataHandler.cpp:3034
namespace ns_AddFileToDataHandlerRecurse {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class NiFile
{
public:
    enum OpenMode
    {
        kOpenRead = 0,   // reasoned name: the mode value 0 this call passes
    };
};

// src: PC_PDB_2019 (class TESFile; only the fields this function uses, at their real offsets)
class BSFile;
class TESFile
{
public:
    TESFile(const char* apPath, const char* apFilename, unsigned int auiFlags, NiFile::OpenMode aeMode, TESFile* apParent);

    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }

    bool CloseTES(bool abForce);
    void AddToDataHandler();

    unsigned long long uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    unsigned long long uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown40;   // spPageCache, meaning unknown
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];   // real fixed-size path buffer
    char m_Path[260];       // real fixed-size path buffer
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned int m_currRefOffset;
    unsigned int uiUnknown29C;   // m_currentform, meaning unknown
    unsigned long long uiUnknown2A0;   // m_currentform, meaning unknown
    unsigned long long uiUnknown2A8;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B0;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B4;   // m_currentchunkID, meaning unknown
    unsigned int m_actualChunkSize;
    unsigned int m_filesize;
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;
    unsigned int uiUnknown2CC;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D0;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D8;   // m_saveform, meaning unknown
    unsigned int uiUnknown2E0;   // m_saveform, meaning unknown
    unsigned int m_saveformoffset;
    unsigned int m_savechunkoffset;
    unsigned long long uiUnknown2F0;   // m_grouplist, meaning unknown
    unsigned long long uiUnknown2F8;   // m_grouplist, meaning unknown
    bool bHasGroups;
    unsigned long long uiUnknown308;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown310;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown318;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown320;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown328;   // fileHeaderInfo, meaning unknown
    unsigned int uiUnknown330;   // fileHeaderInfo, meaning unknown
    unsigned int m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    TESFile** m_pMasterPtrs;
    unsigned long long uiUnknown368;   // DeletedFormTime, meaning unknown
    unsigned char cCompileIndex;
    unsigned short sSmallFileCompileIndex;
    unsigned long long uiUnknown378;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown380;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown388;   // cSummary, meaning unknown
    unsigned long long uiUnknown390;   // cSummary, meaning unknown
    char* pDecompressedFormBuffer;
    unsigned int iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    unsigned int iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BGSHotloadCompletedEvent;


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};


// Gamebryo list (24 bytes); member names are reasoned.
template <class T>
class NiTList
{
public:
    void* pHead;
    void* pTail;
    unsigned int uiCount;
};

class TESObjectList;
class BGSAddonNode;

// src: PC_PDB_2019 (class TESDataHandler; members up to the file list, at their real offsets)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

namespace
{
    // src: PC_PDB_2019 0x14011e2b0
    void AddFileToDataHandlerRecurse(const char* apFilename, const char* apDirectory)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(97), false, 0, 0);

        char ptemp[260];
        strcpy_s(ptemp, 260, apFilename);
        _strupr_s(ptemp, 260);

        TESFile* pFile = 0;
        for (BSSimpleList<TESFile*>* pNode = &BSTSingletonSDMBase_pinstanceS_TESDataHandler->listFiles; pNode && pNode->m_item; pNode = pNode->m_pkNext)
        {
            TESFile* pItem = pNode->m_item;
            if (!_stricmp(ptemp, pItem->m_Filename))
            {
                pFile = pItem;
                break;
            }
        }

        if (!pFile)
        {
            pFile = new TESFile(apDirectory, ptemp, 0x800, NiFile::kOpenRead, 0);
            pFile->CloseTES(false);
            pFile->AddToDataHandler();
        }

        for (BSSimpleList<char*>* pNode = &pFile->listMasters; pNode && (pNode->m_pkNext || pNode->m_item); pNode = pNode->m_pkNext)
            AddFileToDataHandlerRecurse(pNode->m_item, apDirectory);
    }
}
}   // namespace ns_AddFileToDataHandlerRecurse

// @f4 0x1401205e0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_f1eb1234 {

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};






// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

struct lambda_f1eb1234b07534c9552c01c45f134189
{
    BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const
    {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
        if (spactor)
            spactor->ForceUpdateCachedMovementType();
        return BSContainer::kContinue;
    }
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }
};

// ForEach<lambda> on BSTArray<BSPointerHandle<Actor>>; the lambda's real name has no declarable form, so it is a free function.
// src: PC_PDB_2019 0x1401205e0
BSContainer::ForEachResult BSTArray_ForEach_lambda_f1eb1234(const BSTArray<BSPointerHandle<Actor> >* apArray, const lambda_f1eb1234b07534c9552c01c45f134189& functor)
{
    BSTArray<BSPointerHandle<Actor> >::iterator current = apArray->begin();
    BSTArray<BSPointerHandle<Actor> >::iterator last = apArray->end();
    while (current != last)
    {
        if (functor(*current) != BSContainer::kContinue)
            return BSContainer::kStop;
        ++current;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_f1eb1234

// @f4 0x140122130  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Stream {
extern void BSFixedString_dtor(void* str);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

__forceinline void BSFree(void* p) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
}

struct BSFixedString {
    uint64_t pData;
    __forceinline ~BSFixedString() {
        BSFixedString_dtor(this);
    }
};

struct Stream {
    virtual ~Stream();
    uint32_t unk08;
    volatile long refFlags;
};

struct StreamPtr {
    Stream* ptr;

    __forceinline ~StreamPtr() {
        Stream* p = ptr;
        if (p) {
            long cur = p->refFlags;
            long prev;
            long nextVal;
            do {
                prev = cur;
                nextVal = cur - 0x1000;
                cur = _InterlockedCompareExchange(&p->refFlags, nextVal, cur);
            } while (cur != prev);
            if ((nextVal & 0xFFFFF000) == 0) {
                delete p;
            }
        }
    }
};

struct ScatterEntry {
    BSFixedString key;
    StreamPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

typedef void (*Callback)(const BSFixedString&, const StreamPtr&);

struct ScatterTableBase {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    void KillTable(Callback fn, bool freeMem);
};

// src: PC_PDB_2019 0x140122130
void ScatterTableBase::KillTable(Callback aFunctor, bool abFreeMemory) {
    ScatterEntry* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                aFunctor(cur->key, cur->value);
                cur->~ScatterEntry();
            }
            ++cur;
        }
        if (abFreeMemory) {
            BSFree(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Stream

// @f4 0x140125d00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Stream {
// src: PC_PDB_2019 0x140125d00
// Shared/FileIO/TESDataHandler.cpp: BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream>,
//     BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();

    // The reference count lives in the upper 20 bits of m_uiFlags; returns the remaining count bits.
    unsigned int DecRef()
    {
        unsigned int uiCurrent = m_uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = (unsigned int)_InterlockedCompareExchange(&m_uiFlags, (long)uiNew, (long)uiExpected);
        } while (uiCurrent != uiExpected);
        return uiNew & 0xFFFFF000;
    }

    unsigned int m_uiTotalSize;
    unsigned int m_uiFlags;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* pPtr)
    {
        if (pPtr->DecRef() == 0)
            delete pPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefManager<T>::Release(pOld);
    }

    T* pPtr;
};


typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;

template <class KEY, class VALUE>
struct BSTScatterTableDefaultKVStorage
{
    KEY key;
    VALUE value;
};

template <class KEY, class VALUE, template <class, class> class STORAGE>
struct BSTScatterTableEntry : public STORAGE<KEY, VALUE>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

typedef BSTScatterTableEntry<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage> StreamEntry;

void* BSTScatterTableEntry_scalar_deleting_dtor_Stream(StreamEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~StreamEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Stream

// @f4 0x140127a00  bsshader/shaders/BSImagespaceShaderLensFlare.h:141
namespace ns_BSLensFlareRenderData_ClearTextures {
namespace BSResource {
struct EntryBase;
}

struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};

extern void BSResource_EntryQueue_Push_NiTexture(ReleaseQueue* self, BSResource::EntryBase* apEntry);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* apEntry);

struct ReleaseState {
    unsigned char precedingState[0x22700];
    struct {
        ReleaseQueue Buckets[64];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 63;
            BSResource_EntryQueue_Push_NiTexture(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};

extern ReleaseState* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* apRhs) {
        T* pOld = m_pObject;
        if (pOld != apRhs) {
            m_pObject = apRhs;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class NiTexture : public NiRefObject {};

class BSLensFlareSpriteRenderData {
public:
    char pad0[0x40];
    BSResource::EntryBase* pTextureEntry;
    NiPointer<NiTexture> spTexture;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    class iterator : public IteratorBase {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        T* pItem;
    };

    // Forced inline: listing +0x0037..+0x0064 inlines begin() and end() with no call.
    __forceinline iterator begin() const {
        T* pitem = 0;
        if (size)
            pitem = static_cast<T*>(data);
        return iterator(pitem);
    }

    __forceinline iterator end() const {
        T* pitem;
        if (!size)
            pitem = 0;
        else
            pitem = static_cast<T*>(data) + size;
        return iterator(pitem);
    }
};

class BSLensFlareRenderData {
public:
    void ClearTextures();

    float FadeDistRadiusScale;
    float ColorInfluence;
    BSTArray<NiPointer<BSLensFlareSpriteRenderData> > Sprites;
    BSSpinLock Lock;
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 0x140127a00
void BSLensFlareRenderData::ClearTextures() {
    BSAutoLock<BSSpinLock> lock(Lock);
    if (uiRefCount && --uiRefCount == 0) {
        for (NiPointer<BSLensFlareSpriteRenderData>& spSprite : Sprites) {
            BSLensFlareSpriteRenderData* psprite = spSprite.m_pObject;
            psprite->spTexture = 0;
            BSResource::EntryBase* pentry = psprite->pTextureEntry;
            if (pentry) {
                psprite->pTextureEntry = 0;
                ReleaseState* pstate = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pentry))
                    pstate->ReleaseQueueData.Push(pentry, 63);
            }
        }
    }
}
}   // namespace ns_BSLensFlareRenderData_ClearTextures

// @f4 0x1401293d0  shared/fileio/TESDataHandler.cpp:501
namespace ns_InitJL_Init {
class TESDataHandler;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(uint64_t size, uint32_t align, bool aligned);
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};



namespace BSJobs {
class JobList {
public:
    uint64_t unk00;
    JobList(const BSFixedString& name, uint8_t a, uint32_t b, uint32_t c, uint32_t d, bool e, BSEventFlag* f, bool g);
    ~JobList();
};
}

struct InitJobList : BSJobs::JobList {
    void* owner;
    __forceinline InitJobList(const BSFixedString& name, void* o)
        : BSJobs::JobList(name, 1, 4, 0x800, 8, false, nullptr, false)
        , owner(o) {}

    static void* operator new(size_t sz) {
        return MemoryManager::GetSingleton()->Allocate(sz, 0, false);
    }
    static void operator delete(void* p) {
        MemoryManager::GetSingleton()->Deallocate(p, false);
    }
};

struct UniqueInitJobList {
    InitJobList* ptr;
    __forceinline void operator=(InitJobList* p) {
        if (p != ptr) {
            delete ptr;
            ptr = p;
        }
    }
};

extern "C" UniqueInitJobList InitJL_spInitJL;

void InitJL_Init(TESDataHandler* apHandler) {
    InitJL_spInitJL = new InitJobList(BSFixedString("TESInitJL"), apHandler);
}
}   // namespace ns_InitJL_Init

// @f4 0x140129a20  bsshader/shaders/BSImagespaceShaderLensFlare.h:128
namespace ns_BSLensFlareRenderData_LoadTextures {

template <class T>
struct PtrArray {
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return BSTArrayIterator<T>(last);
    }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class BSLensFlareSpriteRenderData {
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void LoadTexture();    // +0x10
};

class BSLensFlareRenderData {
public:
    void LoadTextures();

    uint64_t unk00;
    PtrArray<BSLensFlareSpriteRenderData*> sprites;   // +0x08
    BSSpinLock lock;                                     // +0x20
    uint32_t textureLoads;                               // +0x28
};

// src: PC_PDB_2019 0x140129a20
// Counts a texture user under the lock; the first one loads every sprite's texture.
void BSLensFlareRenderData::LoadTextures()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (textureLoads == 0) {
        for (BSLensFlareSpriteRenderData* sprite : sprites) {
            sprite->LoadTexture();
        }
    }
    ++textureLoads;
}
}   // namespace ns_BSLensFlareRenderData_LoadTextures

// @f4 0x1429a9bc0  shared/fileio/TESDataHandler.cpp:305
namespace ns_init_bDisableDuplicateReferenceCheck_G {
// src: PC_PDB_2019 0x1429a9bc0: bDisableDuplicateReferenceCheck_G. One definition, two functions: its dynamic initializer 0x1429a9bc0 and its atexit
// destructor 0x142b56a40.
SettingT<INISettingCollection> bDisableDuplicateReferenceCheck_G("bDisableDuplicateReferenceCheck:General", true);
}   // namespace ns_init_bDisableDuplicateReferenceCheck_G

// @f4 0x1429a9c20  shared/fileio/TESDataHandler.cpp:336
// src: PC_PDB_2019 0x1429a9c20: bFileCheckModelCollision. One definition, two functions: its dynamic initializer 0x1429a9c20 and its atexit
// destructor 0x142b56a80.
SettingT<INISettingCollection> bFileCheckModelCollision("bFileCheckModelCollision:TestAllCells", false);

// @f4 0x1429a9c80  shared/fileio/TESDataHandler.cpp:337
namespace ns_init_bFileGoneMessage {
// src: PC_PDB_2019 0x1429a9c80: bFileGoneMessage. One definition, two functions: its dynamic initializer 0x1429a9c80 and its atexit
// destructor 0x142b56ac0.
SettingT<INISettingCollection> bFileGoneMessage("bFileGoneMessage:TestAllCells", true);
}   // namespace ns_init_bFileGoneMessage

// @f4 0x1429a9ce0  shared/fileio/TESDataHandler.cpp:338
// src: PC_PDB_2019 0x1429a9ce0: bFileNeededMessage. One definition, two functions: its dynamic initializer 0x1429a9ce0 and its atexit
// destructor 0x142b56b00.
SettingT<INISettingCollection> bFileNeededMessage("bFileNeededMessage:TestAllCells", true);

// @f4 0x1429a9d40  shared/fileio/TESDataHandler.cpp:343
namespace ns_init_bFileShowIcons {
// src: PC_PDB_2019 0x1429a9d40: bFileShowIcons. One definition, two functions: its dynamic initializer 0x1429a9d40 and its atexit
// destructor 0x142b56b40.
SettingT<INISettingCollection> bFileShowIcons("bFileShowIcons:TestAllCells", true);
}   // namespace ns_init_bFileShowIcons

// @f4 0x1429a9da0  shared/fileio/TESDataHandler.cpp:344
// src: PC_PDB_2019 0x1429a9da0: bFileShowTextures. One definition, two functions: its dynamic initializer 0x1429a9da0 and its atexit
// destructor 0x142b56b80.
SettingT<INISettingCollection> bFileShowTextures("bFileShowTextures:TestAllCells", true);

// @f4 0x1429a9e00  shared/fileio/TESDataHandler.cpp:342
namespace ns_init_bFileSkipIconChecks {
// src: PC_PDB_2019 0x1429a9e00: bFileSkipIconChecks. One definition, two functions: its dynamic initializer 0x1429a9e00 and its atexit
// destructor 0x142b56bc0.
SettingT<INISettingCollection> bFileSkipIconChecks("bFileSkipIconChecks:TestAllCells", false);
}   // namespace ns_init_bFileSkipIconChecks

// @f4 0x1429a9e60  shared/fileio/TESDataHandler.cpp:335
// src: PC_PDB_2019 0x1429a9e60: bFileSkipModelChecks. One definition, two functions: its dynamic initializer 0x1429a9e60 and its atexit
// destructor 0x142b56c00.
SettingT<INISettingCollection> bFileSkipModelChecks("bFileSkipModelChecks:TestAllCells", false);

// @f4 0x1429a9ec0  shared/fileio/TESDataHandler.cpp:339
namespace ns_init_bFileTestLoad {
// src: PC_PDB_2019 0x1429a9ec0: bFileTestLoad. One definition, two functions: its dynamic initializer 0x1429a9ec0 and its atexit
// destructor 0x142b56c40.
SettingT<INISettingCollection> bFileTestLoad("bFileTestLoad:TestAllCells", false);
}   // namespace ns_init_bFileTestLoad

// @f4 0x1429a9f20  shared/fileio/TESDataHandler.cpp:340
// src: PC_PDB_2019 0x1429a9f20: bFileUnusedObject. One definition, two functions: its dynamic initializer 0x1429a9f20 and its atexit
// destructor 0x142b56c80.
SettingT<INISettingCollection> bFileUnusedObject("bFileUnusedObject:TestAllCells", false);

// @f4 0x1429a9f80  shared/fileio/TESDataHandler.cpp:6238
namespace ns_init_bKeepPlugin {
// src: PC_PDB_2019 0x1429a9f80: bKeepPlugin. One definition, two functions: its dynamic initializer 0x1429a9f80 and its atexit
// destructor 0x142b56cc0.
SettingT<INISettingCollection> bKeepPlugin("bKeepPluginWhenMerging:General", false);
}   // namespace ns_init_bKeepPlugin

// @f4 0x1429a9fe0  shared/fileio/TESDataHandler.cpp:330
// src: PC_PDB_2019 0x1429a9fe0: bLoadTheMap. One definition, two functions: its dynamic initializer 0x1429a9fe0 and its atexit
// destructor 0x142b56d00.
SettingT<INISettingCollection> bLoadTheMap("bCreate Maps Enable:General", false);

// @f4 0x1429aa140  shared/fileio/TESDataHandler.cpp:346
namespace ns_init_iUpdateESMVersion {
// src: PC_PDB_2019 0x1429aa140: iUpdateESMVersion. One definition, two functions: its dynamic initializer 0x1429aa140 and its atexit
// destructor 0x142b56d80.
SettingT<GameSettingCollection> iUpdateESMVersion("iUpdateESMVersion", 0);
}   // namespace ns_init_iUpdateESMVersion

// @f4 0x1429aa1d0  shared/fileio/TESDataHandler.cpp:292
// src: PC_PDB_2019 0x1429aa1d0: sDLCDefaultVoiceSuffix. One definition, two functions: its dynamic initializer 0x1429aa1d0 and its atexit
// destructor 0x142b56df0.
SettingT<INISettingCollection> sDLCDefaultVoiceSuffix("sDLCDefaultVoiceSuffix:Archive", "en");

// @f4 0x1429aa260  shared/fileio/TESDataHandler.cpp:332
namespace ns_init_sGMMismatch {
// src: PC_PDB_2019 0x1429aa260: sGMMismatch. One definition, two functions: its dynamic initializer 0x1429aa260 and its atexit
// destructor 0x142b56e40.
SettingT<INISettingCollection> sGMMismatch("sGeneralMasterMismatchWarning:GeneralWarnings", "One or more plugins could not find the correct versions of the master files they depend on. Errors may occur during load or game play. Check the \"Warnings.txt\" file for more information.\015\n");
}   // namespace ns_init_sGMMismatch

// @f4 0x1429aa2c0  shared/fileio/TESDataHandler.cpp:328
// src: PC_PDB_2019 0x1429aa2c0: sLocalMasterPath. One definition, two functions: its dynamic initializer 0x1429aa2c0 and its atexit
// destructor 0x142b56e80.
SettingT<INISettingCollection> sLocalMasterPath("sLocalMasterPath:General", "Data\\");

// @f4 0x1429aa320  shared/fileio/TESDataHandler.cpp:329
namespace ns_init_sLocalSavePath {
// src: PC_PDB_2019 0x1429aa320: sLocalSavePath. One definition, two functions: its dynamic initializer 0x1429aa320 and its atexit
// destructor 0x142b56ec0.
SettingT<INISettingCollection> sLocalSavePath("sLocalSavePath:General", "Saves\\");
}   // namespace ns_init_sLocalSavePath

// @f4 0x1429aa380  shared/fileio/TESDataHandler.cpp:331
// src: PC_PDB_2019 0x1429aa380: sMasterMismatch. One definition, two functions: its dynamic initializer 0x1429aa380 and its atexit
// destructor 0x142b56f00.
SettingT<INISettingCollection> sMasterMismatch("sMasterMismatchWarning:GeneralWarnings", "One of the files that \"%s\" is dependent on has changed since the last save.");

// @f4 0x1429aa3e0  shared/fileio/TESDataHandler.cpp:291
namespace ns_init_sResourcePrefixList {
// src: PC_PDB_2019 0x1429aa3e0: sResourcePrefixList. One definition, two functions: its dynamic initializer 0x1429aa3e0 and its atexit
// destructor 0x142b56f40.
SettingT<INISettingCollection> sResourcePrefixList("sResourcePrefixList:Archive", "TEXTURES\\, MESHES\\, FACEGEN\\, INTERFACE\\ , MUSIC\\, SOUND\\, SCRIPTS\\, MAXHEIGHTS\\, VIS\\, GRASS\\, STRINGS\\, MATERIALS\\, LODSETTINGS\\, MISC\\, SHADERSFX\\, PROGRAMS\\");
}   // namespace ns_init_sResourcePrefixList

// @f4 0x142b56a40
// src: PC_PDB_2019 0x1429a9bc0: bDisableDuplicateReferenceCheck_G. One definition, two functions: its dynamic initializer 0x1429a9bc0 and its atexit
// destructor 0x142b56a40.
SettingT<INISettingCollection> bDisableDuplicateReferenceCheck_G("bDisableDuplicateReferenceCheck:General", true);

// @f4 0x142b56a80
namespace ns_atexit_bFileCheckModelCollision {
// src: PC_PDB_2019 0x1429a9c20: bFileCheckModelCollision. One definition, two functions: its dynamic initializer 0x1429a9c20 and its atexit
// destructor 0x142b56a80.
SettingT<INISettingCollection> bFileCheckModelCollision("bFileCheckModelCollision:TestAllCells", false);
}   // namespace ns_atexit_bFileCheckModelCollision

// @f4 0x142b56ac0
// src: PC_PDB_2019 0x1429a9c80: bFileGoneMessage. One definition, two functions: its dynamic initializer 0x1429a9c80 and its atexit
// destructor 0x142b56ac0.
SettingT<INISettingCollection> bFileGoneMessage("bFileGoneMessage:TestAllCells", true);

// @f4 0x142b56b00
namespace ns_atexit_bFileNeededMessage {
// src: PC_PDB_2019 0x1429a9ce0: bFileNeededMessage. One definition, two functions: its dynamic initializer 0x1429a9ce0 and its atexit
// destructor 0x142b56b00.
SettingT<INISettingCollection> bFileNeededMessage("bFileNeededMessage:TestAllCells", true);
}   // namespace ns_atexit_bFileNeededMessage

// @f4 0x142b56b40
// src: PC_PDB_2019 0x1429a9d40: bFileShowIcons. One definition, two functions: its dynamic initializer 0x1429a9d40 and its atexit
// destructor 0x142b56b40.
SettingT<INISettingCollection> bFileShowIcons("bFileShowIcons:TestAllCells", true);

// @f4 0x142b56b80
namespace ns_atexit_bFileShowTextures {
// src: PC_PDB_2019 0x1429a9da0: bFileShowTextures. One definition, two functions: its dynamic initializer 0x1429a9da0 and its atexit
// destructor 0x142b56b80.
SettingT<INISettingCollection> bFileShowTextures("bFileShowTextures:TestAllCells", true);
}   // namespace ns_atexit_bFileShowTextures

// @f4 0x142b56bc0
// src: PC_PDB_2019 0x1429a9e00: bFileSkipIconChecks. One definition, two functions: its dynamic initializer 0x1429a9e00 and its atexit
// destructor 0x142b56bc0.
SettingT<INISettingCollection> bFileSkipIconChecks("bFileSkipIconChecks:TestAllCells", false);

// @f4 0x142b56c00
namespace ns_atexit_bFileSkipModelChecks {
// src: PC_PDB_2019 0x1429a9e60: bFileSkipModelChecks. One definition, two functions: its dynamic initializer 0x1429a9e60 and its atexit
// destructor 0x142b56c00.
SettingT<INISettingCollection> bFileSkipModelChecks("bFileSkipModelChecks:TestAllCells", false);
}   // namespace ns_atexit_bFileSkipModelChecks

// @f4 0x142b56c40
// src: PC_PDB_2019 0x1429a9ec0: bFileTestLoad. One definition, two functions: its dynamic initializer 0x1429a9ec0 and its atexit
// destructor 0x142b56c40.
SettingT<INISettingCollection> bFileTestLoad("bFileTestLoad:TestAllCells", false);

// @f4 0x142b56c80
namespace ns_atexit_bFileUnusedObject {
// src: PC_PDB_2019 0x1429a9f20: bFileUnusedObject. One definition, two functions: its dynamic initializer 0x1429a9f20 and its atexit
// destructor 0x142b56c80.
SettingT<INISettingCollection> bFileUnusedObject("bFileUnusedObject:TestAllCells", false);
}   // namespace ns_atexit_bFileUnusedObject

// @f4 0x142b56cc0
// src: PC_PDB_2019 0x1429a9f80: bKeepPlugin. One definition, two functions: its dynamic initializer 0x1429a9f80 and its atexit
// destructor 0x142b56cc0.
SettingT<INISettingCollection> bKeepPlugin("bKeepPluginWhenMerging:General", false);

// @f4 0x142b56d00
namespace ns_atexit_bLoadTheMap {
// src: PC_PDB_2019 0x1429a9fe0: bLoadTheMap. One definition, two functions: its dynamic initializer 0x1429a9fe0 and its atexit
// destructor 0x142b56d00.
SettingT<INISettingCollection> bLoadTheMap("bCreate Maps Enable:General", false);
}   // namespace ns_atexit_bLoadTheMap

// @f4 0x142b56d80
// src: PC_PDB_2019 0x1429aa140: iUpdateESMVersion. One definition, two functions: its dynamic initializer 0x1429aa140 and its atexit
// destructor 0x142b56d80.
SettingT<GameSettingCollection> iUpdateESMVersion("iUpdateESMVersion", 0);

// @f4 0x142b56df0
namespace ns_atexit_sDLCDefaultVoiceSuffix {
// src: PC_PDB_2019 0x1429aa1d0: sDLCDefaultVoiceSuffix. One definition, two functions: its dynamic initializer 0x1429aa1d0 and its atexit
// destructor 0x142b56df0.
SettingT<INISettingCollection> sDLCDefaultVoiceSuffix("sDLCDefaultVoiceSuffix:Archive", "en");
}   // namespace ns_atexit_sDLCDefaultVoiceSuffix

// @f4 0x142b56e40
// src: PC_PDB_2019 0x1429aa260: sGMMismatch. One definition, two functions: its dynamic initializer 0x1429aa260 and its atexit
// destructor 0x142b56e40.
SettingT<INISettingCollection> sGMMismatch("sGeneralMasterMismatchWarning:GeneralWarnings", "One or more plugins could not find the correct versions of the master files they depend on. Errors may occur during load or game play. Check the \"Warnings.txt\" file for more information.\015\n");

// @f4 0x142b56e80
namespace ns_atexit_sLocalMasterPath {
// src: PC_PDB_2019 0x1429aa2c0: sLocalMasterPath. One definition, two functions: its dynamic initializer 0x1429aa2c0 and its atexit
// destructor 0x142b56e80.
SettingT<INISettingCollection> sLocalMasterPath("sLocalMasterPath:General", "Data\\");
}   // namespace ns_atexit_sLocalMasterPath

// @f4 0x142b56ec0
// src: PC_PDB_2019 0x1429aa320: sLocalSavePath. One definition, two functions: its dynamic initializer 0x1429aa320 and its atexit
// destructor 0x142b56ec0.
SettingT<INISettingCollection> sLocalSavePath("sLocalSavePath:General", "Saves\\");

// @f4 0x142b56f00
namespace ns_atexit_sMasterMismatch {
// src: PC_PDB_2019 0x1429aa380: sMasterMismatch. One definition, two functions: its dynamic initializer 0x1429aa380 and its atexit
// destructor 0x142b56f00.
SettingT<INISettingCollection> sMasterMismatch("sMasterMismatchWarning:GeneralWarnings", "One of the files that \"%s\" is dependent on has changed since the last save.");
}   // namespace ns_atexit_sMasterMismatch

// @f4 0x142b56f40
// src: PC_PDB_2019 0x1429aa3e0: sResourcePrefixList. One definition, two functions: its dynamic initializer 0x1429aa3e0 and its atexit
// destructor 0x142b56f40.
SettingT<INISettingCollection> sResourcePrefixList("sResourcePrefixList:Archive", "TEXTURES\\, MESHES\\, FACEGEN\\, INTERFACE\\ , MUSIC\\, SOUND\\, SCRIPTS\\, MAXHEIGHTS\\, VIS\\, GRASS\\, STRINGS\\, MATERIALS\\, LODSETTINGS\\, MISC\\, SHADERSFX\\, PROGRAMS\\");
