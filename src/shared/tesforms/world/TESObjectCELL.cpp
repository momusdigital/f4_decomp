// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include <string.h>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include <new>
#include "shared/AlwaysMatch.h"
#include "shared/BGSMovableStatic.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Filter.h"
#include "shared/FixedString.h"
#include "shared/ManagedObject.h"
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/RefCounted.h"
#include "shared/Shape.h"
#include "shared/Walker.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/BSTArrayIterator.h"
#include "fields/TESObjectCELL.h"
#include "fields/EXTERIOR_DATA.h"
#include "NiAVObject.h"
#include "types/BGSLightingTemplate.h"
#include "types/NiNode.h"
#include "types/NiRTTI.h"
#include "types/Main.h"
#include "types/LOADED_CELL_DATA.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSLoadedReferenceCollection.h"
#include "types/BGSObjectVisibilityManager.h"
#include "types/ExtraDataList.h"
#include "shared/HandleManager.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiCamera.h"
#include "types/TESObjectLAND.h"
#include "types/NavMeshArray.h"
#include "types/ImageSpaceData.h"
#include "types/TESObjectCELL.h"
#include "types/NavMeshObstacleManager.h"
#include "types/EXTERIOR_DATA.h"
#include "shared/QueuedFile.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x1403ac1f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCELL_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCELL_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCELL_lambda_3917b636_operator_call

// @f4 0x1403ac240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectCELL_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectCELL_lambda_4b841932_operator_call

// @f4 0x1403ac2b0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESObjectCELL_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1403ac310  bsmain/Setting.h:728
// Object that judges items one at a time.
class ItemTester
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(void* item);
};

// Whether a visit should go on to the next item.
enum VisitControl
{
    kVisitStop = 0,
    kVisitContinue = 1
};

// Visitor that ANDs the tester's verdict on every item into a shared flag.
struct AllItemsPassVisitor
{
    bool* allPass;        // 0x00
    ItemTester* tester;   // 0x08

    VisitControl TESObjectCELL_lambda_8070c6ed_operator_call(void* context, void* item);
};

// Folds the verdict for one item into the flag and keeps visiting.
VisitControl AllItemsPassVisitor::TESObjectCELL_lambda_8070c6ed_operator_call(void* context, void* item)
{
    if (item)
        *allPass &= tester->Test(item);
    return kVisitContinue;
}

// @f4 0x1403ac350  shared/tesforms/world/TESObjectCELL.cpp:544
namespace ns_CELLJobs_AnimatedRefJobData_ctor {
// addr: 0x1403ac350
// src: reasoned

struct NiObject {
    virtual ~NiObject();
    volatile long m_uiRefCount;
};

struct BSXFlags {
    uint8_t pad00[0x18];
    uint32_t iFlags;
};

template <class T>
struct NiPointer {
    T* m_pObject;
    NiPointer(T* p) : m_pObject(p) {
        if (m_pObject) {
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
        }
    }
};

struct BSPointerHandle {
    uint32_t iBits;
    BSPointerHandle(const BSPointerHandle& other) : iBits(other.iBits) {}
};

BSXFlags* BSXFlags_Find(void* apObj);

struct AnimatedRefJobData {
    NiPointer<NiObject> sp3D;
    BSPointerHandle hRef;
    float fTime;
    uint32_t uiFlags;
    bool bAllowTransformUpdates;
    AnimatedRefJobData(float afTime, BSPointerHandle aHandle, NiObject* ap3D, bool abAllowTransformUpdates);
};

AnimatedRefJobData::AnimatedRefJobData(
    float afTime,
    BSPointerHandle aHandle,
    NiObject* ap3D,
    bool abAllowTransformUpdates)
    : sp3D(ap3D), hRef(aHandle), fTime(afTime), uiFlags(0), bAllowTransformUpdates(abAllowTransformUpdates)
{
    if (!bAllowTransformUpdates) {
        BSXFlags* pFlags = BSXFlags_Find(ap3D);
        bAllowTransformUpdates = pFlags && (bool)((pFlags->iFlags >> 8) & 1);
    }
}
}   // namespace ns_CELLJobs_AnimatedRefJobData_ctor

// @f4 0x1403ac480  shared/tesforms/world/TESObjectCELL.cpp:1014
namespace ns_CELLJobs_Clear {
struct Object;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};


extern int CELLJobs_AnimatedRefJobDataA_iSize;
extern void* CELLJobs_AnimatedRefJobDataA;
void BSTArrayHeapAllocator_Deallocate(void*);

void CELLJobs_Clear(bool abFreeMemory)
{
    Object* value7 = (Object*)CELLJobs_AnimatedRefJobDataA;
    if (CELLJobs_AnimatedRefJobDataA != 0)
    {
        Object* value6 = (Object*)CELLJobs_AnimatedRefJobDataA;
        if (CELLJobs_AnimatedRefJobDataA_iSize != 0)
        {
            void* value = CELLJobs_AnimatedRefJobDataA;
            int value2 = CELLJobs_AnimatedRefJobDataA_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(&CELLJobs_AnimatedRefJobDataA);
        }
        CELLJobs_AnimatedRefJobDataA_iSize = 0;
        value7 = value6;
    }
}
}   // namespace ns_CELLJobs_Clear

// @f4 0x1403acae0  shared/tesforms/world/TESObjectCELL.cpp:707
namespace ns_CELLJobs_GetJobData {
// One 24-byte entry of a dynamically allocated table.
struct AnimatedRefJobData {
    void* sp3D;
    void* unk08;
    void* unk10;
};

extern AnimatedRefJobData* CELLJobs_AnimatedRefJobDataA;

// Returns the table entry at the index.
AnimatedRefJobData* CELLJobs_GetJobData(uint32_t aIndex)
{
    return &CELLJobs_AnimatedRefJobDataA[aIndex];
}
}   // namespace ns_CELLJobs_GetJobData

// @f4 0x1403acb00  shared/tesforms/world/TESObjectCELL.cpp:1217
namespace ns_EXTERIOR_DATA_operator_assign {
struct Source
{
    int32_t unknown000;
    int32_t unknown004;
    uint8_t unknown008;
};

struct Destination
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008[0x14];
    float unknown01c;
    float unknown020;
    uint8_t unknown024;
};

Destination* EXTERIOR_DATA_operator_assign(Destination* object, const Source* arData)
{
    object->unknown000 = arData->unknown000;
    object->unknown004 = arData->unknown004;
    object->unknown01c = (float)(arData->unknown000 << 0xc);
    object->unknown020 = (float)(arData->unknown004 << 0xc);
    object->unknown024 = arData->unknown008;
    return object;
}
}   // namespace ns_EXTERIOR_DATA_operator_assign

// @f4 0x1403acb40  shared/tesforms/world/TESObjectCELL.cpp:1030
namespace ns_EXTERIOR_DATA_dtor {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BGSTerrainVisibilityData_dtor(uint64_t);

void EXTERIOR_DATA_dtor(int64_t self)

{
  uint64_t pMaxHeightData2;
  int64_t pLODVisData2;

  pMaxHeightData2 = *(uint64_t *)&((fields::EXTERIOR_DATA *)self)->pMaxHeightData;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(pMaxHeightData2),(uint64_t)(0));
  pLODVisData2 = *(int64_t *)&((fields::EXTERIOR_DATA *)self)->pLODVisData;
  if (pLODVisData2 != 0) {
    BGSTerrainVisibilityData_dtor((uint64_t)(pLODVisData2));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(pLODVisData2),(uint64_t)(0));
  }
  return;
}
}   // namespace ns_EXTERIOR_DATA_dtor

// @f4 0x1403acbd0  shared/tesforms/world/TESObjectCELL.cpp:1043
namespace ns_TESObjectCELL_ctor {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char BSTScatterTableKernel_deadbeef_BGSWaterCollisionManager[];
void MemoryManager_UpdateInitState(void* mgr, unsigned int* fence) throw();
void* MemoryManager_Allocate(void* mgr, unsigned long long size, unsigned int align, bool aligned) throw();
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();
void BSTArrayBase_ctor(BSTArrayBase* self) throw();

class TESForm {
public:
    TESForm() throw();
    virtual ~TESForm();
    virtual void GetFormComponentType();
    void SetInitialized(bool abValue) throw();
    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1B[5];
};

class BGSLocalizedString {
public:
    BGSLocalizedString() throw();
    uint32_t uiID;
    uint32_t uiPad;
};

class TESFullName {
public:
    TESFullName() {}
    virtual ~TESFullName();
    BGSLocalizedString kFullName;
};

class ExtraDataList {
public:
    ExtraDataList() throw();
    static void* operator new(size_t aiSize) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, aiSize, 0, false);
    }
    static void operator delete(void*) {}
    volatile long uiRefCount;
    uint8_t pad[0x24];
};

template <class T> struct SmartPtr {
    T* ptr;
    SmartPtr() throw() : ptr(0) {}
    SmartPtr(T* p) throw() : ptr(p) { if (p) _InterlockedIncrement(&p->uiRefCount); }
};

struct CellSpinLock {
    BSSpinLock lock;
    CellSpinLock() throw()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
        lock;
    }
};

struct CellRefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    CellRefArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct CellWaterSet {
    uint64_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    uint32_t uiPad1;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    CellWaterSet() throw() : uiFreeCount(0), uiFreeIdx(0), uiPad1(0), pSentinel(BSTScatterTableKernel_deadbeef_BGSWaterCollisionManager), pEntries(0) {}
};

struct CellVisHandle {
    void* pEntry;
    CellVisHandle() throw() : pEntry(0) {}
};

class INTERIOR_DATA;
class TESObjectLAND;
class NavMeshArray;
class LOADED_CELL_DATA;
class BGSLightingTemplate;
class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESObjectCELL() throw();

    CellSpinLock GrassCreateLock;
    CellSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    SmartPtr<ExtraDataList> spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    CellRefArray ReferencesA;
    SmartPtr<ExtraDataList> spAutoWater;
    CellWaterSet WaterSet;
    CellSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    CellVisHandle hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

// src: PC_PDB_2019 0x1403acbd0
TESObjectCELL::TESObjectCELL() throw()
    : spExtraList(new ExtraDataList())
{
    sCellFlags = 0;
    sCellGameFlags = 0;
    cCellState = 0;
    bAutoWaterLoaded = false;
    pLightingTemplate = 0;
    pCellData = 0;
    pCellLand = 0;
    fWaterHeight = FLT_MAX;
    pNavMeshes = 0;
    cFormType = 0x3f;
    pWorldSpace = 0;
    usVisCalcDate = 0;
    usPreCombineDate = 0;
    RootVisibilityCellID = 0xffffffff;
    pLoadedData = 0;
    bCellDetached = false;
    SetInitialized(true);
}
}   // namespace ns_TESObjectCELL_ctor

// @f4 0x1403ad000  shared/tesforms/world/TESObjectCELL.cpp:1178
namespace ns_TESObjectCELL_ClearData {
struct MemoryManager;

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern bool bAllowPluginPreCalcDataWipe_uValue_str;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);

inline void DeallocateMemory(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class ExtraDataList
{
public:
    void RemoveNonPersistentCellData();
};

struct EXTERIOR_DATA
{
    ~EXTERIOR_DATA();
};

void EXTERIOR_DATA_dtor(EXTERIOR_DATA* data);

struct INTERIOR_DATA;
class BGSLightingTemplate;

class TESObjectCELL
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();

    uint8_t unk08[0x38];
    uint16_t sCellFlags;                    // 0x40
    uint16_t sCellGameFlags;                // 0x42
    uint8_t cCellState;                     // 0x44
    bool bAutoWaterLoaded;                  // 0x45
    bool bCellDetached;                     // 0x46
    ExtraDataList* spExtraList;             // 0x48
    union
    {
        INTERIOR_DATA* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };                                      // 0x50
    uint8_t unk58[0xd8 - 0x58];
    BGSLightingTemplate* pLightingTemplate; // 0xd8
    uint8_t unkE0[0xec - 0xe0];
    uint16_t usVisCalcDate;                 // 0xec
    uint16_t usPreCombineDate;              // 0xee
};

// src: PC_PDB_2019 0x1403ad000
void TESObjectCELL::ClearData()
{
    AllocationContextScope scope;
    scope.Enter(0x67);

    spExtraList->RemoveNonPersistentCellData();

    if ((sCellFlags & 1) != 0)
    {
        DeallocateMemory(pCellDataInterior);
    }
    else
    {
        EXTERIOR_DATA* exterior = pCellDataExterior;
        if (exterior)
        {
            EXTERIOR_DATA_dtor(exterior);
            DeallocateMemory(exterior);
        }
    }

    pCellData = 0;
    pLightingTemplate = 0;
    if (bAllowPluginPreCalcDataWipe_uValue_str)
    {
        usVisCalcDate = 0;
        usPreCombineDate = 0;
    }

    scope.Leave();
}
}   // namespace ns_TESObjectCELL_ClearData

// @f4 0x1403ad0d0  shared/tesforms/world/TESObjectCELL.cpp:2029
namespace ns_TESObjectCELL_CreateDuplicateForm {
class TESObjectCELL;

int TESObjectCELL_CreateDuplicateForm(const TESObjectCELL*)
{
    return 0;
}
}   // namespace ns_TESObjectCELL_CreateDuplicateForm

// @f4 0x1403add10  shared/tesforms/world/TESObjectCELL.cpp:1513
namespace ns_TESObjectCELL_InitItemImpl {
struct TESObjectCELL;

class ScrapHeap;
struct BGSLoadGameBuffer
{
    void* const* vtable;
    char* Buffer_pBuffer;
    ScrapHeap* Buffer_pScrapHeap;
    uint32_t Buffer_uiSize;
    void* loadContext;
};

class TESForm;
struct BGSLoadFormData
{
    void* form;
    uint32_t uiUncompressedSize;
    TESForm* pForm;
    void* referenceTable;
    uint16_t usFlags;
    uint8_t FormInfo;
};

struct BGSLoadFormBuffer : BGSLoadGameBuffer
{
    BGSLoadFormData formState;
};

extern void* const BGSLoadFormBuffer_vftable[];
void BGSLoadGameBuffer_ctor(BGSLoadGameBuffer* buffer);
void BGSLoadFormData_ctor(BGSLoadFormData* state);
void TESObjectCELL_InitItem(TESObjectCELL* cell, BGSLoadFormBuffer* buffer);
void BGSLoadGameBuffer_dtor(BGSLoadGameBuffer* buffer);

void TESObjectCELL_InitItemImpl(TESObjectCELL* cell)
{
    BGSLoadFormBuffer lfb;
    BGSLoadGameBuffer_ctor(&lfb);
    BGSLoadFormData_ctor(&lfb.formState);
    lfb.vtable = BGSLoadFormBuffer_vftable;
    TESObjectCELL_InitItem(cell, &lfb);
    BGSLoadGameBuffer_dtor(&lfb);
}
}   // namespace ns_TESObjectCELL_InitItemImpl

// @f4 0x1403ae440  shared/tesforms/world/TESObjectCELL.cpp:2137
namespace ns_TESObjectCELL_BelongsInGroup {
struct TESObjectCELL;
struct FORM;
struct TESForm;

extern uint32_t formEnumString_2_iFormString;

bool TESForm_BelongsInGroup(TESObjectCELL* cell, FORM* group, bool allow, bool currentOnly);
bool TESForm_FormIDMatchesWithoutIndex(TESForm* form, uint32_t formID);
uint32_t TESObjectCELL_GetGroupBlockKey(TESObjectCELL* cell);
uint32_t TESObjectCELL_GetGroupSubBlockKey(TESObjectCELL* cell);

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iFormID;
};

struct TESForm {
    virtual void LocalUnk00() = 0;
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void LocalUnk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void LocalUnk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0a() = 0;
    virtual void unk0b() = 0;
    virtual void unk0c() = 0;
    virtual void unk0d() = 0;
    virtual void unk0e() = 0;
    virtual void unk0f() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void LocalUnk14() = 0;
    virtual void unk15() = 0;
    virtual void unk16() = 0;
    virtual void unk17() = 0;
    virtual void LocalUnk18() = 0;
    virtual void unk19() = 0;
    virtual void unk1a() = 0;
    virtual void unk1b() = 0;
    virtual void unk1c() = 0;
    virtual void unk1d() = 0;
    virtual void unk1e() = 0;
    virtual void unk1f() = 0;
    virtual void LocalUnk20() = 0;
    virtual void unk21() = 0;
    virtual void unk22() = 0;
    virtual void unk23() = 0;
    virtual void unk24() = 0;
    virtual void unk25() = 0;
    virtual void unk26() = 0;
    virtual void unk27() = 0;
    virtual void LocalUnk28() = 0;
    virtual void unk29() = 0;
    virtual void unk2a() = 0;
    virtual void unk2b() = 0;
    virtual void unk2c() = 0;
    virtual void unk2d() = 0;
    virtual void unk2e() = 0;
    virtual void unk2f() = 0;
    virtual void LocalUnk30() = 0;
    virtual void unk31() = 0;
    virtual void unk32() = 0;
    virtual void unk33() = 0;
    virtual void unk34() = 0;
    virtual void unk35() = 0;
    virtual void unk36() = 0;
    virtual bool matchesGroup(FORM* group, bool allow, bool currentOnly) = 0;
};

struct TESObjectCELL {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint8_t cellFlagBits;
    uint8_t unk41;
    uint64_t spExtraList;
    uint64_t pCellData;
    uint64_t pCellLand;
    uint64_t unk60;
    uint64_t pNavMeshes;
    uint64_t ReferencesA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t spAutoWater;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t WaterSet_pTerminator;
    uint64_t unkb0;
    uint64_t WaterSet_pTable;
    uint64_t kSpinLock;
    TESForm* pWorldSpace;
};

// src: PC_PDB_2019 0x1403ae440
bool TESObjectCELL_BelongsInGroup(TESObjectCELL* cell, FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;

    if (apGroupFORM != 0 && apGroupFORM->form == formEnumString_2_iFormString)
    {
        uint8_t cellFlag = cell->cellFlagBits & 1;
        TESForm* related = cellFlag ? 0 : cell->pWorldSpace;

        switch (apGroupFORM->iFormID)
        {
        case 0:
            if (!abAllowParentGroups)
                break;
            if (cellFlag)
                result = TESForm_BelongsInGroup(cell, apGroupFORM, abAllowParentGroups, abCurrentOnly);
            else
                result = related->matchesGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            break;
        case 1:
            if (cellFlag)
                break;
            if (!TESForm_FormIDMatchesWithoutIndex(related, apGroupFORM->flags))
                break;
            if (abAllowParentGroups || (cell->iFormFlags & 0x400))
                result = true;
            break;
        case 2:
        case 4:
            if (!(cell->iFormFlags & 0x400) && abAllowParentGroups && apGroupFORM->flags == TESObjectCELL_GetGroupBlockKey(cell))
                result = true;
            break;
        case 3:
        case 5:
            if (!(cell->iFormFlags & 0x400))
            {
                if (apGroupFORM->flags == TESObjectCELL_GetGroupSubBlockKey(cell))
                    result = true;
            }
            break;
        }
    }

    return result;
}
}   // namespace ns_TESObjectCELL_BelongsInGroup

// @f4 0x1403ae580  shared/tesforms/world/TESObjectCELL.cpp:2209
namespace ns_TESObjectCELL_CreateGroupData {
extern uint32_t formEnumString_2_iFormString;
extern uint32_t formEnumString_74_iFormString;
extern uint32_t formEnumString_63_iFormString;

struct CellKey {
    uint32_t formID;    // 0x00
    uint32_t unk04;     // 0x04
    uint32_t id;        // 0x08
    uint32_t type;      // 0x0c
    uint32_t unk10;     // 0x10
};

struct TESWorldSpace {
    char pad00[0x14];
    uint32_t id;        // 0x14
};

class TESObjectCELL {   // src: RTTI (owner of virtual slot 56)
public:
    void CreateGroupData(CellKey* out, const CellKey* in);
    uint32_t TESObjectCELL_GetGroupBlockKey();
    uint32_t TESObjectCELL_GetGroupSubBlockKey();

    bool IsInterior() const { return (cellFlags & 1) != 0; }
    TESWorldSpace* GetExterior() const { return IsInterior() ? 0 : exterior; }

    char pad00[0x10];
    uint32_t formFlags;     // 0x10
    char pad14[0x40 - 0x14];
    uint16_t cellFlags;     // 0x40
    char pad42[0xc8 - 0x42];
    TESWorldSpace* exterior;   // 0xc8
};

void TESObjectCELL::CreateGroupData(CellKey* apOutGroupFORM, const CellKey* apParentGroup) {
    if (!apOutGroupFORM)
        return;
    apOutGroupFORM->formID = 0;
    if (!IsInterior()) {
        if (!apParentGroup)
            return;
        switch (apParentGroup->type) {
        case 0:
            if (apParentGroup->id == formEnumString_74_iFormString) {
                apOutGroupFORM->formID = formEnumString_2_iFormString;
                apOutGroupFORM->type = 1;
                apOutGroupFORM->id = GetExterior()->id;
                apOutGroupFORM->unk04 = 0;
                apOutGroupFORM->unk10 = 0;
            }
            break;
        case 1:
            if (apParentGroup->id == GetExterior()->id && !(formFlags & 0x400)) {
                apOutGroupFORM->formID = formEnumString_2_iFormString;
                apOutGroupFORM->type = 4;
                apOutGroupFORM->id = TESObjectCELL_GetGroupBlockKey();
                apOutGroupFORM->unk04 = 0;
                apOutGroupFORM->unk10 = 0;
            }
            break;
        case 4:
            if (apParentGroup->id == TESObjectCELL_GetGroupBlockKey() && !(formFlags & 0x400)) {
                apOutGroupFORM->formID = formEnumString_2_iFormString;
                apOutGroupFORM->type = 5;
                apOutGroupFORM->id = TESObjectCELL_GetGroupSubBlockKey();
                apOutGroupFORM->unk04 = 0;
                apOutGroupFORM->unk10 = 0;
            }
            break;
        }
    } else if (!apParentGroup) {
        apOutGroupFORM->formID = formEnumString_2_iFormString;
        apOutGroupFORM->type = 0;
        apOutGroupFORM->id = formEnumString_63_iFormString;
        apOutGroupFORM->unk04 = 0;
        apOutGroupFORM->unk10 = 0;
    } else {
        switch (apParentGroup->type) {
        case 0:
            if (apParentGroup->id == formEnumString_63_iFormString) {
                apOutGroupFORM->formID = formEnumString_2_iFormString;
                apOutGroupFORM->type = 2;
                apOutGroupFORM->id = TESObjectCELL_GetGroupBlockKey();
                apOutGroupFORM->unk04 = 0;
                apOutGroupFORM->unk10 = 0;
            }
            break;
        case 2:
            if (apParentGroup->id == TESObjectCELL_GetGroupBlockKey()) {
                apOutGroupFORM->formID = formEnumString_2_iFormString;
                apOutGroupFORM->type = 3;
                apOutGroupFORM->id = TESObjectCELL_GetGroupSubBlockKey();
                apOutGroupFORM->unk04 = 0;
                apOutGroupFORM->unk10 = 0;
            }
            break;
        }
    }
}
}   // namespace ns_TESObjectCELL_CreateGroupData

// @f4 0x1403ae720  shared/tesforms/world/TESObjectCELL.cpp:2407
namespace ns_TESObjectCELL_GetGroupBlockKey {
struct TESFile;
struct TESObjectCELL;

TESFile* TESForm_GetFile(TESObjectCELL* form, int index);
bool TESFile_GetSmallFile(TESFile* file);

struct EXTERIOR_DATA
{
    int32_t iCellX;
    int32_t iCellY;
};

class TESFileArray;
struct TESObjectCELL
{
    void* vtable;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint64_t unk18;
    void* fullNameVtable;
    void* fullName;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t cellFlags;
    uint16_t sCellGameFlags;
    uint32_t unk44;
    uint64_t spExtraList_pPtr;
    EXTERIOR_DATA* coordinates;

    uint32_t TESObjectCELL_GetGroupBlockKey();
};

// Exterior cells: the grid coordinates divided by 32, packed as x in the high word and y in the low word.
// Interior cells: the form index within its file (12 bits for small files, 24 otherwise) modulo 10.
uint32_t TESObjectCELL::TESObjectCELL_GetGroupBlockKey()
{
    if (!(cellFlags & 1)) {
        int32_t x;
        int32_t y;
        if (coordinates) {
            x = coordinates->iCellX;
            y = coordinates->iCellY;
        } else {
            x = 0;
            y = 0;
        }
        return ((uint32_t)(int16_t)(x >> 5) << 16) | (uint16_t)(y >> 5);
    }
    uint32_t mask = (TESForm_GetFile(this, 0) && TESFile_GetSmallFile(TESForm_GetFile(this, 0))) ? 0xFFF : 0xFFFFFF;
    return (formID & mask) % 10;
}
}   // namespace ns_TESObjectCELL_GetGroupBlockKey

// @f4 0x1403ae7b0  shared/tesforms/world/TESObjectCELL.cpp:2431
namespace ns_TESObjectCELL_GetGroupSubBlockKey {
// Packs a form's grid position, or (for forms stored in a plugin) derives a small digit from its id.

class TESFile;

class TESForm {
public:
    virtual void Unknown00();
    TESFile* GetFile(int index);
    uint32_t unknown_08[3];
    uint32_t formID;                // 0x14
    char     unknown_18[0x28];
    uint8_t  flags;                 // 0x40
    char     unknown_41[0xf];
    int32_t* position;              // 0x50
};

bool TESFile_GetSmallFile(TESFile* file);

int32_t TESObjectCELL_GetGroupSubBlockKey(TESForm* form)
{
    if (!(form->flags & 1))
    {
        int32_t x;
        int32_t y;
        if (form->position)
        {
            x = form->position[0];
            y = form->position[1];
        }
        else
        {
            x = 0;
            y = 0;
        }
        return ((int16_t)(x >> 3) << 16) | (uint16_t)(y >> 3);
    }
    uint32_t mask;
    if (form->GetFile(0) && TESFile_GetSmallFile(form->GetFile(0)))
        mask = 0xfff;
    else
        mask = 0xffffff;
    uint32_t id = form->formID & mask;
    return (id % 100) / 10;
}
}   // namespace ns_TESObjectCELL_GetGroupSubBlockKey

// @f4 0x1403ae840  shared/tesforms/world/TESObjectCELL.cpp:2456
// src: groups signed cell coordinates in 32-cell intervals and packs the resulting pair.
uint32_t PackCellBlockCoordinates(int x, int y)
{
    int16_t column = static_cast<int16_t>(x >> 5);
    uint16_t row = static_cast<uint16_t>(y >> 5);
    return (static_cast<uint32_t>(column) << 16) | row;
}

// @f4 0x1403ae860  shared/tesforms/world/TESObjectCELL.cpp:2471
// src: groups signed cell coordinates in 8-cell intervals and packs the resulting pair.
uint32_t PackCellSubBlockCoordinates(int x, int y)
{
    int16_t column = static_cast<int16_t>(x >> 3);
    uint16_t row = static_cast<uint16_t>(y >> 3);
    return (static_cast<uint32_t>(column) << 16) | row;
}

// @f4 0x1403aef00  shared/tesforms/world/TESObjectCELL.cpp:10816
namespace ns_TESObjectCELL_RunReferenceMovement {
struct TESObjectCELL;
struct LOADED_CELL_DATA;
class UpdateParameters;
typedef uint32_t ReferenceHandle;

extern float appTimer_fDelta;

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

struct CellReferenceVisitor
{
    TESObjectCELL* cell;
    float* distance;
    UpdateParameters* parameters;
};

VisitResult TESObjectCELL_lambda_ecfda5c3_operator_call(CellReferenceVisitor* visitor, const ReferenceHandle* reference, bool* erase);
void BSTArrayBase_MoveItems(uint32_t* count, ReferenceHandle* entries, uint32_t index,
                   uint32_t end, uint32_t shift, uint32_t elementSize);

struct HandleIterator
{
    ReferenceHandle* current;

    explicit HandleIterator(ReferenceHandle* reference) throw() : current(reference) {}
    ~HandleIterator() throw() {}
    bool operator!=(const HandleIterator& other) const throw() { return current != other.current; }
};

struct HandleArray
{
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    __forceinline ReferenceHandle* At(uint32_t index)
    {
        if (!count)
            return 0;
        return entries + index;
    }

    __forceinline ReferenceHandle* Erase(const HandleIterator& iterator) throw()
    {
        uint32_t index = static_cast<uint32_t>(iterator.current - entries);
        const uint32_t tail = count - index - 1;
        const uint32_t shift = tail < 1 ? tail : 1;
        BSTArrayBase_MoveItems(&count, entries, index, count - shift, shift, sizeof(*entries));
        --count;
        return At(index);
    }
};


struct BSSpinLock
{
    uint32_t OwningThread;
    uint32_t uiLockCount;
};

struct CellReferenceArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorPadding;
    uint32_t count;
};

struct CellWaterSet
{
    uint64_t tableReserved;
    uint32_t hashReserved;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t lastFreeSlot;
    const void* chainEnd;
    uint64_t allocatorReserved;
    void* entries;
};

class TESFileArray;
class ExtraDataList;
class INTERIOR_DATA;
class TESObjectLAND;
class NavMeshArray;
struct TESObjectCELL
{
    void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    void* fullNameVtable;
    const char* strFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    CellReferenceArray ReferencesA;
    void* spAutoWater;
    CellWaterSet WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    void RunReferenceMovement(UpdateParameters* parameters);
};

static_assert(offsetof(TESObjectCELL, cCellState) == 0x44, "cell state offset");
static_assert(offsetof(TESObjectCELL, pLoadedData) == 0xd0, "loaded data offset");

struct LOADED_CELL_DATA
{
    __forceinline HandleArray& UpdateHandles()
    {
        return *reinterpret_cast<HandleArray*>(reinterpret_cast<char*>(this) + 0x120);
    }
};

void TESObjectCELL::RunReferenceMovement(UpdateParameters* arOutRefsToMoveToNewSpacesA)
{
    bool erase;

    const uint8_t attachedState = 8;
    if (cCellState == attachedState)
    {
        LOADED_CELL_DATA* loadedData = pLoadedData;
        if (loadedData)
        {
            float fdeltaTime = appTimer_fDelta;
            CellReferenceVisitor visitor = { this, &fdeltaTime, arOutRefsToMoveToNewSpacesA };
            HandleArray& references = loadedData->UpdateHandles();
            HandleIterator iterator(references.At(0));
            VisitResult result = Continue;

            while (iterator != HandleIterator(references.At(references.count)) && result == Continue)
            {
                erase = false;
                result = TESObjectCELL_lambda_ecfda5c3_operator_call(&visitor, iterator.current, &erase);
                if (erase)
                    iterator.current = references.Erase(iterator);
                else
                    ++iterator.current;
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_RunReferenceMovement

// @f4 0x1403af3f0  shared/tesforms/world/TESObjectCELL.cpp:9431
struct Ctx {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x07];
    void* child;
};

extern char* TESObjectCELL_sDefaultCellName_uValue_str;
extern char str_empty;

void* ExtraDataList_GetEditorID(void* object);

char* TESObjectCELL_GetFormEditorID(Ctx* ctx)
{
    if (ExtraDataList_GetEditorID(ctx->child) != 0)
        return (char*)ExtraDataList_GetEditorID(ctx->child);

    if (!(ctx->flags & 1))
        return TESObjectCELL_sDefaultCellName_uValue_str;
    return &str_empty;
}

// @f4 0x1403af4a0  shared/tesforms/world/TESObjectCELL.cpp:9409
uint8_t TESObjectCELL_GetPersistentCell(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}

// @f4 0x1403af4b0  shared/tesforms/world/TESObjectCELL.cpp:9419
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x400;
    } else {
        fields[4] &= ~0x400;
    }
}

// @f4 0x1403af4d0  shared/tesforms/world/TESObjectCELL.cpp:7508
namespace ns_TESObjectCELL_GetLocation {
class TESFileArray;
class TESForm;
class BGSLocation;
struct BGSEncounterZone
{
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    TESForm* Data_pZoneOwner;
    BGSLocation* Data_pLocation;
};

struct LOADED_CELL_DATA
{
    uint64_t unk00[0x3e];
    BGSEncounterZone* pEncounterZone;
};

class ExtraDataList;
struct TESObjectCELL
{
    uint64_t unk00[8];
    uint8_t flag40;
    uint8_t unk41[7];
    ExtraDataList* spExtraList;
    uint64_t unk50[15];
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    void* GetLocation();
};

extern void* BGSEncounterZone_pNoZone;

BGSEncounterZone* TESObjectCELL_CalculateEncounterZone(TESObjectCELL* owner);
void* ExtraDataList_GetLocation(void* arg);
void* TESWorldSpace_GetLocation(void* arg);

void*TESObjectCELL::GetLocation()
{
    BGSEncounterZone* target = pLoadedData ? pLoadedData->pEncounterZone : TESObjectCELL_CalculateEncounterZone(this);

    if (target != 0 && target != BGSEncounterZone_pNoZone && target->Data_pLocation != 0)
        return target->Data_pLocation;

    void* result = ExtraDataList_GetLocation(spExtraList);
    if (result == 0 && (flag40 & 1) == 0) {
        void* other = pWorldSpace;
        if (other != 0)
            return TESWorldSpace_GetLocation(other);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_GetLocation

// @f4 0x1403af540  shared/tesforms/world/TESObjectCELL.cpp:9326
namespace ns_TESObjectCELL_SetLowestProcessToMiddleLow {
// src: modding community, reference-counted handle subobject
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long handleRefCount;
};

// src: RTTI and primary vtable
class TESForm {
public:
    virtual void UnknownVirtual000();
    virtual void UnknownVirtual001();
    virtual void UnknownVirtual002();
    virtual void UnknownVirtual003();
    virtual void UnknownVirtual004();
    virtual void UnknownVirtual005();
    virtual void UnknownVirtual006();
    virtual void UnknownVirtual007();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual009();
    virtual void UnknownVirtual00A();
    virtual void UnknownVirtual00B();
    virtual void UnknownVirtual00C();
    virtual void UnknownVirtual00D();
    virtual void UnknownVirtual00E();
    virtual void UnknownVirtual00F();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual011();
    virtual void UnknownVirtual012();
    virtual void UnknownVirtual013();
    virtual void UnknownVirtual014();
    virtual void UnknownVirtual015();
    virtual void UnknownVirtual016();
    virtual void UnknownVirtual017();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual019();
    virtual void UnknownVirtual01A();
    virtual void UnknownVirtual01B();
    virtual void UnknownVirtual01C();
    virtual void UnknownVirtual01D();
    virtual void UnknownVirtual01E();
    virtual void UnknownVirtual01F();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual021();
    virtual void UnknownVirtual022();
    virtual void UnknownVirtual023();
    virtual void UnknownVirtual024();
    virtual void UnknownVirtual025();
    virtual void UnknownVirtual026();
    virtual void UnknownVirtual027();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual029();
    virtual void UnknownVirtual02A();
    virtual void UnknownVirtual02B();
    virtual void UnknownVirtual02C();
    virtual void UnknownVirtual02D();
    virtual void UnknownVirtual02E();
    virtual void UnknownVirtual02F();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual031();
    virtual void UnknownVirtual032();
    virtual void UnknownVirtual033();
    virtual void UnknownVirtual034();
    virtual void UnknownVirtual035();
    virtual void UnknownVirtual036();
    virtual void UnknownVirtual037();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual039();
    virtual void UnknownVirtual03A();
    virtual void UnknownVirtual03B();
    virtual void UnknownVirtual03C();
    virtual void UnknownVirtual03D();
    virtual void UnknownVirtual03E();
    virtual void UnknownVirtual03F();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual041();
    virtual void UnknownVirtual042();
    virtual void UnknownVirtual043();
    virtual void UnknownVirtual044();
    virtual void UnknownVirtual045();
    virtual void UnknownVirtual046();
    virtual void UnknownVirtual047();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual049();
    uint64_t SourceFiles_pArray;
    uint64_t unknown10;
    uint64_t unknown18;
};

// src: RTTI and primary vtable, with a reasoned name for the cell callback
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void UnknownVirtual04A();
    virtual void UnknownVirtual04B();
    virtual void UnknownVirtual04C();
    virtual void UnknownVirtual04D();
    virtual void UnknownVirtual04E();
    virtual void UnknownVirtual04F();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual051();
    virtual void UnknownVirtual052();
    virtual void UnknownVirtual053();
    virtual void UnknownVirtual054();
    virtual void UnknownVirtual055();
    virtual void UnknownVirtual056();
    virtual void UnknownVirtual057();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual059();
    virtual void UnknownVirtual05A();
    virtual void UnknownVirtual05B();
    virtual void UnknownVirtual05C();
    virtual void UnknownVirtual05D();
    virtual void UnknownVirtual05E();
    virtual void UnknownVirtual05F();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual061();
    virtual void UnknownVirtual062();
    virtual void UnknownVirtual063();
    virtual void UnknownVirtual064();
    virtual void UnknownVirtual065();
    virtual void UnknownVirtual066();
    virtual void UnknownVirtual067();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual069();
    virtual void UnknownVirtual06A();
    virtual void UnknownVirtual06B();
    virtual void UnknownVirtual06C();
    virtual void UnknownVirtual06D();
    virtual void UnknownVirtual06E();
    virtual void UnknownVirtual06F();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual071();
    virtual void UnknownVirtual072();
    virtual void UnknownVirtual073();
    virtual void UnknownVirtual074();
    virtual void UnknownVirtual075();
    virtual void UnknownVirtual076();
    virtual void UnknownVirtual077();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual079();
    virtual void UnknownVirtual07A();
    virtual void UnknownVirtual07B();
    virtual void UnknownVirtual07C();
    virtual void UnknownVirtual07D();
    virtual void UnknownVirtual07E();
    virtual void UnknownVirtual07F();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual081();
    virtual void UnknownVirtual082();
    virtual void UnknownVirtual083();
    virtual void UnknownVirtual084();
    virtual void UnknownVirtual085();
    virtual void UnknownVirtual086();
    virtual void UnknownVirtual087();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual089();
    virtual void UnknownVirtual08A();
    virtual void UnknownVirtual08B();
    virtual void UnknownVirtual08C();
    virtual void UnknownVirtual08D();
    virtual void UnknownVirtual08E();
    virtual void UnknownVirtual08F();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual091();
    virtual void UnknownVirtual092();
    virtual void UnknownVirtual093();
    virtual void UnknownVirtual094();
    virtual void UnknownVirtual095();
    virtual void UnknownVirtual096();
    virtual void UnknownVirtual097();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual099();
    virtual void UnknownVirtual09A();
    virtual void UnknownVirtual09B();
    virtual void UnknownVirtual09C();
    virtual void UnknownVirtual09D();
    virtual void UnknownVirtual09E();
    virtual void UnknownVirtual09F();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A1();
    virtual void UnknownVirtual0A2();
    virtual void UnknownVirtual0A3();
    virtual void UnknownVirtual0A4();
    virtual void UnknownVirtual0A5();
    virtual void UnknownVirtual0A6();
    virtual void UnknownVirtual0A7();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0A9();
    virtual void UnknownVirtual0AA();
    virtual void UnknownVirtual0AB();
    virtual void UnknownVirtual0AC();
    virtual void UnknownVirtual0AD();
    virtual void UnknownVirtual0AE();
    virtual void UnknownVirtual0AF();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B1();
    virtual void UnknownVirtual0B2();
    virtual void UnknownVirtual0B3();
    virtual void UnknownVirtual0B4();
    virtual void UnknownVirtual0B5();
    virtual void UnknownVirtual0B6();
    virtual void UnknownVirtual0B7();
    virtual void UnknownVirtual0B8();
    virtual void UpdateCellState();
};


// src: RTTI for the base and reasoned name for the count-bearing extra data
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint64_t unknown10;
};

struct CellLoadExtra : BSExtraData {
    uint32_t loadCount;
};


// src: reasoned names for the extra data and its lock
struct ExtraDataList {
    uint64_t unknown00;
    BSExtraData* ExtraData_pHead;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    BSReadWriteLock lock;
};

// src: reasoned name for the cell's array of reference pointers
struct CellReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {
    TESObjectREFR* operator[](int64_t index) const
    {
        return static_cast<TESObjectREFR**>(data)[index];
    }
};

// src: reasoned name from the cell's extra data and reference array
class TESObjectCELL : public TESForm {
public:
    uint64_t unknown20;
    uint64_t strFullName_StringData_pData;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    ExtraDataList* extraData;
    uint64_t pCellDataInterior;
    uint64_t pCellLand;
    uint64_t unknown60;
    uint64_t pNavMeshes;
    CellReferenceArray references;
    uint64_t spAutoWater_pPtr;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t WaterSet_pTerminator;
    uint64_t unknownB0;
    uint64_t WaterSet_pTable;
    BSSpinLock referenceLock;

    void SetLowestProcessToMiddleLow(bool acquire);
    void CellRefLockEnter();
};

extern BSSpinLock SetLowestLock;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// src: reasoned name for the per-thread allocation context
struct ThreadAllocationState {
    uint32_t context;
};
extern __declspec(thread) ThreadAllocationState etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
CellLoadExtra* ExtraProcessMiddleLow_ctor(void* storage);
void BaseExtraList_AddExtra(BSExtraData** head, BSExtraData* entry) throw();
void BaseExtraList_RemoveExtra_BSExtraData(BSExtraData** head, BSExtraData* entry, bool destroy) throw();
BSExtraData* BaseExtraList_GetExtraData(BSExtraData** head, uint8_t type) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

struct CellExtraDataReadGuard {
    explicit CellExtraDataReadGuard(BSReadWriteLock* readLock) : lock(readLock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~CellExtraDataReadGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock* lock;
};

struct CellExtraDataWriteGuard {
    explicit CellExtraDataWriteGuard(BSReadWriteLock* writeLock) : lock(writeLock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~CellExtraDataWriteGuard()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

// src: reasoned name from the ownership and recursion count checks
inline void ReleaseCellSpinLock(BSSpinLock& lock)
{
    lock.Unlock();
}

// src: reasoned name from the cell load entry's acquisition and release
void TESObjectCELL::SetLowestProcessToMiddleLow(bool abFlag)
{
    BSSpinLock_Lock(&SetLowestLock, 0);
    ThreadAllocationState savedContext = etMemContextS;
    etMemContextS.context = 94;

    CellLoadExtra* entry;
    {
        ExtraDataList* extraData = this->extraData;
        CellExtraDataReadGuard readLock(&extraData->lock);
        entry = static_cast<CellLoadExtra*>(BaseExtraList_GetExtraData(&extraData->ExtraData_pHead, 9));
    }

    if (!entry) {
        if (!abFlag)
            goto restoreContext;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* storage = MemoryManager_Instance_cbuffer.Allocate(sizeof(CellLoadExtra), 0, false);
        entry = storage ? ExtraProcessMiddleLow_ctor(storage) : nullptr;

        {
            ExtraDataList* extraData = this->extraData;
            CellExtraDataWriteGuard writeLock(&extraData->lock);
            BaseExtraList_AddExtra(&extraData->ExtraData_pHead, entry);
        }

        CellRefLockEnter();
        int32_t index = static_cast<int32_t>(references.size) - 1;
        while (index >= 0) {
            TESObjectREFR* reference = references[index];
            if (reference) {
                _InterlockedIncrement(&reference->handleRefCount);
                reference->UpdateCellState();
                BSHandleRefObject* handle = reference;
                if ((_InterlockedDecrement(&handle->handleRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            --index;
        }

        ReleaseCellSpinLock(referenceLock);
    }

    if (entry) {
        if (abFlag)
            ++entry->loadCount;
        else
            --entry->loadCount;
        if (entry->loadCount == 0) {
            ExtraDataList* extraData = this->extraData;
            CellExtraDataWriteGuard writeLock(&extraData->lock);
            BaseExtraList_RemoveExtra_BSExtraData(&extraData->ExtraData_pHead, entry, true);
        }
    }

restoreContext:
    etMemContextS = savedContext;
    ReleaseCellSpinLock(SetLowestLock);
}
}   // namespace ns_TESObjectCELL_SetLowestProcessToMiddleLow

// @f4 0x1403af760  shared/tesforms/world/TESObjectCELL.cpp:9372
namespace ns_TESObjectCELL_GetLowestProcessMiddleLow {
extern void BSReadWriteLock_LockForRead(void* lock);
extern void BSReadWriteLock_UnlockRead(void* lock);
extern void* BaseExtraList_GetExtraData(void* list, unsigned char type);
struct ExtraDataLockGuard
{
    void* lock;
    ExtraDataLockGuard(void* value) : lock(value) { BSReadWriteLock_LockForRead(lock); }
    ~ExtraDataLockGuard() throw() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};
// src: reasoned name; checks for extra-data type 9 while holding the list lock.
bool HasLockedExtraDataType9(void* object) throw()
{
    char* data = *reinterpret_cast<char**>(static_cast<char*>(object) + 0x48);
    void* result;
    {
        ExtraDataLockGuard guard(data + 0x20);
        result = BaseExtraList_GetExtraData(data + 8, 9);
    }
    return result != 0;
}
}   // namespace ns_TESObjectCELL_GetLowestProcessMiddleLow

// @f4 0x1403af7b0  shared/tesforms/world/TESObjectCELL.cpp:4783
namespace ns_TESObjectCELL_IsActorCellOwner {
// addr: 0x1403af7b0
// src: public symbol PC_PDB_2019 0x1403af7b0
// TESObjectCELL::IsActorCellOwner(apActor): true when the acting reference, its owner, or its base owns the cell.

class TESActorBase;

class TESBoundObject
{
public:
    uint64_t unk00;             // 0x00
    uint64_t SourceFiles;             // 0x08
    unsigned int iFormFlags;    // 0x10
    unsigned int iFormID;       // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;    // 0x1A
};

struct OBJ_REFR
{
    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    TESBoundObject* pObject; // 0x20
    uint64_t unk28; // 0x28
};

class TESObjectREFR
{
public:
    TESBoundObject* TESObjectREFR_GetOwner() const;

    uint64_t unk00; // 0x00
    uint64_t SourceFiles; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t unk20; // 0x20
    uint64_t unk28; // 0x28
    uint64_t unk30; // 0x30
    uint64_t unk38; // 0x38
    uint64_t unk40; // 0x40
    uint64_t unk48; // 0x48
    uint64_t unk50; // 0x50
    uint64_t unk58; // 0x58
    uint64_t mLock; // 0x60
    uint64_t pSinksA_pBuffer; // 0x68
    uint64_t unk70; // 0x70
    uint64_t unk78; // 0x78
    uint64_t pPendingRegistersA_pBuffer; // 0x80
    uint64_t unk88; // 0x88
    uint64_t unk90; // 0x90
    uint64_t pPendingUnregistersA_pBuffer; // 0x98
    uint64_t unkA0; // 0xA0
    uint64_t unkA8; // 0xA8
    uint64_t unkB0; // 0xB0
    uint64_t pParentCell; // 0xB8
    OBJ_REFR data;  // 0xC0
};

class TESObjectCELL
{
public:
    TESBoundObject* TESObjectCELL_GetOwner() const;
    bool TESObjectCELL_IsActorBaseCellOwner(TESActorBase* apActorBase);
    bool TESObjectCELL_IsActorCellOwner(TESObjectREFR* apActor);
};

class TESActorBase : public TESBoundObject
{
};

bool TESObjectCELL::TESObjectCELL_IsActorCellOwner(TESObjectREFR* apActor)
{
    bool bResult = false;

    if (apActor && apActor->data.pObject->cFormType == 0x2D)
    {
        TESBoundObject* pOwner = apActor->TESObjectREFR_GetOwner();
        if (!pOwner || pOwner->cFormType != 0x2D)
        {
            if (pOwner && TESObjectCELL_GetOwner() == pOwner)
                bResult = true;
            pOwner = apActor->data.pObject;
        }
        if (!bResult)
            bResult = TESObjectCELL_IsActorBaseCellOwner(static_cast<TESActorBase*>(pOwner));
    }

    return bResult;
}
}   // namespace ns_TESObjectCELL_IsActorCellOwner

// @f4 0x1403af860  shared/tesforms/world/TESObjectCELL.cpp:4811
namespace ns_TESObjectCELL_IsActorTrespassing {
class TESForm;
class PlayerCharacter : public Actor {
public:
    bool ReportsCrime() const {
        return (*reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(this) + 0xdff) & 0x20) != 0;
    }
};
extern "C" PlayerCharacter* TESObjectREFR_pPlayerRefr;
extern "C" PlayerCharacter* pPlayer_2;
class TESObjectCELL {
public:
    TESForm* GetOwner() const;
    bool IsActorCellOwner(TESObjectREFR*);
    bool IsActorTrespassing(TESObjectREFR* actor);
    uint16_t Flags() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x40); }
    bool IsPublicArea() const { return (Flags() & 0x20) != 0; }
    bool IsHandChanged() const { return (Flags() & 0x40) != 0; }
};

// src: PC_PDB_2019 0x1403af860
bool TESObjectCELL::IsActorTrespassing(TESObjectREFR* apActor)
{
    bool trespassing = false;
    if ((apActor != TESObjectREFR_pPlayerRefr || pPlayer_2->ReportsCrime()) &&
        GetOwner() && !IsPublicArea() && !IsHandChanged())
        trespassing = !IsActorCellOwner(apActor);
    return trespassing;
}
}   // namespace ns_TESObjectCELL_IsActorTrespassing

// @f4 0x1403af8e0  shared/tesforms/world/TESObjectCELL.cpp:4829
namespace ns_TESObjectCELL_IsActorBaseCellOwner {
class TESActorBase;
extern "C" int ExtraDataList_GetRank(void* self);
extern "C" void* TESObjectCELL_GetOwner(void* self);
extern "C" void TESObjectCELL_CheckOwnership(void* a, void* b, uint32_t c);

class ExtraDataList;
struct TESObjectCELL {
    uint8_t unk00[0x48];
    ExtraDataList* spExtraList;
};

extern "C" void TESObjectCELL_IsActorBaseCellOwner(TESObjectCELL* self, TESActorBase* apActorBase)
{
    int idx = ExtraDataList_GetRank(self->spExtraList);
    if (idx == -1) {
        idx = 0;
    }
    void* p = TESObjectCELL_GetOwner(self);
    TESObjectCELL_CheckOwnership(apActorBase, p, static_cast<uint32_t>(idx));
}
}   // namespace ns_TESObjectCELL_IsActorBaseCellOwner

// @f4 0x1403af940  shared/tesforms/world/TESObjectCELL.cpp:4839
namespace ns_TESObjectCELL_CheckOwnership {
class TESFileArray;
struct TESForm
{
    void* virtualFunctions;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct Faction;
struct TESActorBaseData
{
    void* virtualFunctions;
};

struct TESActorBase : TESForm
{
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    TESActorBaseData ranks;
};

struct CharacterState;
struct PlayerData;

extern PlayerData* pPlayer_2;
TESActorBase* Actor_GetActorBase(PlayerData* data);
CharacterState* Actor_GetNPC(PlayerData* data);
int32_t BGSRelationship_GetRelationshipFavorPointsValue(CharacterState* state, TESForm* actorBase);
int8_t TESActorBaseData_GetFactionRank(TESActorBaseData* ranks, Faction* faction, bool usePlayerRules);
int32_t PlayerCharacter_GetOwnerFactionFriendshipValue(PlayerData* data, Faction* faction);

bool TESObjectCELL_CheckOwnership(TESActorBase* apActorBase, TESForm* apOwner, int32_t aiRank)
{
    bool qualifies = false;
    if (apOwner && apActorBase)
    {
        if (apOwner->cFormType == 0x2d)
        {
            if (apOwner == apActorBase ||
                (apActorBase == Actor_GetActorBase(pPlayer_2) &&
                    BGSRelationship_GetRelationshipFavorPointsValue(Actor_GetNPC(pPlayer_2), apOwner) > 0))
            {
                qualifies = true;
            }
        }
        else if (apOwner->cFormType == 0x0e)
        {
            Faction* faction = reinterpret_cast<Faction*>(apOwner);
            if (TESActorBaseData_GetFactionRank(&apActorBase->ranks, faction, apActorBase->iFormID == 7) >= aiRank)
            {
                qualifies = true;
            }
            else if (apActorBase == Actor_GetActorBase(pPlayer_2) && PlayerCharacter_GetOwnerFactionFriendshipValue(pPlayer_2, faction) > 0)
            {
                qualifies = true;
            }
        }
    }
    return qualifies;
}
}   // namespace ns_TESObjectCELL_CheckOwnership

// @f4 0x1403afa20  shared/tesforms/world/TESObjectCELL.cpp:9456
namespace ns_TESObjectCELL_GetFormDetailedString {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void FormSlot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void FormSlot22();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual void FormSlot46();
    virtual void FormSlot47();
    virtual void FormSlot48();
    virtual void FormSlot49();
    virtual void FormSlot50();
    virtual void FormSlot51();
    virtual void FormSlot52();
    virtual void FormSlot53();
    virtual void FormSlot54();
    virtual void FormSlot55();
    virtual void FormSlot56();
    virtual void FormSlot57();
    virtual const char* GetFormEditorID() const;

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESWorldSpace : public TESForm {};


class TESObjectCELL : public TESForm {
public:
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;

private:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    bool IsPersistent() const { return (formFlags >> 10) & 1; }
    int GetGridX() const { return exteriorData ? exteriorData->iCellX : 0; }
    int GetGridY() const { return exteriorData ? exteriorData->iCellY : 0; }

    char cellComponents[0x20];
    uint16_t cellFlags;
    char cellEditorData[0xE];
    EXTERIOR_DATA* exteriorData;
    char cellRuntimeData[0x70];
    TESWorldSpace* worldSpace;
};

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: PC_PDB_2019 0x1403afa20
void TESObjectCELL::GetFormDetailedString(char* apDest, unsigned int auiSize) const
{
    if (IsInterior()) {
        const unsigned int cellID = formID;
        FormatTextBuffer(apDest, auiSize, "'%s' (%08X)", GetFormEditorID(), cellID);
    } else if (TESWorldSpace* world = worldSpace) {
        const unsigned int worldID = world->formID;
        const int gridY = GetGridY();
        const int gridX = GetGridX();
        const bool persistent = IsPersistent();
        const unsigned int cellID = formID;
        FormatTextBuffer(apDest, auiSize, "%s'%s' (%08X) (%i, %i) in WorldSpace '%s' (%08X)",
                         persistent ? "Persistent cell " : "", GetFormEditorID(), cellID, gridX, gridY,
                         world->GetFormEditorID(), worldID);
    } else {
        const unsigned int cellID = formID;
        FormatTextBuffer(apDest, auiSize, "'%s' (%08X) Invalid WorldSpace", GetFormEditorID(), cellID);
    }
}
}   // namespace ns_TESObjectCELL_GetFormDetailedString

// @f4 0x1403afeb0  shared/tesforms/world/TESObjectCELL.cpp:2755
uint64_t TESObjectCELL_GetExteriorData(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x40);
    if (!((value1 & 1) == 0)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    return value2;
}

// @f4 0x1403afed0  shared/tesforms/world/TESObjectCELL.cpp:2773
namespace ns_TESObjectCELL_GetInteriorData {
class TESFileArray;
class TESFullName
{
public:
    virtual ~TESFullName();
    const char* fullName;
};

struct BSSpinLock
{
    uint32_t OwningThread;
    uint32_t uiLockCount;
};

class ExtraDataList;
struct InteriorCellData;
class INTERIOR_DATA;
struct TESObjectCELL : TESForm, TESFullName
{
    BSSpinLock grassCreateLock;
    BSSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraList;
    union
    {
        INTERIOR_DATA* cellData;
        InteriorCellData* interiorData;
    };
    InteriorCellData* GetInteriorData() const;
};

InteriorCellData* TESObjectCELL::GetInteriorData() const
{
    if ((cellFlags & 1) == 0)
        return nullptr;
    return interiorData;
}
}   // namespace ns_TESObjectCELL_GetInteriorData

// @f4 0x1403afef0  shared/tesforms/world/TESObjectCELL.cpp:2764
// Reasoned: the object at 0x50, or NULL while flag 1 (at 0x40) is set.
struct TESObjectCELL_GetExteriorData_2_Object
{
    void* TESObjectCELL_GetExteriorData_2() const;

    uint8_t unk00[0x40];
    uint8_t flags;  // 0x40
    uint8_t unk41[0xf];
    void*   object; // 0x50
};

void* TESObjectCELL_GetExteriorData_2_Object::TESObjectCELL_GetExteriorData_2() const
{
    if (flags & 1)
        return NULL;
    return object;
}

// @f4 0x1403aff10  shared/tesforms/world/TESObjectCELL.cpp:2782
namespace ns_TESObjectCELL_GetInteriorData_2 {
class TESFileArray;
class TESFullName
{
public:
    virtual ~TESFullName();
    const char* fullName;
};

struct BSSpinLock
{
    uint32_t OwningThread;
    uint32_t uiLockCount;
};

class ExtraDataList;
struct InteriorCellData;
class INTERIOR_DATA;
struct TESObjectCELL : TESForm, TESFullName
{
    BSSpinLock grassCreateLock;
    BSSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraList;
    union
    {
        INTERIOR_DATA* cellData;
        InteriorCellData* interiorData;
    };
    InteriorCellData* GetInteriorData() const;
};

InteriorCellData* TESObjectCELL::GetInteriorData() const
{
    if ((cellFlags & 1) == 0)
        return nullptr;
    return interiorData;
}
}   // namespace ns_TESObjectCELL_GetInteriorData_2

// @f4 0x1403b00d0  shared/tesforms/world/TESObjectCELL.cpp:2947
namespace ns_TESObjectCELL_GetDataAmbientColor {
// addr: 0x1403b00d0
// src: reasoned name, ambient color getter of a cell

struct LightingTemplate;

extern "C" unsigned int BGSLightingTemplate_GetDataAmbient(LightingTemplate* tmpl);

struct InteriorData
{
    unsigned int uiAmbient;    // +0x00
    char pad0[0x54];
    unsigned char ucFlags;     // +0x58
};

struct TESObjectCELL
{
    char pad0[0x40];
    unsigned char ucCellFlags;                     // +0x40
    char pad1[0x0f];
    InteriorData* pCellData;         // +0x50
    char pad2[0x80];
    LightingTemplate* pLightingTemplate; // +0xd8
    void GetDataAmbientColor(float* acolColor);
};

void TESObjectCELL::GetDataAmbientColor(float* acolColor)
{
    unsigned int uiColor;
    if ((ucCellFlags & 1) && pCellData) {
        if ((pCellData->ucFlags & 1) && pLightingTemplate)
            uiColor = BGSLightingTemplate_GetDataAmbient(pLightingTemplate);
        else
            uiColor = pCellData->uiAmbient;
    } else {
        uiColor = 0;
    }
    acolColor[0] = (float)(unsigned char)uiColor * (1.0f / 255.0f);
    acolColor[1] = (float)(unsigned char)((unsigned short)uiColor >> 8) * (1.0f / 255.0f);
    acolColor[2] = (float)(unsigned char)(uiColor >> 16) * (1.0f / 255.0f);
}
}   // namespace ns_TESObjectCELL_GetDataAmbientColor

// @f4 0x1403b01c0  shared/tesforms/world/TESObjectCELL.cpp:2991
namespace ns_TESObjectCELL_GetDataDirectionalColor {

// src: PDB 1.10.155
struct INTERIOR_DATA
{
    unsigned int iAmbient;                           // 00
    unsigned int iDirectional;                       // 04
    unsigned int iFogColorNear;                      // 08
    float fFogNear;                                  // 0C
    float fFogFar;                                   // 10
    unsigned int iDirectionalXY;                     // 14
    unsigned int iDirectionalZ;                      // 18
    float fDirectionalFade;                          // 1C
    float fClipDist;                                 // 20
    float fFogPower;                                 // 24
    char gap28[0x30];                                // 28
    unsigned int uiLightingTemplateInheritanceFlags; // 58
};

// src: PDB 1.10.155
struct BGSLightingTemplate
{
    char gap0[0x20];                                 // 00
};

// src: PDB 1.10.155
struct TESObjectCELL
{
    char gap0[0x40];                                 // 00
    unsigned __int16 sCellFlags;                     // 40
    char gap42[0xE];                                 // 42
    union
    {
        void* pCellData;                             // 50
        INTERIOR_DATA* pCellDataInterior;
    } ___u10;
    char gap58[0x80];                                // 58
    BGSLightingTemplate* pLightingTemplate;          // D8

    // src: PDB 1.10.155
    void GetDataDirectionalColor(NiColor* acolColor);
};

int __fastcall BGSLightingTemplate_GetDataDirectional(BGSLightingTemplate* thisPtr); // BGSLightingTemplate::GetDataDirectional

// Fills the cell's directional colour, each byte channel scaled from 0..255 to 0..1.
void __fastcall TESObjectCELL::GetDataDirectionalColor(NiColor* acolColor)
{
    int dataDirectional;

    if ((this->sCellFlags & 1) != 0 && this->___u10.pCellData != nullptr)
    {
        if ((this->___u10.pCellDataInterior->uiLightingTemplateInheritanceFlags & 2) != 0 && this->pLightingTemplate != nullptr)
            dataDirectional = BGSLightingTemplate_GetDataDirectional(this->pLightingTemplate);
        else
            dataDirectional = this->___u10.pCellDataInterior->iDirectional;
    }
    else
    {
        dataDirectional = 0;
    }

    acolColor->r = (float)(unsigned __int8)dataDirectional * 0.003921569f;
    acolColor->g = (float)(unsigned __int8)((unsigned __int16)dataDirectional >> 8) * 0.003921569f;
    acolColor->b = (float)(unsigned __int8)((unsigned int)dataDirectional >> 16) * 0.003921569f;
}
}   // namespace ns_TESObjectCELL_GetDataDirectionalColor

// @f4 0x1403b0270  shared/tesforms/world/TESObjectCELL.cpp:3016
namespace ns_TESObjectCELL_GetDataDirectionalXY {
// name: returns base form id or owner's

// src: reasoned name (reads a form's base object and returns its form ID, following an owner reference)
struct TESForm {
    uint32_t pad00[5];
    uint32_t formID;
    uint64_t pad18[8];
    uint8_t flags;
    uint64_t pad59[16];
    void* owner;
};

struct TESObjectREFR {
    uint64_t pad00[8];
    uint8_t flags;
    uint8_t pad41[0xf];
    TESForm* baseForm;
    uint64_t pad58[16];
    void* owner;
};

uint32_t BGSLightingTemplate_GetDataDirectionalXY(void* owner);

// src: reasoned name (returns the form ID of the reference's base form, or of the owner's base form)
uint32_t GetReferenceBaseFormID(TESObjectREFR* ref)
{
    if ((ref->flags & 1) != 0) {
        TESForm* base = ref->baseForm;
        if (base != nullptr) {
            if ((base->flags & 0x20) != 0) {
                void* owner = ref->owner;
                if (owner != nullptr) {
                    return BGSLightingTemplate_GetDataDirectionalXY(owner);
                }
            }
            return base->formID;
        }
    }
    return 0;
}
}   // namespace ns_TESObjectCELL_GetDataDirectionalXY

// @f4 0x1403b02b0  shared/tesforms/world/TESObjectCELL.cpp:3032
void TESObjectCELL_SetDataDirectionalXY(uint64_t self, uint64_t aiVal)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x40);
    if ((value1 & 1) == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0x41);
    if ((value2 & 1) != 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value3 + 0x14) = (static_cast<uint32_t>(aiVal) > 0x168) ? 0x168 : static_cast<uint32_t>(aiVal);
    return;
}

// @f4 0x1403b02e0  shared/tesforms/world/TESObjectCELL.cpp:3046
namespace ns_TESObjectCELL_GetDataDirectionalZ {
struct Data {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct EXTERIOR_DATA {
    char pad00[0x18];
    uint32_t MaxHeight;
};

class BGSLightingTemplate;
struct TESObjectCELL {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    EXTERIOR_DATA* pCellData;     // 50
    char pad58[0x80];
    BGSLightingTemplate* pLightingTemplate;    // d8
    uint32_t TESObjectCELL_GetDataDirectionalZ();
};

uint32_t BGSLightingTemplate_GetDataDirectionalZ(void* override);

uint32_t TESObjectCELL::TESObjectCELL_GetDataDirectionalZ()
{
    if (flags & 1) {
        EXTERIOR_DATA* d = pCellData;
        if (d) {
            if (reinterpret_cast<Data*>(d)->flags & 0x20) {
                void* o = pLightingTemplate;
                if (o)
                    return BGSLightingTemplate_GetDataDirectionalZ(o);
            }
            return d->MaxHeight;
        }
    }
    return 0;
}
}   // namespace ns_TESObjectCELL_GetDataDirectionalZ

// @f4 0x1403b0320  shared/tesforms/world/TESObjectCELL.cpp:3061
void TESObjectCELL_SetDataDirectionalZ(uint64_t self, uint64_t aiVal)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x40);
    if ((value1 & 1) == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0x41);
    if ((value2 & 1) != 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value3 + 0x18) = (static_cast<uint32_t>(aiVal) > 0x168) ? 0x168 : static_cast<uint32_t>(aiVal);
    return;
}

// @f4 0x1403b0350  shared/tesforms/world/TESObjectCELL.cpp:3074
namespace ns_TESObjectCELL_GetDataDirectionalFade {
extern "C" float BGSLightingTemplate_GetDataDirectionalFade(void* self);

extern "C" float real_3f800000;

class INTERIOR_DATA;
class BGSLightingTemplate;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0xf];
    void* pCellData;
    uint8_t unk58[0x80];
    BGSLightingTemplate* pLightingTemplate;
};

struct Sub {
    uint8_t unk00[0x1c];
    float value1c;
    uint8_t unk20[0x38];
    uint8_t flags58;
};

extern "C" float TESObjectCELL_GetDataDirectionalFade(TESObjectCELL* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub* sub = static_cast<Sub*>(self->pCellData);
        if (sub != nullptr) {
            if ((sub->flags58 & 0x40) != 0) {
                void* p = self->pLightingTemplate;
                if (p != nullptr) {
                    return BGSLightingTemplate_GetDataDirectionalFade(p);
                }
            }
            return sub->value1c;
        }
    }
    return real_3f800000;
}
}   // namespace ns_TESObjectCELL_GetDataDirectionalFade

// @f4 0x1403b0390  shared/tesforms/world/TESObjectCELL.cpp:3089
struct TESObjectCELL_SetDataDirectionalFade_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataDirectionalFade(TESObjectCELL_SetDataDirectionalFade_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x1c);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b03c0  shared/tesforms/world/TESObjectCELL.cpp:3160
namespace ns_TESObjectCELL_GetDataFogNear {
struct Data {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct EXTERIOR_DATA {
    char pad00[0x8];
    uint32_t value;
};

class BGSLightingTemplate;
struct TESObjectCELL {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    EXTERIOR_DATA* pCellData;     // 50
    char pad58[0x80];
    BGSLightingTemplate* pLightingTemplate;    // d8
    uint32_t TESObjectCELL_GetDataFogNear();
};

uint32_t BGSLightingTemplate_GetDataFogNear(void* override);

uint32_t TESObjectCELL::TESObjectCELL_GetDataFogNear()
{
    if (flags & 1) {
        EXTERIOR_DATA* d = pCellData;
        if (d) {
            if (reinterpret_cast<Data*>(d)->flags & 4) {
                void* o = pLightingTemplate;
                if (o)
                    return BGSLightingTemplate_GetDataFogNear(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace ns_TESObjectCELL_GetDataFogNear

// @f4 0x1403b0400  shared/tesforms/world/TESObjectCELL.cpp:3172
namespace ns_TESObjectCELL_GetDataFogFar {
struct ValueOverride;

// Base record that carries a default value.
struct ValueSource
{
    uint8_t pad00[0x48];
    uint32_t value;  // 0x48
    uint8_t pad4C[0x0C];
    uint8_t flags;   // 0x58: bit 2 allows the owner to override the value
};

// Holder of a value source and an optional override.
struct TESObjectCELL
{
    uint8_t pad00[0x40];
    uint8_t flags;            // 0x40: bit 0 marks the source as valid
    uint8_t pad41[0x0F];
    ValueSource* source;      // 0x50
    uint8_t pad58[0x80];
    ValueOverride* override;  // 0xD8

    uint32_t TESObjectCELL_GetDataFogFar();
};

uint32_t BGSLightingTemplate_GetDataFogFar(ValueOverride* override);

// Returns the override's value when one applies, else the source's value, or 0 without a valid source.
uint32_t TESObjectCELL::TESObjectCELL_GetDataFogFar()
{
    if (!(flags & 1) || !source)
        return 0;
    if ((source->flags & 4) && override)
        return BGSLightingTemplate_GetDataFogFar(override);
    return source->value;
}
}   // namespace ns_TESObjectCELL_GetDataFogFar

// @f4 0x1403b0440  shared/tesforms/world/TESObjectCELL.cpp:3214
namespace ns_TESObjectCELL_GetDataFogNearColor {
// src: PC_PDB_2019 0x1403b0440 (TESObjectCELL::GetDataFogNearColor, Shared/TESForms/World/TESObjectCELL.cpp)


union Color
{
	struct
	{
		uint8_t cRed;
		uint8_t cGreen;
		uint8_t cBlue;
		uint8_t cAlpha;
	};
	uint32_t iColor;
};

struct INTERIOR_DATA
{
	Color AmbientColor;                  // 00
	Color DirectionalColor;              // 04
	Color FogColorNear;                  // 08
	uint8_t pad0C[0x58 - 0x0C];
	uint32_t iInheritFlags;              // 58
	uint8_t pad5C[0x70 - 0x5C];
	float fFogHighNearScale;             // 70
};


uint32_t BGSLightingTemplate_GetDataFogNear(const BGSLightingTemplate* apTemplate);

class TESObjectCELL
{
public:
	enum
	{
		CF_INTERIOR = 1,
	};
	enum
	{
		INHERIT_FOG_NEAR_COLOR = 4,
	};

	bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }

	uint32_t GetFogNearColor() const
	{
		if (IsInterior() && pCellDataInterior)
		{
			if ((pCellDataInterior->iInheritFlags & INHERIT_FOG_NEAR_COLOR) && pLightingTemplate)
				return BGSLightingTemplate_GetDataFogNear(pLightingTemplate);
			return pCellDataInterior->FogColorNear.iColor;
		}
		return 0;
	}

	float GetDataFogHighNearColorScale() const
	{
		if (IsInterior() && pCellDataInterior)
		{
			if ((pCellDataInterior->iInheritFlags & INHERIT_FOG_NEAR_COLOR) && pLightingTemplate)
				return pLightingTemplate->GetDataFogHighNearColorScale();
			return pCellDataInterior->fFogHighNearScale;
		}
		return 0.0f;
	}

	void GetDataFogNearColor(NiColor& acolColor);

	uint8_t pad00[0x40];
	uint16_t sCellFlags;                 // 40
	uint8_t pad42[0x50 - 0x42];
	INTERIOR_DATA* pCellDataInterior;    // 50
	uint8_t pad58[0xD8 - 0x58];
	BGSLightingTemplate* pLightingTemplate; // D8
};

void TESObjectCELL::GetDataFogNearColor(NiColor& acolColor)
{
	uint32_t iColor = GetFogNearColor();
	acolColor.r = (uint8_t)iColor * (1.0f / 255.0f);
	acolColor.g = (uint8_t)((uint16_t)iColor >> 8) * (1.0f / 255.0f);
	acolColor.b = (uint8_t)(iColor >> 16) * (1.0f / 255.0f);

	float fScale = GetDataFogHighNearColorScale();
	acolColor.r *= fScale;
	acolColor.g *= fScale;
	acolColor.b *= fScale;
}
}   // namespace ns_TESObjectCELL_GetDataFogNearColor

// @f4 0x1403b0540  shared/tesforms/world/TESObjectCELL.cpp:3223
namespace ns_TESObjectCELL_GetDataFogFarColor {
struct Owner;

struct Data
{
	char pad0[0x48];
	uint32_t color;         // 0x48
	char pad4c[0x58 - 0x4c];
	uint32_t flags;         // 0x58
	char pad5c[0x74 - 0x5c];
	float fade;             // 0x74
};

uint32_t BGSLightingTemplate_GetDataFogFar(Owner* owner);
float BGSLightingTemplate_GetDataFogFarColorScale(Owner* owner);

struct TESObjectCELL
{
	char pad0[0x40];
	uint32_t flags;             // 0x40
	char pad44[0x50 - 0x44];
	Data* data;       // 0x50
	char pad58[0xd8 - 0x58];
	Owner* owner;     // 0xd8

	uint32_t GetColor()
	{
		if ((flags & 1) && data) {
			if ((data->flags & 4) && owner)
				return BGSLightingTemplate_GetDataFogFar(owner);
			return data->color;
		}
		return 0;
	}

	float GetFade()
	{
		if ((flags & 1) && data) {
			if ((data->flags & 4) && owner)
				return BGSLightingTemplate_GetDataFogFarColorScale(owner);
			return data->fade;
		}
		return 0.0f;
	}

	void TESObjectCELL_GetDataFogFarColor(float* out);
};

void TESObjectCELL::TESObjectCELL_GetDataFogFarColor(float* acolColor)
{
	uint32_t color = GetColor();
	const float scale = 1.0f / 255.0f;
	acolColor[0] = (float)(int)(uint8_t)color * scale;
	acolColor[1] = (float)(int)(uint8_t)((uint16_t)color >> 8) * scale;
	acolColor[2] = (float)(int)(uint8_t)(color >> 16) * scale;
	float fade = GetFade();
	acolColor[0] = acolColor[0] * fade;
	acolColor[1] = acolColor[1] * fade;
	acolColor[2] = acolColor[2] * fade;
}
}   // namespace ns_TESObjectCELL_GetDataFogFarColor

// @f4 0x1403b0640  shared/tesforms/world/TESObjectCELL.cpp:3254
struct TESObjectCELL_SetDataFogNear_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogNear(TESObjectCELL_SetDataFogNear_Target* self, uint32_t edx_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                uint32_t* target = (uint32_t*)rax_val;
                target[0x8 / 4] = edx_val;
            }
        }
    }
}

// @f4 0x1403b0660  shared/tesforms/world/TESObjectCELL.cpp:3264
struct BindingTarget
{
    uint8_t targetState[0x48];
    uint32_t value;
};
struct ObjectBinding
{
    uint8_t bindingState[0x40];
    uint8_t activationFlags;
    uint8_t updateFlags;
    void* owner;
    BindingTarget* target;
};

void TESObjectCELL_SetDataFogFar(ObjectBinding* binding, uint32_t value)
{
    if ((binding->activationFlags & 1) && !(binding->updateFlags & 1))
    {
        BindingTarget* target = binding->target;
        if (target)
            target->value = value;
    }
}

// @f4 0x1403b0680  shared/tesforms/world/TESObjectCELL.cpp:3185
namespace ns_TESObjectCELL_GetDataFogHighNear {
struct Data {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value {
    char pad00[0x64];
    uint32_t value;
};

class BGSLightingTemplate;
struct TESObjectCELL {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value* pCellData;     // 50
    char pad58[0x80];
    BGSLightingTemplate* pLightingTemplate;    // d8
    uint32_t TESObjectCELL_GetDataFogHighNear();
};

uint32_t BGSLightingTemplate_GetDataFogHighNear(void* override);

uint32_t TESObjectCELL::TESObjectCELL_GetDataFogHighNear()
{
    if (flags & 1) {
        Value* d = pCellData;
        if (d) {
            if (reinterpret_cast<Data*>(d)->flags & 4) {
                void* o = pLightingTemplate;
                if (o)
                    return BGSLightingTemplate_GetDataFogHighNear(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace ns_TESObjectCELL_GetDataFogHighNear

// @f4 0x1403b06c0  shared/tesforms/world/TESObjectCELL.cpp:3197
namespace ns_TESObjectCELL_GetDataFogHighFar {
struct Data {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value {
    char pad00[0x68];
    uint32_t value;
};

class BGSLightingTemplate;
struct TESObjectCELL {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value* pCellData;     // 50
    char pad58[0x80];
    BGSLightingTemplate* pLightingTemplate;    // d8
    uint32_t TESObjectCELL_GetDataFogHighFar();
};

uint32_t BGSLightingTemplate_GetDataFogHighFar(void* override);

uint32_t TESObjectCELL::TESObjectCELL_GetDataFogHighFar()
{
    if (flags & 1) {
        Value* d = pCellData;
        if (d) {
            if (reinterpret_cast<Data*>(d)->flags & 4) {
                void* o = pLightingTemplate;
                if (o)
                    return BGSLightingTemplate_GetDataFogHighFar(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace ns_TESObjectCELL_GetDataFogHighFar

// @f4 0x1403b0700  shared/tesforms/world/TESObjectCELL.cpp:3233
namespace ns_TESObjectCELL_GetDataFogHighNearColor {
extern "C" int BGSLightingTemplate_GetDataFogHighNear(void* self);
extern "C" float BGSLightingTemplate_GetDataFogHighNearColorScale(void* self);
extern "C" float real_3b808081;

class INTERIOR_DATA;
class BGSLightingTemplate;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t unk40;
    uint8_t unk41[0xf];
    void* pCellData;
    uint8_t unk58[0x80];
    BGSLightingTemplate* pLightingTemplate;
};

extern "C" void TESObjectCELL_GetDataFogHighNearColor(TESObjectCELL* self, float* acolColor)
{
    uint32_t color;
    if ((self->unk40 & 1) != 0 && self->pCellData != nullptr) {
        uint8_t* p = static_cast<uint8_t*>(self->pCellData);
        if ((p[0x58] & 4) != 0 && self->pLightingTemplate != nullptr) {
            color = static_cast<uint32_t>(BGSLightingTemplate_GetDataFogHighNear(self->pLightingTemplate));
        } else {
            color = *reinterpret_cast<uint32_t*>(p + 0x64);
        }
    } else {
        color = 0;
    }

    const float scale = real_3b808081;
    uint32_t c = color;
    uint32_t b0 = c & 0xff;
    uint16_t w = static_cast<uint16_t>(c);
    uint16_t secondWord = static_cast<uint16_t>(w >> 8);
    uint8_t b1 = static_cast<uint8_t>(secondWord);
    uint32_t b2 = (c >> 0x10) & 0xff;

    acolColor[0] = static_cast<float>(static_cast<int>(b0)) * scale;
    acolColor[1] = static_cast<float>(static_cast<int>(b1)) * scale;
    acolColor[2] = static_cast<float>(static_cast<int>(b2)) * scale;

    float mul;
    if ((self->unk40 & 1) != 0 && self->pCellData != nullptr) {
        uint8_t* p = static_cast<uint8_t*>(self->pCellData);
        if ((p[0x58] & 4) != 0 && self->pLightingTemplate != nullptr) {
            mul = BGSLightingTemplate_GetDataFogHighNearColorScale(self->pLightingTemplate);
        } else {
            mul = *reinterpret_cast<float*>(p + 0x78);
        }
    } else {
        mul = 0.0f;
    }

    acolColor[0] = mul * acolColor[0];
    acolColor[1] = mul * acolColor[1];
    acolColor[2] = mul * acolColor[2];
}
}   // namespace ns_TESObjectCELL_GetDataFogHighNearColor

// @f4 0x1403b0800  shared/tesforms/world/TESObjectCELL.cpp:3242
namespace ns_TESObjectCELL_GetDataFogHighFarColor {
// src: PC_PDB_2019 0x1403b0800

class BGSLightingTemplate
{
public:
    float GetDataFogHighFarColorScale();
};

unsigned int BGSLightingTemplate_GetDataFogHighFar(BGSLightingTemplate* pTemplate);

// The data block an interior cell points at.
struct INTERIOR_DATA
{
    uint8_t  m_reserved[0x58];
    uint8_t  flags;                     // 0x58 bit 2: the lighting template overrides the block
    uint8_t  m_reserved2[0x0F];
    uint32_t uiFogHighFar;              // 0x68
    uint8_t  m_reserved3[0x10];
    float    fFogHighFarScale;          // 0x7C
};

class TESObjectCELL
{
public:
    void GetDataFogHighFarColor(NiColor& acolColor);

private:
    uint8_t m_reserved[0x40];
    uint16_t sCellFlags;                            // 0x40 bit 0: interior
    uint8_t m_reserved2[0x0E];
    INTERIOR_DATA* pCellData;                       // 0x50
    uint8_t m_reserved3[0x80];
    BGSLightingTemplate* pLightingTemplate;         // 0xD8
};

void TESObjectCELL::GetDataFogHighFarColor(NiColor& acolColor)
{
    unsigned int uiColor;
    if ((sCellFlags & 1) != 0 && pCellData != 0)
    {
        if ((pCellData->flags & 4) != 0 && pLightingTemplate != 0)
            uiColor = BGSLightingTemplate_GetDataFogHighFar(pLightingTemplate);
        else
            uiColor = pCellData->uiFogHighFar;
    }
    else
    {
        uiColor = 0;
    }

    acolColor.r = (float)(int)(uiColor & 0xFF) * (1.0f / 255.0f);
    acolColor.g = (float)(unsigned char)((unsigned short)uiColor >> 8) * (1.0f / 255.0f);
    acolColor.b = (float)(int)((uiColor >> 16) & 0xFF) * (1.0f / 255.0f);

    float fScale;
    if ((sCellFlags & 1) != 0 && pCellData != 0)
    {
        if ((pCellData->flags & 4) != 0 && pLightingTemplate != 0)
            fScale = pLightingTemplate->GetDataFogHighFarColorScale();
        else
            fScale = pCellData->fFogHighFarScale;
    }
    else
    {
        fScale = 0.0f;
    }

    acolColor.r *= fScale;
    acolColor.g *= fScale;
    acolColor.b *= fScale;
}
}   // namespace ns_TESObjectCELL_GetDataFogHighFarColor

// @f4 0x1403b0b00  shared/tesforms/world/TESObjectCELL.cpp:3384
namespace ns_TESObjectCELL_GetDataFogNearPlane {
extern "C" float BGSLightingTemplate_GetDataFogNearPlane(void* self);

class INTERIOR_DATA;
class BGSLightingTemplate;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* pCellData;
    uint8_t unk58[0x80];
    BGSLightingTemplate* pLightingTemplate;
};

struct Sub {
    uint8_t unk00[0x0C];
    float value0C;
    uint8_t unk10[0x48];
    uint8_t flags58;
};

extern "C" float TESObjectCELL_GetDataFogNearPlane(TESObjectCELL* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub* sub = static_cast<Sub*>(self->pCellData);
        if (sub != nullptr) {
            if ((sub->flags58 & 8) != 0) {
                void* p = self->pLightingTemplate;
                if (p != nullptr) {
                    return BGSLightingTemplate_GetDataFogNearPlane(p);
                }
            }
            return sub->value0C;
        }
    }
    return 0.0f;
}
}   // namespace ns_TESObjectCELL_GetDataFogNearPlane

// @f4 0x1403b0b40  shared/tesforms/world/TESObjectCELL.cpp:3399
struct TESObjectCELL_SetDataFogNearPlane_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogNearPlane(TESObjectCELL_SetDataFogNearPlane_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(rax_val);
                target[0x0c / 4] = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0b70  shared/tesforms/world/TESObjectCELL.cpp:3414
namespace ns_TESObjectCELL_GetDataFogFarPlane {
struct Lookup50;
struct BGSLightingTemplate;

// Stand-in for the object owning the lookup pointer.
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0f];
    Lookup50* pCellData;
    uint8_t unk58[0x80];
    BGSLightingTemplate* pLightingTemplate;
    float GetDataFogFarPlane();
};

// Stand-in for the entry found at Owner+0x50.
struct Lookup50 {
    uint8_t unk00[0x10];
    float value10;
    uint8_t unk14[0x44];
    uint8_t flags58;
};

struct BGSLightingTemplate {
    uint8_t unk00[0x30];
    float Data_fFogFar;
};

float BGSLightingTemplate_GetDataFogFarPlane(BGSLightingTemplate* obj);

// Returns the lookup value; when the entry is flagged, the alternate
// object's value is used instead.
float TESObjectCELL::GetDataFogFarPlane()
{
    if ((flags40 & 1) != 0) {
        Lookup50* entry = pCellData;
        if (entry != 0) {
            if ((entry->flags58 & 0x10) != 0) {
                BGSLightingTemplate* other = pLightingTemplate;
                if (other != 0)
                    return BGSLightingTemplate_GetDataFogFarPlane(other);
            }
            return entry->value10;
        }
    }

    return 0.0f;
}
}   // namespace ns_TESObjectCELL_GetDataFogFarPlane

// @f4 0x1403b0bb0  shared/tesforms/world/TESObjectCELL.cpp:3429
struct TESObjectCELL_SetDataFogFarPlane_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogFarPlane(TESObjectCELL_SetDataFogFarPlane_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(rax_val);
                target[0x10 / 4] = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0be0  shared/tesforms/world/TESObjectCELL.cpp:3444
namespace ns_TESObjectCELL_GetDataFogHeightMid {
struct ValueOverride;

struct ValueSettings
{
    uint8_t settingsStorage[0x58];
    uint32_t flags;
    float value;
};

class ExtraDataList;
struct TESObjectCELL
{
    uint8_t sourceStorage[0x40];
    uint32_t flags;
    uint32_t updateFlags;
    ExtraDataList* spExtraList;
    const ValueSettings* pCellData;
    uint8_t sourceState[0x80];
    const ValueOverride* pLightingTemplate;
    float GetDataFogHeightMid() const;
};

float BGSLightingTemplate_GetDataFogHeightMid(const ValueOverride* overrideValue);

float TESObjectCELL::GetDataFogHeightMid() const
{
    if (flags & 1)
    {
        if (const ValueSettings* settings = pCellData)
        {
            if ((settings->flags & 4) && pLightingTemplate)
            {
                return BGSLightingTemplate_GetDataFogHeightMid(pLightingTemplate);
            }
            return settings->value;
        }
    }
    return 0.0f;
}
}   // namespace ns_TESObjectCELL_GetDataFogHeightMid

// @f4 0x1403b0c20  shared/tesforms/world/TESObjectCELL.cpp:3459
struct TESObjectCELL_SetDataFogHeightMid_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogHeightMid(TESObjectCELL_SetDataFogHeightMid_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x5c);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0c50  shared/tesforms/world/TESObjectCELL.cpp:3474
namespace ns_TESObjectCELL_GetDataFogHeightRange {
extern "C" float BGSLightingTemplate_GetDataFogHeightRange(void* self);

class INTERIOR_DATA;
class BGSLightingTemplate;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* pCellData;
    uint8_t unk58[0x80];
    BGSLightingTemplate* pLightingTemplate;
};

struct Sub {
    uint8_t unk00[0x58];
    uint8_t flags58;
    uint8_t unk59[0x06];
    float value60;
};

extern "C" float TESObjectCELL_GetDataFogHeightRange(TESObjectCELL* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub* sub = static_cast<Sub*>(self->pCellData);
        if (sub != nullptr) {
            if ((sub->flags58 & 4) != 0) {
                void* p = self->pLightingTemplate;
                if (p != nullptr) {
                    return BGSLightingTemplate_GetDataFogHeightRange(p);
                }
            }
            return sub->value60;
        }
    }
    return 0.0f;
}
}   // namespace ns_TESObjectCELL_GetDataFogHeightRange

// @f4 0x1403b0c90  shared/tesforms/world/TESObjectCELL.cpp:3489
struct TESObjectCELL_SetDataFogHeightRange_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogHeightRange(TESObjectCELL_SetDataFogHeightRange_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x60);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0cc0  shared/tesforms/world/TESObjectCELL.cpp:3504
extern float BGSLightingTemplate_GetDataFogFarHeightMid(const void *owner);
// src: reasoned lookup of a captured value with an optional owner override.
float GetCapturedOverrideScalar(const void *capture) {
  const uint8_t *data = static_cast<const uint8_t *>(capture);
  if (data[0x40] & 1) {
    const void *entry = *reinterpret_cast<void *const *>(data + 0x50);
    if (entry) {
      if (*(static_cast<const uint8_t *>(entry) + 0x58) & 4) {
        const void *owner = *reinterpret_cast<void *const *>(data + 0xD8);
        if (owner)
          return BGSLightingTemplate_GetDataFogFarHeightMid(owner);
      }
      return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(entry) + 0x80);
    }
  }
  return 0;
}

// @f4 0x1403b0d00  shared/tesforms/world/TESObjectCELL.cpp:3519
struct TESObjectCELL_SetDataFogFarHeightMid_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogFarHeightMid(TESObjectCELL_SetDataFogFarHeightMid_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x80);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0d30  shared/tesforms/world/TESObjectCELL.cpp:3534
struct EffectMagnitudeOverride;

struct EffectDefinition
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint32_t flags;
    uint32_t reserved5c;
    uint32_t reserved60;
    uint32_t reserved64;
    uint32_t reserved68;
    uint32_t reserved6c;
    uint32_t reserved70;
    uint32_t reserved74;
    uint32_t reserved78;
    uint32_t reserved7c;
    uint32_t reserved80;
    float magnitude;
};

struct EffectEntry
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint32_t flags;
    uint32_t reserved44;
    uint64_t reserved48;
    EffectDefinition* definition;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    EffectMagnitudeOverride* magnitudeOverride;
};

float BGSLightingTemplate_GetDataFogFarHeightRange(const EffectMagnitudeOverride* magnitudeOverride);

float TESObjectCELL_GetDataFogFarHeightRange(const EffectEntry* entry)
{
    if ((entry->flags & 1) && entry->definition)
    {
        if ((entry->definition->flags & 4) && entry->magnitudeOverride)
        {
            return BGSLightingTemplate_GetDataFogFarHeightRange(entry->magnitudeOverride);
        }
        return entry->definition->magnitude;
    }
    return 0.0f;
}

// @f4 0x1403b0d70  shared/tesforms/world/TESObjectCELL.cpp:3549
struct TESObjectCELL_SetDataFogFarHeightRange_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogFarHeightRange(TESObjectCELL_SetDataFogFarHeightRange_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x84);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0da0  shared/tesforms/world/TESObjectCELL.cpp:3565
namespace ns_TESObjectCELL_GetDataFogPower {
extern float real_3f800000;
extern float BGSLightingTemplate_GetDataFogPower(void* arg);

struct RefrData
{
    char pad00[0x24];
    float scale;
};

// src: RTTI
struct TESObjectREFR
{
    char pad00[0x40];
    uint8_t flags;
    char pad41[0x0f];
    RefrData* pData;
    char pad58[0x80];
    void* pExtraData;
};

float TESObjectCELL_GetDataFogPower(TESObjectREFR* pRefr)
{
    if ((pRefr->flags & 1) != 0)
    {
        RefrData* pData = pRefr->pData;
        if (pData != NULL)
        {
            if ((*(uint32_t*)((char*)pData + 0x58) & 0x100) != 0)
            {
                void* pExtra = pRefr->pExtraData;
                if (pExtra != NULL)
                    return BGSLightingTemplate_GetDataFogPower(pExtra);
            }

            return pData->scale;
        }
    }

    return real_3f800000;
}
}   // namespace ns_TESObjectCELL_GetDataFogPower

// @f4 0x1403b0de0  shared/tesforms/world/TESObjectCELL.cpp:3580
struct TESObjectCELL_SetDataFogPower_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogPower(TESObjectCELL_SetDataFogPower_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x24);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0e10  shared/tesforms/world/TESObjectCELL.cpp:3595
namespace ns_TESObjectCELL_GetDataFogClamp {
struct Source {
    char pad[0x4c];
    float value;            // 0x4c
    char pad50[0x58 - 0x50];
    uint32_t flags;         // 0x58
};

struct Provider;

struct TESObjectCELL {
    char pad0[0x40];
    uint8_t flags;                  // 0x40
    char pad41[0x50 - 0x41];
    Source* pCellData;       // 0x50
    char pad58[0xd8 - 0x58];
    Provider* pLightingTemplate;   // 0xd8
    float GetDataFogClamp();
};

extern float real_3f800000;
float BGSLightingTemplate_GetDataFogClamp(Provider* p);

float TESObjectCELL::GetDataFogClamp()
{
    if (flags & 1) {
        Source* src = pCellData;
        if (src) {
            if (src->flags & 0x200) {
                Provider* p = pLightingTemplate;
                if (p)
                    return BGSLightingTemplate_GetDataFogClamp(p);
            }
            return src->value;
        }
    }
    return real_3f800000;
}
}   // namespace ns_TESObjectCELL_GetDataFogClamp

// @f4 0x1403b0e50  shared/tesforms/world/TESObjectCELL.cpp:3610
struct TESObjectCELL_SetDataFogClamp_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogClamp(TESObjectCELL_SetDataFogClamp_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x4c);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0e80  shared/tesforms/world/TESObjectCELL.cpp:3625
struct ScaleSource {
    uint8_t unknown00[0x58];
    uint8_t flags;
    uint8_t unknown59[0x13];
    float scale;
};

struct ScaledObject {
    uint8_t unknown00[0x40];
    uint8_t flags;
    uint8_t unknown41[0xf];
    ScaleSource* source;
    uint8_t unknown58[0x80];
    void* scaleOverride;
};

float BGSLightingTemplate_GetDataFogHighDensityScale(void* scaleOverride);

// src: reasoned name (reads the scale from the object's source, or from its override, else 1.0)
float GetObjectScale(ScaledObject* object)
{
    if (object->flags & 1) {
        ScaleSource* source = object->source;
        if (source) {
            if ((source->flags & 4) && object->scaleOverride) {
                return BGSLightingTemplate_GetDataFogHighDensityScale(object->scaleOverride);
            }
            return source->scale;
        }
    }
    return 1.0f;
}

// @f4 0x1403b0ec0  shared/tesforms/world/TESObjectCELL.cpp:3640
struct TESObjectCELL_SetDataFogHighDensityScale_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogHighDensityScale(TESObjectCELL_SetDataFogHighDensityScale_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x6c);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0ef0  shared/tesforms/world/TESObjectCELL.cpp:3655
namespace ns_TESObjectCELL_GetDataClipDist {
extern "C" float BGSLightingTemplate_GetDataClipDist(void* self);

class INTERIOR_DATA;
class BGSLightingTemplate;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* pCellData;
    uint8_t unk58[0x80];
    BGSLightingTemplate* pLightingTemplate;
};

struct Sub {
    uint8_t unk00[0x20];
    float value20;
    uint8_t unk24[0x34];
    uint8_t flags58;
};

extern "C" float TESObjectCELL_GetDataClipDist(TESObjectCELL* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub* sub = static_cast<Sub*>(self->pCellData);
        if (sub != nullptr) {
            if ((sub->flags58 & 0x80) != 0) {
                void* p = self->pLightingTemplate;
                if (p != nullptr) {
                    return BGSLightingTemplate_GetDataClipDist(p);
                }
            }
            return sub->value20;
        }
    }
    return 0.0f;
}
}   // namespace ns_TESObjectCELL_GetDataClipDist

// @f4 0x1403b0f30  shared/tesforms/world/TESObjectCELL.cpp:3670
struct TESObjectCELL_SetDataClipDist_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataClipDist(TESObjectCELL_SetDataClipDist_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x20);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0f60  shared/tesforms/world/TESObjectCELL.cpp:3102
namespace ns_TESObjectCELL_GetDataLightFadeStart {
extern "C" float BGSLightingTemplate_GetDataLightFadeStart(void* self);

class INTERIOR_DATA;
class BGSLightingTemplate;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* pCellData;
    uint8_t unk58[0x80];
    BGSLightingTemplate* pLightingTemplate;
};

struct Sub {
    uint8_t unk00[0x50];
    float value50;
    uint8_t unk54[0x04];
    uint32_t flags58;
};

extern "C" float TESObjectCELL_GetDataLightFadeStart(TESObjectCELL* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub* sub = static_cast<Sub*>(self->pCellData);
        if (sub != nullptr) {
            if ((sub->flags58 & 0x400) != 0) {
                if (self->pLightingTemplate != nullptr) {
                    return BGSLightingTemplate_GetDataLightFadeStart(self->pLightingTemplate);
                }
            }
            return sub->value50;
        }
    }
    return 0.0f;
}
}   // namespace ns_TESObjectCELL_GetDataLightFadeStart

// @f4 0x1403b0fa0  shared/tesforms/world/TESObjectCELL.cpp:3117
struct TESObjectCELL_SetDataLightFadeStart_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataLightFadeStart(TESObjectCELL_SetDataLightFadeStart_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x50);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b0fd0  shared/tesforms/world/TESObjectCELL.cpp:3130
extern float BGSLightingTemplate_GetDataLightFadeEnd(const void *owner);
// src: reasoned lookup of a captured value with an optional owner override.
float GetCapturedOverrideWeight(const void *capture) {
  const uint8_t *data = static_cast<const uint8_t *>(capture);
  if (data[0x40] & 1) {
    const void *entry = *reinterpret_cast<void *const *>(data + 0x50);
    if (entry) {
      if (*reinterpret_cast<const uint32_t *>(static_cast<const uint8_t *>(entry) + 0x58) & 1024) {
        const void *owner = *reinterpret_cast<void *const *>(data + 0xD8);
        if (owner)
          return BGSLightingTemplate_GetDataLightFadeEnd(owner);
      }
      return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(entry) + 0x54);
    }
  }
  return 0;
}

// @f4 0x1403b1010  shared/tesforms/world/TESObjectCELL.cpp:3145
struct TESObjectCELL_SetDataLightFadeEnd_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataLightFadeEnd(TESObjectCELL_SetDataLightFadeEnd_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x54);
                *target = xmm1_val;
            }
        }
    }
}

// @f4 0x1403b1040  shared/tesforms/world/TESObjectCELL.cpp:3685
namespace ns_TESObjectCELL_GetDataX {
struct TESObjectCELL
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xf];
    int32_t* pCellData;
};

extern "C" int32_t TESObjectCELL_GetDataX(const TESObjectCELL* self)
{
    if (!(self->flag & 1))
    {
        if (self->pCellData != nullptr)
        {
            return *self->pCellData;
        }
    }

    return 0;
}
}   // namespace ns_TESObjectCELL_GetDataX

// @f4 0x1403b1060  shared/tesforms/world/TESObjectCELL.cpp:3696
namespace ns_TESObjectCELL_GetDataY {
struct TESObjectCELL
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xf];
    int32_t* pCellData;
};

extern "C" int32_t TESObjectCELL_GetDataY(const TESObjectCELL* self)
{
    if (!(self->flag & 1))
    {
        if (self->pCellData != nullptr)
        {
            return self->pCellData[1];
        }
    }

    return 0;
}
}   // namespace ns_TESObjectCELL_GetDataY

// @f4 0x1403b1080  shared/tesforms/world/TESObjectCELL.cpp:3707
uint32_t TESObjectCELL_GetDataXandY(uint64_t self, uint64_t arX, uint64_t arY)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x40);
    if (!((value1 & 1) != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x50);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2);
            *reinterpret_cast<uint32_t*>(arX) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value2 + 0x4);
            *reinterpret_cast<uint32_t*>(arY) = value5;
            return value5;
        }
        *reinterpret_cast<uint32_t*>(arX) = 0;
        *reinterpret_cast<uint32_t*>(arY) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arX) = 0;
    *reinterpret_cast<uint32_t*>(arY) = 0;
    return 0;
}

// @f4 0x1403b10b0  shared/tesforms/world/TESObjectCELL.cpp:3741
namespace ns_TESObjectCELL_GetWorldX {
class INTERIOR_DATA;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0xf];
    INTERIOR_DATA* pCellData;
};

struct Data_Data {
    uint8_t unk00[0x1c];
    float value;
};

extern "C" float TESObjectCELL_GetWorldX_Data_GetValue(Data_Data* data)
{
    return data->value;
}

extern "C" float TESObjectCELL_GetWorldX(const TESObjectCELL* self)
{
    if (self->flags & 1)
    {
        return 0.0f;
    }

    void* ptr = self->pCellData;
    if (ptr != nullptr)
    {
        return TESObjectCELL_GetWorldX_Data_GetValue((Data_Data*)ptr);
    }

    return 0.0f;
}
}   // namespace ns_TESObjectCELL_GetWorldX

// @f4 0x1403b10d0  shared/tesforms/world/TESObjectCELL.cpp:3759
namespace ns_TESObjectCELL_GetWorldY {
class INTERIOR_DATA;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0xf];
    INTERIOR_DATA* pCellData;
};

struct SubObj {
    uint8_t unk00[0x20];
    float value;
};

extern "C" float TESObjectCELL_GetWorldY(const TESObjectCELL* self)
{
    if (self->flags & 1)
    {
        return 0.0f;
    }

    void* ptr = self->pCellData;
    if (ptr != nullptr)
    {
        return ((SubObj*)ptr)->value;
    }

    return 0.0f;
}
}   // namespace ns_TESObjectCELL_GetWorldY

// @f4 0x1403b10f0  shared/tesforms/world/TESObjectCELL.cpp:3778
uint32_t TESObjectCELL_GetWorldXandY(uint64_t self, uint64_t arX, uint64_t arY)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x40);
    if (!((value1 & 1) != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x50);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x1c);
            *reinterpret_cast<uint32_t*>(arX) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value2 + 0x20);
            *reinterpret_cast<uint32_t*>(arY) = value5;
            return value5;
        }
        *reinterpret_cast<uint32_t*>(arX) = 0;
        *reinterpret_cast<uint32_t*>(arY) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arX) = 0;
    *reinterpret_cast<uint32_t*>(arY) = 0;
    return 0;
}

// @f4 0x1403b1120  shared/tesforms/world/TESObjectCELL.cpp:3799
namespace ns_TESObjectCELL_SetDataCoord {
struct EXTERIOR_DATA
{
    int32_t iCellX;
    int32_t iCellY;
    char pad08[0x14];
    float fWorldX;
    float fWorldY;
};

struct TESObjectCELL
{
    char pad00[0x40];
    uint8_t flags;
    char pad41[0xf];
    EXTERIOR_DATA* pCoord;
    void SetDataCoord(int32_t x, int32_t y);
};

void TESObjectCELL::SetDataCoord(int32_t aiX, int32_t aiY)
{
    if ((flags & 1) != 0)
        return;

    EXTERIOR_DATA* pCoord = this->pCoord;
    if (pCoord == 0)
        return;

    pCoord->iCellX = aiX;
    pCoord->iCellY = aiY;
    pCoord->fWorldX = (float)(aiX << 12);
    pCoord->fWorldY = (float)(aiY << 12);
}
}   // namespace ns_TESObjectCELL_SetDataCoord

// @f4 0x1403b1160  shared/tesforms/world/TESObjectCELL.cpp:2846
extern int32_t BGSLightingTemplate_GetDataDirectionalAmbientColor(const void *owner, int32_t index);
// src: reasoned lookup of a captured value with an optional owner override.
int32_t GetCapturedOverrideComponent(const void *capture, int32_t index) {
  const uint8_t *data = static_cast<const uint8_t *>(capture);
  if (data[0x40] & 1) {
    const void *entry = *reinterpret_cast<void *const *>(data + 0x50);
    if (entry) {
      if (*(static_cast<const uint8_t *>(entry) + 0x58) & 1) {
        const void *owner = *reinterpret_cast<void *const *>(data + 0xD8);
        if (owner)
          return BGSLightingTemplate_GetDataDirectionalAmbientColor(owner, index);
      }
      return *reinterpret_cast<const int32_t *>(static_cast<const uint8_t *>(entry) + 0x28 + static_cast<int64_t>(index) * 4);
    }
  }
  return 0;
}

// @f4 0x1403b11a0  shared/tesforms/world/TESObjectCELL.cpp:2885
namespace ns_TESObjectCELL_GetDataDirectionalAmbientColors_NiColor {
struct NiColor {
    float r, g, b;
    void setPacked(unsigned color) {
        const float scale = 1.0f / 255.0f;
        r = static_cast<unsigned char>(color) * scale;
        g = static_cast<unsigned char>(static_cast<unsigned short>(color) >> 8) * scale;
        b = static_cast<unsigned char>(color >> 16) * scale;
    }
};

struct InteriorData {
    unsigned char lighting[0x28];
    unsigned colors[7];
    float fresnelPower;
    unsigned char fogSettings[0x10];
    unsigned inherit;
};
struct BGSLightingTemplate;
struct TESObjectCELL {
    unsigned char formState[0x40];
    unsigned char cellFlags;
    unsigned char cellState[0xf];
    InteriorData* interior;
    unsigned char cellObjects[0x80];
    BGSLightingTemplate* lightingTemplate;
    void GetDataDirectionalAmbientColors(NiColor* ambient, NiColor& specular, float& fresnel) const;
};
struct Sky;
struct World {
    unsigned char worldState[0x98];
    Sky* sky;
};
extern World* tes_2;
extern NiColor NiColor_BLACK;
extern void Sky_GetDirectionalAmbientColorsFromTemplate(Sky*, BGSLightingTemplate*, unsigned, float, NiColor*, NiColor*, float*);

void TESObjectCELL::GetDataDirectionalAmbientColors(NiColor* aDAColors, NiColor& arAmbSpecTint, float& arFresnel) const {
    if ((cellFlags & 1) && interior) {
        const InteriorData* data = interior;
        if ((data->inherit & 1) && lightingTemplate) {
            Sky_GetDirectionalAmbientColorsFromTemplate(tes_2->sky, lightingTemplate, 0, 0.0f, aDAColors, &arAmbSpecTint, &arFresnel);
            return;
        }
        for (unsigned i = 0; i < 6; ++i)
            aDAColors[i].setPacked(data->colors[i]);
        arAmbSpecTint.setPacked(data->colors[6]);
        arFresnel = data->fresnelPower;
    } else {
        aDAColors[5] = NiColor_BLACK;
        aDAColors[4] = aDAColors[5];
        aDAColors[3] = aDAColors[5];
        aDAColors[2] = aDAColors[5];
        aDAColors[1] = aDAColors[5];
        aDAColors[0] = aDAColors[5];
        arAmbSpecTint = NiColor_BLACK;
        arFresnel = 1.0f;
    }
}
}   // namespace ns_TESObjectCELL_GetDataDirectionalAmbientColors_NiColor

// @f4 0x1403b14b0  shared/tesforms/world/TESObjectCELL.cpp:2865
namespace ns_TESObjectCELL_GetDataAmbientFresnel {
struct LightingTemplate;
struct ExtraDataList;
struct Land;
struct NavMeshArray;
struct ObjectReference;
struct WaterEntry;
struct WaterUpdate;
struct WorldSpace;
struct LoadedCellData;

struct DirectionalAmbientLighting
{
    uint32_t axisColors[6];
    uint32_t specularTint;
    float fresnelPower;
};

struct InteriorLighting
{
    uint32_t ambientColor;
    uint32_t directionalColor;
    uint32_t nearFogColor;
    float nearFogDistance;
    float farFogDistance;
    uint32_t directionalRotationXY;
    uint32_t directionalRotationZ;
    float directionalFade;
    float clipDistance;
    float fogPower;
    DirectionalAmbientLighting ambientLighting;
    uint32_t farFogColor;
    float fogClamp;
    float lightFadeStart;
    float lightFadeEnd;
    uint32_t inheritanceFlags;
};

struct BSSpinLock
{
    uint32_t OwningThread;
    uint32_t uiLockCount;
};

struct CellReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocatorPadding;
    uint32_t count;
};

struct CellWaterSet
{
    uint64_t tableReserved;
    uint32_t hashReserved;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t lastFreeSlot;
    const WaterEntry* chainEnd;
    uint64_t allocatorReserved;
    WaterEntry* entries;
};

class TESFileArray;
struct TESObjectCELL
{
    void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    void* fullNameVtable;
    const char* strFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    InteriorLighting* pCellData;
    Land* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    CellReferenceArray ReferencesA;
    WaterUpdate* spAutoWater;
    CellWaterSet WaterSet;
    BSSpinLock kSpinLock;
    WorldSpace* pWorldSpace;
    LoadedCellData* pLoadedData;
    LightingTemplate* pLightingTemplate;
    float GetDataAmbientFresnel() const;
};

float BGSLightingTemplate_GetDataAmbientFresnel(const LightingTemplate* lightingTemplate);

static_assert(offsetof(TESObjectCELL, sCellFlags) == 0x40, "cell flags offset");
static_assert(offsetof(TESObjectCELL, pCellData) == 0x50, "cell lighting offset");
static_assert(offsetof(TESObjectCELL, pLightingTemplate) == 0xD8, "lighting template offset");
static_assert(offsetof(InteriorLighting, inheritanceFlags) == 0x58, "inheritance flags offset");

float TESObjectCELL::GetDataAmbientFresnel() const
{
    const uint16_t interiorCell = 1;
    const uint32_t inheritAmbientLighting = 1;
    float fresnelPower = 1.0f;

    if ((sCellFlags & interiorCell) && pCellData)
    {
        const InteriorLighting* interior = pCellData;
        if ((interior->inheritanceFlags & inheritAmbientLighting) && pLightingTemplate)
            return BGSLightingTemplate_GetDataAmbientFresnel(pLightingTemplate);

        fresnelPower = interior->ambientLighting.fresnelPower;
    }
    return fresnelPower;
}
}   // namespace ns_TESObjectCELL_GetDataAmbientFresnel

// @f4 0x1403b14f0  shared/tesforms/world/TESObjectCELL.cpp:2924
namespace ns_TESObjectCELL_GetDataDirectionalAmbientColors {
struct SubObject
{
    uint8_t unk00[0x28];
    uint8_t unk28[0x30];
    uint8_t flags58;
};

class BGSLightingTemplate;
struct TESObjectCELL
{
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0f];
    SubObject* pCellData;
    uint8_t unk58[0x80];
    BGSLightingTemplate* pLightingTemplate;
    void* GetDataDirectionalAmbientColors();
};

void* TESObjectCELL::GetDataDirectionalAmbientColors()
{
    if ((flags40 & 1) != 0)
    {
        SubObject* sub = pCellData;
        if (sub != 0)
        {
            if ((sub->flags58 & 1) != 0 && pLightingTemplate != 0)
                return (uint8_t*)pLightingTemplate + 0xb8;
            return (uint8_t*)sub + 0x28;
        }
    }
    return 0;
}
}   // namespace ns_TESObjectCELL_GetDataDirectionalAmbientColors

// @f4 0x1403b1530  shared/tesforms/world/TESObjectCELL.cpp:4882
namespace ns_TESObjectCELL_GetLand {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Child;
void* AllocateDefaultAlignedBytes(size_t size) throw();
Child* TESObjectLAND_ctor(void* memory) throw();

struct TESObjectCELL
{
    char pad00[0x10];
    uint32_t iFormFlags;         // 0x10
    char pad14[0x40 - 0x14];
    uint8_t flags40;        // 0x40
    char pad41[0x58 - 0x41];
    Child* pCellLand; // 0x58

    Child* TESObjectCELL_GetLand();
};

void TESObjectLAND_SetCell(Child* child, TESObjectCELL* owner) throw();

static inline bool Bit13(uint32_t f) { return (f >> 13) & 1; }
Child* TESObjectCELL::TESObjectCELL_GetLand()
{
    Child* result = 0;
    if (!(flags40 & 1) && !(iFormFlags & 0x400) && !Bit13(iFormFlags))
    {
        if (!pCellLand)
        {
            ScopedMemoryContext context(0x69);
            void* memory = AllocateDefaultAlignedBytes(0x48);
            Child* created = 0;
            if (memory)
                created = TESObjectLAND_ctor(memory);
            pCellLand = created;
            TESObjectLAND_SetCell(created, this);
        }
        result = pCellLand;
    }
    return result;
}
}   // namespace ns_TESObjectCELL_GetLand

// @f4 0x1403b1690  shared/tesforms/world/TESObjectCELL.cpp:12375
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void* TESObjectCELL_GetNavMeshArray(UnkObject* self) {
    return self->unk68;
}

// @f4 0x1403b16a0  shared/tesforms/world/TESObjectCELL.cpp:12381
namespace ns_TESObjectCELL_SetNavMeshArray {
struct TESObjectCELL;

class NavMeshArray;
struct TESObjectCELL
{
    uint8_t pad0[0x68];
    void* pNavMeshes; // +0x68
    void SetNavMeshArray(NavMeshArray* apArg2);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_dtor_BSTSmartPointer_NavMesh(void*);
void NavMeshArray_ClearAllMeshes(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void TESObjectCELL::SetNavMeshArray(NavMeshArray* apNavMeshArray)
{
    if (pNavMeshes != 0)
    {
        void* value = pNavMeshes;
        NavMeshArray_ClearAllMeshes(pNavMeshes);
        BSTArray_dtor_BSTSmartPointer_NavMesh(value);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        pNavMeshes = apNavMeshArray;
        return;
    }
    pNavMeshes = apNavMeshArray;
}
}   // namespace ns_TESObjectCELL_SetNavMeshArray

// @f4 0x1403b1730  shared/tesforms/world/TESObjectCELL.cpp:12391
namespace ns_TESObjectCELL_AddNavmesh {
extern "C" void TESObjectCELL_CellRefLockEnter(void* self);
extern "C" void NavMeshArray_AddNavMesh(void* self, void** item, bool flag);

class NavMeshArray;
struct TESObjectCELL {
    uint8_t unk00[0x68];
    NavMeshArray* pNavMeshes;
    uint8_t unk70[0x50];
    uint32_t kSpinLock_OwningThread;
    volatile long unk_c4;
};

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" bool TESObjectCELL_AddNavmesh(TESObjectCELL* self, void** arspNewMesh)
{
    bool result = false;
    TESObjectCELL_CellRefLockEnter(self);
    if (self->pNavMeshes != nullptr) {
        void* ptr = *arspNewMesh;
        void* local = ptr;
        if (ptr != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(ptr)->refCount);
        }
        NavMeshArray_AddNavMesh(self->pNavMeshes, &local, true);
        result = true;
    }
    long eax = self->unk_c4;
    long ecx = eax - 1;
    if (ecx == 0) {
        self->kSpinLock_OwningThread = ecx;
        _mm_mfence();
        _InterlockedCompareExchange(&self->unk_c4, ecx, eax);
        return result;
    }
    _InterlockedDecrement(&self->unk_c4);
    return result;
}
}   // namespace ns_TESObjectCELL_AddNavmesh

// @f4 0x1403b1930  shared/tesforms/world/TESObjectCELL.cpp:12409
namespace ns_TESObjectCELL_RemoveNavmesh {
class TESFile { public: bool GetMaster() const; };

class TESForm { public:
    TESFile* GetFile(int idx);
};

class NavMesh : public TESForm { public:
    char pad[0x30 - sizeof(void*) * 0];
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { public:
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    ~BSTSmartPointer();
    T* pPtr;
};

class NavMeshArray { public:
    void RemoveNavMesh(BSTSmartPointer<NavMesh> spMesh);
};

class TESObjectCELL {
public:
    bool RemoveNavmesh(const BSTSmartPointer<NavMesh>& arspOldMesh);
private:
    void CellRefLockEnter();
public:

    char pad0[0x40];
    uint16_t sCellFlags;        // 0x40
    char pad1[0x68 - 0x42];
    NavMeshArray* pNavMeshes;   // 0x68
    char pad2[0xc0 - 0x70];
    BSSpinLock kSpinLock;       // 0xc0
};

// src: PC_PDB_2019 0x1403b1930
bool TESObjectCELL::RemoveNavmesh(const BSTSmartPointer<NavMesh>& arspOldMesh)
{
    bool removed = false;
    CellRefLockEnter();
    if (pNavMeshes) {
        TESFile* file = arspOldMesh.pPtr->GetFile(-1);
        if ((file && !arspOldMesh.pPtr->GetFile(-1)->GetMaster()) || (sCellFlags & 0x10)) {
            pNavMeshes->RemoveNavMesh(arspOldMesh);
            removed = true;
        }
    }
    kSpinLock.Unlock();
    return removed;
}
}   // namespace ns_TESObjectCELL_RemoveNavmesh

// @f4 0x1403b1a00  shared/tesforms/world/TESObjectCELL.cpp:12457
namespace ns_TESObjectCELL_ReplaceNavmesh {
struct NavMesh
{
    char field_0[0x30];
    long uiRefCount;
};

struct RefObjectPtr
{
    NavMesh* object;

    RefObjectPtr(const RefObjectPtr& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->uiRefCount);
    }
    ~RefObjectPtr();
};

class NavMeshArray;
struct TESObjectCELL
{
    char field_0[0x40];
    uint32_t flags;
    char field_44[0x24];
    NavMeshArray* pNavMeshes;
    char field_70[0x50];
    BSSpinLock lock;
    bool ReplaceNavmesh(const RefObjectPtr& object, const RefObjectPtr& source);
};

void TESObjectCELL_CellRefLockEnter(TESObjectCELL* owner);
void* TESForm_GetFile(NavMesh* object, int index);
bool TESFile_GetMaster(void* data);
void NavMeshArray_AddNavMesh(void* target, RefObjectPtr source, bool flag);
void NavMeshArray_RemoveNavMesh(void* target, RefObjectPtr object);

bool TESObjectCELL::ReplaceNavmesh(const RefObjectPtr& arspOldMesh, const RefObjectPtr& arspNewMesh)
{
    bool handled = false;
    TESObjectCELL_CellRefLockEnter(this);
    if (pNavMeshes)
    {
        if ((TESForm_GetFile(arspOldMesh.object, -1) && !TESFile_GetMaster(TESForm_GetFile(arspOldMesh.object, -1))) ||
            (flags & 0x10))
        {
            NavMeshArray_AddNavMesh(pNavMeshes, arspNewMesh, true);
            NavMeshArray_RemoveNavMesh(pNavMeshes, arspOldMesh);
            handled = true;
        }
    }
    uint32_t lockCount = lock.lockCount;
    if (lockCount - 1 == 0)
    {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
    return handled;
}
}   // namespace ns_TESObjectCELL_ReplaceNavmesh

// @f4 0x1403b1e80  shared/tesforms/world/TESObjectCELL.cpp:10324
namespace ns_TESObjectCELL_AttachToPortalGraph {
struct NiNode;
struct NodeMethods {
  void *destructor;
  void (*deleteThis)(NiNode *);
  void *sceneMethods[56];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
struct NiNode {
  NodeMethods *methods;
  long references;
  char sceneData[0x128-12];
  NiNode **children;
  unsigned short capacity, size;
  NiNode *child(unsigned short i) { return i < size ? children[i] : 0; }
};
struct BSPortalGraph { char graphState[0x70]; NiNode *root; };
template <class T> struct ArrayIterator {
  T *cursor;
  ArrayIterator(T *p) : cursor(p) {}
  T &operator*() const { return *cursor; }
  ArrayIterator &operator++() { ++cursor; return *this; }
  bool operator!=(const ArrayIterator &other) const { return cursor != other.cursor; }
};
typedef ArrayIterator<NiNode *> Iterator;
struct LOADED_CELL_DATA {
  char cellState[0xd8];
  NiNode **AttachedTransitionCellA_pBuffer;
  size_t capacity;
  unsigned AttachedTransitionCellA_iSize;
  char sceneState[0x1b8-0xec];
  BSPortalGraph *spPortalGraph;
  NiNode *root;

  bool empty() const { return AttachedTransitionCellA_iSize == 0; }
  Iterator begin() const { return empty() ? 0 : AttachedTransitionCellA_pBuffer; }
  Iterator end() const { return empty() ? 0 : AttachedTransitionCellA_pBuffer + AttachedTransitionCellA_iSize; }
};
struct TESWorldSpace { char worldData[0x88]; unsigned char flags; };
extern BSPortalGraph *TESWorldSpace_GetPortalGraph(TESWorldSpace *);
enum CellNode { ActorNode, MarkerNode, LandNode, StaticNode, DynamicNode, OcclusionPlane, PortalNode };
struct TESObjectCELL {
  char form[0x40];
  unsigned char flags;
  char state[0xc8-0x41];
  TESWorldSpace *world;
  LOADED_CELL_DATA *loaded;
  NiNode *child(unsigned short i) {
    return loaded && loaded->root ? loaded->root->child(i) : 0;
  }
    void AttachToPortalGraph();
};
extern NiNode *BSShaderManager_St;
extern void BSPortalGraph_AttachQAlwaysRenderChild(BSPortalGraph *, NiNode *);
extern void BSPortalGraph_AddUnboundNode(BSPortalGraph *, NiNode *);
struct VisibilityManager;
extern VisibilityManager *BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(VisibilityManager *, NiNode *);
// src: cell node indices, loaded cell data and the portal graph layout.
void TESObjectCELL::AttachToPortalGraph() {
  BSPortalGraph *graph = loaded ? loaded->spPortalGraph : 0;
  if (!graph)
    graph = !(flags & 1) && world ? TESWorldSpace_GetPortalGraph(world) : 0;
  BSPortalGraph_AttachQAlwaysRenderChild(graph, child(ActorNode));
  BSPortalGraph_AttachQAlwaysRenderChild(graph, BSShaderManager_St->size <= OcclusionPlane ? 0 : BSShaderManager_St->children[OcclusionPlane]);
  if (!(flags & 1) && world && (world->flags & 0x40)) {
    for (unsigned i = 0; i < 4; ++i) {
      NiNode *root = loaded ? loaded->root : 0;
      NiNode *group = root ? root->child(LandNode) : 0;
      BSPortalGraph_AttachQAlwaysRenderChild(graph, group ? group->children[i] : 0);
    }
  }
  BSPortalGraph_AttachQAlwaysRenderChild(graph, child(DynamicNode));
  if (flags & 1) {
    NiNode *node = child(PortalNode);
    node->methods->attachChild(node, graph->root, true);
  }
  BSPortalGraph_AddUnboundNode(graph, child(StaticNode));
  if (LOADED_CELL_DATA *data = loaded) {
    auto &&it = data->begin();
    auto end = data->end();
    for (; it != end; ++it) {
      NiNode *node = *it;
      if (node) {
        _InterlockedIncrement(&node->references);
        BSPortalGraph_AttachQAlwaysRenderChild(graph, node);
        BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, node);
        long remaining = _InterlockedDecrement(&node->references);
        if (!remaining)
          node->methods->deleteThis(node);
      }
    }
  }
}
}   // namespace ns_TESObjectCELL_AttachToPortalGraph

// @f4 0x1403b2140  shared/tesforms/world/TESObjectCELL.cpp:4083
namespace ns_TESObjectCELL_Load3D {
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};
struct NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3& operator=(const NiMatrix3& other) {
        for (int i = 0; i < 3; ++i) {
            const NiPoint4& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};
struct NiTransform { NiMatrix3 rotate; NiPoint3 translate; float scale; };
struct NiBound {
    NiPoint3 center;
    float radius;
    void Set(const NiPoint3& middle, float size) {
        center = middle;
        radius = size;
    }
};
struct NiNode;
struct BSMultiBoundAABB;
struct NiRefObject;
struct NiDispatch {
    void* deletingDestructor;
    void (*deleteThis)(NiRefObject*);
    void* objectMethods[43];
    void (*setAppCulled)(NiNode*, bool);
    void* updateMethods[12];
    void (*attachChild)(NiNode*, NiNode*, bool);
};
struct NiRefObject {
    NiDispatch* methods;
    volatile long references;
    unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
    unsigned long DecRefCount() {
        unsigned long remaining = _InterlockedDecrement(&references);
        if (remaining == 0) methods->deleteThis(this);
        return remaining;
    }
};
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
    NiPointer(T* object) : ptr(object) { if (object) object->IncRefCount(); }
    NiPointer& operator=(const NiPointer& other) { return *this = other.ptr; }
    void reset() {
        if (ptr) {
            ptr->DecRefCount();
            ptr = 0;
        }
    }
    T* operator->() const { return ptr; }
    NiPointer& operator=(T* object) {
        T* previous = ptr;
        if (previous != object) {
            if (object) object->IncRefCount();
            ptr = object;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }
};
struct ChildArray {
    void NiTArray_SetSize_NiAVObject_NiTNewInterface(unsigned short size);
    void SetGrowBy(unsigned short growth) { growBy = growth; }
    void* methods;
    NiNode** data;
    unsigned short capacity, freeIndex, size, growBy;
};
struct SceneFlags {
    enum Flag : unsigned __int64 { AlwaysDraw = 1ULL << 11, FixedBound = 1ULL << 13, PickOff = 1ULL << 44 };
    unsigned __int64 value;
    void Set(Flag flag, bool enabled) {
        if (enabled) value |= flag;
        else value &= ~static_cast<unsigned __int64>(flag);
    }
};
struct NiNode : NiRefObject {
    void SetAppCulled(bool culled) { methods->setAppCulled(this, culled); }
    void AttachChild(NiNode* child, bool firstAvailable) { methods->attachChild(this, child, firstAvailable); }
    void NiObjectNET_SetName(const FixedString& name);
    void NiObjectNET_SetName_2(FixedString& name);
    static NiNode* Create(unsigned short childCount = 0);
    const char* name;
    NiTimeController* controller;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    SceneFlags flags;
    void SetFixedBound(bool fixed) {
        flags.Set(SceneFlags::FixedBound, fixed);
    }
    void SetAlwaysDraw(bool enable) {
        flags.Set(SceneFlags::AlwaysDraw, enable);
        if (enable) {
            worldBound.Set(worldBound.center, 1.0f);
        }
    }
    void* userData;
    float fadeAmount;
    unsigned meshLOD;
    ChildArray children;
    long dirtyState;
    float meshLODFadeAmount;
};
struct __declspec(align(16)) BSMultiBoundAABB : NiRefObject {
    unsigned __int64 shapeState[2];
    NiPoint3 center;
    float centerAlignment;
    NiPoint3 halfExtent;
    float extentAlignment;
};
struct BoundDispatch {
    void* shapeMethods[48];
    void (*setCenter)(BSMultiBoundAABB*, const NiPoint3&);
};
struct BSMultiBound : NiRefObject {
    unsigned visitState;
    NiPointer<BSMultiBoundAABB> shape;
};
struct BSMultiBoundNode : NiNode {
    NiPointer<BSMultiBound> bound;
    unsigned cullMode, lastAccumulatedTime;
};
struct NiUpdateData {
    NiUpdateData() : time(0.0f), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    NiCamera* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
};
struct EXTERIOR_DATA {
    unsigned coordinateData[7];
    float worldX, worldY;
};
struct BSPortalGraph {
    unsigned char graphData[0x70];
    NiPointer<NiNode> sharedGeometry;
};
struct LOADED_CELL_DATA {
    unsigned char referenceMaps[0xc0], referenceArrays[0xc0], waterAndGeometryData[0x38];
    BSPortalGraph* spPortalGraph;
    NiPointer<NiNode> cell3D, lightMarkerNode, soundMarkerNode, multiBoundNode, combinedObjects;
};
enum CellCullMask {
    CullActors = 1u << 0,
    CullMarkers = 1u << 1,
    CullLand = 1u << 2,
    CullStatics = 1u << 3,
    CullMultiBounds = 1u << 5,
    CullWater = 1u << 6,
    CullGroup7 = 1u << 7,
    CullGroup8 = 1u << 8,
    CullLightMarkers = 1u << 9,
    CullSoundMarkers = 1u << 10
};

struct TESObjectCELL {
    enum CellState : unsigned char { Loading = 3, Loaded = 4 };
    void CreateLoadedData();
    void AttachMultiBoundNodes();
    void QueueVisibilityData();
    void InitHavok();
    BSPortalGraph* CreatePortalGraph();
    NiNode* Load3D();
    unsigned char form[0x20], fullName[0x10];
    unsigned __int64 grassCreateLock, grassTaskLock;
    unsigned short cellFlags, cellGameFlags;
    CellState cellState;
    bool autoWaterLoaded, cellDetached;
    ExtraDataList* extraList;
    EXTERIOR_DATA* exterior;
    TESObjectLAND* land;
    float waterHeight;
    NavMeshArray* navMeshes;
    unsigned char references[0x18];
    void* autoWater;
    unsigned char waterSet[0x30];
    unsigned __int64 spinLock;
    void* worldSpace;
    LOADED_CELL_DATA* loadedData;
};
struct SaveLoadManager {
    bool IsLoading() const { return ((flags >> 1) & 1) != 0; }
    bool IsSaving() const { return ((flags >> 4) & 1) != 0; }
    unsigned char saveLoadData[0x360];
    unsigned flags;
};
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
struct MemoryManager {
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return &MemoryManager_Instance_cbuffer;
    }
};
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
    unsigned previous;
    explicit AutoMemContext(unsigned current) : previous(etMemContextS) {
        etMemContextS = current;
    }
    void Restore() const { etMemContextS = previous; }
};
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_IDENTITY;
extern unsigned TESObjectCELL_iNodeCullFlags, S21_TESObjectCELL;
extern FixedString dynamicNode;
extern SaveLoadManager* pSaveLoadGame;
extern BSMultiBoundNode* BSMultiBoundNode_ctor(void*);
extern BSMultiBound* BSMultiBound_ctor(void*);
extern BSMultiBoundAABB* BSMultiBoundAABB_ctor(void*);
extern NiNode* NiNode_ctor(void*, unsigned short);
inline NiNode* NiNode::Create(unsigned short childCount) {
    void* storage = MemoryManager::GetSingleton()->Allocate(sizeof(NiNode), 16, true);
    return storage ? NiNode_ctor(storage, childCount) : 0;
}
extern FixedString* BSFixedString_ctor_char(FixedString*, const char*);
extern void BSFixedString_dtor(FixedString*);
extern void NiAVObject_Update(NiNode*, NiUpdateData&);
extern void BGSSaveLoadGame_InitForms(SaveLoadManager*, bool);
extern void atexit_TESObjectCELL_Load3D_dynamicNode();
extern int atexit_atonexit(void (*onExit)());

NiNode* TESObjectCELL::Load3D() {
    AutoMemContext cellContext(103);
    NiNode* existing = 0;
    if (loadedData) {
        existing = loadedData->cell3D.ptr;
    }
    NiNode* root = existing;
    if (!root) {
        cellState = Loading;
        cellDetached = false;
        void* memory = MemoryManager::GetSingleton()->Allocate(sizeof(BSMultiBoundNode), 16, true);
        BSMultiBoundNode* cellRoot = memory ? BSMultiBoundNode_ctor(memory) : 0;
        root = cellRoot;
        root->local.translate = NiPoint3_ZERO;
        root->local.rotate = NiMatrix3_IDENTITY;
        memory = MemoryManager::GetSingleton()->Allocate(sizeof(BSMultiBound), 0, false);
        BSMultiBound* bound = memory ? BSMultiBound_ctor(memory) : 0;
        memory = MemoryManager::GetSingleton()->Allocate(sizeof(BSMultiBoundAABB), 16, true);
        BSMultiBoundAABB* box = memory ? BSMultiBoundAABB_ctor(memory) : 0;
        NiPoint3 cellLoc;
        if (!(cellFlags & 1) && exterior) {
            cellLoc.x = exterior->worldX;
            cellLoc.y = exterior->worldY;
        } else {
            cellLoc.x = cellLoc.y = 0.0f;
        }
        cellLoc.z = 0.0f;
        cellLoc.x += 2048.0f;
        cellLoc.y += 2048.0f;
        reinterpret_cast<BoundDispatch*>(box->methods)->setCenter(box, cellLoc);
        box->halfExtent.x = 3072.0f;
        box->halfExtent.y = 3072.0f;
        box->halfExtent.z = 0.0f;
        bound->shape = box;
        cellRoot->bound = bound;
        root->SetFixedBound(true);
        root->SetAlwaysDraw(true);
        root->children.NiTArray_SetSize_NiAVObject_NiTNewInterface(10);

        NiNode* child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->children.SetGrowBy(32);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullActors) != 0);
        root->AttachChild(child, true);

        NiNode* markers = NiNode::Create();
        markers->SetAlwaysDraw(true);
        markers->SetFixedBound(true);
        markers->children.SetGrowBy(32);
        markers->flags.Set(SceneFlags::PickOff, true);
        markers->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullMarkers) != 0);
        root->AttachChild(markers, true);
        markers->children.NiTArray_SetSize_NiAVObject_NiTNewInterface(2);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->children.SetGrowBy(32);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullLightMarkers) != 0);
        markers->AttachChild(child, true);
        NiPointer<NiNode> lightMarker(child);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->children.SetGrowBy(32);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullSoundMarkers) != 0);
        markers->AttachChild(child, true);
        NiPointer<NiNode> soundMarker(child);

        NiNode* landNode = NiNode::Create();
        landNode->SetAlwaysDraw(true);
        landNode->SetFixedBound(true);
        landNode->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullLand) != 0);
        root->AttachChild(landNode, true);
        landNode->children.NiTArray_SetSize_NiAVObject_NiTNewInterface(4);

        for (size_t i = 0; i < 4; ++i) {
            memory = MemoryManager::GetSingleton()->Allocate(sizeof(BSMultiBoundNode), 16, true);
            BSMultiBoundNode* quadrant = memory ? BSMultiBoundNode_ctor(memory) : 0;
            quadrant->cullMode = 1;
            memory = MemoryManager::GetSingleton()->Allocate(sizeof(BSMultiBound), 0, false);
            BSMultiBound* region = memory ? BSMultiBound_ctor(memory) : 0;
            memory = MemoryManager::GetSingleton()->Allocate(sizeof(BSMultiBoundAABB), 16, true);
            region->shape = memory ? BSMultiBoundAABB_ctor(memory) : 0;
            quadrant->bound = region;
            landNode->AttachChild(quadrant, true);
        }

        NiNode* statics = NiNode::Create();
        statics->SetAlwaysDraw(true);
        statics->SetFixedBound(true);
        statics->children.SetGrowBy(32);
        statics->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullStatics) != 0);
        root->AttachChild(statics, true);

        NiPointer<NiNode> combined(NiNode::Create());
        combined->SetAlwaysDraw(true);
        combined->SetFixedBound(true);
        combined->children.SetGrowBy(32);
        statics->AttachChild(combined.ptr, true);

        if (!(S21_TESObjectCELL & 1)) {
            S21_TESObjectCELL |= 1;
            BSFixedString_ctor_char(&dynamicNode, "DynamicNode");
            atexit_atonexit(atexit_TESObjectCELL_Load3D_dynamicNode);
        }

        child = NiNode::Create();
        child->children.SetGrowBy(128);
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->NiObjectNET_SetName(dynamicNode);
        child->SetAppCulled(false);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullMultiBounds) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullWater) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullGroup7) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullGroup8) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        root->AttachChild(child, true);

        NiUpdateData UpdateData;
        NiAVObject_Update(root, UpdateData);
        CreateLoadedData();
        loadedData->cell3D = root;
        loadedData->lightMarkerNode = lightMarker;
        loadedData->soundMarkerNode = soundMarker;
        loadedData->combinedObjects = combined;
        AttachMultiBoundNodes();
        QueueVisibilityData();
        InitHavok();
        if (!pSaveLoadGame->IsLoading() && !pSaveLoadGame->IsSaving()) {
            bool startedLoad = (BGSSaveLoadGame_iThreadSpecificFlags & 1) == 0;
            BGSSaveLoadGame_iThreadSpecificFlags |= 1;
            bool wasUpdating = (BGSSaveLoadGame_iThreadSpecificFlags & 8) != 0;
            BGSSaveLoadGame_iThreadSpecificFlags |= 8;
            BGSSaveLoadGame_InitForms(pSaveLoadGame, false);
            if (wasUpdating) BGSSaveLoadGame_iThreadSpecificFlags |= 8;
            else BGSSaveLoadGame_iThreadSpecificFlags &= ~8u;
            if (!startedLoad) BGSSaveLoadGame_iThreadSpecificFlags |= 1;
            else BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
        }
        cellState = Loaded;
        combined.reset();
        soundMarker.reset();
        lightMarker.reset();
    }
    BSPortalGraph* graph = CreatePortalGraph();
    if (graph && !graph->sharedGeometry.ptr) {
        NiNode* portal = NiNode::Create();
        FixedString name;
        portal->NiObjectNET_SetName_2(*BSFixedString_ctor_char(&name, "Shared Portal Geometry"));
        BSFixedString_dtor(&name);
        portal->SetAlwaysDraw(true);
        portal->SetFixedBound(true);
        graph->sharedGeometry = portal;
    }
    cellContext.Restore();
    return root;
}
}   // namespace ns_TESObjectCELL_Load3D

// @f4 0x1403b30f0  shared/tesforms/world/TESObjectCELL.cpp:4061
namespace ns_TESObjectCELL_Get3D {
// The part's value at +0x1c0.  src: reasoned name
class NiNode;
struct LOADED_CELL_DATA {
    char unknown000[0x1c0];
    NiNode* value;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct TESObjectCELL {
    char unknown000[0xd0];
    LOADED_CELL_DATA* part;

    NiNode* TESObjectCELL_Get3D() const;
};

// The part's value, or null when there is no part.
NiNode* TESObjectCELL::TESObjectCELL_Get3D() const
{
    return part ? part->value : 0;
}
}   // namespace ns_TESObjectCELL_Get3D

// @f4 0x1403b3110  shared/tesforms/world/TESObjectCELL.cpp:4445
namespace ns_TESObjectCELL_Clear3D {
// addr: 0x1403b3110
// src: reasoned; PC_PDB_2019 0x1403b3110 (TESObjectCELL::Clear3D)

class bhkWorld;

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int DecRefCount() {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    long m_uiRefCount;
};

struct NiPointer {
    NiRefObject* m_pObject;
};

struct ExtraDataList {
    bhkWorld* ExtraDataList_GetbhkWorld();
    NiRefObject* ExtraDataList_GetCellHfCollision();
    void ExtraDataList_SetbhkWorld(bhkWorld* apWorld);
};

struct ListenerIface {
    void BSRagdollContactListenerModifierInterface_ProcessQueue();
};

struct RHandle {
    RHandle& BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(void* apEntry);
};

void FOIslandActivationListener_RemoveFromWorld(bhkWorld* apWorld);
bool NiObjectGarbage_Add(const NiPointer& aspObject);
extern ListenerIface* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
extern __declspec(thread) unsigned int etMemContextS;

struct ContextGuard {
    unsigned int saved;
    ContextGuard(unsigned int id) : saved(etMemContextS) { etMemContextS = id; }
    void Leave() { etMemContextS = saved; }
};

struct TESObjectCELL {
    char pad00[0x44];
    unsigned char cCellState;
    char bAutoWaterLoaded;
    unsigned char bCellDetached;
    char pad47[0x48 - 0x47];
    ExtraDataList* extraList;
    char pad50[0xd0 - 0x50];
    char* pLoadedData;
    char padd8[0xe0 - 0xd8];
    RHandle handle;

    void TESObjectCELL_FreeLoadedData();
    void TESObjectCELL_Clear3D();
};

void TESObjectCELL::TESObjectCELL_Clear3D()
{
    ContextGuard guard(0x67);
    bhkWorld* pWorld = extraList->ExtraDataList_GetbhkWorld();
    if (pWorld)
        FOIslandActivationListener_RemoveFromWorld(pWorld);
    cCellState = 1;
    TESObjectCELL_FreeLoadedData();
    NiRefObject* pHf = extraList->ExtraDataList_GetCellHfCollision();
    if (pHf) {
        NiPointer sp;
        sp.m_pObject = pHf;
        _InterlockedIncrement(&pHf->m_uiRefCount);
        NiObjectGarbage_Add(sp);
        if (sp.m_pObject)
            sp.m_pObject->DecRefCount();
    }
    BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface->BSRagdollContactListenerModifierInterface_ProcessQueue();
    extraList->ExtraDataList_SetbhkWorld(0);
    if (pLoadedData)
        *(int*)(pLoadedData + 0x204) = 0;
    if (pLoadedData)
        *(int*)(pLoadedData + 0x200) = 0;
    if (pLoadedData)
        *(int*)(pLoadedData + 0x208) = 0;
    handle.BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(0);
    cCellState = 0;
    bCellDetached = 0;
    guard.Leave();
}
}   // namespace ns_TESObjectCELL_Clear3D

// @f4 0x1403b3220  shared/tesforms/world/TESObjectCELL.cpp:4515
namespace ns_TESObjectCELL_GetOwner {
// The owner of a cell: the owner its extra data names, or else the owner of its encounter zone (the loaded cell
// data's zone, or the callee's answer for an unloaded cell) unless that is the zone at BGSEncounterZone_pNoZone.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 TESForms.h (the fields read here, the
// rest by offset).
class TESForm;         // src: RTTI
class ExtraDataList;   // src: RTTI
class BGSLocation;     // src: RTTI

// src: CommonLibF4 TESForms.h
struct ENCOUNTER_ZONE_DATA
{
    TESForm* zoneOwner;      // 00
    BGSLocation* location;   // 08
};

// src: RTTI (BGSEncounterZone); data after CommonLibF4 TESForms.h
class BGSEncounterZone
{
public:
    uint8_t unknown000[0x20];
    ENCOUNTER_ZONE_DATA data;   // 20
};

// src: CommonLibF4 TESForms.h
struct LOADED_CELL_DATA
{
    uint8_t unknown000[0x1F0];
    BGSEncounterZone* encounterZone;   // 1F0
};

extern BGSEncounterZone* BGSEncounterZone_pNoZone;   // a zone whose owner does not count

// src: RTTI (TESObjectCELL); fields after CommonLibF4 TESForms.h
class TESObjectCELL
{
public:
    TESForm* GetOwner();

    uint8_t unknown000[0x48];
    ExtraDataList* extraList;        // 48 (a BSTSmartPointer in CommonLibF4)
    uint8_t unknown050[0x80];
    LOADED_CELL_DATA* loadedData;    // D0
};

TESForm* ExtraDataList_GetOwner(ExtraDataList* extraList);            // the owner the extra data names
BGSEncounterZone* TESObjectCELL_CalculateEncounterZone(TESObjectCELL* cell);         // the zone of a cell without loaded data

TESForm* TESObjectCELL::GetOwner()
{
    TESForm* owner = ExtraDataList_GetOwner(extraList);
    if (!owner) {
        BGSEncounterZone* zone = loadedData ? loadedData->encounterZone : TESObjectCELL_CalculateEncounterZone(this);
        if (zone && zone != BGSEncounterZone_pNoZone) {
            owner = zone->data.zoneOwner;
        }
    }
    return owner;
}
}   // namespace ns_TESObjectCELL_GetOwner

// @f4 0x1403b3290  shared/tesforms/world/TESObjectCELL.cpp:4531
namespace ns_TESObjectCELL_GetOwnershipGlobal {
// TESObjectCELL_GetOwnershipGlobal: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetGlobal();
};

struct TESObjectCELL {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t GrassCreateLock;  // 30
    uint64_t GrassTaskLock;  // 38
    uint64_t unk40;  // 40
    ExtraDataList* inner;  // 48

    void TESObjectCELL_GetOwnershipGlobal();
};

void TESObjectCELL::TESObjectCELL_GetOwnershipGlobal()
{
    inner->ExtraDataList_GetGlobal();
}
}   // namespace ns_TESObjectCELL_GetOwnershipGlobal

// @f4 0x1403b32a0  shared/tesforms/world/TESObjectCELL.cpp:4538
namespace ns_TESObjectCELL_GetOwnershipRank {
struct Part;
int ExtraDataList_GetRank(Part* part);

// src: reasoned name
struct TESObjectCELL {
    char unknown000[0x48];
    Part* spExtraList;

    int TESObjectCELL_GetOwnershipRank();
};

// The part's index, with "none" (-1) read as 0.
int TESObjectCELL::TESObjectCELL_GetOwnershipRank()
{
    int index = ExtraDataList_GetRank(spExtraList);
    return index == -1 ? 0 : index;
}
}   // namespace ns_TESObjectCELL_GetOwnershipRank

// @f4 0x1403b32c0  shared/tesforms/world/TESObjectCELL.cpp:4671
namespace ns_TESObjectCELL_GetDetachTime {
// TESObjectCELL_GetDetachTime: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetDetachTime();
};

struct TESObjectCELL {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t GrassCreateLock;  // 30
    uint64_t GrassTaskLock;  // 38
    uint64_t unk40;  // 40
    ExtraDataList* inner;  // 48

    void TESObjectCELL_GetDetachTime();
};

void TESObjectCELL::TESObjectCELL_GetDetachTime()
{
    inner->ExtraDataList_GetDetachTime();
}
}   // namespace ns_TESObjectCELL_GetDetachTime

// @f4 0x1403b32d0  shared/tesforms/world/TESObjectCELL.cpp:4679
namespace ns_TESObjectCELL_SetDetachTime_uint {
struct LoadedCellData;
int32_t ExtraDataList_GetDetachTime(LoadedCellData* data);
void ExtraDataList_SetDetachTime(LoadedCellData* data, uint32_t flags);

struct GameSettings {
    uint8_t unk00[0x360];
    uint32_t flags;
};

struct GameState {
    uint8_t unk00[0x25];
    bool loading;
};

extern GameSettings* pSaveLoadGame;
extern GameState* appMain;

struct EXTERIOR_DATA {
    __forceinline EXTERIOR_DATA(const EXTERIOR_DATA& other) : x(other.x), y(other.y) {}

    int32_t x;
    int32_t y;
};

__forceinline bool TestBit(uint32_t value, uint32_t bit) {
    return ((value >> bit) & 1) != 0;
}

__forceinline bool FitsInByte(int32_t value) {
    return static_cast<uint32_t>(value + 0x80) <= 0xff;
}

class TESObjectCELL {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void SetFlags(uint32_t flags);
    virtual void ClearFlags(uint32_t flags);

    void TESObjectCELL_SetDetachTime_uint(uint32_t flags, bool force);

    uint8_t unk08[0x38];
    uint8_t stateFlags;
    uint8_t unk41[7];
    LoadedCellData* spExtraList;
    EXTERIOR_DATA* pCellData;
};

// Updates the cell's attachment flags.
void TESObjectCELL::TESObjectCELL_SetDetachTime_uint(uint32_t aiTime, bool abForce) {
    if (!abForce && aiTime == 0xffffffff && !ExtraDataList_GetDetachTime(spExtraList)) {
        return;
    }
    if (!((TestBit(pSaveLoadGame->flags, 1) || appMain->loading) && aiTime && !abForce)) {
        ExtraDataList_SetDetachTime(spExtraList, aiTime);
    }
    if (aiTime) {
        SetFlags(0x40000000);
        if (!(stateFlags & 1)) {
            EXTERIOR_DATA* point = pCellData;
            if (point) {
                EXTERIOR_DATA copy(*point);
                if (!FitsInByte(copy.x) || !FitsInByte(copy.y)) {
                    SetFlags(0x10000000);
                    return;
                }
            }
            SetFlags(0x20000000);
        }
    } else {
        ClearFlags(0x70000000);
    }
}
}   // namespace ns_TESObjectCELL_SetDetachTime_uint

// @f4 0x1403b33d0  shared/tesforms/world/TESObjectCELL.cpp:4716
namespace ns_TESObjectCELL_SetCellOwnership {
class TESObjectCELL;

class TESObjectCELL
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x40];
	unsigned __int64 spExtraList;
public:
    void SetCellOwnership(unsigned __int64 auiArg1);
};

void ExtraDataList_SetOwnership(unsigned __int64, unsigned __int64, unsigned int);

void TESObjectCELL::SetCellOwnership(unsigned __int64 pform)
{
	ExtraDataList_SetOwnership(spExtraList, pform, 0);
	V13(8);
}
}   // namespace ns_TESObjectCELL_SetCellOwnership

// @f4 0x1403b3400  shared/tesforms/world/TESObjectCELL.cpp:4728
namespace ns_TESObjectCELL_GetEncounterZone {
class BGSEncounterZone;
class TESObjectCELL;

BGSEncounterZone* TESObjectCELL_CalculateEncounterZone(TESObjectCELL* cell);

// A loaded cell's data: its encounter zone at 0x1f0.  src: modding community (CommonLibF4 LOADED_CELL_DATA)
struct LOADED_CELL_DATA {
    char unk000[0x1f0];
    BGSEncounterZone* encounterZone;
};

// A cell: its loaded data at 0xd0.  src: modding community (CommonLibF4 TESObjectCELL)
class TESObjectCELL {
public:
    BGSEncounterZone* GetEncounterZone();

    char unk00[0xd0];
    LOADED_CELL_DATA* loadedData;
};

// The cell's encounter zone: from the loaded data when the cell is loaded, else looked up.  src: modding community (CommonLibF4 + Address Library)
BGSEncounterZone* TESObjectCELL::GetEncounterZone()
{
    if (loadedData) {
        return loadedData->encounterZone;
    }
    return TESObjectCELL_CalculateEncounterZone(this);
}
}   // namespace ns_TESObjectCELL_GetEncounterZone

// @f4 0x1403b3420  shared/tesforms/world/TESObjectCELL.cpp:4740
namespace ns_TESObjectCELL_CalculateEncounterZone {
class BGSEncounterZone;
class BGSLocation
{
public:
    BGSEncounterZone* GetEncounterZone(bool abWorldspaceFallback) const;
};

class ExtraDataList
{
public:
    BGSEncounterZone* GetEncounterZone() const;
    BGSLocation* GetLocation() const;
};

class TESWorldSpace
{
public:
    BGSEncounterZone* GetEncounterZone() const;
};

class TESObjectCELL
{
public:
    BGSEncounterZone* CalculateEncounterZone() const;

    bool IsFlagBit3() const { return (formFlags >> 3) & 1; }

    char pad00[0x10];
    uint32_t formFlags;             // 0x10
    char pad14[0x40 - 0x14];
    uint16_t sCellFlags;            // 0x40
    char pad42[0x48 - 0x42];
    ExtraDataList* spExtraList;     // 0x48
    char pad50[0xc8 - 0x50];
    TESWorldSpace* pWorldSpace;     // 0xc8
};

// src: PC_PDB_2019 0x1403b3420
BGSEncounterZone* TESObjectCELL::CalculateEncounterZone() const
{
    BGSEncounterZone* zone = spExtraList->GetEncounterZone();
    if (!zone)
    {
        if (IsFlagBit3())
        {
            BGSLocation* location = spExtraList->GetLocation();
            if (location)
                zone = location->GetEncounterZone(true);
        }
        if (!zone && !(sCellFlags & 1) && pWorldSpace)
            zone = pWorldSpace->GetEncounterZone();
    }
    return zone;
}
}   // namespace ns_TESObjectCELL_CalculateEncounterZone

// @f4 0x1403b34c0  shared/tesforms/world/TESObjectCELL.cpp:14238
namespace ns_TESObjectCELL_IsCombinedObjectRef_TESObjectREFR {
extern "C" unsigned char bUseCombinedObjects_uValue_str;

struct BSReadWriteLock {
    unsigned char data[8];
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();
extern "C" void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed) throw();

struct ReadLockGuard {
    BSReadWriteLock* lock;

    ReadLockGuard(BSReadWriteLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct CombinedObjectNode {
    unsigned int formID;
    unsigned int pad;
    CombinedObjectNode* next;
};

struct CombinedObjectTable {
    unsigned char pad00[0x24];
    unsigned int mask;
    unsigned char pad28[8];
    CombinedObjectNode* end;
    unsigned char pad38[8];
    CombinedObjectNode* buckets;
};

struct BaseExtraList {
    unsigned char data[0x18];
};

struct ExtraDataList {
    unsigned char pad00[8];
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

struct TESObjectREFR {
    unsigned char pad00[0x14];
    unsigned int iFormID;
};

struct TESObjectCELL {
    unsigned char pad00[0x48];
    ExtraDataList* extraList;

    bool IsCombinedObjectRef(const TESObjectREFR& arRef) const;
};

extern "C" CombinedObjectTable* BaseExtraList_GetExtraData(BaseExtraList* list, unsigned char kind) throw();

// src: PC_PDB_2019 0x1403b34c0
bool TESObjectCELL::IsCombinedObjectRef(const TESObjectREFR& arRef) const
{
    if (bUseCombinedObjects_uValue_str)
    {
        ExtraDataList* pPtr = this->extraList;

        CombinedObjectTable* pTable;
        {
            ReadLockGuard guard(&pPtr->lock);
            pTable = BaseExtraList_GetExtraData(&pPtr->extraData, 0xC5);
        }

        if (!pTable)
            return false;

        unsigned int iFormID = arRef.iFormID;
        unsigned int aiCRC;
        BSCRC32_GenerateCRC_2(&aiCRC, iFormID, 0);

        CombinedObjectNode* buckets = pTable->buckets;
        if (!buckets)
            return false;

        CombinedObjectNode* node = buckets + (aiCRC & (pTable->mask - 1));
        if (!node || !node->next)
            return false;

        do
        {
            if (node->formID == iFormID)
                return true;
            node = node->next;
            if (!node)
                return false;
        } while (node != pTable->end);

        return false;
    }
    return false;
}
}   // namespace ns_TESObjectCELL_IsCombinedObjectRef_TESObjectREFR

// @f4 0x1403b3590  shared/tesforms/world/TESObjectCELL.cpp:14253
namespace ns_TESObjectCELL_IsCombinedObjectRef_uint {
class TESObjectREFR;
class TESObjectCELL;

class TESForm {
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual void vf050();
    virtual TESObjectREFR* AsReference();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60;
    unsigned long long unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0;
    TESObjectCELL* parentCell;
};

class TESObjectCELL {
public:
    static TESObjectREFR* IsCombinedObjectRef(unsigned int auiRefID);
    bool IsCombinedObjectRef(const TESObjectREFR& arRef) const;
};

// src: PC_PDB_2019 0x1403b3590
TESObjectREFR* TESObjectCELL::IsCombinedObjectRef(unsigned int auiRefID)
{
    TESObjectREFR* pRef = nullptr;
    TESForm* pForm = TESForm::GetFormByNumericID(auiRefID);
    if (pForm) {
        pRef = pForm->AsReference();
        if (pRef) {
            TESObjectCELL* pCell = pRef->parentCell;
            if (!pCell || !pCell->IsCombinedObjectRef(*pRef))
                pRef = nullptr;
        }
    }
    return pRef;
}
}   // namespace ns_TESObjectCELL_IsCombinedObjectRef_uint

// @f4 0x1403b3820  shared/tesforms/world/TESObjectCELL.cpp:14284
namespace ns_TESObjectCELL_HasLoadedCombinedObjects {
extern "C" int BGSCombinedCellGeometryDB_CheckHandleForCell(void* a1, void* a2);

struct LOADED_CELL_DATA
{
    char pad000[0x188];
    char m_sub188[0x88];
    int CombinedObjectsAttached;
};

struct TESObjectCELL
{
    char pad000[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    bool HasLoadedCombinedObjects();
};

bool TESObjectCELL::HasLoadedCombinedObjects()
{
    LOADED_CELL_DATA* p = pLoadedData;
    bool result = false;
    if (p != NULL)
    {
        result = p->CombinedObjectsAttached != 0;
        if (result)
            return result;
    }
    else
        result = false;
    LOADED_CELL_DATA* q = pLoadedData;
    if (q != NULL)
        result = BGSCombinedCellGeometryDB_CheckHandleForCell((char*)q + 0x188, this) == 0;
    return result;
}
}   // namespace ns_TESObjectCELL_HasLoadedCombinedObjects

// @f4 0x1403b3870  shared/tesforms/world/TESObjectCELL.cpp:14277
// src: reasoned — tests a count in an optional object state block.
uint32_t HasObjectStateCount(const void *object) {
  const void *state = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0xD0);
  uint32_t result = 0;
  if (state) {
    result = *reinterpret_cast<const uint32_t *>(
                 static_cast<const uint8_t *>(state) + 0x210) != 0;
  }
  return result;
}

// @f4 0x1403b3890  shared/tesforms/world/TESObjectCELL.cpp:4556
namespace ns_TESObjectCELL_GetHasLockList {
// The looked-up result with its type byte.  src: reasoned name
struct BGSListForm
{
    uint8_t pad000[0x1a];
    uint8_t cFormType;   // +0x1a
};

// The object holding the lookup handle.  src: reasoned name
class ExtraDataList;
struct TESObjectCELL
{
    uint8_t pad000[0x48];
    ExtraDataList*   spExtraList;   // +0x48
    bool GetHasLockList();
};

// Looks the handle up.  src: reasoned name
extern "C" BGSListForm* ExtraDataList_GetLockList(void* p);
// Tests the result.  src: reasoned name
extern "C" int BGSListForm_QSizeOfArray(BGSListForm* r);

// Returns true unless the result is missing or the type is the special one.
// src: reasoned name
bool TESObjectCELL::GetHasLockList()
{
    BGSListForm* r = ExtraDataList_GetLockList(spExtraList);
    if (r != NULL)
    {
        if (r->cFormType == 0x5e)
            return BGSListForm_QSizeOfArray(r) != 0;
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectCELL_GetHasLockList

// @f4 0x1403b38d0  shared/tesforms/world/TESObjectCELL.cpp:4603
namespace ns_TESObjectCELL_GetActorInLockList {
__int64 ExtraDataList_GetLockList(__int64);
__int64 Actor_GetActorBase(__int64);

struct Fl_32_48It { __int64* p; Fl_32_48It(__int64* q) : p(q) {} __int64& operator*() const { return *p; } Fl_32_48It& operator++() { ++p; return *this; } bool operator!=(const Fl_32_48It& o) const { return p != o.p; } }; struct Fl_32_48 { char p0[32]; __int64* data; char p1[8]; unsigned int count; bool empty() const { return count == 0; } Fl_32_48It begin() { return Fl_32_48It(empty() ? 0 : data); } Fl_32_48It end() { return Fl_32_48It(empty() ? 0 : data + count); } }; bool TESObjectCELL_GetActorInLockList(__int64 self, __int64 arActor)
{
    __int64 v1004;
    ;
    __int64 lockList;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1021;
    __int64 actorBase;
    unsigned char v1035;
    __int64 v1038;
    bool v1039;
    __int64 actorBase2;
    ;
    ;
    __int64 v1055;
    ;
    ;
    ;
    ;
    unsigned char v1066;
    bool vret = false;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 72));
    ;
    lockList = (__int64)ExtraDataList_GetLockList((__int64)(v1004));
    v1019 = (__int64)(lockList);
    if (lockList != (__int64)0) {
        v1020 = (unsigned int)(*(unsigned char*)((char*)(lockList) + 26));
        if (v1020 == (unsigned int)45) {
            v1021 = (__int64)((arActor));
            actorBase = (__int64)Actor_GetActorBase((__int64)(v1021));
            v1035 = (unsigned char)(actorBase == v1019);
            vret = (((unsigned char)(v1035)) != 0); goto L_ret;
        }
        if (v1020 == (unsigned int)94) {
            v1038 = (__int64)((arActor));
            v1039 = 0;
            actorBase2 = (__int64)Actor_GetActorBase((__int64)(v1038));

            v1055 = (__int64)(actorBase2);

            for (__int64 fl_x53 : *(Fl_32_48*)(v1019)) {

                if (fl_x53 == v1055) {
                v1039 = 1; break;
                }

            }

            vret = v1039; goto L_ret;
        }
    }
    v1066 = (unsigned char)((unsigned char)0);
    L_ret:; return vret;
}
}   // namespace ns_TESObjectCELL_GetActorInLockList

// @f4 0x1403b3b40  shared/tesforms/world/TESObjectCELL.cpp:4773
namespace ns_TESObjectCELL_SetDetachTime {
class TESObjectCELL;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;

void TESObjectCELL_SetDetachTime_uint(void*, uint32_t, int);
uint32_t Calendar_GetHoursPassed(void*);

void TESObjectCELL_SetDetachTime(TESObjectCELL* object)
{
    TESObjectCELL_SetDetachTime_uint(object, Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_Calendar), 0);
}
}   // namespace ns_TESObjectCELL_SetDetachTime

// @f4 0x1403b3b70  shared/tesforms/world/TESObjectCELL.cpp:14297
namespace ns_TESObjectCELL_QueueCombinedObjectArt {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

extern bool bUseCombinedObjects_uValue_str; // whether the feature is enabled

// src: modding community (Sky singleton)
struct LocalSky
{
    uint8_t unk00[0x58];
    void*   unk58; // 0x58
};

extern LocalSky* tes_2;

struct TESObjectCELL;

struct LOADED_CELL_DATA
{
    uint8_t  unk000[0x188];
    void*    first;  // 0x188
    void*    second; // 0x190
    uint8_t  unk198[0x78];
    uint32_t state;  // 0x210
};

void BGSCombinedCellGeometryDB_UpdateRequest(void** first, void** second, TESObjectCELL* reference, uint32_t mode) throw();

struct TESObjectCELL
{
    void TESObjectCELL_QueueCombinedObjectArt();

    uint8_t         unk00[0x40];
    uint8_t         flags; // 0x40
    uint8_t         unk41[0x8F];
    LOADED_CELL_DATA* data;  // 0xD0
};

// In memory context 0x67: refreshes the reference's data when enabled, and marks it when it has nothing.
void TESObjectCELL::TESObjectCELL_QueueCombinedObjectArt()
{
    MemoryContextScope scope(0x67);
    if (bUseCombinedObjects_uValue_str)
    {
        uint32_t mode = ((flags & 1) || tes_2->unk58) ? 3 : 1;
        BGSCombinedCellGeometryDB_UpdateRequest(&data->first, &data->second, this, mode);
    }
    if (!data->first)
    {
        data->state = 1;
    }
}
}   // namespace ns_TESObjectCELL_QueueCombinedObjectArt

// @f4 0x1403b4610  shared/tesforms/world/TESObjectCELL.cpp:14630
namespace ns_TESObjectCELL_GetAttachedTransitionCell {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    void* pData;   // BSStringPool::Entry*
};

class NiNode : public NiRefObject
{
public:
    BSFixedString m_name;   // +0x10 (NiObjectNET)
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() {
        if (!size) return BSTArrayIterator<T>(nullptr);
        return BSTArrayIterator<T>(static_cast<T*>(data));
    }
    BSTArrayIterator<T> end() {
        // Q14: Select the end pointer before constructing the iterator.
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(data) + size);
    }
};

struct LOADED_CELL_DATA
{
    char pad000[0xd8];
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> TransitionCells;   // +0xd8
};

class TESObjectCELL
{
public:
    NiNode* GetAttachedTransitionCell(const BSFixedString& arName) const;

    char pad00[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // +0xd0
};

// src: PC_PDB_2019 0x1403b4610
NiNode* TESObjectCELL::GetAttachedTransitionCell(const BSFixedString& arName) const
{
    // Q14: Save the first match and return it after the loop.
    NiNode* found = nullptr;
    if (pLoadedData) {
        for (NiNode* node : pLoadedData->TransitionCells) {
            if (node && node->m_name == arName) {
                found = node;
                break;
            }
        }
    }
    return found;
}
}   // namespace ns_TESObjectCELL_GetAttachedTransitionCell

// @f4 0x1403b4680  shared/tesforms/world/TESObjectCELL.cpp:14651
extern "C" {
    extern void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiNode(void* rcx, void* rdx);
}

extern "C" void TESObjectCELL_AddAttachedTransitionCell(void* rcx, void* rdx)
{
    struct TargetObject {
        uint8_t unk00[0xd0];
        void* ptr;
    };

    TargetObject* obj = (TargetObject*)rcx;
    void* rcx_ptr = obj->ptr;

    if (rcx_ptr != nullptr && rdx != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)rcx_ptr + 0xd8;
        BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiNode(adjusted_ptr, rdx);
    }
}

// @f4 0x1403b46b0  shared/tesforms/world/TESObjectCELL.cpp:15777
namespace ns_TESObjectCELL_RegisterCombinedObjectVisibility {
class TESObjectCELL;
class BSFadeNode;

template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(uint32_t auiBit) const { return (m_uFlags >> auiBit) & 1; }

    T m_uFlags;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();

    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject_m_pObject;
    NiTFlags<uint64_t, NiAVObject> flags;  // +0x108
};

template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSPreCulledObjects {
    void UpdateIDto3DMap(uint32_t auiID, NiAVObject* apObject);
}

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

extern TES* tes_2;

// Element storage of the combined-object array (stand-in for the engine's array template).
template <class T>
class CombinedArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? 0 : static_cast<T*>(data); }
    T* end() const { return empty() ? 0 : static_cast<T*>(data) + size; }
};

class LOADED_CELL_DATA {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t EmittanceSourceRefMap_pTerminator;
    uint64_t unk20;
    uint64_t EmittanceSourceRefMap_pTable;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t EmittanceLightRefMap_pTerminator;
    uint64_t unk50;
    uint64_t EmittanceLightRefMap_pTable;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t MultiboundRefMap_pTerminator;
    uint64_t unk80;
    uint64_t MultiboundRefMap_pTable;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t RefMultiboundMap_pTerminator;
    uint64_t unkb0;
    uint64_t RefMultiboundMap_pTable;
    CombinedArray<NiPointer<NiAVObject> > CombinedObjects;  // +0xc0
    uint64_t AttachedTransitionCellA_pBuffer;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t AnimatedRefA_pBuffer;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t FlickeringLightA_pBuffer;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t MovingRefs_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t DecalRefsA_pBuffer;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t SkyActorsA_pBuffer;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t FlightAvoidAreasA_pBuffer;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t hCombinedGeometry_pEntry;
    uint64_t spCombinedGeometryTask_m_pObject;
    uint64_t unk198;
    uint64_t ActivatingRefs_m_pkNext;
    uint64_t unk1a8;
    uint64_t WaterRefs_m_pkNext;
    uint64_t spPortalGraph_m_pObject;
    uint64_t spCell3D_m_pObject;
    uint64_t spLightMarkerNode_m_pObject;
    uint64_t spSoundMarkerNode_m_pObject;
    uint64_t spMultiBoundNode_m_pObject;
    uint64_t spCombinedObjects_m_pObject;
    uint64_t spCombinedStaticCollision_m_pObject;
    uint64_t pEncounterZone;
    uint64_t uiVisibleDistantFadeInTime;
    uint64_t unk200;
    uint64_t unk208;
    uint32_t CombinedObjectsAttached_Value;
    uint16_t unk214;
    bool bCombinedObjectVisibilityRegistered;  // +0x216
};

class EXTERIOR_DATA {
public:
    int32_t iCellX;  // +0x00
    int32_t iCellY;  // +0x04
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
};

class TESFullName {
public:
    virtual ~TESFullName();
    uint64_t sFullName;
};

class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;
class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    int32_t GetDataX() const { return (!IsInterior() && pCellDataExterior) ? pCellDataExterior->iCellX : 0; }
    int32_t GetDataY() const { return (!IsInterior() && pCellDataExterior) ? pCellDataExterior->iCellY : 0; }

    void RegisterCombinedObjectVisibility();

    BSSpinLock GrassCreateLock;      // +0x30
    BSSpinLock GrassTaskLock;        // +0x38
    uint16_t sCellFlags;             // +0x40
    uint16_t sCellGameFlags;         // +0x42
    uint8_t cCellState;              // +0x44
    bool bAutoWaterLoaded;           // +0x45
    bool bCellDetached;              // +0x46
    ExtraDataList* spExtraList;               // +0x48
    EXTERIOR_DATA* pCellDataExterior;  // +0x50
    TESObjectLAND* pCellLand;                 // +0x58
    float fWaterHeight;              // +0x60
    NavMeshArray* pNavMeshes;                // +0x68
    void* ReferencesA[3];            // +0x70
    void* spAutoWater;               // +0x88
    void* WaterSet[6];               // +0x90
    BSSpinLock kSpinLock;            // +0xc0
    void* pWorldSpace;               // +0xc8
    LOADED_CELL_DATA* pLoadedData;   // +0xd0
};

// src: PC_PDB_2019 0x1403b46b0
void TESObjectCELL::RegisterCombinedObjectVisibility()
{
    if (!tes_2->IsCellLoaded(this, true))
        return;
    if (pLoadedData->bCombinedObjectVisibilityRegistered || !pLoadedData->CombinedObjects.size)
        return;

    int32_t iX = GetDataX();
    int32_t iY = GetDataY();
    uint32_t uiIndex = 0;
    for (NiPointer<NiAVObject>& spObject : pLoadedData->CombinedObjects) {
        NiAVObject* pObject = spObject.m_pObject;
        if (pObject->flags.GetBit(14) && pObject->IsFadeNode()) {
            uint32_t uiID = 0xfd000000 | (uiIndex & 0x3fff);
            int32_t iCellX = iX % 32;
            int32_t iCellY = iY % 32;
            if (iCellX < 0)
                iCellX += 32;
            if (iCellY < 0)
                iCellY += 32;
            uiID |= ((iCellX << 5) | iCellY) << 14;
            ++uiIndex;
            BSPreCulledObjects::UpdateIDto3DMap(uiID, spObject.m_pObject);
        }
    }
    pLoadedData->bCombinedObjectVisibilityRegistered = true;
}
}   // namespace ns_TESObjectCELL_RegisterCombinedObjectVisibility

// @f4 0x1403b4830  shared/tesforms/world/TESObjectCELL.cpp:15804
class Unknown_Element {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* Unk30();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;

    bool IsFlag14Set() const { return ((unk108 >> 14) & 1) != 0; }
};

// A position in the owner's element list.
struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Element** pos) : pos(pos) {}

    Unknown_Element** pos;
};

class Unknown_Owner {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    BSTArrayHeapAllocator unkC0;
    BSTArrayBase unkD0;
    uint32_t unkD4;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint32_t unk210;
    uint16_t unk214;
    bool unk216;

    Unknown_Element** Data() { return static_cast<Unknown_Element**>(unkC0.data); }
    Unknown_Iterator begin()
    {
        Unknown_Element** first = nullptr;
        if (unkD0.size) {
            first = Data();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Element** last;
        if (unkD0.size == 0) {
            last = nullptr;
        } else {
            last = Data() + unkD0.size;
        }
        return Unknown_Iterator(last);
    }
};

struct Unknown_Cell {
    int32_t x;
    int32_t y;
};

void BSPreCulledObjects_UpdateIDto3DMap(uint32_t id, uint32_t arg);


class Unknown {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
    uint16_t unk42;
    uint32_t unk44;
    uint64_t unk48;
    Unknown_Cell* unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    Unknown_Owner* unkD0;

    int GetCellX() const { return (!(unk40 & 1) && unk50) ? unk50->x : 0; }
    int GetCellY() const { return (!(unk40 & 1) && unk50) ? unk50->y : 0; }

    void TESObjectCELL_UnregisterCombinedObjectVisibility();
};

void Unknown::TESObjectCELL_UnregisterCombinedObjectVisibility()
{
    Unknown_Owner* owner = unkD0;
    if (!owner || !owner->unk216 || !owner->unkD0.size) {
        return;
    }
    int x = GetCellX();
    int y = GetCellY();
    uint32_t index = 0;
    Unknown_Owner* list = unkD0;
    Unknown_Iterator it = list->begin();
    Unknown_Iterator last = list->end();
    for (; it.pos != last.pos; ++it.pos) {
        Unknown_Element* element = *it.pos;       if (element->IsFlag14Set() && element->Unk30()) {
            uint32_t id = (index & 0x3fff) | 0xfd000000;
            int cellX = x % 32;
            int cellY = y % 32;
            if (cellX < 0) {
                cellX += 32;
            }
            if (cellY < 0) {
                cellY += 32;
            }
            uint32_t packed = (((cellX << 5) | cellY) << 14) | id;
            ++index;
            BSPreCulledObjects_UpdateIDto3DMap(packed, 0);
        }
    }
    unkD0->unk216 = false;
}

// @f4 0x1403b49a0  shared/tesforms/world/TESObjectCELL.cpp:6379
namespace ns_TESObjectCELL_GetbhkWorld {
class bhkWorld;
class ExtraCellData;

extern bhkWorld** BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

bhkWorld* ExtraDataList_GetbhkWorld(ExtraCellData* data);

// A cell: flags at 0x40 (bit 0: interior), its interior data at 0x48.  src: modding community (F4SE TESObjectCELL)
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();

    uint8_t GetFlags() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x40); }
    ExtraCellData* GetCellData() const { return *reinterpret_cast<ExtraCellData* const*>(reinterpret_cast<const char*>(this) + 0x48); }
};

// The physics world of the cell: an interior's own, or the exterior world.  src: modding community (F4SE 0.6.23)
bhkWorld* TESObjectCELL::GetHavokWorld()
{
    if (GetFlags() & 1) {
        return ExtraDataList_GetbhkWorld(GetCellData());
    }
    return *BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
}
}   // namespace ns_TESObjectCELL_GetbhkWorld

// @f4 0x1403b49c0  shared/tesforms/world/TESObjectCELL.cpp:10757
namespace ns_TESObjectCELL_SetupCellHfCollision {
struct TESObjectCELL;
struct Object2;

class ExtraDataList;
struct TESObjectCELL
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    ExtraDataList* spExtraList; // +0x48
    void SetupCellHfCollision();
};

struct Object2
{
    void* m0; // +0x0
};

extern Object2* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern __declspec(thread) int etMemContextS;
void* CellHfCollision_Add(void*, void*);
void* ExtraDataList_GetbhkWorld(void*);
void* ExtraDataList_GetCellHfCollision(void*);

void TESObjectCELL::SetupCellHfCollision()
{
    void* value3;
    if ((m40 & 1) != 0)
    {
        void* result = ExtraDataList_GetbhkWorld(spExtraList);
        value3 = result;
    }
    else
    {
        value3 = BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->m0;
    }
    void* result2 = ExtraDataList_GetCellHfCollision(spExtraList);
    if (value3 != 0 && result2 != 0)
    {
        int value5 = etMemContextS;
        etMemContextS = 0x37;
        CellHfCollision_Add(result2, value3);
        etMemContextS = value5;
    }
}
}   // namespace ns_TESObjectCELL_SetupCellHfCollision

// @f4 0x1403b4a50  shared/tesforms/world/TESObjectCELL.cpp:4500
namespace ns_TESObjectCELL_FreeCellHfCollision {
uint64_t ExtraDataList_GetCellHfCollision(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t NiObjectGarbage_Add(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void TESObjectCELL_FreeCellHfCollision(uint64_t self)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    const uint64_t callResult81 = ExtraDataList_GetCellHfCollision(value41);
    if (!(callResult81 == 0)) {
        outputValue1 = callResult81;
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult81)->value);
        NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value371 = outputValue1;
        if (!(value371 == 0)) {
            const uint32_t atomicValue471 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value371)->value));
            if (!(atomicValue471 != 0)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value371);
                reinterpret_cast<NiRefObject*>(value371)->Invoke();
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_FreeCellHfCollision

// @f4 0x1403b4aa0  shared/tesforms/world/TESObjectCELL.cpp:11078
namespace ns_TESObjectCELL_Pick {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// src: PC_PDB_2019 (bhkPickData, reduced: the hit body's collision filter info inside npResult)
class bhkPickData
{
public:
    NiAVObject* GetNiAVObject() const throw();

    char m_unk00[0xac];
    unsigned int uiHitCollisionFilterInfo;   // ac (npResult)
};

// src: PC_PDB_2019
class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData) throw();
};

// src: PC_PDB_2019
class ExtraDataList
{
public:
    bhkWorld* GetbhkWorld() const throw();
};

// src: PC_PDB_2019 (ExteriorCellSingleton, reduced: the exterior physics world first)
struct ExteriorCellSingleton
{
    bhkWorld* pWorld;   // 00
};

// ExteriorCellSingleton::pInstanceS
extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

// src: PC_PDB_2019 (LOADED_CELL_DATA, reduced; the object returned for ground hits, reasoned name)
struct LOADED_CELL_DATA
{
    char m_unk000[0x1c0];
    NiAVObject* pGroundObject;   // 1c0
};

// collision layer of the cell's ground  src: modding community (COL_LAYER 17 = L_GROUND)
enum COL_LAYER
{
    COL_LAYER_GROUND = 17
};

// src: PC_PDB_2019 (TESObjectCELL, reduced to the fields used here)
class TESObjectCELL
{
public:
    enum
    {
        CF_INTERIOR = 1
    };

    NiAVObject* Pick(bhkPickData& arResult);

    char m_unk00[0x40];
    unsigned short sCellFlags;        // 40
    unsigned short sCellGameFlags;    // 42
    char m_unk44[0x4];
    ExtraDataList* spExtraList;       // 48
    char m_unk50[0x80];
    LOADED_CELL_DATA* pLoadedData;    // d0
};

// src: PC_PDB_2019 0x1403b4aa0
NiAVObject* TESObjectCELL::Pick(bhkPickData& arResult)
{
    MemoryContextScope scope(0x32);
    bhkWorld* pWorld;
    if (sCellFlags & CF_INTERIOR)
        pWorld = spExtraList->GetbhkWorld();
    else
        pWorld = BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pWorld;
    if (pWorld && pWorld->PickObject(arResult))
    {
        if ((COL_LAYER)(arResult.uiHitCollisionFilterInfo & 0x7f) == COL_LAYER_GROUND)
        {
            NiAVObject* pGround = 0;
            if (pLoadedData)
                pGround = pLoadedData->pGroundObject;
            return pGround;
        }
        return arResult.GetNiAVObject();
    }
    return 0;
}
}   // namespace ns_TESObjectCELL_Pick

// @f4 0x1403b4b60  shared/tesforms/world/TESObjectCELL.cpp:11276
namespace ns_TESObjectCELL_GetLandHeight {
class TESObjectCELL;
extern "C" void* TESObjectCELL_GetLand(void* self);
extern "C" bool TESObjectLAND_GetLandHeight_NiPoint3(void* self, void* a, void* b);

extern "C" bool TESObjectCELL_GetLandHeight(TESObjectCELL* self, void* arPos, uint32_t* arHeight)
{
    void* result = TESObjectCELL_GetLand(self);
    if (result != nullptr) {
        return TESObjectLAND_GetLandHeight_NiPoint3(result, arPos, arHeight);
    }
    *arHeight = 0;
    return false;
}
}   // namespace ns_TESObjectCELL_GetLandHeight

// @f4 0x1403b4bb0  shared/tesforms/world/TESObjectCELL.cpp:4937
namespace ns_TESObjectCELL_GetRegionList {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() throw() { etMemContextS = saved; }

    uint32_t saved;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CellData;
struct ExtraList;

CellData* ExtraDataList_GetRegionList(ExtraList* list) throw();
void ExtraDataList_SetRegionList(ExtraList* list, CellData* data) throw();
// Builds the data in the given memory and returns it.
CellData* TESRegionList_ctor(void* memory, uint32_t mode) throw();

struct TESObjectCELL {
    CellData* TESObjectCELL_GetRegionList(bool create) throw();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint8_t flags;
    uint8_t unk41;
    uint16_t sCellGameFlags;
    uint32_t unk44;
    ExtraList* spExtraList;
};

// Returns the cell's data; when there is none yet and it is asked for, makes it (in allocation context 0x62).
// Cells whose first flag is set never have any.
CellData* TESObjectCELL::TESObjectCELL_GetRegionList(bool abCreateIfNotFound) throw()
{
    AllocationContextScope scope(0x62);
    if (flags & 1) {
        return 0;
    }
    CellData* data = ExtraDataList_GetRegionList(spExtraList);
    if (!data && abCreateIfNotFound) {
        void* memory = GetMemoryManager()->Allocate(0x20, 0, false);
        data = memory ? TESRegionList_ctor(memory, 0) : 0;
        ExtraDataList_SetRegionList(spExtraList, data);
    }
    return data;
}
}   // namespace ns_TESObjectCELL_GetRegionList

// @f4 0x1403b4d40  shared/tesforms/world/TESObjectCELL.cpp:4987
namespace ns_TESObjectCELL_GetExteriorWaterHeight {
// addr: 0x1403b4d40
// src: reasoned

float TESWorldSpace_GetDefaultWaterHeight(void* source);

struct TESObjectCELL
{
    float TESObjectCELL_GetExteriorWaterHeight() const;

    bool HasWater() const { return ((sCellFlags >> 1) & 1) != 0; }
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    uint8_t  unk00[0x40];
    uint16_t sCellFlags;       // 0x40
    uint8_t  unk42[0x1e];
    float    fWaterHeight;       // 0x60
    uint8_t  unk64[0x64];
    void*    pWorldSpace;      // 0xc8
};

float TESObjectCELL::TESObjectCELL_GetExteriorWaterHeight() const
{
    float result = -3.402823466e+38f;
    if (HasWater() && !IsInterior())
    {
        if (!(fWaterHeight >= 2147483648.0f))
        {
            result = fWaterHeight;
        }
        else if (pWorldSpace)
        {
            result = TESWorldSpace_GetDefaultWaterHeight(pWorldSpace);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_GetExteriorWaterHeight

// @f4 0x1403b4d90  shared/tesforms/world/TESObjectCELL.cpp:5125
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_GetWaterHeight {
#define NIPOINT3_SPECIAL_MEMBERS

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class ExtraDataList;
class bhkWorld;
struct LOADED_CELL_DATA;
struct NavMeshArray;
class TESObjectLAND;
class BGSLightingTemplate;

template <unsigned int T_BITS, unsigned int T_AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class ExtraDataList {
public:
    bhkWorld* GetbhkWorld() const;
};

class TESWorldSpace {
public:
    float GetDefaultWaterHeight();
};

class ExteriorCellSingleton {
public:
    bhkWorld* pWorld;
};

extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

struct GridCell {
    TESObjectCELL* pCell;
};

class GridCellArray {
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiGridSize;
};

class TES {
public:
    TESObjectCELL* GetSkyCell() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t pGridDistantA;
    GridCellArray* pGridCellArray;
    uint64_t pObjRoot;
    uint64_t pLODLandRoot;
    uint64_t pObjLODWaterRoot;
    uint64_t pObjLight;
    uint64_t pObjFog;
    uint64_t unk48;
    uint64_t unk50;
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;

class INTERIOR_DATA;
class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool HasWater() const { return (sCellFlags >> 1) & 1; }
    bhkWorld* GetPhysicsWorld() const {
        return IsInterior() ? spExtraList->GetbhkWorld() : BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pWorld;
    }

    bool GetWaterHeight(
        const NiPoint3& arPos,
        float& arHeight,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* aphOutWaterRef);

private:
    bool GetWaterHeightForLoadedData(
        LOADED_CELL_DATA* apLoadedData,
        bhkWorld* apWorld,
        const NiPoint3& arPos,
        float& arHeight,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* aphOutWaterRef) const;

public:

    void* pFullNameVtbl;
    BSFixedString cFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArrayHeapAllocator kReferencesAlloc;
    BSTArrayBase kReferencesBase;
    void* spAutoWater;
    uint64_t WaterSet[6];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    uint64_t hVisibilityData;
    unsigned int RootVisibilityCellID;
    unsigned short usVisCalcDate;
    unsigned short usPreCombineDate;
};

struct WaterHeightCellFunctor {
    TESObjectCELL* pThis;
    bool* pHitWater;
    const NiPoint3* pStartingPos;
    float* pHeight;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >** pOutWaterRef;
};

// Lambda operator() <lambda_9d229b4f7325ee38c0398078a47c0bd9>::operator()(TESObjectCELL*)
int TESObjectCELL_lambda_9d229b4f_operator_call(WaterHeightCellFunctor* apFunctor, TESObjectCELL* apCell);

// src: PC_PDB_2019 0x1403b4d90
bool TESObjectCELL::GetWaterHeight(
    const NiPoint3& arPos,
    float& arHeight,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* aphOutWaterRef)
{
    NiPoint3 startingPos(arPos.x, arPos.y, arPos.z);

    if (IsInterior() && !HasWater()) {
        arHeight = -FLT_MAX;
        return false;
    }

    float fHeight = -FLT_MAX;
    if (HasWater() && !IsInterior()) {
        if (!(fWaterHeight >= 2147483648.0f)) {
            fHeight = fWaterHeight;
        } else if (pWorldSpace) {
            fHeight = pWorldSpace->GetDefaultWaterHeight();
        }
    }
    arHeight = fHeight;

    bool bhitWater = false;
    if (pLoadedData) {
        bhitWater = GetWaterHeightForLoadedData(pLoadedData, GetPhysicsWorld(), startingPos, arHeight, aphOutWaterRef);
    }

    if (!bhitWater) {
        WaterHeightCellFunctor kFunctor;
        kFunctor.pThis = this;
        kFunctor.pHitWater = &bhitWater;
        kFunctor.pStartingPos = &startingPos;
        kFunctor.pHeight = &arHeight;
        kFunctor.pOutWaterRef = &aphOutWaterRef;

        TES* pTES = tes_2;
        TESObjectCELL* pInterior = pTES->pInteriorCell;
        if (pInterior) {
            if (pInterior != this && pInterior->pLoadedData) {
                bhitWater = GetWaterHeightForLoadedData(
                    pInterior->pLoadedData,
                    pInterior->GetPhysicsWorld(),
                    startingPos,
                    arHeight,
                    aphOutWaterRef);
            }
        } else {
            GridCellArray* pGrid = pTES->pGridCellArray;
            int eResult = 1;
            for (uint32_t x = 0; x < pGrid->uiGridSize && eResult == 1; ++x) {
                for (uint32_t y = 0; y < pGrid->uiGridSize && eResult == 1; ++y) {
                    TESObjectCELL* pCell = pGrid->Get(x, y)->pCell;
                    if (pCell && pCell->cCellState == 8) {
                        if (pCell != this && pCell->pLoadedData) {
                            bhitWater = GetWaterHeightForLoadedData(
                                pCell->pLoadedData,
                                pCell->GetPhysicsWorld(),
                                startingPos,
                                arHeight,
                                aphOutWaterRef);
                        }
                        eResult = bhitWater ? 0 : 1;
                    }
                }
            }
            if (eResult == 1) {
                TESObjectCELL* pSkyCell = pTES->GetSkyCell();
                if (pSkyCell && pSkyCell->cCellState == 8) {
                    TESObjectCELL_lambda_9d229b4f_operator_call(&kFunctor, pSkyCell);
                }
            }
        }
    }

    return bhitWater;
}
}   // namespace ns_TESObjectCELL_GetWaterHeight
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1403b5070  shared/tesforms/world/TESObjectCELL.cpp:5168
namespace ns_TESObjectCELL_SetWaterHeight {
class TESWorldSpace
{
public:
    float GetDefaultWaterHeight();
};

inline bool AreClose(float a, float b, float eps)
{
    if (a > b)
        return !(a - b >= eps);
    return !(b - a >= eps);
}

class TESObjectCELL
{
public:
    char pad0[0x40];
    unsigned short sCellFlags;
    char pad1[0x60 - 0x42];
    float fWaterHeight;
    char pad2[0xc8 - 0x64];
    TESWorldSpace* pWorldSpace;
    void SetWaterHeight(float afWaterHeight);
};

// src: PC_PDB_2019 0x1403b5070
void TESObjectCELL::SetWaterHeight(float afWaterHeight)
{
    if (!(sCellFlags & 1) && pWorldSpace)
    {
        if (AreClose(pWorldSpace->GetDefaultWaterHeight(), afWaterHeight, 0.001f))
        {
            fWaterHeight = 3.402823466e+38f;
            return;
        }
    }
    fWaterHeight = afWaterHeight;
}
}   // namespace ns_TESObjectCELL_SetWaterHeight

// @f4 0x1403b50f0  shared/tesforms/world/TESObjectCELL.cpp:5180
namespace ns_TESObjectCELL_GetMusicType {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Unk28_3b50f0 {
    uint8_t unk00[0x28];
    void* unk28;
};

struct UnkD0_3b50f0 {
    uint8_t unk00[0x1f0];
    Unk28_3b50f0* unk1f0;
};

struct Global_3b50f0 {
    uint8_t unk00[0x50];
    void* unk50;
};

struct Obj_3b50f0 {
    uint8_t unk00[0x40];
    uint32_t flags40;
    uint32_t unk44;
    void* unk48;
    uint8_t unk50[0xc0 - 0x50];
    BSSpinLock lock;
    void* unkC8;
    UnkD0_3b50f0* unkD0;
};

extern Unk28_3b50f0* BGSEncounterZone_pNoZone;
extern Global_3b50f0* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;

extern "C" void* __fastcall ExtraDataList_GetMusicType(void* p);
extern "C" Unk28_3b50f0* __fastcall TESObjectCELL_CalculateEncounterZone(Obj_3b50f0* self);
extern "C" void* __fastcall ExtraDataList_GetLocation(void* p);
extern "C" void* __fastcall TESWorldSpace_GetLocation(void* p);
extern "C" void* __fastcall BGSLocation_GetMusicType(void* p);
extern "C" void* __fastcall TESWorldSpace_GetMusicType(void* p);

void* __fastcall LocalTarget(Obj_3b50f0* self) {
    LockGuard guard(&self->lock);
    void* res = ExtraDataList_GetMusicType(self->unk48);
    if (res) {
        return res;
    }
    Unk28_3b50f0* tmp = self->unkD0 ? self->unkD0->unk1f0 : TESObjectCELL_CalculateEncounterZone(self);
    void* p = 0;
    if (tmp && tmp != BGSEncounterZone_pNoZone) {
        p = tmp->unk28;
    }
    if (!p) {
        p = ExtraDataList_GetLocation(self->unk48);
    }
    if (!p) {
        if (!(self->flags40 & 1) && self->unkC8) {
            p = TESWorldSpace_GetLocation(self->unkC8);
        }
    }
    if (p) {
        res = BGSLocation_GetMusicType(p);
        if (res) {
            return res;
        }
    }
    if (!(self->flags40 & 1)) {
        res = BSTSingletonSDMBase_pinstanceS_PlayerRegionState->unk50;
        if (res) {
            return res;
        }
        if (self->unkC8) {
            res = TESWorldSpace_GetMusicType(self->unkC8);
        }
    }
    return res;
}
}   // namespace ns_TESObjectCELL_GetMusicType

// @f4 0x1403b5230  shared/tesforms/world/TESObjectCELL.cpp:5228
namespace ns_TESObjectCELL_GetAcousticSpace {
// TESObjectCELL_GetAcousticSpace: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetAcousticSpace();
};

struct TESObjectCELL {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t GrassCreateLock;  // 30
    uint64_t GrassTaskLock;  // 38
    uint64_t unk40;  // 40
    ExtraDataList* inner;  // 48

    void TESObjectCELL_GetAcousticSpace();
};

void TESObjectCELL::TESObjectCELL_GetAcousticSpace()
{
    inner->ExtraDataList_GetAcousticSpace();
}
}   // namespace ns_TESObjectCELL_GetAcousticSpace

// @f4 0x1403b5240  shared/tesforms/world/TESObjectCELL.cpp:5235
void* ExtraDataList_GetSkyRegion(void* object);

// Reasoned: ExtraDataList_GetSkyRegion of the object at 0x48 while flag 1 (at 0x40) is set, else NULL.
struct TESObjectCELL_GetSkyRegion_Object
{
    void* TESObjectCELL_GetSkyRegion() const;

    uint8_t unk00[0x40];
    uint8_t flags;  // 0x40
    uint8_t unk41[7];
    void*   object; // 0x48
};

void* TESObjectCELL_GetSkyRegion_Object::TESObjectCELL_GetSkyRegion() const
{
    if (flags & 1)
        return ExtraDataList_GetSkyRegion(object);
    return NULL;
}

// @f4 0x1403b5260  shared/tesforms/world/TESObjectCELL.cpp:5247
namespace ns_TESObjectCELL_GetImageSpace {
// TESObjectCELL_GetImageSpace: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetImageSpace();
};

struct TESObjectCELL {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t GrassCreateLock;  // 30
    uint64_t GrassTaskLock;  // 38
    uint64_t unk40;  // 40
    ExtraDataList* inner;  // 48

    void TESObjectCELL_GetImageSpace();
};

void TESObjectCELL::TESObjectCELL_GetImageSpace()
{
    inner->ExtraDataList_GetImageSpace();
}
}   // namespace ns_TESObjectCELL_GetImageSpace

// @f4 0x1403b5270  shared/tesforms/world/TESObjectCELL.cpp:5313
namespace ns_TESObjectCELL_SetImageSpace {
// TESObjectCELL_SetImageSpace: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_SetImageSpace();
};

struct TESObjectCELL {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t GrassCreateLock;  // 30
    uint64_t GrassTaskLock;  // 38
    uint64_t unk40;  // 40
    ExtraDataList* inner;  // 48

    void TESObjectCELL_SetImageSpace();
};

void TESObjectCELL::TESObjectCELL_SetImageSpace()
{
    inner->ExtraDataList_SetImageSpace();
}
}   // namespace ns_TESObjectCELL_SetImageSpace

// @f4 0x1403b5280  shared/tesforms/world/TESObjectCELL.cpp:5271
namespace ns_TESObjectCELL_GetImageSpaceBaseData {
class TESForm {
public:
    virtual ~TESForm();
};


class TESImageSpace : public TESForm {
public:
    uint8_t pad[0x18];
    ImageSpaceData data;
};

extern ImageSpaceData TESWeather_kImageSpaceBaseData;

class BGSLightingTemplate;
struct TESWorldSpace {
    uint8_t pad[0x190];
    BGSLightingTemplate* resource;
};

class ExtraDataList;
struct TESObjectCELL {
    uint8_t pad0[0x40];
    uint8_t flagsA;
    uint8_t flagsB;
    uint8_t pad1[6];
    ExtraDataList* spExtraList;
    uint8_t pad2[0x78];
    TESWorldSpace* owner;

    ImageSpaceData* TESObjectCELL_GetImageSpaceBaseData();
};

void* ExtraDataList_GetImageSpace(void* key);
TESForm* TESForm_GetFormByNumericID(uint32_t id);

ImageSpaceData* TESObjectCELL::TESObjectCELL_GetImageSpaceBaseData()
{
    if (!(flagsA & 1) || (flagsB & 1)) { if ((flagsA & 1) || !owner || !owner->resource) return &TESWeather_kImageSpaceBaseData; }
    TESImageSpace* space = (TESImageSpace*)ExtraDataList_GetImageSpace(spExtraList);
    if (!space)
        space = dynamic_cast<TESImageSpace*>(TESForm_GetFormByNumericID(0x167));
    return &space->data;
}
}   // namespace ns_TESObjectCELL_GetImageSpaceBaseData

// @f4 0x1403b5300  shared/tesforms/world/TESObjectCELL.cpp:5291
namespace ns_TESObjectCELL_GetImageSpaceLUTData {
struct ImageSpaceLUTData;
struct TESObjectCELL;
struct TESWorldSpace;

class ExtraDataList;
struct TESObjectCELL
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    unsigned char m41; // +0x41
    uint8_t pad42[0x6];
    ExtraDataList* spExtraList_pPtr; // +0x48
    uint8_t pad50[0x78];
    TESWorldSpace* mc8; // +0xc8
    void* GetImageSpaceLUTData(ImageSpaceLUTData* apInteriorOut);
};

class BGSLightingTemplate;
struct TESWorldSpace
{
    uint8_t pad0[0x190];
    BGSLightingTemplate* pLightingTemplate; // +0x190
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESImageSpace_RTTI_Type_Descriptor[];
extern unsigned char TESWeather_kImageSpaceLUTData[];
void* ExtraDataList_GetImageSpace(void*, void*);
void* TESForm_GetFormByNumericID(int);
void* TESImageSpace_GetImageSpaceLUTData(void*, void*);
void* RTDynamicCast(void*, int, void*, void*, int);

void* TESObjectCELL::GetImageSpaceLUTData(ImageSpaceLUTData* apInteriorOut)
{
    void* result;
    void* value4;
    void* result2;
    void* result3;
    void* result4;
    if ((m40 & 1) == 0 || (m41 & 1) != 0)
    {
        if (!(((m40 & 1) == 0 && mc8 != 0) && mc8->pLightingTemplate != 0))
        {
            goto L_7d;
        }
    }
    result = ExtraDataList_GetImageSpace(spExtraList_pPtr, apInteriorOut);
    value4 = result;
    if (result == 0)
    {
        result2 = TESForm_GetFormByNumericID(0x167);
        result3 = RTDynamicCast(result2, 0, TESForm_RTTI_Type_Descriptor, TESImageSpace_RTTI_Type_Descriptor, 0);
        value4 = result3;
    }
    result4 = TESImageSpace_GetImageSpaceLUTData(value4, apInteriorOut);
    return apInteriorOut;
    L_7d: ;
    return TESWeather_kImageSpaceLUTData;
}
}   // namespace ns_TESObjectCELL_GetImageSpaceLUTData

// @f4 0x1403b5390  shared/tesforms/world/TESObjectCELL.cpp:5260
namespace ns_TESObjectCELL_GetGodRays {
struct TESObjectCELL;
struct BGSLightingTemplate;

struct TESObjectCELL
{
	char pad00[0x48];
	unsigned __int64 spExtraList;
	char pad50[0x88];
	BGSLightingTemplate* pLightingTemplate;
    unsigned __int64 GetGodRays();
};

struct BGSLightingTemplate
{
	char pad00[0xb0];
	unsigned __int64 pGodRays;
};

unsigned __int64 ExtraDataList_GetGodRays(unsigned __int64);

unsigned __int64 TESObjectCELL::GetGodRays()
{
	unsigned __int64 u482 = ExtraDataList_GetGodRays(spExtraList);
	unsigned __int64 v2;
	v2 = u482;
	if (!u482)
	{
	BGSLightingTemplate* pd82 = pLightingTemplate;
	unsigned __int64 v1;
	v1 = u482;
	if (pd82)
	{
	v1 = pd82->pGodRays;
	}
	v2 = v1;
	}
	return v2;
}
}   // namespace ns_TESObjectCELL_GetGodRays

// @f4 0x1403b53d0  shared/tesforms/world/TESObjectCELL.cpp:5320
namespace ns_TESObjectCELL_GetWaterType {
extern "C" void* ExtraDataList_GetWaterType(void* self);
extern "C" void* TESWorldSpace_GetWaterType(void* self);
extern "C" void* pDefaultWater;

class ExtraDataList;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x7];
    ExtraDataList* spExtraList;
    uint8_t unk50[0x78];
    void* pWorldSpace;
};

extern "C" void* TESObjectCELL_GetWaterType(const TESObjectCELL* self)
{
    void* result = ExtraDataList_GetWaterType(self->spExtraList);
    if (result == nullptr) {
        if ((self->flags40 & 1) == 0) {
            void* p = self->pWorldSpace;
            if (p != nullptr) {
                result = TESWorldSpace_GetWaterType(p);
                if (result != nullptr) {
                    return result;
                }
            }
        }
        result = pDefaultWater;
    }
    return result;
}
}   // namespace ns_TESObjectCELL_GetWaterType

// @f4 0x1403b5420  shared/tesforms/world/TESObjectCELL.cpp:5339
namespace ns_TESObjectCELL_SetWaterType {
class TESWaterForm;
// The default target object.  src: reasoned name
extern "C" void* pDefaultWater;

// Resolves the secondary object.  src: traced callee
extern "C" void* TESWorldSpace_GetWaterType(void* object);

// Applies the resulting value to the target.  src: traced callee
extern "C" void ExtraDataList_SetWaterType(void* target, void* value);

// The owner object.  src: reasoned name
class ExtraDataList;
struct TESObjectCELL {
    uint8_t pad00[0x40];  // 0x040
    uint8_t flags;        // 0x040
    uint8_t pad41[0x07];  // 0x041
    ExtraDataList* spExtraList;        // 0x048
    uint8_t pad50[0x78];  // 0x050
    void* pWorldSpace;        // 0x0c8
    void SetWaterType(TESWaterForm* value);
};

// Selects the value for the target and applies it.
// src: reasoned name
void TESObjectCELL::SetWaterType(TESWaterForm* apWater)
{
    void* target = pDefaultWater;
    if (!(flags & 1)) {
        void* object = pWorldSpace;
        if (object != NULL)
            target = TESWorldSpace_GetWaterType(object);
    }
    if (apWater != target) {
        ExtraDataList_SetWaterType(spExtraList, apWater);
        return;
    }
    ExtraDataList_SetWaterType(spExtraList, NULL);
}
}   // namespace ns_TESObjectCELL_SetWaterType

// @f4 0x1403b5480  shared/tesforms/world/TESObjectCELL.cpp:13296
namespace ns_TESObjectCELL_CheckSkyCellActorsProcessLevel {
// addr: 0x1403b5480

// src: PC_PDB_2019 0x1403b5480
// void TESObjectCELL::CheckSkyCellActorsProcessLevel(): lets every actor the loaded
// cell lists check whether its process level should change for the sky cell.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class LocalBSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESForm, reduced: only the vtable length matters here)
class LocalTESForm
{
public:
    virtual ~LocalTESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (TESObjectREFR, reduced: BSHandleRefObject base at +0x20)
class TESObjectREFR : public LocalTESForm, public LocalBSHandleRefObject
{
public:
    virtual bool TryChangeSkyCellActorsProcessLevel();   // slot 186 (Actor overrides it)
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<INDEX_BITS, AGE_BITS>)
template <int INDEX_BITS, int AGE_BITS>
class LocalBSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = LocalBSUntypedPointerHandle<21, 5> >
class LocalBSPointerHandle
{
public:
    Handle hUntyped;
};

// NiPointer<TESObjectREFR> as seen by the caller: the strong reference it receives is released by hand.
struct RefSmartPtr
{
    TESObjectREFR* m_pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(LocalBSPointerHandle<TESObjectREFR>& arHandle, RefSmartPtr& arSmartPointer) throw();

inline RefSmartPtr LocalGetSmartPointer(LocalBSPointerHandle<TESObjectREFR>& arHandle)
{
    RefSmartPtr spResult;
    spResult.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arHandle, spResult);
    return spResult;
}

// src: PC_PDB_2019 (LOADED_CELL_DATA, reduced: the actor handles at +0x150)
struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    LocalBSPointerHandle<TESObjectREFR>& operator[](unsigned int uiIndex) const
    {
        return ((LocalBSPointerHandle<TESObjectREFR>*)data)[uiIndex];
    }
};

struct LOADED_CELL_DATA
{
    char unk000[0x150];
    ActorHandleArray SkyActorsA;   // 150
};

// src: PC_PDB_2019 (TESObjectCELL, reduced)
class TESObjectCELL
{
public:
    void TESObjectCELL_CheckSkyCellActorsProcessLevel() throw();   // CheckSkyCellActorsProcessLevel

    char unk00[0xD0];
    LOADED_CELL_DATA* pLoadedData;   // D0
};

void TESObjectCELL::TESObjectCELL_CheckSkyCellActorsProcessLevel() throw()
{
    unsigned int uiCount = pLoadedData->SkyActorsA.size;
    for (unsigned int i = 0; i < uiCount; ++i) {
        RefSmartPtr spref = LocalGetSmartPointer(pLoadedData->SkyActorsA[i]);
        if (spref.m_pObject) {
            spref.m_pObject->TryChangeSkyCellActorsProcessLevel();
            spref.m_pObject->DecRefCount();
        }
    }
}
}   // namespace ns_TESObjectCELL_CheckSkyCellActorsProcessLevel

// @f4 0x1403b5540  shared/tesforms/world/TESObjectCELL.cpp:2489
namespace ns_TESObjectCELL_SetInterior {
// An object with 16-bit flags at +0x40.  src: reasoned name
struct TESObjectCELL {
    char unknown000[0x40];
    uint16_t sCellFlags;

    void TESObjectCELL_SetInterior(bool on);
};

// Turns flag 0x1 on or off.
void TESObjectCELL::TESObjectCELL_SetInterior(bool abVal)
{
    if (abVal)
        sCellFlags |= 0x1;
    else
        sCellFlags &= ~0x1;
}
}   // namespace ns_TESObjectCELL_SetInterior

// @f4 0x1403b5560  shared/tesforms/world/TESObjectCELL.cpp:2499
namespace ns_TESObjectCELL_SetPublic {
struct TESForm
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068(int value);
};

struct TESObjectCELL : TESForm
{
    uint8_t unknown008[0x38];
    uint16_t sCellFlags;
    void SetPublic(bool enable);
};

void TESObjectCELL::SetPublic(bool abVal)
{
    if (abVal)
        sCellFlags |= 0x20;
    else
        sCellFlags &= 0xffdf;
    unknown068(2);
}
}   // namespace ns_TESObjectCELL_SetPublic

// @f4 0x1403b5590  shared/tesforms/world/TESObjectCELL.cpp:2514
namespace ns_TESObjectCELL_SetTempPublic {
struct TESObjectCELL
{
    uint8_t unknown000[0x40];
    uint16_t sCellFlags;
    void SetTempPublic(bool enable);
};

struct VirtualTable
{
    uint8_t unknown000[0x68];
    void (*virtual0d0)(TESObjectCELL*, int);
};

void TESObjectCELL::SetTempPublic(bool abVal)
{
    if (abVal)
        sCellFlags |= 0x40;
    else
        sCellFlags &= 0xffbf;
    VirtualTable* table = *(VirtualTable**)this;
    table->virtual0d0(this, 2);
}
}   // namespace ns_TESObjectCELL_SetTempPublic

// @f4 0x1403b55c0  shared/tesforms/world/TESObjectCELL.cpp:2526
namespace ns_TESObjectCELL_GetPublicState {
struct RecordFlags
{
    bool IsFlag20() const { return flag20; }
    bool IsFlag40() const { return flag40; }
    uint16_t unk0 : 5;
    uint16_t flag20 : 1;
    uint16_t flag40 : 1;
    uint16_t unk7 : 9;
};
struct TESObjectCELL
{
    bool TESObjectCELL_GetPublicState() const;
    char pad00[0x40];
    RecordFlags flags;    // 0x40
};

bool TESObjectCELL::TESObjectCELL_GetPublicState() const
{
    if (flags.IsFlag20())
        return true;
    return flags.IsFlag40();
}
}   // namespace ns_TESObjectCELL_GetPublicState

// @f4 0x1403b55f0  shared/tesforms/world/TESObjectCELL.cpp:2539
namespace ns_TESObjectCELL_SetWarnToLeave {
class TESObjectCELL
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(int mode);

    uint8_t field08[56];
    uint16_t sCellFlags;
public:
    void SetWarnToLeave(bool state);
};

void TESObjectCELL::SetWarnToLeave(bool abVal)
{
    if (abVal)
        sCellFlags |= 0x200;
    else
        sCellFlags &= 0xfdff;
    unk68(2);
}
}   // namespace ns_TESObjectCELL_SetWarnToLeave

// @f4 0x1403b5630  shared/tesforms/world/TESObjectCELL.cpp:2552
struct TESObjectCELL_SetFullySeen_Obj {
    void* vtable;
    uint8_t unk08[0x3a];
    uint16_t flags;
};

extern "C" void TESObjectCELL_SetFullySeen(TESObjectCELL_SetFullySeen_Obj* self, uint8_t dl)
{
    if (dl != 0)
    {
        self->flags |= 1;
    }
    else
    {
        self->flags &= 0xFFFE;
    }

    void* vtable = self->vtable;
    typedef void (*VFn)(void*, uint32_t);
    VFn fn = *reinterpret_cast<VFn*>(reinterpret_cast<uint8_t*>(vtable) + 0x68);
    fn(self, 2);
}

// @f4 0x1403b5660  shared/tesforms/world/TESObjectCELL.cpp:2565
namespace ns_TESObjectCELL_GetOffLimits {
// src: RTTI
class TESObjectCELL {
public:
    bool GetOffLimits();

    uint8_t pad00[0x10];
    uint32_t flags;
};

// Bit 17 of the flags at +0x10.  src: modding community (Buffout 4 PDB)
bool TESObjectCELL::GetOffLimits()
{
    return ((flags >> 17) & 1) ? true : false;
}
}   // namespace ns_TESObjectCELL_GetOffLimits

// @f4 0x1403b5670  shared/tesforms/world/TESObjectCELL.cpp:2577
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask20000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x20000;
    } else {
        fields[4] &= ~0x20000;
    }
}

// @f4 0x1403b5690  shared/tesforms/world/TESObjectCELL.cpp:2583
namespace ns_TESObjectCELL_GetCantWaitHere {
struct Source;

struct TESObjectCELL {
    uint8_t unk00[0x10];
    uint32_t iFormFlags;
    uint8_t unk14[0x2c];
    uint8_t ownFlags;
    uint8_t unk41[0x87];
    Source* pWorldSpace;
    bool GetCantWaitHere();
};

bool TESWorldSpace_GetCantWaitHere(Source* source);

// Reads flag 0x80000 from the object itself, or asks its source.
bool TESObjectCELL::GetCantWaitHere()
{
    if (ownFlags & 1) {
        if (iFormFlags & 0x80000)
            return true;
    } else if (pWorldSpace) {
        return TESWorldSpace_GetCantWaitHere(pWorldSpace);
    }
    return false;
}
}   // namespace ns_TESObjectCELL_GetCantWaitHere

// @f4 0x1403b56c0  shared/tesforms/world/TESObjectCELL.cpp:2605
extern "C" void TESObjectCELL_SetCantWaitHere(void* rcx, uint8_t r8)
{
    struct TargetStruct {
        uint8_t unk00[0x10];
        uint32_t value;
        uint8_t unk14[0x2c];
        uint32_t flags;
    };

    TargetStruct* target = (TargetStruct*)rcx;

    if ((target->flags & 1) != 0)
    {
        if (r8 != 0)
        {
            target->value |= 0x80000;
        }
        else
        {
            target->value &= 0xfff7ffff;
        }
    }
}

// @f4 0x1403b56f0  shared/tesforms/world/TESObjectCELL.cpp:2615
struct ChildNode;
bool TESWorldSpace_CantTravelFrom(ChildNode* child);

struct FlaggedNode
{
    enum { kInverted = 1, kSet = 4 };

    char pad00[0x40];
    uint32_t flags;             // 0x40
    char pad44[0xc8 - 0x44];
    ChildNode* child; // 0xc8
};

// True when the set flag is on (the inverted flag flips it); otherwise, unless inverted, asks the child.
bool TESObjectCELL_CantTravelFrom(FlaggedNode* node)
{
    bool result = false;
    if ((node->flags & FlaggedNode::kSet) != 0)
        result = true;
    bool inverted = (node->flags & FlaggedNode::kInverted) != 0;
    if (inverted)
        result = !result;
    if (result)
        return true;
    if (!inverted && node->child)
        return TESWorldSpace_CantTravelFrom(node->child);
    return false;
}

// @f4 0x1403b5740  shared/tesforms/world/TESObjectCELL.cpp:2638
namespace ns_TESObjectCELL_SetCantTravelFrom {
struct TESObjectCELL
{
    void**   m_pVt;
    uint8_t  m_auGap08[0x38];
    union
    {
        uint16_t sCellFlags;
        struct
        {
            uint8_t m_bFlags40;
            uint8_t m_bFlags41;
        };
    };
    void SetCantTravelFrom(bool arg);
};

typedef void (*VFunc)(TESObjectCELL* self, int arg);

void TESObjectCELL::SetCantTravelFrom(bool abVal)
{
    bool b = abVal;
    if (m_bFlags40 & 1)
        b = !b;
    if (b)
        sCellFlags |= 4;
    else
        sCellFlags &= ~4;
    reinterpret_cast<TESForm*>(this)->AddChange(2);
}
}   // namespace ns_TESObjectCELL_SetCantTravelFrom

// @f4 0x1403b5780  shared/tesforms/world/TESObjectCELL.cpp:2657
struct CellFlags
{
    uint16_t : 13;
    uint16_t followersCannotTravel : 1;
};

uint8_t TESObjectCELL_PlayerFollowersCantWarpHere(const void* cell)
{
    const char* data = static_cast<const char*>(cell);
    const CellFlags* flags = reinterpret_cast<const CellFlags*>(data + 0x40);
    return flags->followersCannotTravel;
}

// @f4 0x1403b57a0  shared/tesforms/world/TESObjectCELL.cpp:2667
namespace ns_TESObjectCELL_SetPlayerFollowersCantWarpHere {
// TESObjectCELL_SetPlayerFollowersCantWarpHere: sets or clears flag 0x2000 of the 16-bit flags at +0x40.
// src: reasoned (name unknown)
struct TESObjectCELL {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t GrassCreateLock;  // 30
    uint64_t GrassTaskLock;  // 38
    uint16_t flags;  // 40

    void TESObjectCELL_SetPlayerFollowersCantWarpHere(bool a_set);
};

void TESObjectCELL::TESObjectCELL_SetPlayerFollowersCantWarpHere(bool abVal)
{
    if (abVal) {
        flags |= 0x2000;
    } else {
        flags &= ~0x2000;
    }
}
}   // namespace ns_TESObjectCELL_SetPlayerFollowersCantWarpHere

// @f4 0x1403b57c0  shared/tesforms/world/TESObjectCELL.cpp:2724
// addr: 0x1403b57c0
// src: reasoned

class RefState {
public:
    uint8_t gap_00[0x24];
    uint8_t bits;
};

class RefOwner {
public:
    uint8_t gap_00[0x40];
    uint8_t locked;
    uint8_t gap_41[0x0F];
    RefState* state;
};

void TESObjectCELL_SetHideLand(RefOwner* owner, int index, int state)
{
    if (owner->locked & 1)
        return;

    RefState* ref = owner->state;
    if (!ref)
        return;

    switch (state) {
    case 0: {
        uint8_t mask = (uint8_t)((1 << (index + 4)) | (1 << index));
        ref->bits &= (uint8_t)~mask;
        return;
    }
    case 1:
        ref->bits = (uint8_t)((ref->bits & (uint8_t)~(1 << (index + 4))) | (uint8_t)(1 << index));
        return;
    case 2: {
        uint8_t mask = (uint8_t)((1 << (index + 4)) | (1 << index));
        ref->bits |= mask;
        return;
    }
    default:
        return;
    }
}

// @f4 0x1403b5840  shared/tesforms/world/TESObjectCELL.cpp:2678
struct CellWorldSpace;
struct CellLandData
{
    char unk00[0x24];
    signed char cHideQuads;
};

bool TESWorldSpace_GetNoLand(CellWorldSpace* world);

struct CellHideLandView
{
    char unk00[0x40];
    unsigned short sCellFlags;
    char unk42[0x0e];
    CellLandData* pCellData;
    char unk58[0x70];
    CellWorldSpace* pWorldSpace;

    // Returns the hide state of one land quad: 0 visible, 1 or 2 hidden.
    int TESObjectCELL_GetHideLand_uint(unsigned int aiQuad) const;
};

int CellHideLandView::TESObjectCELL_GetHideLand_uint(unsigned int aiQuad) const
{
    unsigned int eState = 0;
    if (!(sCellFlags & 1) && pWorldSpace && TESWorldSpace_GetNoLand(pWorldSpace))
        eState += 2;
    else if (!(sCellFlags & 1) && pCellData)
    {
        int iData = pCellData->cHideQuads;
        if (iData & (1 << aiQuad))
        {
            bool bSet = (iData & (1 << (unsigned char)(aiQuad + 4))) != 0;
            eState = bSet + 1;
        }
    }
    return (int)eState;
}

// @f4 0x1403b5990  shared/tesforms/world/TESObjectCELL.cpp:6389
namespace ns_TESObjectCELL_CheckRefWants3D {
struct KeywordBase
{
    virtual ~KeywordBase();
    virtual bool unk00(void* apKeyword, void* apInstance) const;
};

class TESBoundObject;
class ExtraDataList;
struct TESObjectREFR
{
    void* vtbl;
    char pad08[8];
    uint32_t iFormFlags;
    uint32_t iFormID;
    char pad18[2];
    uint8_t cFormType;
    char pad1b[0x35];
    KeywordBase keywordBase;
    char pad58[0x88];
    TESBoundObject* data_pObjectReference;
    char pade8[0x18];
    ExtraDataList* spExtraList;

    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

struct Actor
{
    char pad0[0x378];
    int32_t eCriticalStage;
};

struct TESObjectCELL
{
    char pad0[0x10];
    uint32_t iFormFlags;

    bool IsFlag13() const { return (iFormFlags >> 13) & 1; }
};

struct DoorTeleportData
{
    uint64_t pTransitionCell;
};

bool Actor_OutsideSkyCellRange(const Actor* apActor);
bool TESContainer_ContainerCanHoldForm(const void* apForm);
bool TESObjectCELL_IsCombinedObjectRef(const TESObjectCELL* apCell, const TESObjectREFR& arRef);
void* ExtraDataList_GetInstanceData(const void* apExtra);
void* ExtraDataList_GetLinkedRef(const void* apExtra, void* apKeyword, bool abFlag);
DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR* apRef);

extern uint8_t* pPlayer_2;
extern void* Skip3DLoadOnVertibird_DO_pForm;
extern void* EMSystemTurfLink_DO_pForm;

// src: PC_PDB_2019 0x1403b5990
bool TESObjectCELL_CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef)
{
    bool bWants = false;
    if (apRef && !apRef->IsDisabled() && !apRef->IsDeleted()) {
        const Actor* pActor =
            apRef->cFormType == 0x41 ? (const Actor*)apRef : 0;
        if (pActor) {
            bWants = !(apCell && apCell->IsFlag13() && Actor_OutsideSkyCellRange(pActor));
            switch (pActor->eCriticalStage) {
            case ACS_GOO_END:
            case ACS_DISINTEGRATE_END:
                bWants = false;
                break;
            }
        } else if (TESContainer_ContainerCanHoldForm(apRef->data_pObjectReference)) {
            bWants = !((pPlayer_2[0xe00] >> 4) & 1);
        } else {
            bWants = !(apCell && TESObjectCELL_IsCombinedObjectRef(apCell, *apRef));
        }
        if (bWants && (pPlayer_2[0xe00] & 0x10)) {
            void* pInstance = ExtraDataList_GetInstanceData(apRef->spExtraList);
            bWants = !(apRef->keywordBase.unk00(Skip3DLoadOnVertibird_DO_pForm, pInstance)
                || ExtraDataList_GetLinkedRef(apRef->spExtraList, EMSystemTurfLink_DO_pForm, false)
                || (TESObjectREFR_GetTeleport(apRef) && TESObjectREFR_GetTeleport(apRef)->pTransitionCell));
        }
    }
    return bWants;
}
}   // namespace ns_TESObjectCELL_CheckRefWants3D

// @f4 0x1403b6160  shared/tesforms/world/TESObjectCELL.cpp:12248
namespace ns_TESObjectCELL_UpdateFadeNodes {
// NiTFlags<unsigned __int64,NiAVObject>  // src: PDB 1.10.155
union NiFlags
{
    unsigned int Flags;
    unsigned __int64 Flags64;
};

// BSFadeNode (partial)  // src: PDB 1.10.155
struct NiAVObject
{
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual void Reserved4() {}
    virtual void Reserved5() {}
    virtual NiAVObject* IsFadeNode() { return nullptr; }

    char pad[0x100];                 // 0x08 .. 0x107
    NiFlags m_uFlags;                // 0x108  // src: PDB 1.10.155
    char padFlags[0x90];             // 0x110 .. 0x19F
    float fCurrentFade;              // 0x1a0  // src: PDB 1.10.155
    float fCurrentDecalFade;         // 0x1a4  // src: PDB 1.10.155
    char padFade[0xC];               // 0x1a8 .. 0x1b3
    float fPreviousMaxA;             // 0x1b4  // src: PDB 1.10.155
};

// BSHandleRefObject  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject() {}
    virtual void DeleteThis() {}
    unsigned int m_uiRefCount;       // 0x08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// TESObjectREFR (partial)  // src: PDB 1.10.155
struct TESObjectREFR
{
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual void Reserved4() {}
    virtual void Reserved5() {}
    virtual NiAVObject* Get3D() { return nullptr; }

    char pad[0x18];                         // 0x08 .. 0x1f
    BSHandleRefObject handleRefObject;      // 0x20  // src: PDB 1.10.155
    char padFlags[0xD8];                    // 0x30 .. 0x107
    NiFlags m_uFlags;                       // 0x108  // src: PDB 1.10.155
};

struct ReferencesArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESObjectREFR** begin() const
    {
        return size == 0 ? nullptr : (TESObjectREFR**)data;
    }

    TESObjectREFR** end() const
    {
        return size == 0 ? nullptr : (TESObjectREFR**)data + size;
    }
};

// LOADED_CELL_DATA (partial)  // src: PDB 1.10.155
struct LOADED_CELL_DATA
{
    char pad[0xc0];
    ReferencesArray PreCombinedA;   // 0xc0  // src: PDB 1.10.155
};

// TESObjectCELL (partial)  // src: PDB 1.10.155
struct TESObjectCELL
{
    char pad[0x70];
    ReferencesArray ReferencesA;    // 0x70  // src: PDB 1.10.155
    char padRefs[0x38];             // 0x88 .. 0xbf
    BSSpinLock kSpinLock;           // 0xc0  // src: PDB 1.10.155
    char padLock[0x8];              // 0xc8 .. 0xcf
    LOADED_CELL_DATA* pLoadedData;  // 0xd0  // src: PDB 1.10.155

    void UpdateFadeNodes();  // src: PDB 1.10.155
};

extern "C" {
void TESObjectCELL_CellRefLockEnter(TESObjectCELL* apCell);       // TESObjectCELL::CellRefLockEnter  // src: PDB 1.10.155
NiAVObject* TESObjectREFR_Get3D(TESObjectREFR* apRef); // TESObjectREFR::Get3D  // src: PDB 1.10.155
}

// TESObjectCELL::UpdateFadeNodes  // src: PDB 1.10.155
void TESObjectCELL::UpdateFadeNodes()
{
    TESObjectCELL_CellRefLockEnter(this);

    int lastIndex = (int)ReferencesA.size - 1;
    for (__int64 i = lastIndex; i >= 0; --i)
    {
        TESObjectREFR* ref = ((TESObjectREFR**)ReferencesA.data)[i];
        if (ref != nullptr)
        {
            ref->handleRefObject.IncRefCount();
            NiAVObject* object3D = TESObjectREFR_Get3D(ref);
            if (object3D != nullptr)
            {
                unsigned __int64 flags = object3D->m_uFlags.Flags64;
                if ((unsigned char)(flags >> 0xE) & 1)
                {
                    NiAVObject* fadeNode = object3D->IsFadeNode();
                    if (fadeNode != nullptr)
                    {
                        unsigned __int64& fadeFlags = fadeNode->m_uFlags.Flags64;
                        fadeNode->fPreviousMaxA = 1.0f;
                        fadeNode->fCurrentDecalFade = 1.0f;
                        fadeNode->fCurrentFade = 1.0f;
                        fadeFlags |= 0x2000000000ULL;
                    }
                }
            }
            ref->handleRefObject.DecRefCount();
        }
    }

    LOADED_CELL_DATA* loadedData = pLoadedData;
    if (loadedData != nullptr)
    {
        TESObjectREFR** it[1];
        it[0] = loadedData->PreCombinedA.begin();
        TESObjectREFR** endBuffer = loadedData->PreCombinedA.end();
        for (; it[0] != endBuffer; ++it[0])
        {
            TESObjectREFR* ref = *it[0];
            if (ref != nullptr)
            {
                unsigned __int64 flags = ref->m_uFlags.Flags64;
                if ((unsigned char)(flags >> 0xE) & 1)
                {
                    NiAVObject* fadeNode = ref->Get3D();
                    if (fadeNode != nullptr)
                    {
                        unsigned __int64& fadeFlags = fadeNode->m_uFlags.Flags64;
                        fadeNode->fPreviousMaxA = 1.0f;
                        fadeNode->fCurrentDecalFade = 1.0f;
                        fadeNode->fCurrentFade = 1.0f;
                        fadeFlags |= 0x2000000000ULL;
                    }
                }
            }
        }
    }

    long lockCount = (long)kSpinLock.lockCount;
    long last = lockCount - 1;
    if (last == 0)
    {
        kSpinLock.owningThread = (unsigned)last;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&kSpinLock.lockCount, last, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&kSpinLock.lockCount);
    }
}
}   // namespace ns_TESObjectCELL_UpdateFadeNodes

// @f4 0x1403b6300  shared/tesforms/world/TESObjectCELL.cpp:14264
namespace ns_TESObjectCELL_GetCombinedRefSet {
// When the feature switch bUseCombinedObjects_uValue_str is on, returns the data block (+0x60) of the owner's extra data of type
// 0xc5 (ExtraDataList at +0x48, looked up under its lock by BaseExtraList_GetExtraData); otherwise or without it, null. Real names unknown.

// src: modding community (BSReadWriteLock)
struct LocalBSReadWriteLock
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void BSReadWriteLock_LockForRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct LocalBSAutoWriteLock
{
    LocalBSAutoWriteLock(LocalBSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LocalBSAutoWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    LocalBSReadWriteLock* lock;
};

struct BSExtraData
{
    char unk00[0x60];
    char data[8];   // 60
};

extern bool bUseCombinedObjects_uValue_str;

// src: modding community (BaseExtraList: the extra data chain)
struct LocalBaseExtraList
{
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct LocalExtraDataList
{
    BSExtraData* GetByType(uint8_t type)
    {
        LocalBSAutoWriteLock locker(&lock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    LocalBaseExtraList list;         // 08
    char unk10[0x20 - 0x10];
    LocalBSReadWriteLock lock;       // 20
};

struct Reference
{
    void* GetExtraData();

    char unk00[0x48];
    LocalExtraDataList* extraList;   // 48
};

void* Reference::GetExtraData()
{
    if (bUseCombinedObjects_uValue_str) {
        BSExtraData* extra = extraList->GetByType(0xc5);
        if (extra)
            return extra->data;
    }
    return 0;
}
}   // namespace ns_TESObjectCELL_GetCombinedRefSet

// @f4 0x1403b6370  shared/tesforms/world/TESObjectCELL.cpp:14141
// Object whose vtable is installed here (src: RTTI TESObjectCELL::IDecalRefFunctor).
struct TESObjectCELL_IDecalRefFunctor {
    const void* const* vtable;
};

// vtable of TESObjectCELL::IDecalRefFunctor (src: RTTI .?AUIDecalRefFunctor@TESObjectCELL@@)
extern const void* const TESObjectCELL_IDecalRefFunctor_vftable[];

// src: RTTI (constructor of TESObjectCELL::IDecalRefFunctor with nothing to do but install its vtable)
void ConstructTESObjectCELL_IDecalRefFunctor(TESObjectCELL_IDecalRefFunctor* object)
{
    object->vtable = TESObjectCELL_IDecalRefFunctor_vftable;
}

// @f4 0x1403b6400  shared/tesforms/world/TESObjectCELL.cpp:14126
extern "C" {
    extern void BSTArray_ForEach_TESObjectCELL(void* rcx);
}

extern "C" void TESObjectCELL_ForEachDecalRef(void* rcx)
{
    struct TargetStruct {
        uint8_t unk00[0xd0];
        void* ptr;
    };

    void* unk_ptr = ((TargetStruct*)rcx)->ptr;

    if (unk_ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk_ptr + 0x138;
        BSTArray_ForEach_TESObjectCELL(adjusted_ptr);
    }
}

// @f4 0x1403b6420  shared/tesforms/world/TESObjectCELL.cpp:6837
namespace ns_TESObjectCELL_RemoveReference {
class TESObjectREFR;
class TESObjectCELL;
class TESForm;
class Actor;
class TESWorldSpace;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class OcclusionPlaneLinkedRefData {
public:
  RefHandle linked[4];
};
extern class BGSEncounterZone *TESObjectREFR_GetEncounterZone(TESObjectREFR const *self) throw();
extern class BGSEncounterZone *TESObjectCELL_CalculateEncounterZone(TESObjectCELL const *self) throw();
extern void TESObjectREFR_SetEncounterZone(TESObjectREFR *self,
                          class BGSEncounterZone *apZone) throw();
extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL *self) throw();
extern void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(void *self, unsigned int aiIndex,
                          unsigned int aiHowMany) throw();
extern void BGSLoadedReferenceCollection_RemoveReference(BGSLoadedReferenceCollection *self,
                          class TESObjectREFR *apRef) throw();
extern class BGSObjectVisibilityManager &BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance() throw();
extern void BGSObjectVisibilityManager_RemoveReference(BGSObjectVisibilityManager *self,
                          class TESObjectREFR &arRef) throw();
extern bool TESObjectREFR_IsActivatingChildren(TESObjectREFR *self) throw();
extern void TESObjectCELL_QueueMovingRefOperation(class TESObjectREFR *apRef, bool abAdd) throw();
extern void TESObjectCELL_RemoveSkyActorRef(TESObjectCELL *self, class Actor *apActor) throw();
extern bool TESObjectREFR_IsDecalRef(TESObjectREFR const *self) throw();
extern bool TESForm_IsCreated(TESForm const *self) throw();
extern void ExtraDataList_SetPersistentCell(ExtraDataList *self,
                          class TESObjectCELL *apCell) throw();
extern void TESWorldSpace_RemoveFromPersistentRefData(TESWorldSpace *self,
                          class TESObjectREFR *apRef) throw();
extern class OcclusionPlaneLinkedRefData *
ExtraDataList_GetOcclusionPlaneLinkedRefData(ExtraDataList *self) throw();
extern bool TESObjectREFR_GetRefPersists(TESObjectREFR const *self) throw();
extern void ExtraDataList_ClearIgnoredAttractionKeywords(ExtraDataList *self) throw();

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  void **Methods() { return *reinterpret_cast<void ***>(this); }
  TESFileArray* sourceFiles;
  unsigned flags;
  bool IsSkyCell() const { return ((flags >> 13) & 1) != 0; }
  bool IsPersistent() const { return ((flags >> 14) & 1) != 0; }
  unsigned formID;
  unsigned short version;
  unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xe0 - 0x30];
  TESForm *objectReference;
  char transformData[0x100 - 0xe8];
  ExtraDataList *extraList;
  RefHandle GetHandle() throw();
  void SetParentCell(TESObjectCELL *cell) {
    typedef void (*SetParent)(TESObjectREFR *, TESObjectCELL *);
    reinterpret_cast<SetParent>(Methods()[191])(this, cell);
  }
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
struct LOADED_CELL_DATA {
  char loadedState[0x1f0];
  BGSEncounterZone *pEncounterZone;
};
struct CellReferences : BSTArrayHeapAllocator, BSTArrayBase {
  void Remove(TESObjectREFR *ref) {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (static_cast<TESObjectREFR **>(data)[i] == ref)
        index = i;
    if (index != ~0u)
      BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(this, index, 1);
  }
};
class TESObjectCELL : public TESForm {
public:
  char nameAndLocks[0x40 - 0x20];
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  char cellData[0x70 - 0x45];
  CellReferences ReferencesA;
  char waterData[0xc0 - 0x88];
  BSSpinLock kSpinLock;
  TESWorldSpace *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
  BGSEncounterZone *GetZone() const {
    return pLoadedData ? pLoadedData->pEncounterZone : TESObjectCELL_CalculateEncounterZone(this);
  }
  void RemoveReference(TESObjectREFR *apRef);
};
extern void TESObjectCELL_RemoveActivatingRef(TESObjectCELL *, RefHandle) throw();
extern void TESObjectCELL_RemoveAnimatedRef(TESObjectCELL *, RefHandle, TESObjectREFR &,
                          bool) throw();
extern void TESObjectCELL_RemoveEmittanceRef(TESObjectCELL *, RefHandle) throw();
extern void TESObjectCELL_RemoveDecalRef(TESObjectCELL *, RefHandle) throw();
extern __declspec(thread) bool TESDataHandler_bSaveLoad;
extern BGSEncounterZone *BGSEncounterZone_pNoZone;
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern TESForm *pPlaneMarker;
struct GameState {
  char state[0x100d];
  bool loading;
};
extern GameState *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 0x1403b6420
void TESObjectCELL::RemoveReference(TESObjectREFR *apRef) {
  if (!apRef)
    return;
  RefHandle href = apRef->GetHandle();
  TESForm *base = apRef->objectReference;
  if (!TESDataHandler_bSaveLoad &&
      (apRef->formType == 65 ? apRef : 0) &&
      !(flags & 0x400) && !TESObjectREFR_GetEncounterZone(apRef)) {
    if (GetZone())
      TESObjectREFR_SetEncounterZone(apRef, GetZone());
    else
      TESObjectREFR_SetEncounterZone(apRef, BGSEncounterZone_pNoZone);
  }

  TESObjectCELL_CellRefLockEnter(this);
  ReferencesA.Remove(apRef);
  kSpinLock.Unlock();
  if (cCellState == 7 || cCellState == 8) {
    BGSLoadedReferenceCollection_RemoveReference(pLoadedReferenceCollection, apRef);
    BGSObjectVisibilityManager_RemoveReference(&BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(), *apRef);
  }
  if (pLoadedData) {
    if (TESObjectREFR_IsActivatingChildren(apRef))
      TESObjectCELL_RemoveActivatingRef(this, href);
    TESObjectCELL_RemoveAnimatedRef(this, href, *apRef, true);
    TESObjectCELL_RemoveEmittanceRef(this, href);
    TESObjectCELL_QueueMovingRefOperation(apRef, false);
    Actor *actor = apRef->formType == 65 ? static_cast<Actor *>(apRef) : 0;
    if (actor && IsSkyCell())
      TESObjectCELL_RemoveSkyActorRef(this, actor);
    if (TESObjectREFR_IsDecalRef(apRef) && !TESForm_IsCreated(apRef))
      TESObjectCELL_RemoveDecalRef(this, href);
  }
  if (flags & 0x400) {
    ExtraDataList_SetPersistentCell(apRef->extraList, 0);
    if (!(sCellFlags & 1) && pWorldSpace)
      TESWorldSpace_RemoveFromPersistentRefData(pWorldSpace, apRef);
    return;
  }
  apRef->SetParentCell(0);
  if (base == pPlaneMarker) {
    OcclusionPlaneLinkedRefData *links = ExtraDataList_GetOcclusionPlaneLinkedRefData(apRef->extraList);
    if (links) {
      for (int i = 0; i < 4; ++i) {
        if (!links->linked[i].value)
          continue;
        NiPointer<TESObjectREFR> splinkedRef;
        RefManager::GetSmartPointer(links->linked[i], splinkedRef);
        OcclusionPlaneLinkedRefData *other =
            ExtraDataList_GetOcclusionPlaneLinkedRefData(splinkedRef.ptr->extraList);
        if (other) {
          for (int j = 0; j < 4; ++j) {
            NiPointer<TESObjectREFR> splinkedRef2;
            RefManager::GetSmartPointer(links->linked[j], splinkedRef2);
            if (splinkedRef2.ptr == apRef)
              other->linked[j].value = 0;
          }
        }
      }
    }
  }
  if (!apRef->IsPersistent() && !TESObjectREFR_GetRefPersists(apRef) &&
      !BSTSingletonSDMBase_pinstanceS_TESDataHandler->loading && !TESDataHandler_bSaveLoad) {
    typedef void (*MarkChanged)(TESObjectCELL *, bool);
    reinterpret_cast<MarkChanged>(Methods()[41])(this, true);
  }
  ExtraDataList_ClearIgnoredAttractionKeywords(apRef->extraList);
}
}   // namespace ns_TESObjectCELL_RemoveReference

// @f4 0x1403b6930  shared/tesforms/world/TESObjectCELL.cpp:13933
namespace ns_TESObjectCELL_GetMaxHeightAtPoint {
// addr: 0x1403b6930

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// The coarse height grid of an exterior cell: a base height plus one byte per 128-unit square.
struct MaxHeightData
{
    float fOffset;
    unsigned char cHeightsA[32 * 32];
};

struct EXTERIOR_DATA
{
    int iCellX;
    int iCellY;
    MaxHeightData* pMaxHeightData;
};

class TESObjectCELL
{
public:
    enum
    {
        CF_INTERIOR = 0x1
    };

    bool TESObjectCELL_GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const;

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
    EXTERIOR_DATA* GetExteriorData() const { return IsInterior() ? 0 : pCellDataExterior; }
    bool HasMaxHeightData() const { return !IsInterior() && pCellDataExterior->pMaxHeightData != 0; }
    const MaxHeightData* GetMaxHeightData() const { return GetExteriorData()->pMaxHeightData; }
    float GetMaxHeightOffset() const { return HasMaxHeightData() ? GetMaxHeightData()->fOffset : 0.0f; }
    const unsigned char* GetMaxHeights() const { return HasMaxHeightData() ? GetMaxHeightData()->cHeightsA : 0; }
    void GetCellCoords(int& iX, int& iY) const
    {
        if (!IsInterior() && pCellDataExterior)
        {
            iX = pCellDataExterior->iCellX;
            iY = pCellDataExterior->iCellY;
        }
        else
        {
            iX = 0;
            iY = 0;
        }
    }

    char m_pad00[0x40];
    unsigned short sCellFlags;  // +0x40
    char m_pad42[0x50 - 0x42];
    EXTERIOR_DATA* pCellDataExterior;  // +0x50
};

// src: public symbols PC_PDB_2019 0x1403b6930, TESObjectCELL GetMaxHeightAtPoint
bool TESObjectCELL::TESObjectCELL_GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const
{
    float fOffset = GetMaxHeightOffset();
    const unsigned char* pHeights = GetMaxHeights();
    bool bFound = pHeights != 0;
    if (bFound)
    {
        int iCellX;
        int iCellY;
        GetCellCoords(iCellX, iCellY);
        int iX = (unsigned int)aPoint.x - (iCellX << 12);
        int iY = (unsigned int)aPoint.y - (iCellY << 12);
        if (iX < 0 || iY < 0 || iX >= 4096 || iY >= 4096)
        {
            bFound = false;
        }
        else
        {
            unsigned int uiIndex = ((unsigned int)iX / 128) * 4096 / 128 + (unsigned int)iY / 128;
            afOutMaxHeight = (float)(unsigned int)(pHeights[uiIndex] << 7) + fOffset;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_TESObjectCELL_GetMaxHeightAtPoint

// @f4 0x1403b6c80  shared/tesforms/world/TESObjectCELL.cpp:13919
namespace ns_TESObjectCELL_GetMaxHeight {
// Reads the value a holder stands for into `out`, and reports whether the value had to come from
// another holder - which is how the callers know the value was not the one they were already holding.
//
// A holder either carries the value itself or names the holder that does, so a holder without the
// value reads it through the holder it names.

// Bit 0 of a holder's flags: this holder carries the value itself rather than naming another one.
const uint8_t holdsValue = 1u;

// A value that is either held here or lives in another holder of the same kind.
struct TESObjectCELL
{
    uint8_t reserved_00[0x18];
    uint32_t value;                         // 0x18  the value itself
    uint8_t reserved_1C[0x40 - 0x1C];
    uint8_t flags;                          // 0x40  see holdsValue
    uint8_t reserved_41[0x50 - 0x41];
    TESObjectCELL* pCellData;                     // 0x50  the holder that carries the value, when this one
                                            //       does not
    bool GetMaxHeight(uint32_t* out) const;
};

bool TESObjectCELL::GetMaxHeight(uint32_t* arHeightOut) const
{
    const bool takenFromOther = (flags & holdsValue) == 0;

    if (takenFromOther)
    {
        const TESObjectCELL* source = (flags & holdsValue) != 0 ? nullptr : pCellData;
        *arHeightOut = source->value;
    }

    return takenFromOther;
}
}   // namespace ns_TESObjectCELL_GetMaxHeight

// @f4 0x1403b7a70  shared/tesforms/world/TESObjectCELL.cpp:14660
namespace ns_TESObjectCELL_FillNodeToPortalGraphRefMap {
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(0); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Item;
struct TESObjectCELL;

struct Closure
{
    TESObjectCELL* self;
    void* arg;
};

int TESObjectCELL_lambda_e34f493e_operator_call(Closure* closure, Item* item) throw();

struct TESObjectCELL
{
    void TESObjectCELL_FillNodeToPortalGraphRefMap(void* arg) throw();

    char pad00[0x70];
    Item** ReferencesA_pBuffer;     // 0x70
    char pad78[0x80 - 0x78];
    int ReferencesA_iSize;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0
};

void TESObjectCELL::TESObjectCELL_FillNodeToPortalGraphRefMap(void* arNodeToPortalGraphRefMap) throw()
{
    Closure closure;
    closure.self = this;
    closure.arg = arNodeToPortalGraphRefMap;
    BSAutoLock guard(&lock);
    int result = 1;
    for (int i = ReferencesA_iSize - 1; i >= 0; --i)
    {
        if (result != 1)
            break;
        Item* item = ReferencesA_pBuffer[i];
        result = TESObjectCELL_lambda_e34f493e_operator_call(&closure, item);
    }
}
}   // namespace ns_TESObjectCELL_FillNodeToPortalGraphRefMap

// @f4 0x1403b7b20  shared/tesforms/world/TESObjectCELL.cpp:517
// src: reasoned — constant 0x80000000 (sign bit of a 32-bit mask)
unsigned int TESObjectCELL_QNonOccluderCombinedObjectBit()
{
    return 0x80000000u;
}

// @f4 0x1403b81d0  shared/tesforms/world/TESObjectCELL.cpp:14179
namespace ns_TESObjectCELL_RemoveAutoWaterFromWaterCollisionManager {
struct Part;
void BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList(Part* part);

// An object with an optional part at +0x88.  src: reasoned name
struct TESObjectCELL {
    char unknown000[0x88];
    Part* spAutoWater;

    void TESObjectCELL_RemoveAutoWaterFromWaterCollisionManager();
};

// Hands the part on when there is one.
void TESObjectCELL::TESObjectCELL_RemoveAutoWaterFromWaterCollisionManager()
{
    if (spAutoWater)
        BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList(spAutoWater);
}
}   // namespace ns_TESObjectCELL_RemoveAutoWaterFromWaterCollisionManager

// @f4 0x1403b81f0  shared/tesforms/world/TESObjectCELL.cpp:1159
namespace ns_TESObjectCELL_SetDecalsQueued {
// The part's byte setting at +0x214.  src: reasoned name
struct LOADED_CELL_DATA {
    char unknown000[0x214];
    bool setting;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct TESObjectCELL {
    char unknown000[0xd0];
    LOADED_CELL_DATA* pLoadedData;

    void TESObjectCELL_SetDecalsQueued(bool value);
};

// Sets the part's setting, if there is a part.
void TESObjectCELL::TESObjectCELL_SetDecalsQueued(bool abQueued)
{
    if (pLoadedData)
        pLoadedData->setting = abQueued;
}
}   // namespace ns_TESObjectCELL_SetDecalsQueued

// @f4 0x1403b8210  shared/tesforms/world/TESObjectCELL.cpp:12282
namespace ns_TESObjectCELL_AddObstaclesAndDoors {
// src: PC_PDB_2019 0x1403b8210
// TESObjectCELL::AddObstaclesAndDoors


extern "C" void NavMeshObstacleManager_AddObstacleForReference(NavMeshObstacleManager* manager, void* reference);
extern "C" void NavMeshObstacleManager_OnDoorClose(NavMeshObstacleManager* manager, void* reference);

extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

struct ExtraList {
    void** vtable;
    volatile long refCount;  // +8
};

class TESObjectREFR {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual bool IsObstacleCandidate();  // slot 34 at vtable+0x110

    unsigned char reserved[0x20];        // up to +0x28
    volatile long refCount;              // +0x28
    unsigned char reserved2[0xb0];       // up to +0xe0
    unsigned char* data_pObjectReference;            // +0xe0
    ExtraList* extras;                   // +0xe4? -> use +0x20 separately
};

struct RefArray {
    TESObjectREFR** data;   // +0x70 from this
    unsigned char reserved[8];
    unsigned int count;     // +0x80 from this
};

struct CellStub {
    unsigned char reserved[0x70];
    RefArray refs;                 // +0x70
    unsigned char reserved2[0x38]; // up to +0xc0
    volatile long owner;           // +0xc0
    volatile long lockCount;       // +0xc4
};

extern "C" void TESObjectCELL_CellRefLockEnter(void* self);
extern "C" int BGSOpenCloseForm_GetOpenState(const void* reference);

void TESObjectCELL_AddObstaclesAndDoors(TESObjectCELL* selfRaw)
{
    CellStub* self = reinterpret_cast<CellStub*>(selfRaw);
    TESObjectCELL_CellRefLockEnter(selfRaw);

    int count = static_cast<int>(self->refs.count);
    for (int i = count - 1; i >= 0; --i) {
        TESObjectREFR* ref = self->refs.data[i];
        if (!ref)
            continue;
        _InterlockedIncrement(&ref->refCount);
        if (ref->IsObstacleCandidate())
            NavMeshObstacleManager_AddObstacleForReference(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, ref);

        if (ref->data_pObjectReference[0x1a] == 0x20) {
            int state = BGSOpenCloseForm_GetOpenState(ref);
            if (state == 1) {
                if (!(ref->data_pObjectReference[0x130] & 0x10))
                    NavMeshObstacleManager_AddObstacleForReference(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, ref);
            } else {
                NavMeshObstacleManager_OnDoorClose(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, ref);
            }
        }

        ExtraList* extras = reinterpret_cast<ExtraList*>(reinterpret_cast<unsigned char*>(ref) + 0x20);
        if ((_InterlockedDecrement(&extras->refCount) & 0x3ff) == 0) {
            void (**vtable)(ExtraList*) = reinterpret_cast<void (**)(ExtraList*)>(extras->vtable);
            vtable[1](extras);
        }
    }

    long lockValue = self->lockCount;
    if (lockValue - 1 == 0) {
        self->owner = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&self->lockCount, 0, lockValue);
    } else {
        _InterlockedDecrement(&self->lockCount);
    }
}
}   // namespace ns_TESObjectCELL_AddObstaclesAndDoors

// @f4 0x1403b85e0  shared/tesforms/world/TESObjectCELL.cpp:6003
uint64_t ProcessLists_ChangeProcessLevel(uint64_t, uint64_t, uint32_t, uint32_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint64_t BSTSingletonSDMBase_pinstanceS_ProcessLists;

uint64_t TESObjectCELL_ChangeProcessLevel(uint64_t self, uint64_t abChangeLevel, uint64_t abForceLastSeenTime)
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x100d);
        if (!(value2 != 0)) {
            const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            return ProcessLists_ChangeProcessLevel(value3, self, static_cast<uint32_t>(static_cast<uint8_t>(abChangeLevel)), static_cast<uint32_t>(static_cast<uint8_t>(abForceLastSeenTime)));
        }
        return value1;
    }
    return value1;
}

// @f4 0x1403b8620  shared/tesforms/world/TESObjectCELL.cpp:6014
namespace ns_TESObjectCELL_ProcessActorsAnimPose {
struct UpdateManager;
struct UpdateQueue;
struct QueueLock
{
    volatile uint32_t owner;
    volatile long depth;
};

extern UpdateManager* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void TESObjectCELL_CellRefLockEnter(UpdateQueue* queue);
void ProcessLists_ProcessActorsAnimationPose(UpdateManager* manager, UpdateQueue* queue);

inline void ReleaseQueueLock(QueueLock* lock)
{
    const long depth = lock->depth;
    if (depth - 1 == 0)
    {
        lock->owner = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&lock->depth, 0, depth);
    }
    else
    {
        _InterlockedDecrement(&lock->depth);
    }
}

void TESObjectCELL_ProcessActorsAnimPose(UpdateQueue* queue)
{
    TESObjectCELL_CellRefLockEnter(queue);
    ProcessLists_ProcessActorsAnimationPose(BSTSingletonSDMBase_pinstanceS_ProcessLists, queue);
    ReleaseQueueLock(reinterpret_cast<QueueLock*>(
        reinterpret_cast<unsigned char*>(queue) + 0xc0));
}
}   // namespace ns_TESObjectCELL_ProcessActorsAnimPose

// @f4 0x1403b8800  shared/tesforms/world/TESObjectCELL.cpp:6110
namespace ns_TESObjectCELL_SaveGameTest {
struct Actor;
struct ReferenceCount;

typedef void (*ActorMethod)(Actor* actor);
typedef void (*HandleMethod)(ReferenceCount* handle);

struct ReferenceCount
{
    const HandleMethod* methods;
    volatile long count;
};

struct NiPoint3
{
    float x;
    float y;
    float z;
};

class TESFileArray;
struct Actor
{
    const ActorMethod* methods;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    ReferenceCount handle;
    uint8_t referenceComponents[0xa0];
    NiPoint3 position;

    void Refresh()
    {
        methods[189](this);
    }
};

struct ActorPtr
{
    Actor* object;

    Actor* Get() const
    {
        return object;
    }
};

struct ActorArray
{
    ActorPtr* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    const ActorPtr& At(size_t index) const
    {
        return entries[index];
    }
};

struct BSSpinLock
{
    volatile long owner;
    volatile long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct TESObjectCELL
{
    uint8_t eventSource[0x70];
    ActorArray ReferencesA;
    uint8_t trackingState[0x38];
    BSSpinLock kSpinLock;
    void SaveGameTest();
};

extern Actor* TESObjectREFR_pPlayerRefr;

void TESObjectCELL_CellRefLockEnter(TESObjectCELL* tracker);
void TESObjectCELL_UpdateSeenDataForPlayerLoc(const NiPoint3* position, TESObjectCELL* tracker);

void TESObjectCELL::SaveGameTest()
{
    TESObjectCELL_CellRefLockEnter(this);
    for (int64_t index = static_cast<int32_t>(ReferencesA.count - 1); index >= 0; --index)
    {
        const ActorPtr& pointer = ReferencesA.At(static_cast<size_t>(index));
        Actor* actor = pointer.Get();
        if (actor)
        {
            _InterlockedIncrement(&actor->handle.count);
            if (actor != TESObjectREFR_pPlayerRefr)
            {
                actor->Refresh();
                TESObjectCELL_UpdateSeenDataForPlayerLoc(&actor->position, this);
            }
            ReferenceCount& handle = actor->handle;
            const long count = _InterlockedExchangeAdd(&handle.count, -1) - 1;
            if ((count & 0x3ff) == 0)
                handle.methods[1](&handle);
        }
    }
    kSpinLock.Release();
}
}   // namespace ns_TESObjectCELL_SaveGameTest

// @f4 0x1403b8b50  shared/tesforms/world/TESObjectCELL.cpp:12555
namespace ns_TESObjectCELL_AddLocationMarker {
extern __declspec(thread) volatile int etMemContextS;

class NiAVObject;

class TESObjectCELL
{
public:
    NiAVObject* AddLocationMarker(NiPoint3 const& arLocation, char const* apName, NiColorA const* apColor);
};

// src: PC_PDB_2019 0x1403b8b50
NiAVObject* TESObjectCELL::AddLocationMarker(NiPoint3 const& arLocation, char const* apName, NiColorA const* apColor)
{
    etMemContextS = etMemContextS;
    return nullptr;
}
}   // namespace ns_TESObjectCELL_AddLocationMarker

// @f4 0x1403b8b80  shared/tesforms/world/TESObjectCELL.cpp:12596
namespace ns_TESObjectCELL_ClearLocationMarkers {
extern __declspec(thread) volatile int etMemContextS;
void TouchThreadMemoryContext() { etMemContextS = etMemContextS; }
}   // namespace ns_TESObjectCELL_ClearLocationMarkers

// @f4 0x1403b8d40  shared/tesforms/world/TESObjectCELL.cpp:14189
namespace ns_TESObjectCELL_RemoveWaterObject {
struct BGSWaterUpdateI {
    virtual void unk00(uint32_t flags);
    long uiRefCount;
};

struct WaterPtr {
    BGSWaterUpdateI* pPtr;
};

struct AlwaysMatch {
};

struct LocalWaterSet {
    char pad[0x20];
    void* pEntries;
};

struct TESObjectCELL {
    char pad[0x98];
    LocalWaterSet WaterSet;
    void RemoveWaterObject(BGSWaterUpdateI& arWater);
};

void BSCRC32_GenerateCRC_uint64(uint32_t*,uint64_t,uint32_t);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(LocalWaterSet*, void*, uint32_t, const WaterPtr*, AlwaysMatch*);

void TESObjectCELL::RemoveWaterObject(BGSWaterUpdateI& arWater)
{
    BGSWaterUpdateI* water = &arWater;
    WaterPtr spwater = { water };
    if (water) {
        _InterlockedIncrement(&water->uiRefCount);
    }
    LocalWaterSet* set = &WaterSet;
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(&crc, reinterpret_cast<uint64_t>(water), 0);
    AlwaysMatch functor;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(set, set->pEntries, crc, &spwater, &functor);
    if (water && _InterlockedDecrement(&water->uiRefCount) == 0) {
        water->unk00(1);
    }
}
}   // namespace ns_TESObjectCELL_RemoveWaterObject

// @f4 0x1403b8dc0  shared/tesforms/world/TESObjectCELL.cpp:14208
namespace ns_TESObjectCELL_SetAutoWater {
struct AutoWater
{
    virtual void Release(int flags) = 0;

    long uiRefCount;
};

struct TESObjectCELL
{
    uint8_t unk00[0x88];
    AutoWater* spAutoWater;
    void SetAutoWater(AutoWater* object);
};

void TESObjectCELL::SetAutoWater(AutoWater* apWater)
{
    AutoWater* previous = spAutoWater;
    if (apWater != previous)
    {
        if (apWater != 0)
            _InterlockedIncrement(&apWater->uiRefCount);

        spAutoWater = apWater;

        if (previous != 0 && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}
}   // namespace ns_TESObjectCELL_SetAutoWater

// @f4 0x1403b8e00  shared/tesforms/world/TESObjectCELL.cpp:14216
void *TESObjectCELL_QAutoWater(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x88);
}

// @f4 0x1403b8e10  shared/tesforms/world/TESObjectCELL.cpp:14164
namespace ns_TESObjectCELL_SetWaterObjectsDisabled {
struct ToggleableEntry;
void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(ToggleableEntry* entry, bool enabled);

struct TableSlot
{
    ToggleableEntry* entry;
    TableSlot* next;
};

struct TableIterator
{
    TableSlot* current;
    TableSlot* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct EntryTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    TableSlot* chainEnd;
    void* allocator;
    TableSlot* slots;

    TableIterator Begin() const
    {
        TableIterator iterator = { 0, 0 };
        if (slots)
        {
            iterator.current = slots;
            iterator.end = slots + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    TableSlot* End() const
    {
        return slots ? slots + capacity : 0;
    }
};

struct TESObjectCELL
{
    uint8_t baseState[0x88];
    ToggleableEntry* spAutoWater;
    void* owner;
    EntryTable entries;

    void TESObjectCELL_SetWaterObjectsDisabled(bool enabled);
};

void TESObjectCELL::TESObjectCELL_SetWaterObjectsDisabled(bool abDisabled)
{
    if (spAutoWater)
        BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(spAutoWater, abDisabled);

    TableIterator iterator = entries.Begin();
    TableSlot* end = entries.End();
    for (; iterator.current != end; iterator.Advance())
        BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(iterator.current->entry, abDisabled);
}
}   // namespace ns_TESObjectCELL_SetWaterObjectsDisabled

// @f4 0x1403b8ee0  shared/tesforms/world/TESObjectCELL.cpp:14224
namespace ns_TESObjectCELL_ClearWaterObjects {
extern "C" void BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager(void* self, void* other);

struct TESObjectCELL {
    uint8_t unk00[0x88];
    void* spAutoWater;
    uint8_t unk90[0xc];
    uint32_t WaterSet_uiSize;
    uint32_t WaterSet_uiFree;
    uint32_t WaterSet_uiLastFree;
    uint8_t unka8[0x10];
    void* WaterSet_pTable;
};

extern "C" void TESObjectCELL_ClearWaterObjects(TESObjectCELL* self)
{
    void* p = self->spAutoWater;
    if (p != nullptr) {
        BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList(p);
        void* q = self->spAutoWater;
        if (q != nullptr) {
            self->spAutoWater = nullptr;
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(q)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(q, 1);
            }
        }
    }

    void* rbx = self->WaterSet_pTable;
    if (rbx != nullptr) {
        uint32_t edi = self->WaterSet_uiSize;
        if (edi != 0) {
            do {
                --edi;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager(rbx, rbx);
                    void* rcx = *reinterpret_cast<void**>(rbx);
                    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
                    if (rcx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                            void** vtbl = *reinterpret_cast<void***>(rcx);
                            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
                        }
                    }
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
    } else {
        self->WaterSet_uiSize = 0;
    }

    uint32_t eax = self->WaterSet_uiSize;
    self->WaterSet_uiFree = eax;
    self->WaterSet_uiLastFree = eax;
}
}   // namespace ns_TESObjectCELL_ClearWaterObjects

// @f4 0x1403b8fb0  shared/tesforms/world/TESObjectCELL.cpp:6135
namespace ns_TESObjectCELL_ClearReference3D {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class NiNode;
class NiAVObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode() const;
  virtual NiNode *IsNode();
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char objectNet[0x18];
  NiNode *m_pkParent;
  char transforms[0xd8];
  struct Flags {
    uint64_t flags;
    void Clear(uint64_t bits) { flags &= ~bits; }
  } m_uFlags;
  bool TestFlag(unsigned index) const { return (m_uFlags.flags >> index) & 1; }
};
class NiNode : public NiAVObject {
public:
  struct Methods {
    void *beforeDetach[61];
    void (*DetachChild)(NiNode *, NiAVObject *);
  };
  void DetachChild(NiAVObject *child) {
    (*reinterpret_cast<const Methods *const *>(this))->DetachChild(this, child);
  }
};
class BSFadeNode : public NiNode {
public:
  char fadeProperties[0x90];
  float fCurrentFade, fCurrentDecalFade, fBoundRadius, fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;
};
class BSAutoWriteLock {
public:
  BSReadWriteLock *pLock;
  BSAutoWriteLock(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForWrite(); }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
class BaseExtraList {
public:
  bool RemoveExtra(unsigned char);
  char list[0x18];
};
struct ExtraDataList {
  unsigned long long refs;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  bool RemoveExtra(unsigned char type) {
    BSAutoWriteLock guard(ExtraRWLock);
    return ExtraData.RemoveExtra(type);
  }
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *beforeSet3D[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
  };
  void Set3D(NiAVObject *node, bool queue) {
    (*reinterpret_cast<const Methods *const *>(this))->Set3D(this, node, queue);
  }
  char referenceState[0xc0];
  LOADED_REF_DATA* pLoadedData;
  BGSInventoryList* pInventoryList;
  ExtraDataList *spExtraList;
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern NiAVObject *TESObjectREFR_Get3D(const TESObjectREFR *);
class IOManager;
extern IOManager *pIOManager_2;
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskState[0x28];
  long refs;
};
extern void IOManager_CancelTask(IOManager *, QueuedFile *, void *);
extern void *BSResource_RHandleType_operator_assign_Data(void *, void *);
struct LOADED_CELL_DATA {
  char geometryData[0x188];
  void *hCombinedGeometry;
  QueuedFile *spCombinedGeometryTask;
  char activatingAndWaterRefs[0x28];
  NiNode *spCell3D;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
class TESObjectCELL : public TESForm {
public:
  void ClearPortalGraph();
  void ClearReference3D() throw();
  char cellData[0x50];
  BSTArray<TESObjectREFR *> ReferencesA;
  char waterState[0x38];
  BSSpinLock kSpinLock;
  class TESWorldSpace *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
};

extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL *);

// src: PC_PDB_2019 0x1403b8fb0
void TESObjectCELL::ClearReference3D() throw() {
  MemoryContext context(100);
  TESObjectCELL_CellRefLockEnter(this);
  if (pLoadedData) {
    BSResource_RHandleType_operator_assign_Data(&pLoadedData->hCombinedGeometry, 0);
    if (pLoadedData->spCombinedGeometryTask) {
      IOManager_CancelTask(pIOManager_2, pLoadedData->spCombinedGeometryTask, 0);
      QueuedFile *task = pLoadedData->spCombinedGeometryTask;
      if (task) {
        pLoadedData->spCombinedGeometryTask = 0;
        if (!_InterlockedDecrement(&task->refs))
          delete task;
      }
    }
  }
  ClearPortalGraph();
  if (pLoadedData && pLoadedData->spCell3D) {
    NiNode *root = pLoadedData->spCell3D;
    if (root->m_pkParent)
      root->m_pkParent->DetachChild(root);
    root = pLoadedData->spCell3D;
    if (root) {
      pLoadedData->spCell3D = 0;
      root->DecRefCount();
    }
  }
  for (int i = ReferencesA.size - 1; i >= 0; --i) {
    TESObjectREFR *ref = ReferencesA[i];
    if (ref) {
      ref->IncRefCount();
      if (ref->pLoadedData) {
        ref->spExtraList->RemoveExtra(0xba);
      }
      if (ref != TESObjectREFR_pPlayerRefr) {
        NiAVObject *node = TESObjectREFR_Get3D(ref);
        if (node && node->TestFlag(14)) {
          BSFadeNode *fade = node->IsFadeNode();
          if (fade) {
            fade->fCurrentFade = 0;
            fade->fCurrentDecalFade = 0;
            fade->fPreviousMaxA = 1;
            fade->m_uFlags.Clear(uint64_t(1) << 37);
          }
        }
        ref->Set3D(0, true);
      }
      ref->DecRefCount();
    }
  }
  kSpinLock.Unlock();
}
}   // namespace ns_TESObjectCELL_ClearReference3D

// @f4 0x1403b9530  shared/tesforms/world/TESObjectCELL.cpp:6256
namespace ns_TESObjectCELL_AttachLights {
struct NiRefObject
{
    virtual void Unk00();
    virtual void Destroy();
    uint32_t m_uiRefCount;      // 0x08
};

struct Item
{
    char pad00[0x20];
    NiRefObject counted;      // 0x20
};

void TESObjectCELL_CellRefLockEnter(void* container) throw();
void TESObjectREFR_AddLight(Item* item) throw();
void TESObjectREFR_RemoveLight(Item* item, int arg) throw();

struct TESObjectCELL
{
    void TESObjectCELL_AttachLights(bool flag);

    char pad00[0x70];
    Item** ReferencesA_pBuffer;     // 0x70
    char pad78[0x80 - 0x78];
    int ReferencesA_iSize;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0
};

void TESObjectCELL::TESObjectCELL_AttachLights(bool abAttach)
{
    TESObjectCELL_CellRefLockEnter(this);
    for (int i = ReferencesA_iSize - 1; i >= 0; --i)
    {
        Item* item = ReferencesA_pBuffer[i];
        if (item)
        {
            _InterlockedIncrement((long*)&item->counted.m_uiRefCount);
            if (abAttach)
                TESObjectREFR_AddLight(item);
            else
                TESObjectREFR_RemoveLight(item, 0);
            NiRefObject* c = &item->counted;
            if (((_InterlockedExchangeAdd((long*)&c->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    uint32_t expected = lock.lockCount;
    uint32_t n = expected - 1;
    if (0 == n)
    {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, n, expected);
    }
    else
    {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}
}   // namespace ns_TESObjectCELL_AttachLights

// @f4 0x1403b9cb0  shared/tesforms/world/TESObjectCELL.cpp:6572
namespace ns_TESObjectCELL_CalcRefCenterPoint {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& arOther) const
    {
        return NiPoint3(x + arOther.x, y + arOther.y, z + arOther.z);
    }

    NiPoint3 operator*(float afScalar) const
    {
        return NiPoint3(x * afScalar, y * afScalar, z * afScalar);
    }
};

extern const NiPoint3 NiPoint3_ZERO;

struct TESObjectCELL;

struct CalcMinMaxFunc
{
    TESObjectCELL* cell;
    uint32_t& processedRefCount;
    NiPoint3& minLocation;
    NiPoint3& maxLocation;

    CalcMinMaxFunc(TESObjectCELL* apCell, uint32_t& arCount, NiPoint3& arMin, NiPoint3& arMax)
        : cell(apCell), processedRefCount(arCount), minLocation(arMin), maxLocation(arMax)
    {
    }
};

extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL* apCell);
extern void TESObjectCELL_lambda_0bbbdb01_operator_call(CalcMinMaxFunc* apFunc, bool abPersistent);

struct TESObjectCELL
{
    uint8_t pad00[0xc0];
    BSSpinLock spinLock; // +0xc0

    void CalcRefCenterPoint(NiPoint3& aOutCenter);
};

// src: PC_PDB_2019 0x1403b9cb0
void TESObjectCELL::CalcRefCenterPoint(NiPoint3& aOutCenter)
{
    aOutCenter = NiPoint3_ZERO;
    TESObjectCELL_CellRefLockEnter(this);

    uint32_t processedRefCount = 0;
    NiPoint3 maxLocation;
    NiPoint3 minLocation(FLT_MAX, FLT_MAX, FLT_MAX);
    maxLocation = NiPoint3(FLT_MIN, FLT_MIN, FLT_MIN);

    CalcMinMaxFunc calcMinMaxFunc(this, processedRefCount, minLocation, maxLocation);
    TESObjectCELL_lambda_0bbbdb01_operator_call(&calcMinMaxFunc, true);
    TESObjectCELL_lambda_0bbbdb01_operator_call(&calcMinMaxFunc, false);

    if (processedRefCount > 0)
    {
        aOutCenter = (maxLocation + minLocation) * 0.5f;
    }

    spinLock.Unlock();
}
}   // namespace ns_TESObjectCELL_CalcRefCenterPoint

// @f4 0x1403bac30  shared/tesforms/world/TESObjectCELL.cpp:7448
namespace ns_TESObjectCELL_FindTeleportDoorsForLocation {
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  uint32_t saved;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self) throw();

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  explicit BSAutoReadLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
  ~BSAutoReadLock() throw() {
    if (pLock)
      BSReadWriteLock_UnlockRead(pLock);
  }
};

class BaseExtraList {
public:
  char extraData[0x18];
};
extern bool BaseExtraList_HasExtra(const BaseExtraList *self, unsigned char acType) throw();

class ExtraDataList {
public:
  virtual ~ExtraDataList() throw();
  BaseExtraList BaseExtras;
  BSReadWriteLock ExtraRWLock;
  __forceinline bool HasType(unsigned char acType) throw() {
    BSAutoReadLock locker(&ExtraRWLock);
    return BaseExtraList_HasExtra(&BaseExtras, acType);
  }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x8];
  uint32_t formFlags;
  char formID[6];
  uint8_t formType;
  char pad1b[5];
  bool IsDeleted() const { return (formFlags >> 11) & 1; }
  bool IsDisabled() const { return (formFlags >> 5) & 1; }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xe0 - 0x30];
  TESForm *pObjectReference;
  char referenceData2[0x100 - 0xe8];
  ExtraDataList *pExtraList;
};
extern float TESObjectREFR_GetDistanceSqFromPoint(const TESObjectREFR *self, const NiPoint3 &aPt) throw();

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) throw() {
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  NiPointer(const NiPointer &rhs) throw() {
    T *p = rhs.ptr;
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};

class BSTObjectArena {
public:
  char arenaData[0x38];
  uint32_t uiSize;
};
extern unsigned int BSTObjectArena_Add_TESObjectREFR_NiPointer(BSTObjectArena *self, NiPointer<TESObjectREFR> aValue) throw();

extern TESForm *pJailMarker;

class TESObjectCELL {
public:
  char cellData[0x70];
  TESObjectREFR **ReferencesData;
  uint32_t ReferencesCapacity;
  uint32_t ReferencesPad;
  uint32_t ReferencesSize;
  char cellData2[0xc0 - 0x84];
  BSSpinLock kSpinLock;
  unsigned int FindTeleportDoorsForLocation(const NiPoint3 &arLocation, float afRadius, BSTObjectArena &arRetDoors);
};
extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL *self) throw();

// src: PC_PDB_2019 0x1403bac30
unsigned int TESObjectCELL::FindTeleportDoorsForLocation(const NiPoint3 &arLocation, float afRadius,
                                                        BSTObjectArena &arRetDoors) {
  ScopedMemoryContext context(0x64);
  float fRadiusSq = afRadius * afRadius;
  TESObjectCELL_CellRefLockEnter(this);
  for (int i = ReferencesSize - 1; i >= 0; --i) {
    NiPointer<TESObjectREFR> spref(ReferencesData[i]);
    if (spref && !spref->IsDeleted() && !spref->IsDisabled() && spref->pObjectReference->formType == 0x20 &&
        spref->pObjectReference != pJailMarker && spref->pExtraList->HasType(0x2b) &&
        !(TESObjectREFR_GetDistanceSqFromPoint(spref, arLocation) > fRadiusSq))
      BSTObjectArena_Add_TESObjectREFR_NiPointer(&arRetDoors, spref);
  }
  kSpinLock.Unlock();
  return arRetDoors.uiSize;
}
}   // namespace ns_TESObjectCELL_FindTeleportDoorsForLocation

// @f4 0x1403bafb0  shared/tesforms/world/TESObjectCELL.cpp:6966
namespace ns_TESObjectCELL_GetCOCPlacementInfo {
// A three-component vector.  src: reasoned name
struct NiPoint3 {
    float x;
    float y;
    float z;
};

// The sub-object the reference's position is read from.  src: reasoned name
struct EXTERIOR_DATA {
    uint8_t m_pad00[0x1c];
    float fWorldX;  // +0x1c
    float fWorldY;  // +0x20
};

// The reference whose world position and rotation are produced.  src: reasoned name
struct TESObjectCELL {
    uint8_t m_pad00[0x40];
    uint8_t m_flags40;       // +0x40
    uint8_t m_pad41[0x0f];
    EXTERIOR_DATA* pCellData;  // +0x50
};

// The base world position adjustment.  src: reasoned name
extern "C" float real_45000000;
// The default rotation components.  src: reasoned name
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
// The global switch that skips the final update.  src: reasoned name
extern "C" uint8_t bDefaultCOCPlacement_uValue_str;

// Returns the world object the reference belongs to.  src: traced callee
extern "C" void* TESObjectCELL_GetLand(TESObjectCELL* self);
// Applies the position to the world object.  src: traced callee
extern "C" void TESObjectLAND_GetLandHeight_NiPoint3(void* world, void* position, void* height);
// Applies a reference's local transform.  src: traced callee
extern "C" void TESObjectCELL_LoadAllTempData(TESObjectCELL* self);
// Updates the reference's world data with the new position and rotation.
// src: traced callee
extern "C" void TESObjectCELL_DetermineCOCPlacement(TESObjectCELL* self, NiPoint3* position, NiPoint3* rotation);

// Produces the reference's world position and rotation, refreshing the world
// object when the reference is not yet attached.  src: reasoned name
void UpdateWorldPosition(TESObjectCELL* self, NiPoint3* aOutPos, NiPoint3* aOutRot,
                         bool abAllowCellLoad)
{
    float x;
    float y;

    if ((self->m_flags40 & 1) == 0 && self->pCellData != 0) {
        x = self->pCellData->fWorldX;
        y = self->pCellData->fWorldY;
    } else {
        x = 0.0f;
        y = 0.0f;
    }

    x += real_45000000;
    y += real_45000000;

    aOutPos->z = 0.0f;
    aOutPos->x = x;
    aOutPos->y = y;

    aOutRot->x = NiPoint3_ZERO;
    aOutRot->y = NiPoint3_ZERO_y;
    aOutRot->z = NiPoint3_ZERO_z;

    if ((self->m_flags40 & 1) == 0) {
        void* world = TESObjectCELL_GetLand(self);
        TESObjectLAND_GetLandHeight_NiPoint3(world, aOutPos, &aOutPos->z);
    }

    if (bDefaultCOCPlacement_uValue_str != 0 && (self->m_flags40 & 1) == 0)
        return;

    if (abAllowCellLoad)
        TESObjectCELL_LoadAllTempData(self);

    TESObjectCELL_DetermineCOCPlacement(self, aOutPos, aOutRot);
}
}   // namespace ns_TESObjectCELL_GetCOCPlacementInfo

// @f4 0x1403bb610  shared/tesforms/world/TESObjectCELL.cpp:13269
struct DECAL_CREATION_DATA;

struct DECAL_CREATION_DATA
{
	char pad00[0x98];
	unsigned __int64 pParentCell;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
void BGSDecalManager_AddDecal(unsigned __int64, DECAL_CREATION_DATA*, unsigned __int64, unsigned int);

void TESObjectCELL_AddDecal(unsigned __int64 auiArg0, DECAL_CREATION_DATA& apArg1, unsigned __int64 auiArg2)
{
	if (!apArg1.pParentCell)
	{
	apArg1.pParentCell = auiArg0;
	}
	BGSDecalManager_AddDecal(BSTSingletonSDMBase_pinstanceS_BGSDecalManager, &apArg1, auiArg2, 0);
}

// @f4 0x1403bb640  shared/tesforms/world/TESObjectCELL.cpp:7635
// Reasoned: sets the object at 0xc8 unless flag 1 (at 0x40) is set.
struct TESObjectCELL_SetWorldSpace_Object
{
    void TESObjectCELL_SetWorldSpace(void* object);

    uint8_t unk00[0x40];
    uint8_t flags;  // 0x40
    uint8_t unk41[0x87];
    void*   object; // 0xc8
};

void TESObjectCELL_SetWorldSpace_Object::TESObjectCELL_SetWorldSpace(void* value)
{
    if (!(flags & 1))
        object = value;
}

// @f4 0x1403bb8f0  shared/tesforms/world/TESObjectCELL.cpp:7684
namespace ns_TESObjectCELL_GetTempDataOffset {
// addr: 0x1403bb8f0
// src: public PC_PDB_2019 0x1403bb8f0

class TESObjectCELL;

class TESFile
{
public:
    TESFile* TESFile_GetThreadSafeParent();
    uint32_t TESFile_GetTempOffsetForCell(TESObjectCELL* apCell) const;
};

class TESForm
{
public:
    TESFile* TESForm_GetFile(int32_t aiIndex);
};

class TESObjectCELL : public TESForm
{
public:
    uint32_t TESObjectCELL_GetTempDataOffset(TESFile* apFile);

    char pad00[0x40];
    uint8_t cellFlags;       // +0x40
    char pad41[0xc8 - 0x41];
    uint32_t iTempDataOffset; // +0xc8
};

// TESObjectCELL::GetTempDataOffset
uint32_t TESObjectCELL::TESObjectCELL_GetTempDataOffset(TESFile* apFile)
{
    uint32_t result = 0;
    if (cellFlags & 1)
    {
        TESFile* parent = apFile->TESFile_GetThreadSafeParent();
        TESFile* file = TESForm_GetFile(0);
        if ((parent ? parent : apFile) == file)
        {
            result = iTempDataOffset;
        }
        else
        {
            result = apFile->TESFile_GetTempOffsetForCell(this);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_GetTempDataOffset

// @f4 0x1403bb970  shared/tesforms/world/TESObjectCELL.cpp:7705
namespace ns_TESObjectCELL_SetTempDataOffset {
struct TESFile;

struct TESObjectCELL {
    uint8_t data[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    uint32_t iTempDataOffset;
    void SetTempDataOffset(TESFile* file, uint32_t val);
};

extern "C" TESFile* TESFile_GetThreadSafeParent(void* p);
extern "C" TESFile* TESForm_GetFile(void* form, int idx);
extern "C" void TESFile_SetTempOffsetForCell(void* a, void* b, uint32_t c);

void TESObjectCELL::SetTempDataOffset(TESFile* apFile, uint32_t auiOffset)
{
    if (flags & 1)
    {
        TESFile* over = TESFile_GetThreadSafeParent(apFile);
        TESFile* f = TESForm_GetFile(this, 0);
        TESFile* cmp = over ? over : apFile;
        if (cmp == f)
        {
            iTempDataOffset = auiOffset;
            return;
        }
        TESFile_SetTempOffsetForCell(apFile, this, auiOffset);
    }
}
}   // namespace ns_TESObjectCELL_SetTempDataOffset

// @f4 0x1403bba00  shared/tesforms/world/TESObjectCELL.cpp:7722
namespace ns_TESObjectCELL_GetInteriorOffset {
// addr: 0x1403bba00
// src: public PC_PDB_2019 0x1403bba00

class TESObjectCELL;

struct InteriorData
{
    char pad00[0x88];
    uint32_t offset;
};

class TESFile
{
public:
    TESFile* TESFile_GetThreadSafeParent();
    uint32_t TESFile_GetInteriorOffsetForCell(TESObjectCELL* apCell) const;
};

class TESForm
{
public:
    TESFile* TESForm_GetFile(int32_t aiIndex);
};

class TESObjectCELL : public TESForm
{
public:
    uint32_t TESObjectCELL_GetInteriorOffset(TESFile* apFile);

    char pad00[0x40];
    uint8_t cellFlags;
    char pad41[0x50 - 0x41];
    InteriorData* data;
};

uint32_t TESObjectCELL::TESObjectCELL_GetInteriorOffset(TESFile* apFile)
{
    uint32_t result = 0;
    if (cellFlags & 1)
    {
        TESFile* parent = apFile->TESFile_GetThreadSafeParent();
        TESFile* file = TESForm_GetFile(0);
        if ((parent ? parent : apFile) == file)
        {
            if ((cellFlags & 1) && data)
                result = data->offset;
        }
        else
        {
            result = apFile->TESFile_GetInteriorOffsetForCell(this);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_GetInteriorOffset

// @f4 0x1403bba90  shared/tesforms/world/TESObjectCELL.cpp:7747
// When the object is active: if the reference (or its base object) is the object's own owner, stores the value in the
// owner's extra data; otherwise forwards the value to the reference.

struct OwnerExtra
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;     // 40
	uint64_t unk48;     // 48
	uint64_t unk50;     // 50
	uint64_t unk58;     // 58
	uint64_t unk60;     // 60
	uint64_t unk68;     // 68
	uint64_t unk70;     // 70
	uint64_t unk78;     // 78
	uint64_t unk80;     // 80
	uint32_t value;     // 88
};

struct ValueTarget;

struct ValueOwner
{
	ValueTarget* TESForm_GetFile(uint32_t a_index);  // owner
	void TESObjectCELL_SetInteriorOffset(ValueTarget* a_target, uint32_t a_value);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint8_t flags;        // 40
	uint8_t unk41;        // 41
	uint16_t unk42;       // 42
	uint32_t unk44;       // 44
	uint64_t unk48;       // 48
	OwnerExtra* extra;    // 50
};

struct ValueTarget
{
	ValueTarget* TESFile_GetThreadSafeParent();                               // base object
	void TESFile_SetInteriorOffsetForCell(ValueOwner* a_owner, uint32_t a_value);  // set value
};

void ValueOwner::TESObjectCELL_SetInteriorOffset(ValueTarget* a_target, uint32_t a_value)
{
	if (!(flags & 1))
		return;
	ValueTarget* base = a_target->TESFile_GetThreadSafeParent();
	ValueTarget* owner = TESForm_GetFile(0);
	if ((base ? base : a_target) == owner) {
		if ((flags & 1) && extra)
			extra->value = a_value;
	} else {
		a_target->TESFile_SetInteriorOffsetForCell(this, a_value);
	}
}

// @f4 0x1403bc430  shared/tesforms/world/TESObjectCELL.cpp:7803
extern uint32_t TESObjectCELL_iHoursToClearCorpses_uValue_str;

uint32_t TESObjectCELL_GetHoursToClearCorpses()
{
    return TESObjectCELL_iHoursToClearCorpses_uValue_str;
}

// @f4 0x1403bc440  shared/tesforms/world/TESObjectCELL.cpp:7809
extern uint64_t HoursToRespawnCellMult_DO_pForm;
extern uint32_t TESObjectCELL_iHoursToRespawnCell_uValue_str;

uint32_t TESObjectCELL_GetHoursToRespawnCell()
{
    const uint64_t value1 = HoursToRespawnCellMult_DO_pForm;
    const uint32_t value2 = TESObjectCELL_iHoursToRespawnCell_uValue_str;
    if (value1 == 0) {
        return value2;
    }
    const float value3 = *reinterpret_cast<const float*>(value1 + 0x30);
    return static_cast<uint32_t>(static_cast<int64_t>((static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value2))) * value3)));
}

// @f4 0x1403bc470  shared/tesforms/world/TESObjectCELL.cpp:7820
namespace ns_TESObjectCELL_GetHoursToRespawnCellCleared {
extern uint64_t HoursToRespawnCellMult_DO_pForm;
extern uint32_t TESObjectCELL_iHoursToRespawnCellCleared_uValue_str;
extern uint64_t HoursToRespawnCellClearedMult_DO_pForm;

uint32_t TESObjectCELL_GetHoursToRespawnCellCleared()
{
    const uint64_t value1 = HoursToRespawnCellMult_DO_pForm;
    const uint32_t value2 = TESObjectCELL_iHoursToRespawnCellCleared_uValue_str;
    if (value1 == 0) {
        return value2;
    }
    const uint64_t value3 = HoursToRespawnCellClearedMult_DO_pForm;
    const float value4 = *reinterpret_cast<const float*>(value3 + 0x30);
    return static_cast<uint32_t>(static_cast<int64_t>((static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value2))) * value4)));
}
}   // namespace ns_TESObjectCELL_GetHoursToRespawnCellCleared

// @f4 0x1403bc4b0  shared/tesforms/world/TESObjectCELL.cpp:7768
struct UnkStruct {
    uint8_t unk00[0x134];
    uint8_t unk134;
};

extern "C" UnkStruct* TESObjectCELL_GetLocation();

extern "C" uint8_t TESObjectCELL_GetLocationCleared()
{
    UnkStruct* ptr = TESObjectCELL_GetLocation();

    if (ptr != nullptr)
    {
        return ptr->unk134;
    }

    return 0;
}

// @f4 0x1403bc4e0  shared/tesforms/world/TESObjectCELL.cpp:7780
namespace ns_TESObjectCELL_CheckShouldReset {
struct SettingValue
{
    char pad00[0x30];
    float fValue;               // 0x30
};

extern SettingValue* HoursToRespawnCellMult_DO_pForm;
extern SettingValue* HoursToRespawnCellClearedMult_DO_pForm;
extern uint32_t TESObjectCELL_iHoursToRespawnCellCleared_uValue_str;
extern uint32_t TESObjectCELL_iHoursToRespawnCell_uValue_str;

struct TESObjectCELL
{
    static bool CheckShouldReset(uint32_t auiCurrentTime, uint32_t auiLastSeenTime, bool abCleared);
};

// src: PC_PDB_2019 0x1403bc4e0
bool TESObjectCELL::CheckShouldReset(uint32_t auiCurrentTime, uint32_t auiLastSeenTime, bool abCleared)
{
    if (auiLastSeenTime - 1 <= 0xfffffffd) {
    uint32_t threshold;
    if (abCleared) {
        threshold = TESObjectCELL_iHoursToRespawnCellCleared_uValue_str;
        if (HoursToRespawnCellMult_DO_pForm)
            threshold = (uint32_t)((float)threshold * HoursToRespawnCellClearedMult_DO_pForm->fValue);
    } else {
        threshold = TESObjectCELL_iHoursToRespawnCell_uValue_str;
        if (HoursToRespawnCellMult_DO_pForm)
            threshold = (uint32_t)((float)threshold * HoursToRespawnCellMult_DO_pForm->fValue);
    }
    if (auiCurrentTime > auiLastSeenTime && auiCurrentTime - auiLastSeenTime > threshold)
        return true;
    return false;
    }
    return true;
}
}   // namespace ns_TESObjectCELL_CheckShouldReset

// @f4 0x1403bc550  shared/tesforms/world/TESObjectCELL.cpp:8145
namespace ns_TESObjectCELL_GetLocalMapTexturePath {
class DynamicMemoryManagementPol {};

template <typename T, int N, typename Allocator>
class BSStringT {
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const char* apString, size_t auiSize);
};

class TESFile {
public:
    char pad00[0x70];
    char cFilename[260];
};

class TESForm {
public:
    TESFile* GetFile(int aiIndex);
};

class TESObjectCELL : public TESForm {
public:
    void GetLocalMapTexturePath(BSStringT<char, -1, DynamicMemoryManagementPol>& aString);
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
extern const char str_empty_3[];

// src: PC_PDB_2019 0x1403bc550
void TESObjectCELL::GetLocalMapTexturePath(BSStringT<char, -1, DynamicMemoryManagementPol>& aString) {
    char ppath[260];
    TESFile* pFile = GetFile(0);
    if (pFile) {
        FormatTextBuffer(ppath, 260, "%s%s", ".\\Data\\Textures\\Maps\\", pFile->cFilename);
        ppath[strlen(ppath) - 4] = '\0';
        strcat_s(ppath, 260, str_empty_3);
    } else {
        FormatTextBuffer(ppath, 260, ".\\Data\\Textures\\Maps\\");
    }
    aString.Set(ppath, 0);
}
}   // namespace ns_TESObjectCELL_GetLocalMapTexturePath

// @f4 0x1403bc600  shared/tesforms/world/TESObjectCELL.cpp:8167
namespace ns_TESObjectCELL_GetExteriorLocalMapTextureName {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct Out_BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign;

struct EXTERIOR_DATA
{
    uint32_t iCellX;     // 0x00
    uint32_t iCellY;    // 0x04
};

class TESWorldSpace
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

class TESObjectCELL
{
public:
    void TESObjectCELL_GetExteriorLocalMapTextureName(Out_BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign* out);
    void TESObjectCELL_GetLocalMapTexturePath(Out_BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign* out);

    bool IsEmpty() const { return (flags & 1) != 0; }
    uint32_t GetSecond() const { return (!IsEmpty() && indices) ? indices->iCellY : 0; }
    uint32_t GetFirst() const { return (!IsEmpty() && indices) ? indices->iCellX : 0; }

    char pad00[0x40];
    uint8_t flags;                  // 0x40
    char pad41[0x50 - 0x41];
    EXTERIOR_DATA* indices;        // 0x50
    char pad58[0xc8 - 0x58];
    TESWorldSpace* named;         // 0xC8
};

void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(Out_BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign* out, const char* text);

extern const char str_NONE[];   // "NONE"
extern const char str_s_02i_02i_dds[];   // "%s.%02i.%02i.dds"

void TESObjectCELL::TESObjectCELL_GetExteriorLocalMapTextureName(Out_BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign* aString)
{
    if (IsEmpty())
        return;
    TESObjectCELL_GetLocalMapTexturePath(aString);
    const char* name = (!IsEmpty() && named) ? named->GetName() : str_NONE;
    char pfilename[0x104];
    FormatTextBuffer(pfilename, sizeof(pfilename), str_s_02i_02i_dds, name, GetFirst(), GetSecond());
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(aString, pfilename);
}
}   // namespace ns_TESObjectCELL_GetExteriorLocalMapTextureName

// @f4 0x1403bc6c0  shared/tesforms/world/TESObjectCELL.cpp:8188
namespace ns_TESObjectCELL_GetInteriorLocalMapTextureName {
struct TextureName;
struct TESObjectCELL;

struct TextureSourceDispatch {
    void (*inheritedMethods[58])();
    const char* (*GetTextureStem)(TESObjectCELL*);
};

extern void TESObjectCELL_GetLocalMapTexturePath(TESObjectCELL* source);
extern int BSsprintf_char_uint64(char* buffer, size_t capacity, const char* format, ...);
extern void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(TextureName* name, const char* text);

struct TESObjectCELL {
    TextureSourceDispatch* dispatch;
    uint8_t inheritedState[0x38];
    uint8_t textureFlags;

    void TESObjectCELL_GetInteriorLocalMapTextureName(TextureName* name);
};

void TESObjectCELL::TESObjectCELL_GetInteriorLocalMapTextureName(TextureName* aString) {
    if (textureFlags & 1) {
        TESObjectCELL_GetLocalMapTexturePath(this);
        char pfilename[260];
        BSsprintf_char_uint64(pfilename, sizeof(pfilename), "%s.dds", dispatch->GetTextureStem(this));
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(aString, pfilename);
    }
}
}   // namespace ns_TESObjectCELL_GetInteriorLocalMapTextureName

// @f4 0x1403bc9d0  shared/tesforms/world/TESObjectCELL.cpp:8324
namespace region3102 {
struct RegionData;struct RegionQuery;struct RegionDataRecord;
struct RegionBoundary {unsigned TESRegionPointList_GetDistanceInsideAtMax();unsigned GetNext(){return TESRegionPointList_GetDistanceInsideAtMax();}float TESRegionPointList_GetScaleBasedOnLocation(void*,float);};
struct BoundaryNode {RegionBoundary* item;BoundaryNode* next;RegionBoundary* GetItem(){return item;}BoundaryNode* GetNext(){return next;}};
struct DataList {RegionData* TESRegionDataList_Find(int);};
struct RegionEntry{unsigned char prefix[0x10];unsigned flags;unsigned char pad[12];DataList* data;BoundaryNode* boundary;bool IsDisabled(){return (flags>>5)&1;}DataList* GetData(){return data;}BoundaryNode* GetBoundaries(){return boundary;}};
struct RegionNode{RegionEntry* item;RegionNode* next;RegionEntry* GetItem(){return item;}RegionNode* GetNext(){return next;}};
struct RegionData{virtual void v0();virtual void v1();virtual void v2();virtual int GetType();virtual void v4();virtual void v5();virtual void v6();virtual bool IsValid();bool overrideFlag;unsigned char unk,priority,last;bool IsOverride(){return overrideFlag;}unsigned char GetPriority(){return priority;}};
struct RegionQueryForm{unsigned char prefix[0x14];unsigned id;unsigned GetId(){return id;}};
struct RegionQuery{virtual void v0();virtual int GetType();virtual RegionQueryForm* GetForm();virtual RegionQueryForm* GetSecondary();};
struct QueryHandler{bool TESRegionObjectList_IsInListTOL(RegionQuery*,bool,bool);};struct PairHandler{void* TESRegionGrassObjectList_Find(unsigned,unsigned);};
struct RegionDataRecord{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual PairHandler* GetPairs();virtual QueryHandler* GetQueries();};
struct RegionDataManager{virtual void v0();virtual void v1();virtual void v2();virtual RegionDataRecord* GetRecord2(RegionData*);virtual void v4();virtual void v5();virtual void v6();virtual RegionDataRecord* GetRecord6(RegionData*);};
struct RegionLoadHandler{unsigned char prefix[0x1018];RegionDataManager* manager;RegionDataManager* GetRegionDataManager(){return manager;}};extern RegionLoadHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
struct RegionListHeader{void* header;};struct RegionList:RegionListHeader,RegionNode{};
struct RegionCell{unsigned char prefix[0x40];unsigned char flags;RegionList* TESObjectCELL_GetRegionList(bool);RegionList* GetRegionList(bool b){return TESObjectCELL_GetRegionList(b);}bool IsInterior(){return flags&1;}float TESObjectCELL_GetScaleBasedOnLocation(void*,int,RegionQuery*);};
inline float MaximumWeight(float a,float b){return a>b?a:b;}
inline float MinimumWeight(float a,float b){return a<b?a:b;}
float RegionCell::TESObjectCELL_GetScaleBasedOnLocation(void* point, int kind, RegionQuery* query)
{
    RegionNode* a = GetRegionList(true);
    if (IsInterior() || !a)
        return 0.0f;
    int eb = -1;
    float f = 3.402823466e+38F;
    float s;
    float h;
    RegionData* i;
    BoundaryNode* p;
    RegionDataRecord* cf;
    RegionDataRecord* b;
    RegionQuery* q;
    while (a && a->GetItem())
    {
        if (a->GetItem()->IsDisabled())
        {
            a = a->GetNext();
            continue;
        }
        s = 0.0f;
        i = a->GetItem()->GetData()->TESRegionDataList_Find(kind);
        if (!i || !i->IsValid())
        {
            a = a->GetNext();
            continue;
        }
        if (i->IsOverride())
        {
            if (i->GetPriority() <= eb)
            {
                a = a->GetNext();
                continue;
            }
        }
        else if (eb >= 0)
        {
            a = a->GetNext();
            continue;
        }
        p = a->GetItem()->GetBoundaries();
        while (p && p->GetItem())
        {
            if (s > 0.0)
                break;
            h = p->GetItem()->TESRegionPointList_GetScaleBasedOnLocation(point, (float)p->GetItem()->GetNext());
            if (h > 1.0)
                h = 1.0f;
            s = MaximumWeight(s, h);
            p = p->GetNext();
        }
        if (!(s > 0.0f))
        {
            a = a->GetNext();
            continue;
        }
        if (i->IsOverride())
        {
            f = 3.402823466e+38F;
            eb = i->GetPriority();
        }
        if (i->GetType() == 2 && query && query->GetForm() && query->GetType() == 0)
        {
            cf = (BSTSingletonSDMBase_pinstanceS_TESDataHandler)->GetRegionDataManager()->GetRecord2(i);
            if (!cf->GetQueries()->TESRegionObjectList_IsInListTOL(query, true, false))
            {
                a = a->GetNext();
                continue;
            }
        }
        else if (i->GetType() == 6 && query && query->GetForm() && query->GetType() == 1)
        {
            b = (BSTSingletonSDMBase_pinstanceS_TESDataHandler)->GetRegionDataManager()->GetRecord6(i);
            q = query;
            if (!b->GetPairs()->TESRegionGrassObjectList_Find(q->GetForm()->GetId(), q->GetSecondary() ? q->GetSecondary()->GetId() : -1))
            {
                a = a->GetNext();
                continue;
            }
        }
        while (p && p->GetItem())
        {
            h = p->GetItem()->TESRegionPointList_GetScaleBasedOnLocation(point, (float)p->GetItem()->GetNext());
            if (h > 1.0)
                h = 1.0f;
            s = MaximumWeight(s, h);
            p = p->GetNext();
        }
        if(f >= s) f=s;
        a = a->GetNext();
    }
    if (!(f >= 0.0f))
        f = 0.0f;
    if (f > 1.0)
        f = 0.0f;
    return f;
}

}

// @f4 0x1403bce30  shared/tesforms/world/TESObjectCELL.cpp:8438
namespace ns_TESObjectCELL_IsPointInCellExterior {
// Cell-grid coordinates of a map cell (4096 world units per cell).
// src: reasoned name (the grid PackCellBlockCoordinates in this unit uses)
struct CellGridCoordinates
{
    int32_t x;
    int32_t y;
};

// The object that tests a world position against a cell-grid coordinate pair.
struct CellCoordinateVolume
{
    uint64_t vtable;                  // +0x00
    uint64_t unk08;                   // +0x08
    uint32_t flags;                   // +0x10
    uint32_t unk14;                   // +0x14
    uint32_t unk18;                   // +0x18
    uint32_t unk1c;                   // +0x1c
    uint32_t unk20;                   // +0x20
    uint32_t unk24;                   // +0x24
    uint32_t unk28;                   // +0x28
    uint32_t unk2c;                   // +0x2c
    uint32_t unk30;                   // +0x30
    uint32_t unk34;                   // +0x34
    uint32_t unk38;                   // +0x38
    uint32_t unk3c;                   // +0x3c
    uint8_t byte40;                   // +0x40
    uint8_t unk41;                    // +0x41
    uint16_t unk42;                   // +0x42
    uint32_t unk44;                   // +0x44
    uint32_t unk48;                   // +0x48
    uint32_t unk4c;                   // +0x4c
    CellGridCoordinates* coordinates; // +0x50

    // src: reasoned name (the callers reject references outside the cell grid)
    bool ContainsPosition(const float* position);
};

// Rounds a value down to the nearest integer.
static inline int32_t FloorToInt(float value)
{
    float base = (float)(int32_t)value;
    if (value - base >= 0.0f)
        return (int32_t)base;
    return (int32_t)(base - 1.0f);
}

// True when the world position lies in the cell grid position the object records.
static __forceinline bool IsPositionInCellGrid(CellCoordinateVolume* self, const float* position)
{
    if (self->byte40 & 1)
        return false;

    unsigned char inRange = (unsigned char)(self->flags >> 13);
    if (inRange & 1)
        return true;

    int32_t cellX;
    int32_t cellY;
    CellGridCoordinates* coordinates = self->coordinates;
    if (coordinates != nullptr)
    {
        cellX = coordinates->x;
        cellY = coordinates->y;
    }
    else
    {
        cellX = cellY = 0;
    }

    if ((FloorToInt(position[0]) >> 12) != cellX)
        return false;
    return (FloorToInt(position[1]) >> 12) == cellY;
}

bool CellCoordinateVolume::ContainsPosition(const float* aPt)
{
    return IsPositionInCellGrid(this, aPt);
}
}   // namespace ns_TESObjectCELL_IsPointInCellExterior

// @f4 0x1403bced0  shared/tesforms/world/TESObjectCELL.cpp:11322
// Always true (a trivial override).
bool TESObjectCELL_IsParentForm()
{
    return true;
}

// @f4 0x1403bcee0  shared/tesforms/world/TESObjectCELL.cpp:11331
namespace ns_TESObjectCELL_IsFormTypeChild {
// Whether a form type is one a cell holds as a child: the reference types (REFR to PHZD), LAND and NAVM.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Form types after CommonLibF4 TESForms.h (ENUM_FORM_ID).
enum ENUM_FORM_ID
{
    kREFR = 0x40,
    kACHR = 0x41,
    kPMIS = 0x42,
    kPARW = 0x43,
    kPGRE = 0x44,
    kPBEA = 0x45,
    kPFLA = 0x46,
    kPCON = 0x47,
    kPBAR = 0x48,
    kPHZD = 0x49,
    kWRLD = 0x4A,
    kLAND = 0x4B,
    kNAVM = 0x4C
};

// src: RTTI (TESObjectCELL)
class TESObjectCELL
{
public:
    virtual ~TESObjectCELL();
    bool IsFormTypeChild(uint8_t formType);
};

bool TESObjectCELL::IsFormTypeChild(uint8_t aeType)
{
    switch (aeType)
    {
    case kREFR:
    case kACHR:
    case kPMIS:
    case kPARW:
    case kPGRE:
    case kPBEA:
    case kPFLA:
    case kPCON:
    case kPBAR:
    case kPHZD:
    case kLAND:
    case kNAVM:
        return true;
    default:
        return false;
    }
}
}   // namespace ns_TESObjectCELL_IsFormTypeChild

// @f4 0x1403bcf00  shared/tesforms/world/TESObjectCELL.cpp:11340
namespace ns_TESObjectCELL_IsFormTypeCellChild {
// src: reasoned from TESWorldSpace::IsFormTypeChild and the cell record ranges.
bool IsCellChildFormType(unsigned char aeType)
{
    return (aeType >= 0x40 && aeType <= 0x49) || (aeType >= 0x4b && aeType <= 0x4c);
}
}   // namespace ns_TESObjectCELL_IsFormTypeCellChild

// @f4 0x1403bcf20  shared/tesforms/world/TESObjectCELL.cpp:11294
namespace ns_TESObjectCELL_IsFormCellChild {
// Maps the form type.  src: reasoned name
extern "C" int TESForm_GetFormTypeFromFormString(int aType);

// The form type of the base.  src: reasoned name
extern "C" int formEnumString_2_iFormString;

// The object.  src: reasoned name
struct FORM
{
    int form;    // 0x00
    char pad004[8];
    int iFormID;   // 0x0c
};

// Tests whether the object is one of the accepted forms.
// src: reasoned name
bool TESObjectCELL_IsFormCellChild(FORM* apFORM)
{
    if (apFORM == NULL)
        return false;

    if (apFORM->form == formEnumString_2_iFormString)
    {
        int v = apFORM->iFormID;
        if (v == 6 || v == 8 || v == 9)
            return true;
        return false;
    }

    int t = TESForm_GetFormTypeFromFormString(apFORM->form);
    if ((unsigned char)(t - 0x40) <= 9 || (unsigned char)(t - 0x4b) <= 1)
        return true;

    return false;
}
}   // namespace ns_TESObjectCELL_IsFormCellChild

// @f4 0x1403bcf70  shared/tesforms/world/TESObjectCELL.cpp:9991
namespace ns_TESObjectCELL_SetAltered {
struct TESObjectCELL;
class TESWorldSpace;

struct TESObjectCELL
{
	char pad00[0x10];
	unsigned int iFormFlags;
	char pad14[0x2c];
	unsigned char u40;
	char pad41[0x87];
	TESWorldSpace* pWorldSpace;
};

class TESWorldSpace
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual unsigned int V41(unsigned char);
};

void TESForm_SetAltered();

unsigned int TESObjectCELL_SetAltered(TESObjectCELL* apThis)
{
	TESForm_SetAltered();
	unsigned int u102 = apThis->iFormFlags;
	if (!((unsigned char)(u102 >> 0xe) & 1))
	{
	if (((unsigned char)(u102 >> 1) & 1))
	{
	if (!(apThis->u40 & 1))
	{
	TESWorldSpace* pc82 = apThis->pWorldSpace;
	if (pc82)
	{
	return pc82->V41(1);

	}
	}
	}
	}
	return u102 >> 0xe;
}
}   // namespace ns_TESObjectCELL_SetAltered

// @f4 0x1403bd030  shared/tesforms/world/TESObjectCELL.cpp:8995
namespace ns_TESObjectCELL_FindReferenceInFile {
// addr: 0x1403bd030
// src: PC_PDB_2019 0x1403bd030
// src: public symbol name, PC_PDB_2019 0x1403bd030

// group record type tag
extern unsigned int formEnumString_63_iFormString;
// child group record type tag
extern unsigned int formEnumString_2_iFormString;

// FORM
struct FORM
{
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
};

// TESFile
struct TESFile
{
    // NextForm
    bool TESFile_NextForm(bool abSkipIgnored);

    char pad000[0x29c];
    FORM m_currentform;
};

// TESObjectCELL::IsFormCellChild
bool TESObjectCELL_IsFormCellChild(FORM* apForm);

// TESObjectCELL::FindReferenceInFile
bool TESObjectCELL_FindReferenceInFile(TESFile* apFile, unsigned int aiRefID)
{
    if (!apFile) return false;
    FORM* pForm = &apFile->m_currentform;
    if (pForm->form == formEnumString_63_iFormString) {
        if (!apFile->TESFile_NextForm(true)) return false;
    } else if (pForm->form != formEnumString_2_iFormString || !TESObjectCELL_IsFormCellChild(pForm)) {
        return false;
    }
    if (pForm->form != formEnumString_2_iFormString) return false;
    unsigned int uiRemaining = pForm->length - 0x18;
    bool bOk = apFile->TESFile_NextForm(true);
    if (!bOk) return false;
    aiRefID &= 0xffffff;
    bool bFound = false;
    unsigned int uiOffset = 0;
    FORM* pCur = &apFile->m_currentform;
    do {
        if (uiOffset >= uiRemaining) break;
        if (pCur->form != formEnumString_2_iFormString) {
            if ((apFile->m_currentform.iFormID & 0xffffff) == aiRefID) {
                bFound = true;
                break;
            }
            uiOffset += 0x18;
            uiOffset += pCur->length;
        } else {
            uiOffset += 0x18;
        }
        bOk = apFile->TESFile_NextForm(true);
        if (bOk) pCur = &apFile->m_currentform;
    } while (bOk);
    if (!bOk) return false;
    return bFound;
}
}   // namespace ns_TESObjectCELL_FindReferenceInFile

// @f4 0x1403bd140  shared/tesforms/world/TESObjectCELL.cpp:9074
namespace ns_TESObjectCELL_FindLandDataInFile {
// src: PC_PDB_2019 0x1403bd140

class BSFile;
class TESBitArrayFile;
class TESObjectCELL;

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iForm;
    uint32_t iVersionControlID1;
    uint16_t sFormVersion;
    uint16_t sVCVersion;
};

struct FORM_GROUP {
    uint32_t form;
    uint32_t iGroupSize;
    uint32_t iLabel;
    uint32_t iGroupType;
    uint32_t iVersionControlID1;
    uint32_t iVersionControlID2;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap {
public:
    uint64_t aTableData[6];
};

class TESFile {
public:
    ENUM_FORM_ID GetTESForm();
    bool NextForm(bool abSkipGroup);
    bool NextGroup();

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    BSTHashMap<uint32_t, TESFile*, BSTDefaultScatterTable> ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
    uint32_t m_filesize;
    uint32_t m_fileoffset;
    uint32_t m_formoffset;
    uint32_t m_chunkoffset;
    FORM m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
    BSSimpleList<FORM_GROUP*> m_grouplist;
    bool bHasGroups;
    uint64_t m_FileInfo[4];
    uint32_t fileHeaderInfo[3];
    uint32_t m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<void*> listMastersData;
    uint32_t iMasterCount;
    TESFile** m_pMasterPtrs;
    uint64_t DeletedFormTime;
    uint8_t cCompileIndex;
    uint16_t sSmallFileCompileIndex;
    uint64_t cCreatedBy[2];
    uint64_t cSummary[2];
    char* pDecompressedFormBuffer;
    uint32_t iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    uint32_t iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;
};

extern "C" {
    extern uint32_t formEnumString_2_iFormString;
    extern uint32_t formEnumString_63_iFormString;
}

class TESObjectCELL : public TESForm {
public:
    static bool IsFormCellChild(FORM* apForm);
    static bool FindLandDataInFile(TESFile* apFile);

private:
    static inline bool IsCellChildFormType(uint8_t acFormType) {
        switch (acFormType) {
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4B:
        case 0x4C:
            return true;
        default:
            return false;
        }
    }
};

// src: PC_PDB_2019 0x1403bd140
bool TESObjectCELL::FindLandDataInFile(TESFile* apFile) {
    if (!apFile) {
        return false;
    }

    FORM* pForm = &apFile->m_currentform;
    if (pForm->form != formEnumString_63_iFormString) {
        return false;
    }
    if (!apFile->NextForm(true)) {
        return false;
    }
    if (!IsFormCellChild(pForm)) {
        return false;
    }
    if (!apFile->NextForm(true)) {
        return false;
    }
    if (!IsFormCellChild(pForm)) {
        return false;
    }
    if (pForm->form != formEnumString_2_iFormString) {
        return false;
    }

    FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
    if (pGroup->iGroupType == 8) {
        apFile->NextGroup();
        if (!IsFormCellChild(pForm)) {
            return false;
        }
    }
    if (pGroup->iGroupType != 9) {
        return false;
    }

    apFile->NextForm(true);
    bool bFound = false;
    while (IsCellChildFormType(static_cast<uint8_t>(apFile->GetTESForm()))) {
        if (apFile->GetTESForm() == LAND_ID) {
            bFound = true;
            break;
        }
        apFile->NextForm(true);
    }
    return bFound;
}
}   // namespace ns_TESObjectCELL_FindLandDataInFile

// @f4 0x1403bd270  shared/tesforms/world/TESObjectCELL.cpp:9190
namespace ns_TESObjectCELL_GetLootBag {
// addr: 0x1403bd270
// src: PC_PDB_2019 0x1403bd270 (TESObjectCELL::GetLootBag)
// Under the cell's reference lock, walks the cell's references from the back and returns the
// first one whose base object is the loot bag container.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class LocalBSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESBoundObject;

// src: PC_PDB_2019 (OBJ_REFR, only the base object is used)
struct LocalOBJ_REFR
{
    float fAngle[4];                    // 00
    float fLocation[4];                 // 10
    TESBoundObject* pObjectReference;   // 20
};

// src: PC_PDB_2019 (TESForm, 0x20 bytes; its fields are not used here)
class LocalTESForm
{
public:
    virtual ~LocalTESForm();

    void* pSourceFiles;         // 08
    unsigned int iFormFlags;    // 10
    unsigned int iFormID;       // 14
    unsigned short sFormFlags;  // 18
    unsigned char cFormType;    // 1a
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, BSHandleRefObject at 0x20)
class LocalTESObjectREFR : public LocalTESForm, public LocalBSHandleRefObject
{
public:
    void* pEventSinks[(0xb8 - 0x30) / 8];   // 30 event sink and interface bases
    class TESObjectCELL* pParentCell;       // b8
    LocalOBJ_REFR data;                          // c0
};

// src: modding community (NiPointer<T>)
template <class T>
class LocalNiPointer
{
public:
    LocalNiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            static_cast<LocalBSHandleRefObject*>(m_pObject)->IncRefCount();
    }
    LocalNiPointer(const LocalNiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            static_cast<LocalBSHandleRefObject*>(m_pObject)->IncRefCount();
    }
    ~LocalNiPointer()
    {
        if (m_pObject)
            static_cast<LocalBSHandleRefObject*>(m_pObject)->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
struct LocalBSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

// the loot bag container base object
extern TESBoundObject* pDefLootBag;

// src: PC_PDB_2019 (TESObjectCELL, fields this function uses)
class TESObjectCELL
{
public:
    LocalTESObjectREFR* TESObjectCELL_GetLootBag() throw();

private:
    void CellRefLockLeave() { kSpinLock.Unlock(); }

    char formBase[0x70];                                 // 00 TESForm, TESFullName, cell data
    LocalBSTArray<LocalNiPointer<LocalTESObjectREFR> > ReferencesA;     // 70
    char waterData[0xc0 - 0x88];                         // 88
    BSSpinLock kSpinLock;                                // c0
};

// src: PC_PDB_2019 (the out-of-line entry to the cell's reference lock)
void TESObjectCELL_CellRefLockEnter(TESObjectCELL* cell);

LocalTESObjectREFR* TESObjectCELL::TESObjectCELL_GetLootBag() throw()
{
    LocalTESObjectREFR* pLootBag = 0;
    TESObjectCELL_CellRefLockEnter(this);
    for (int i = ReferencesA.size - 1; i >= 0; --i)
    {
        LocalTESObjectREFR* pRef = ReferencesA[i].m_pObject;
        if (!pRef) continue;
        pRef->IncRefCount();
        if (pRef->data.pObjectReference == pDefLootBag) { pLootBag = pRef; pRef->DecRefCount(); break; }
        pRef->DecRefCount();
    }

    CellRefLockLeave();
    return pLootBag;
}
}   // namespace ns_TESObjectCELL_GetLootBag

// @f4 0x1403bd4b0  shared/tesforms/world/TESObjectCELL.cpp:9251
namespace ns_TESObjectCELL_FillLootBag {
// TESObjectCELL::FillLootBag  // src: PC_PDB_2019 0x1403bd4b0

extern "C" unsigned __int64 pDefLootBag;

extern "C" {
    extern short ExtraDataList_GetCount(void* extraList);
    extern bool TESContainer_ContainerCanHoldType(uint8_t formType);
    extern void TESObjectCELL_CellRefLockEnter(void* cell);
    extern void TESObjectREFR_AddReferenceItem(void* bagRef, void* itemRef, int count);
    extern void TESObjectREFR_MarkAsPickedUp(void* itemRef);
}

struct BSHandleRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESBoundObject {
    char pad[0x1a];
    uint8_t cFormType;
    char pad2[0x139];
    uint32_t flags;
};

class ExtraDataList;
struct TESObjectREFR {
    char pad0[0x10];
    uint32_t iFormFlags;
    char pad14[0xc];
    BSHandleRefObject handleRefObject;
    char pad30[0xb0];
    TESBoundObject* pObjectReference;
    char padE8[0x18];
    ExtraDataList* spExtraList;
};

struct TESObjectCELL {
    char pad0[0x70];
    TESObjectREFR** references;
    char pad78[8];
    uint32_t referenceCount;
    char pad84[0x3c];
    BSSpinLock kSpinLock;

    void FillLootBag(TESObjectREFR* apBagRef);
};

void TESObjectCELL::FillLootBag(TESObjectREFR* apBagRef)
{
    if (apBagRef == nullptr)
        return;
    if (apBagRef->pObjectReference != (TESBoundObject*)pDefLootBag)
        return;

    TESObjectCELL_CellRefLockEnter(this);

    for (int index = (int)referenceCount - 1; index >= 0; --index) {
        TESObjectREFR* itemRef = references[index];
        if (itemRef != nullptr) {
            _InterlockedIncrement(&itemRef->handleRefObject.m_uiRefCount);

            uint32_t formFlags = itemRef->iFormFlags;
            uint8_t flagA = (uint8_t)(formFlags >> 5);
            uint8_t flagB = (uint8_t)(formFlags >> 0xb);
            if ((flagA & 1) == 0 && (flagB & 1) == 0) {
                TESBoundObject* object = itemRef->pObjectReference;
                int formType = object->cFormType;
                bool canHold;
                if (formType != 0x22) {
                    canHold = TESContainer_ContainerCanHoldType(formType);
                    if (!canHold)
                        goto release_ref;
                } else {
                    canHold = ((object->flags >> 1) & 1) != 0;
                    if (!canHold)
                        goto release_ref;
                }
                short count = ExtraDataList_GetCount(itemRef->spExtraList);
                TESObjectREFR_AddReferenceItem(apBagRef, itemRef, count);
                TESObjectREFR_MarkAsPickedUp(itemRef);
            }

        release_ref:
            BSHandleRefObject* handle = &itemRef->handleRefObject;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }

    kSpinLock.Unlock();
}
}   // namespace ns_TESObjectCELL_FillLootBag

// @f4 0x1403bd5e0  shared/tesforms/world/TESObjectCELL.cpp:9294
// Always false (a trivial override).
bool TESObjectCELL_CheckNeedLootBag()
{
    return false;
}

// @f4 0x1403bd5f0  shared/tesforms/world/TESObjectCELL.cpp:8469
namespace ns_TESObjectCELL_FindInFileFast {
struct TESObjectCELL;
struct EXTERIOR_DATA;
struct TESFile;

struct TESObjectCELL
{
	char pad00[0x14];
	unsigned int iFormID;
	char pad18[0x28];
	unsigned char u40;
	char pad41[0xf];
	EXTERIOR_DATA* pCellData;
	char pad58[0x70];
	unsigned __int64 pWorldSpace;
};

struct EXTERIOR_DATA
{
	unsigned int iCellX;
	unsigned int iCellY;
};

struct TESFile
{
	char pad00[0x2a8];
	unsigned int m_currentform_iFormID;
};

unsigned char TESFile_GetMaster(TESFile*);
unsigned int TESObjectCELL_GetInteriorOffset(TESObjectCELL*, TESFile*);
unsigned __int64 TESFile_SetOffset(TESFile*, unsigned int);
void TESWorldSpace_FindCellInFile(unsigned __int64, TESFile*, unsigned int, unsigned int);
unsigned int TESFile_GetTESForm(TESFile*);

unsigned char TESObjectCELL_FindInFileFast(TESObjectCELL* apThis, TESFile* apFile)
{
	if (apFile)
	{
	unsigned char master = TESFile_GetMaster(apFile);
	if ((unsigned char)master)
	{
	if ((apThis->u40 & 1))
	{
	unsigned int interiorOffset = TESObjectCELL_GetInteriorOffset(apThis, apFile);
	unsigned __int64 v0;
	v0 = interiorOffset;
	if ((unsigned int)interiorOffset)
	{
	unsigned __int64 setOffset = TESFile_SetOffset(apFile, (unsigned int)interiorOffset);
	v0 = setOffset;
	}
	}
	else
	{
	unsigned __int64 uc82 = apThis->pWorldSpace;
	if (uc82)
	{
	EXTERIOR_DATA* p502 = apThis->pCellData;
	unsigned int v4;
	unsigned int v3;
	if (p502)
	{
	v3 = p502->iCellX;
	v4 = p502->iCellY;
	}
	else
	{
	v3 = 0;
	v4 = 0;
	}
	TESWorldSpace_FindCellInFile(uc82, apFile, v3, v4);
	}
	}
	unsigned int tESForm = TESFile_GetTESForm(apFile);
	if ((unsigned int)tESForm == 0x3f)
	{
	unsigned int u142 = apThis->iFormID;
	if (apFile->m_currentform_iFormID == u142)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_TESObjectCELL_FindInFileFast

// @f4 0x1403be460  shared/tesforms/world/TESObjectCELL.cpp:9301
namespace ns_TESObjectCELL_GetHasTempData {
struct TESObjectCELL
{
	char pad00[0x40];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
    bool GetHasTempData() const;
};

bool TESObjectCELL::GetHasTempData() const
{
	return ucField;
}
}   // namespace ns_TESObjectCELL_GetHasTempData

// @f4 0x1403be470  shared/tesforms/world/TESObjectCELL.cpp:9311
namespace ns_TESObjectCELL_SetHasTempData {
// An object with 16-bit flags at +0x40.  src: reasoned name
struct TESObjectCELL {
    char unknown000[0x40];
    uint16_t sCellFlags;

    void TESObjectCELL_SetHasTempData(bool on);
};

// Turns flag 0x10 on or off.
void TESObjectCELL::TESObjectCELL_SetHasTempData(bool abVal)
{
    if (abVal)
        sCellFlags |= 0x10;
    else
        sCellFlags &= ~0x10;
}
}   // namespace ns_TESObjectCELL_SetHasTempData

// @f4 0x1403be490  shared/tesforms/world/TESObjectCELL.cpp:8933
namespace ns_TESObjectCELL_GetVisibilityFilename {
class TESFile;
class TESForm;
class TESObjectCELL;
int BSsprintf(char *, unsigned __int64, char const *, ...);
class TESForm {
public:
    TESFile * GetFile(int);
};
class TESObjectCELL {
public:
    void GetVisibilityFilename(char * apOutBuffer, unsigned int auiBufferSize) const;
};

inline bool bit_7(uint32_t f) { return (f >> 7) & 1; }

// src: PC_PDB_2019 0x1403be490
void TESObjectCELL::GetVisibilityFilename(char * apOutBuffer, unsigned int auiBufferSize) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint32_t v2;

    if ((apOutBuffer != (char *)0x0) && (auiBufferSize != 0)) {
        v1 = ((uint8_t *)(((TESForm *)(self))->GetFile(0)));
        if ((v1 != (uint8_t *)0x0) && (!bit_7(*(uint32_t *)(self + 0x10)))) {
            v2 = *(uint32_t *)(self + 0xe8);
            if (v2 == 0xffffffff) {
                v2 = *(uint32_t *)(self + 0x14);
            }
            BSsprintf(apOutBuffer, auiBufferSize, (char const *)("Data\\Vis\\%s\\%08X.uvd"), v1 + 0x70, v2 & 0xffffff);
            return;
        }
        *apOutBuffer = '\0';
    }
    return;
}
}   // namespace ns_TESObjectCELL_GetVisibilityFilename

// @f4 0x1403be530  shared/tesforms/world/TESObjectCELL.cpp:8945
namespace ns_TESObjectCELL_QueueVisibilityData {
class TESFile
{
public:
    char pad00[0x70];
    char filename[0x104];       // 0x70
};

class TESForm
{
public:
    TESFile* GetFile(int index);

    bool IsFlag80() const { return (flags >> 7) & 1; }

    void* vtable;               // 0x00
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Streamed resource entry; bits 28-30 of the flags are its state.
struct ResourceEntry
{
    char pad00[0xC];
    volatile uint32_t flags;    // 0x0C: updated by the loader threads
    char pad10[0x20 - 0x10];

    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

int BSPrecomputedVisibility_BSVisDB_Request_char(const char* path, ResourceEntry** entry, uint32_t flag);

class TESObjectCELL : public TESForm
{
public:
    void TESObjectCELL_QueueVisibilityData();

    char pad18[0xE0 - 0x18];
    ResourceEntry* visibility;    // 0xE0
    uint32_t RootVisibilityCellID;                  // 0xE8
    uint16_t usVisCalcDate;                      // 0xEC
};

void TESObjectCELL::TESObjectCELL_QueueVisibilityData()
{
    if (!visibility || !visibility->IsLoaded())
    {
        TESFile* file = GetFile(0);
        if (file && !IsFlag80())
        {
            uint32_t id = RootVisibilityCellID;
            if (id == 0xFFFFFFFF)
                id = formID;
            char pfilename[0x104];
            FormatTextBuffer(pfilename, sizeof(pfilename), "Data\\Vis\\%s\\%08X.uvd", file->filename, id & 0xFFFFFF);
            if (pfilename[0] && BSPrecomputedVisibility_BSVisDB_Request_char(pfilename, &visibility, 1) != 1)
                return;
        }
        usVisCalcDate = 0;
    }
}
}   // namespace ns_TESObjectCELL_QueueVisibilityData

// @f4 0x1403be5f0  shared/tesforms/world/TESObjectCELL.cpp:8961
namespace ns_TESObjectCELL_LoadAndAttachVisibilityData {
class TESFile
{
public:
    char pad00[0x70];
    char filename[0x104];       // 0x70
};

class TESForm
{
public:
    TESFile* GetFile(int index);

    bool IsFlag80() const { return (flags >> 7) & 1; }

    void* vtable;               // 0x00
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Streamed resource entry; bits 28-30 of the flags are its state.
struct ResourceEntry
{
    char pad00[0xC];
    volatile uint32_t flags;    // 0x0C: updated by the loader threads
    char pad10[0x20 - 0x10];
    void* data;                 // 0x20

    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

void BSPrecomputedVisibility_BSVisDB_Demand_char(const char* path, ResourceEntry** entry);
void BSPrecomputedVisibility_MultiCellVisibilityData_AddCellVisibilityData(void* manager, uint32_t formID, void** data);

extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

class TESObjectCELL : public TESForm
{
public:
    void TESObjectCELL_LoadAndAttachVisibilityData();

    char pad18[0xE0 - 0x18];
    ResourceEntry* visibility;    // 0xE0
    uint32_t RootVisibilityCellID;                  // 0xE8: -1 = use the form ID
};

// Requests the form's precomputed visibility file (Data\Vis\<plugin>\<id>.uvd) and registers it once loaded.
void TESObjectCELL::TESObjectCELL_LoadAndAttachVisibilityData()
{
    if (!visibility || !visibility->IsLoaded())
    {
        TESFile* file = GetFile(0);
        if (file && !IsFlag80())
        {
            uint32_t id = RootVisibilityCellID;
            if (id == 0xFFFFFFFF)
                id = formID;
            char pfilename[0x104];
            FormatTextBuffer(pfilename, sizeof(pfilename), "Data\\Vis\\%s\\%08X.uvd", file->filename, id & 0xFFFFFF);
            if (pfilename[0])
                BSPrecomputedVisibility_BSVisDB_Demand_char(pfilename, &visibility);
        }
    }
    if (visibility && visibility->IsLoaded() && visibility->data)
        BSPrecomputedVisibility_MultiCellVisibilityData_AddCellVisibilityData(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, formID, &visibility->data);
}
}   // namespace ns_TESObjectCELL_LoadAndAttachVisibilityData

// @f4 0x1403be700  shared/tesforms/world/TESObjectCELL.cpp:13975
namespace ns_TESObjectCELL_LoadedVisibleDistantRef {
struct Target
{
    uint8_t  unk000[0x1b8];
    uint32_t unk1B8; // 0x1b8
};

struct Data
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual Target* GetTarget(); // slot 6

    uint8_t  unk008[0x100];
    uint64_t flags; // 0x108
};

struct TESObjectREFR
{
    Data* GetData() { return ((Data* (*)(TESObjectREFR*))(*(void***)this)[140])(this); }
};

struct TESObjectCELL
{
    void TESObjectCELL_LoadedVisibleDistantRef(TESObjectREFR* source);
};

void TESObjectCELL::TESObjectCELL_LoadedVisibleDistantRef(TESObjectREFR* apRef)
{
    Data* data = apRef->GetData();
    if ((uint8_t)(data->flags >> 14) & 1)
    {
        Target* target = data->GetTarget();
        if (target)
        {
            target->unk1B8 = 0;
        }
    }
}
}   // namespace ns_TESObjectCELL_LoadedVisibleDistantRef

// @f4 0x1403be750  shared/tesforms/world/TESObjectCELL.cpp:13987
namespace ns_TESObjectCELL_QReadyToHideLOD {
struct TESObjectCELL;
struct LOADED_CELL_DATA;

struct TESObjectCELL
{
	char pad00[0xd0];
	LOADED_CELL_DATA* pLoadedData;
    unsigned char QReadyToHideLOD();
};

struct LOADED_CELL_DATA
{
	char pad00[0x1f8];
	unsigned __int64 uiVisibleDistantFadeInTime;
	char pad200[0x10];
	unsigned int CombinedObjectsAttached;
};

extern unsigned __int64 appTimer_uiLastTime;

unsigned char TESObjectCELL::QReadyToHideLOD()
{
	LOADED_CELL_DATA* pd02 = pLoadedData;
	if (pd02)
	{
	unsigned __int64 u1f82 = pd02->uiVisibleDistantFadeInTime;
	if (appTimer_uiLastTime > u1f82)
	{
	if (pd02->CombinedObjectsAttached)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_TESObjectCELL_QReadyToHideLOD

// @f4 0x1403be790  shared/tesforms/world/TESObjectCELL.cpp:14026
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_SkipVisibleDistantFadeForLoadedCells {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);


class TESObjectCELL;
class TES {
public:
  char pad00[0x68];
  TESObjectCELL **pInteriorBuffer;
};
extern TES *tes_2;
extern unsigned int TES_GetExteriorBufferSize(TES const *self); // TES::GetInteriorBufferSize


extern int SkipVisibleDistantFadeFunc(NiPointer<TESObjectREFR> &aspRef);

struct BSSafeSleep {
  unsigned uiAttempts;
  BSSafeSleep() : uiAttempts(0) {}
  void Wait() {
    if (uiAttempts < 10000) {
      ++uiAttempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

// BSSpinLock::Lock as the game inlines it here (BSSpinLock.h declares it out of line).
static inline void LockCell(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long *)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    BSSafeSleep sleeper;
    while (_InterlockedCompareExchange(count, 1, 0))
      sleeper.Wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}

class TESObjectCELL {
public:
  char pad00[0x70];
  BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
  char pad88[0xc0 - 0x88];
  BSSpinLock kSpinLock;
  void *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
  static void SkipVisibleDistantFadeForLoadedCells();

private:
  void CellRefLockEnter();
};

// src: PC_PDB_2019 0x1403be790
void TESObjectCELL::SkipVisibleDistantFadeForLoadedCells() {
  for (unsigned i = 0; i < TES_GetExteriorBufferSize(tes_2); ++i) {
    TESObjectCELL *pCell = tes_2->pInteriorBuffer[i];
    if (pCell) {
      pCell->pLoadedData->uiVisibleDistantFadeInTime = 0;
      pCell->pLoadedData->iQueuedDistantRefCount = 0;
      pCell->CellRefLockEnter();
      LockCell(pCell->kSpinLock);
      int result = 1;
      for (int j = pCell->ReferencesA.size - 1; j >= 0 && result == 1; --j)
        result = SkipVisibleDistantFadeFunc(static_cast<NiPointer<TESObjectREFR> *>(pCell->ReferencesA.QBuffer())[static_cast<unsigned>(j)]);
      pCell->kSpinLock.Unlock();
      pCell->kSpinLock.Unlock();
    }
  }
}
}   // namespace ns_TESObjectCELL_SkipVisibleDistantFadeForLoadedCells
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1403be920  shared/tesforms/world/TESObjectCELL.cpp:9395
namespace ns_TESObjectCELL_GetLoadingTempData {
// Thread-local byte holding the cell's temporary loading data.  // src: PDB 1.10.155
extern __declspec(thread) unsigned char TESObjectCELL_bLoadingTempData;

// TESObjectCELL::GetLoadingTempData  // src: PDB 1.10.155
unsigned char TESObjectCELL_GetLoadingTempData()
{
    return TESObjectCELL_bLoadingTempData;
}
}   // namespace ns_TESObjectCELL_GetLoadingTempData

// @f4 0x1403be950  shared/tesforms/world/TESObjectCELL.cpp:9402
namespace ns_TESObjectCELL_SetLoadingTempData {
extern __declspec(thread) uint8_t TESObjectCELL_bLoadingTempData;
// src: reasoned — assigns the thread-local processing flag.
void SetThreadProcessingFlag(uint8_t abVal) { TESObjectCELL_bLoadingTempData = abVal; }
}   // namespace ns_TESObjectCELL_SetLoadingTempData

// @f4 0x1403be980  shared/tesforms/world/TESObjectCELL.cpp:12751
// src: reasoned name
struct Limits {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
    int64_t last;
    uint32_t count;

    Limits* TESObjectCELL_RENDER_DATA_ctor();
};

// Starts with the default limits.
Limits* Limits::TESObjectCELL_RENDER_DATA_ctor()
{
    first = 1200;
    second = 800000;
    third = 100;
    fourth = 15;
    last = -1;
    count = 8;
    return this;
}

// @f4 0x1403be9c0  shared/tesforms/world/TESObjectCELL.cpp:12762
namespace ns_TESObjectCELL_RENDER_TEST_DATA_ctor {
void TESObjectCELL_DefaultRenderTestCallback();

class TESObjectCELL {
public:
    struct RENDER_DATA {
        int32_t unk00;
        int32_t unk04;
        int32_t unk08;
        int32_t unk0C;
        int64_t unk10;
        int32_t unk18;
        int32_t unk1C;

        RENDER_DATA()
            : unk00(0x4B0)
            , unk04(0xC3500)
            , unk08(0x64)
            , unk0C(0x0F)
            , unk10(-1)
            , unk18(8)
        {}
    };

    struct RENDER_TEST_DATA {
        RENDER_DATA Thresholds;
        void (*pFailureCallbackFunc)();
        void* pFailureCallbackData;

        RENDER_TEST_DATA();
    };
};

// src: PC_PDB_2019 0x1403be9c0
TESObjectCELL::RENDER_TEST_DATA::RENDER_TEST_DATA()
    : Thresholds()
    , pFailureCallbackFunc(&TESObjectCELL_DefaultRenderTestCallback)
    , pFailureCallbackData(0)
{}
}   // namespace ns_TESObjectCELL_RENDER_TEST_DATA_ctor

// @f4 0x1403bef30  shared/tesforms/world/TESObjectCELL.cpp:12905
namespace ns_TESObjectCELL_RenderTestPos {
namespace DirectX {
void XMScalarSinCos(float *sine, float *cosine, float radians);
}
extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMIdentityR0, DirectX_g_XMNegateX, DirectX_g_XMNegateY;

static inline void makeZRotation(NiMatrix3 &rot, float angle) {
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    __m128 x = _mm_unpacklo_ps(c, s);
    _mm_store_ps(rot.m_pEntry[0].m_pt, x);
    _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DirectX_g_XMNegateX));
    _mm_store_ps(rot.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
}

static inline void makeXRotation(NiMatrix3 &rot, float angle) {
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    const __m128 &c = _mm_set_ss(cosAngle);
    const __m128 &s = _mm_set_ss(sinAngle);
    const __m128 &y = _mm_shuffle_ps(c, s, 0xc3);
    _mm_store_ps(rot.m_pEntry[0].m_pt, DirectX_g_XMIdentityR0);
    _mm_store_ps(rot.m_pEntry[1].m_pt, y);
    _mm_store_ps(rot.m_pEntry[2].m_pt, _mm_mul_ps(_mm_shuffle_ps(y, y, 0xd8), DirectX_g_XMNegateY));
}

static inline __m128 rotateRow(__m128 row, const __m128 &xAxis, const __m128 &yAxis, const __m128 &zAxis) {
    const __m128 &xLane = _mm_shuffle_ps(row, row, 0);
    const __m128 &yLane = _mm_shuffle_ps(row, row, 0x55);
    const __m128 &zLane = _mm_shuffle_ps(row, row, 0xaa);
    __m128 x = _mm_mul_ps(xLane, xAxis);
    __m128 y = _mm_mul_ps(yLane, yAxis);
    __m128 z = _mm_mul_ps(zLane, zAxis);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
    _mm_store_ps(dest.m_pEntry[0].m_pt, _mm_load_ps(src.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_pEntry[1].m_pt, _mm_load_ps(src.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_pEntry[2].m_pt, _mm_load_ps(src.m_pEntry[2].m_pt));
}

extern float DEG_TO_RAD_TESObjectCELL;
class TESObjectCELL : public TESForm {
public:
  struct RENDER_TEST_DATA;
  static bool RenderTestPosRot(TESObjectCELL *, const NiPoint3 &,
                               const NiMatrix3 &, RENDER_TEST_DATA *);
  static bool RenderTestPos(TESObjectCELL *, const NiPoint3 &,
                            RENDER_TEST_DATA *);
};

// src: PC_PDB_2019 0x1403bef30
bool TESObjectCELL::RenderTestPos(TESObjectCELL *apCell,
                                  const NiPoint3 &aTestPos,
                                  RENDER_TEST_DATA *apTestData) {
  bool passed = true;
  int pitch = 45;
  for (size_t elevations = 3; elevations; --elevations) {
    float radiansPerDegree = DEG_TO_RAD_TESObjectCELL;
    NiMatrix3 pitchRotation;
    const float &pitchRadians = -(pitch * radiansPerDegree);
    makeXRotation(pitchRotation, pitchRadians);
    pitch -= 45;

    int yaw = 0;
    size_t directions = 8;
    for (;;) {
      NiMatrix3 yawRotation;
      makeZRotation(yawRotation, -(yaw * radiansPerDegree));
      NiMatrix3 testrot;
      copyRotation(testrot, pitchRotation);

      yaw += 45;

      NiMatrix3 product;
      const __m128 xAxis = _mm_load_ps(yawRotation.m_pEntry[0].m_pt);
      const __m128 yAxis = _mm_load_ps(yawRotation.m_pEntry[1].m_pt);
      const __m128 zAxis = _mm_load_ps(yawRotation.m_pEntry[2].m_pt);
      _mm_store_ps(product.m_pEntry[0].m_pt,
                   rotateRow(_mm_load_ps(testrot.m_pEntry[0].m_pt), xAxis, yAxis, zAxis));
      _mm_store_ps(product.m_pEntry[1].m_pt,
                   rotateRow(_mm_load_ps(testrot.m_pEntry[1].m_pt), xAxis, yAxis, zAxis));
      {
        const __m128 row = _mm_load_ps(testrot.m_pEntry[2].m_pt);
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(row, row, 0), xAxis);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), yAxis);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), zAxis);
        _mm_store_ps(product.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
      }
      copyRotation(testrot, product);

      if (!RenderTestPosRot(apCell, aTestPos, testrot, apTestData))
        passed = false;
      if (!--directions)
        break;
      radiansPerDegree = DEG_TO_RAD_TESObjectCELL;
    }
  }
  return passed;
}
}   // namespace ns_TESObjectCELL_RenderTestPos

// @f4 0x1403bf170  shared/tesforms/world/TESObjectCELL.cpp:12940
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_RenderTestPosRot {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

class NiUpdateContext;
class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), updateContext(0), flags(0), traversalState(0), updateState(0) {}

    float time;
    NiUpdateContext* updateContext;
    unsigned int flags;
    unsigned int traversalState;
    unsigned int updateState;
};


class NiNode;
class NiExtraDataContainer;
class NiTimeController;
class NiCollisionObject;

class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

class NiAVObject : public NiObjectNET {
public:
    // src: Gamebryo 3.2 NiAVObject.inl (NiAVObject::SetTranslate, NiAVObject::SetRotate)
    void SetTranslate(const NiPoint3& kTrn) { m_kLocal.m_Translate = kTrn; }
    void SetRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }
    void Update(NiUpdateData& update);

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(unsigned int index) const {
        // src: Gamebryo 3.2 NiNode.inl (NiNode::GetAt)
        if (m_kChildren.size <= index)
            return 0;
        return m_kChildren.data[index];
    }

private:
    struct ChildArray {
        virtual ~ChildArray();
        NiPointer<NiAVObject>* data;
        uint16_t capacity;
        uint16_t size;
        uint16_t count;
        uint16_t growBy;
    } m_kChildren;
};

class Main {
public:
    void Swap();
};

class BSGeometryListCullingProcess;
namespace DrawWorld {
    BSGeometryListCullingProcess* QGeometryListCullingProcess();
}

class BSShaderManager {
public:
    static void UpdateTimers(bool advance);
};

class ShadowSceneNode : public NiNode {
public:
    unsigned short GetActiveLightCount();
};

extern NiNode* Main_spWorldRoot;
extern Main* appMain;
extern ShadowSceneNode* BSShaderManager_St;

class TESObjectCELL {
public:
    struct RENDER_DATA
    {
        RENDER_DATA()
            : uiGeometryCount(1200), uiTriangleCount(800000), uiNewRenderPassCount(100),
              uiActiveLights(15), uiTotalTime(0xffffffffffffffffui64), uiAccumulateTime(8) {}

        unsigned int uiGeometryCount;       // 0x00
        unsigned int uiTriangleCount;       // 0x04
        unsigned int uiNewRenderPassCount;  // 0x08
        unsigned int uiActiveLights;        // 0x0c
        unsigned __int64 uiTotalTime;       // 0x10
        unsigned int uiAccumulateTime;      // 0x18
    };

    struct RENDER_FAILURE_DATA
    {
        RENDER_DATA RenderData;    // 0x00
        TESObjectCELL* pTestCell;  // 0x20
        NiPoint3 TestPos;          // 0x28
        NiMatrix3 TestRot;         // 0x40
    };

    struct RENDER_TEST_DATA
    {
        RENDER_DATA Thresholds;                                               // 0x00
        void (__fastcall* pFailureCallbackFunc)(RENDER_FAILURE_DATA*, void*);  // 0x20
        void* pFailureCallbackData;                                           // 0x28
    };

    static bool RenderTestPosRot(TESObjectCELL* apCell, const NiPoint3& aTestPos, const NiMatrix3& aTestRot,
                                 RENDER_TEST_DATA* apTestData);
};

// src: PC_PDB_2019 0x1403bf170
bool TESObjectCELL::RenderTestPosRot(TESObjectCELL* apCell, const NiPoint3& aTestPos, const NiMatrix3& aTestRot,
                                     RENDER_TEST_DATA* apTestData)
{
    // src: fnv_decomp src/fallout_shared/tesobjectcell.cpp UpdateAndCheckBudget (0x00558430, the FNV twin: camera root
    // fetched for each transform write and the update; the else-if threshold chain, then the callback test)
    const NiNode& cameraRoot = *Main_spWorldRoot;
    cameraRoot.GetAt(0)->SetTranslate(aTestPos);
    cameraRoot.GetAt(0)->SetRotate(aTestRot);
    NiUpdateData UpdateData;
    cameraRoot.GetAt(0)->Update(UpdateData);

    unsigned __int64 uiStartTime = GetTickCount64();
    appMain->Swap();
    DrawWorld::QGeometryListCullingProcess();
    BSShaderManager::UpdateTimers(true);

    RENDER_FAILURE_DATA faildata;
    faildata.RenderData.uiTotalTime = GetTickCount64() - uiStartTime;
    faildata.RenderData.uiGeometryCount = 0;
    faildata.RenderData.uiTriangleCount = 0;
    unsigned short usActiveLights = BSShaderManager_St->GetActiveLightCount();
    faildata.RenderData.uiActiveLights = usActiveLights;

    bool bFailed = false;
    if (faildata.RenderData.uiGeometryCount > apTestData->Thresholds.uiGeometryCount)
        bFailed = true;
    else if (faildata.RenderData.uiTriangleCount > apTestData->Thresholds.uiTriangleCount)
        bFailed = true;
    else if (faildata.RenderData.uiNewRenderPassCount > apTestData->Thresholds.uiNewRenderPassCount)
        bFailed = true;
    else if (usActiveLights > apTestData->Thresholds.uiActiveLights)
        bFailed = true;
    else if (faildata.RenderData.uiAccumulateTime > apTestData->Thresholds.uiAccumulateTime)
        bFailed = true;
    else if (faildata.RenderData.uiTotalTime > apTestData->Thresholds.uiTotalTime)
        bFailed = true;

    if (bFailed && apTestData->pFailureCallbackFunc != 0)
    {
        faildata.pTestCell = apCell;
        faildata.TestPos = aTestPos;
        faildata.TestRot = aTestRot;
        apTestData->pFailureCallbackFunc(&faildata, apTestData->pFailureCallbackData);
    }
    return bFailed == false;
}

static_assert(sizeof(NiPointer<NiAVObject>) == 8, "child slot");
static_assert(offsetof(TESObjectCELL::RENDER_FAILURE_DATA, TestRot) == 0x40, "failure rotation");
static_assert(sizeof(TESObjectCELL::RENDER_TEST_DATA) == 0x30, "test data");
}   // namespace ns_TESObjectCELL_RenderTestPosRot
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1403bf430  shared/tesforms/world/TESObjectCELL.cpp:13024
namespace ns_TESObjectCELL_DefaultRenderTestCallback {
// Same code as 0x14019c020 (matched). Original name unknown.
void TESObjectCELL_SaveRenderFailureData();

void TESObjectCELL_DefaultRenderTestCallback(void)
{
    TESObjectCELL_SaveRenderFailureData();
    return;
}
}   // namespace ns_TESObjectCELL_DefaultRenderTestCallback

// @f4 0x1403bf440  shared/tesforms/world/TESObjectCELL.cpp:13031
namespace ns_TESObjectCELL_SaveRenderFailureData {
struct TESWorldSpace;
struct ReportFormMethods {
  void *baseMethods[58];
  const char *(*editorID)(TESWorldSpace *);
};
struct TESWorldSpace {
  ReportFormMethods *methods;
  char formHeader[12];
  unsigned iFormID;
  const char *name() { return methods->editorID(this); }
};
struct EXTERIOR_DATA {
  int x, y;
};
struct TESObjectCELL : TESWorldSpace {
  char cellHeader[0x40 - 0x18];
  unsigned char flags;
  char cellData[0x50 - 0x41];
  EXTERIOR_DATA *coords;
  char cellState[0xc8 - 0x58];
  TESWorldSpace *pWorldSpace;
  bool interior() const { return (flags & 1) != 0; }
  TESWorldSpace *worldspace() const { return interior() ? 0 : pWorldSpace; }
  int gridX() const { return !interior() && coords ? coords->x : 0; }
  int gridY() const { return !interior() && coords ? coords->y : 0; }
};
struct RENDER_FAILURE_DATA {
  unsigned geometry, triangles, passes, lights;
  unsigned __int64 RenderData_uiTotalTime;
  char timing[8];
  TESObjectCELL *pTestCell;
  float x, y, z;
  char cameraState[12];
  float orientation[3][3];
};
struct ReportFile;
struct ReportFileMethods {
  void (*destroy)(ReportFile *, unsigned);
  void *streamMethods[5];
  size_t (*write)(ReportFile *, const void *, size_t);
  void (*configure)(ReportFile *, unsigned, unsigned);
  void *ioMethod;
  void (*seek)(ReportFile *, int, int);
};
struct ReportFile {
  ReportFileMethods *methods;
  size_t position;
  void writeBytes(const char *data, size_t bytes) {
    position += methods->write(this, data, bytes);
  }
};
struct ReportHeap;
extern ReportHeap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS;
extern TESObjectCELL *pLastFailedCell;
extern unsigned NiFile_ms_iSeekSet;
extern float RAD_TO_DEG_TESObjectCELL;
extern void BSSystemDir_MakeDir(const char *);
extern void BSSystemFile_DeleteFileA(const char *);
extern void MemoryManager_UpdateInitState(ReportHeap *, unsigned *);
extern void *MemoryManager_Allocate(ReportHeap *, size_t, unsigned, bool);
extern ReportFile *BSFile_ctor_char(void *, const char *, unsigned, unsigned,
                                 bool);
extern void NiMatrix3_ToEulerAnglesXYZ(const float (*)[3], float &, float &, float &);
extern int FormatTextBuffer(char *, size_t, const char *, ...);

static inline ReportFile *openReport(const char *path, unsigned mode) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  void *memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1b0, 0, false);
  return memory ? BSFile_ctor_char(memory, path, mode, 0x2800, false) : 0;
}

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  void restore() const { etMemContextS = previous; }
};
void TESObjectCELL_SaveRenderFailureData(RENDER_FAILURE_DATA *report) {
  MemoryContext context(103);
  if (!report) {
    pLastFailedCell = 0;
  } else {
    BSSystemDir_MakeDir("RTF");
    char pfilename[260], ptext[260];
    if (report->pTestCell->interior())
      FormatTextBuffer(pfilename, sizeof(pfilename), "%sINT-%s.txt", ".\\RTF\\",
                       report->pTestCell->name());
    else {
      TESWorldSpace *world = report->pTestCell->worldspace();
      int y = report->pTestCell->gridY();
      int x = report->pTestCell->gridX();
      FormatTextBuffer(pfilename, sizeof(pfilename), "%sEXT-%s-(%i, %i).txt", ".\\RTF\\",
                       world->name(), x, y);
    }
    ReportFile *file;
    if (pLastFailedCell != report->pTestCell) {
      BSSystemFile_DeleteFileA(pfilename);
      file = openReport(pfilename, 1);
      file->methods->seek(file, 0, 0);
      file->methods->configure(file, 0, NiFile_ms_iSeekSet);
      FormatTextBuffer(ptext, sizeof(ptext),
                       "cell ID\tcamera pos\tcamera rot\tgeom count\ttri "
                       "count\tnew pass count\tactive lights\r\n");
      file->writeBytes(ptext, (unsigned)strlen(ptext));
      pLastFailedCell = report->pTestCell;
    } else {
      file = openReport(pfilename, 2);
      file->methods->seek(file, 0, 0);
    }
    float fx, fy, rz;
    NiMatrix3_ToEulerAnglesXYZ(report->orientation, fx, fy, rz);
    FormatTextBuffer(ptext, sizeof(ptext),
                     "(%08X)\t(%.2f, %.2f, %.2f)\t(%.2f, %.2f, "
                     "%.2f)\t%I64u\t%u\t%u\t%u\t%u\r\n",
                     report->pTestCell->iFormID, report->x, report->y, report->z,
                     fx * RAD_TO_DEG_TESObjectCELL, fy * RAD_TO_DEG_TESObjectCELL, rz * RAD_TO_DEG_TESObjectCELL,
                     report->RenderData_uiTotalTime, report->geometry, report->triangles,
                     report->passes, report->lights);
    file->writeBytes(ptext, (unsigned)strlen(ptext));
    file->methods->destroy(file, 1);
  }
  context.restore();
}
}   // namespace ns_TESObjectCELL_SaveRenderFailureData

// @f4 0x1403c0960  shared/tesforms/world/TESObjectCELL.cpp:11662
struct TESObjectCELL_GetNorthRotation_Data;
float ExtraDataList_GetNorthRotation(TESObjectCELL_GetNorthRotation_Data* data);

struct TESObjectCELL_GetNorthRotation_Base
{
    uint8_t unk00[0x2b8];
    float   value; // 0x2b8
};

// Reasoned: the value from the data (0x48) when flag 0 (0x40) is set, else the base's value.
struct TESObjectCELL_GetNorthRotation_Object
{
    float TESObjectCELL_GetNorthRotation() const;

    uint8_t              unk00[0x40];
    uint8_t              flags; // 0x40
    uint8_t              unk41[7];
    TESObjectCELL_GetNorthRotation_Data*  data;  // 0x48
    uint8_t              unk50[0x78];
    TESObjectCELL_GetNorthRotation_Base*  base;  // 0xc8
};

float TESObjectCELL_GetNorthRotation_Object::TESObjectCELL_GetNorthRotation() const
{
    if (flags & 1)
        return ExtraDataList_GetNorthRotation(data);
    return base->value;
}

// @f4 0x1403c0990  shared/tesforms/world/TESObjectCELL.cpp:11539
namespace ns_TESObjectCELL_CheckSaveGame {
class ExtraDataList;
struct TESObjectCELL {
    uint8_t unk00[0x48];
    ExtraDataList* spExtraList;
};

#pragma pack(push, 1)
struct BGSSaveFormBuffer {
    uint8_t unk00[0x1B];
    uint32_t Header_iChangeFlags;
};
#pragma pack(pop)

extern bool TESForm_CheckSaveGame(TESObjectCELL* obj, BGSSaveFormBuffer* arg);
extern void* ExtraDataList_GetSeenData(void* p48);

// src: reasoned from disassembly
bool TESObjectCELL_CheckSaveGame(TESObjectCELL* obj, BGSSaveFormBuffer* apSaveGameBuffer) {
    bool ok = TESForm_CheckSaveGame(obj, apSaveGameBuffer);
    if ((apSaveGameBuffer->Header_iChangeFlags & 0x80000000) != 0) {
        if (!ExtraDataList_GetSeenData(obj->spExtraList)) {
            apSaveGameBuffer->Header_iChangeFlags &= 0x7fffffff;
        }
    }
    return ok;
}
}   // namespace ns_TESObjectCELL_CheckSaveGame

// @f4 0x1403c0ae0  shared/tesforms/world/TESObjectCELL.cpp:11581
namespace ns_TESObjectCELL_LoadGame {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern __declspec(thread) int32_t etMemContextS;  // .tls + 0x9c0: load marker

struct TESForm;
class BGSLoadFormBuffer
{
public:
    uint8_t unk00[0x40];
    uint32_t flags;  // iChangeFlags.iFlags  // src: PC_PDB_2019 0x1403c0ae0
};

struct SeenData
{
    virtual void Fn00() = 0;
    virtual void Fn08(BGSLoadFormBuffer* buffer) = 0;
    virtual void LoadGame(BGSLoadFormBuffer* buffer) = 0;
};

class ExtraDataList;
class TESObjectCELL
{
public:
    virtual void Fn00() = 0;
    virtual void Fn08() = 0;
    virtual void Fn10() = 0;
    virtual void Fn18() = 0;
    virtual void Fn20() = 0;
    virtual void Fn28() = 0;
    virtual void Fn30() = 0;
    virtual void Fn38() = 0;
    virtual void Fn40() = 0;
    virtual void Fn48() = 0;
    virtual void Fn50() = 0;
    virtual void Fn58() = 0;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);  // src: PC_PDB_2019 0x1403c0ae0
    virtual void AddChange(uint32_t code) = 0;

    uint8_t unk08Bytes[0x20];
    uint8_t localizedString[0x18];
    uint16_t flags;
    uint16_t flags2;
    uint8_t unk44Bytes[4];
    ExtraDataList* extraData;
};

void TESForm_LoadGame(TESObjectCELL* cell, BGSLoadFormBuffer* buffer);  // TESForm::LoadGame
void MemoryManager_UpdateInitState(uint64_t* heap, unsigned int* state);  // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate
void* ExtraDataList_GetSeenData(void* extraData);  // ExtraDataList::GetSeenData
void ExtraDataList_SetSeenData(void* extraData, SeenData* seenData);  // ExtraDataList::SetSeenData
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t count);  // LoadDataEndian
SeenData* IntSeenData_ctor(void* object, char a, char b);  // IntSeenData::IntSeenData
SeenData* SeenData_ctor(void* object);  // SeenData::SeenData
char* BGSLoadGameBuffer_LoadStringA_char(BGSLoadFormBuffer* buffer, char* dest);  // LoadStringA
bool BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* buffer, uint32_t& formId);  // LoadFormID
TESForm* TESForm_GetFormByNumericID(uint32_t formId);  // TESForm::GetFormByNumericID
void ExtraDataList_SetOwnership(void* extraData, TESForm* form, bool flag);  // SetOwnership
void BGSLocalizedString_SetString(void* localizedString, const char* text);  // BGSLocalizedString::SetString

static inline void EnsureMemory()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context) { previous = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = previous; }
};

void TESObjectCELL::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)  // src: PC_PDB_2019 0x1403c0ae0
{
    uintptr_t zero = 0;
    AllocationContextScope outer;
    outer.Enter(0x67);
    TESForm_LoadGame(this, apLoadGameBuffer);

    if (((uint8_t)(apLoadGameBuffer->flags >> 1) & 1) != 0)
    {
        uint16_t loadedFlags = static_cast<uint16_t>(zero);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &loadedFlags, 2, 2);
        flags &= 0xdd9b;
        flags |= static_cast<uint16_t>(loadedFlags & 0x2264);
        flags2 = static_cast<uint16_t>(loadedFlags & 0xdd9b);
    }

    if (apLoadGameBuffer->flags & 0x80000000)
    {
        SeenData* seen = static_cast<SeenData*>(ExtraDataList_GetSeenData(extraData));
        if (!seen)
        {
            if (flags & 1)
            {
                EnsureMemory();
                void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
                seen = memory ? IntSeenData_ctor(memory, 0, 0) : reinterpret_cast<SeenData*>(zero);
            }
            else
            {
                EnsureMemory();
                void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false);
                seen = memory ? SeenData_ctor(memory) : reinterpret_cast<SeenData*>(zero);
            }
            ExtraDataList_SetSeenData(extraData, seen);
        }
        seen->LoadGame(apLoadGameBuffer);
    }

    char pfullname[0x110];
    if (((uint8_t)(apLoadGameBuffer->flags >> 2) & 1) != 0)
    {
        BGSLoadGameBuffer_LoadStringA_char(apLoadGameBuffer, pfullname);
        AllocationContextScope inner;
        inner.Enter(0x62);
        BGSLocalizedString_SetString(&localizedString, pfullname);
        inner.Leave();
    }

    if (((uint8_t)(apLoadGameBuffer->flags >> 3) & 1) != 0)
    {
        uint32_t formId = static_cast<uint32_t>(zero);
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, formId);
        TESForm* form = TESForm_GetFormByNumericID(formId);
        ExtraDataList_SetOwnership(extraData, form, false);
        AddChange(8);
    }

    outer.Leave();
}
}   // namespace ns_TESObjectCELL_LoadGame

// @f4 0x1403c0dd0  shared/tesforms/world/TESObjectCELL.cpp:11645
namespace ns_TESObjectCELL_ClearPersistentRef3D {
// addr: 0x1403c0dd0
// src: PC_PDB_2019 0x1403c0dd0 (TESObjectCELL::ClearPersistentRef3D)

// The engine thread keeps its allocation context in a slot of its TLS block.
// src: reasoned name
extern "C" __declspec(thread) unsigned int etMemContextS;

// Sets the thread allocation context until it is put back.
// src: reasoned name
class ThreadMemoryContextScope
{
public:
    explicit ThreadMemoryContextScope(unsigned int aContext)
        : m_savedContext(etMemContextS) { etMemContextS = aContext; }
    void Leave() { etMemContextS = m_savedContext; }

private:
    unsigned int m_savedContext;
};

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class LocalBSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESForm, reduced to the vtable size this function needs)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void ClearPersistent3D(unsigned int aValue, bool aFlag);

    char pad[0x20 - sizeof(void*)];
};

// src: PC_PDB_2019 (TESObjectREFR: the handle-ref base starts at 0x20)
class LocalTESObjectREFR : public TESObjectREFR, public LocalBSHandleRefObject
{
};

// The reference smart pointer is just the object pointer in the cell array.
struct NiPointer
{
    LocalTESObjectREFR* m_pObject;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiPointer& operator[](uint32_t i) const
    { return ((NiPointer*)data)[i]; }
};

// src: PC_PDB_2019 (the form compared before the virtual call)
extern LocalTESObjectREFR* TESObjectREFR_pPlayerRefr;
bool TESObjectREFR_GetRefPersists(LocalTESObjectREFR* apRef);
class TESObjectCELL;
void TESObjectCELL_CellRefLockEnter(TESObjectCELL* apCell);

// src: PC_PDB_2019 (TESObjectCELL, fields this function uses)
class TESObjectCELL
{
public:
    void TESObjectCELL_ClearPersistentRef3D();

private:
    char formBase[0x70];                                  // 00
    RefArray ReferencesA;                       // 70
    char waterData[0xc0 - 0x88];                          // 88
    BSSpinLock kSpinLock;                                 // c0
};

void TESObjectCELL::TESObjectCELL_ClearPersistentRef3D()
{
    ThreadMemoryContextScope contextScope(0x67);
    TESObjectCELL_CellRefLockEnter(this);
    for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0; --i)
    {
        LocalTESObjectREFR* pRef = ReferencesA[i].m_pObject;
        if (!pRef)
            continue;
        pRef->IncRefCount();
        if (pRef != TESObjectREFR_pPlayerRefr && TESObjectREFR_GetRefPersists(pRef))
            pRef->ClearPersistent3D(0, true);
        pRef->DecRefCount();
    }
    kSpinLock.Unlock();
    contextScope.Leave();
}
}   // namespace ns_TESObjectCELL_ClearPersistentRef3D

// @f4 0x1403c10b0  shared/tesforms/world/TESObjectCELL.cpp:11703
namespace ns_TESObjectCELL_ClearSeenData {
class TESObjectCELL;

class TESObjectCELL
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned int);
	char pad08[0x3a];
	unsigned short sCellGameFlags;
	char pad44[0x4];
	unsigned __int64 spExtraList;
public:
    void ClearSeenData();
};

void ExtraDataList_SetSeenData(unsigned __int64, unsigned int);

void TESObjectCELL::ClearSeenData()
{
	ExtraDataList_SetSeenData(spExtraList, 0);
	sCellGameFlags = sCellGameFlags & 0xfffe;
	V14(0x80000000);
}
}   // namespace ns_TESObjectCELL_ClearSeenData

// @f4 0x1403c1b20  shared/tesforms/world/TESObjectCELL.cpp:11932
namespace ns_TESObjectCELL_GetSeenValue {
struct NiPoint3 { float x, y, z; };
struct VisibilityMask;
struct Grid;
struct CellTable;
struct ExtraData;
struct World {
    char worldState[0x58];
    Grid* grid;
};
struct Cell {
    char formData[0x40];
    unsigned char flags;
    ExtraData* extra;
};
extern World* tes_2;
extern CellTable* TES_GetWorldSpace(World*);
extern VisibilityMask* TESObjectCELL_GetIntSeenSection(Grid*, unsigned char, unsigned char, bool);
extern void SeenData_GetPosForCoord(const NiPoint3*, bool, unsigned*, unsigned*);
extern Cell* TESWorldSpace_GetCellFromKey(CellTable*, unsigned);
extern VisibilityMask* ExtraDataList_GetSeenData(ExtraData*);
extern bool SeenData_IsSeenBitTrue(VisibilityMask*, unsigned, unsigned);

static inline int CellCoordinate(float value) {
    float whole = static_cast<float>(static_cast<int>(value));
    if (!(value - whole >= 0.0f))
        whole -= 1.0f;
    return static_cast<int>(whole) >> 12;
}
unsigned TESObjectCELL_GetSeenValue(const NiPoint3& aCoord) {
    unsigned count = 0;
    Grid* grid = tes_2->grid;
    if (grid) {
        int cellX = (static_cast<int>(aCoord.x) - 2048) >> 12;
        int cellY = (static_cast<int>(aCoord.y) - 2048) >> 12;
        unsigned x = 0, y = 0;
        SeenData_GetPosForCoord(&aCoord, true, &x, &y);
        VisibilityMask* centerMask = TESObjectCELL_GetIntSeenSection(grid, cellX, cellY, false);
        if (centerMask && SeenData_IsSeenBitTrue(centerMask, x, y))
            ++count;
        VisibilityMask* northMask = 0;
        bool crossesNorth = false;
        if (y == 15) {
            crossesNorth = true;
            northMask = TESObjectCELL_GetIntSeenSection(grid, cellX, cellY + 1, false);
            if (northMask && SeenData_IsSeenBitTrue(northMask, x, 0))
                ++count;
        } else if (centerMask && SeenData_IsSeenBitTrue(centerMask, x, y + 1))
            ++count;
        VisibilityMask* eastMask = 0;
        bool crossesEast = false;
        if (x == 15) {
            crossesEast = true;
            eastMask = TESObjectCELL_GetIntSeenSection(grid, cellX + 1, cellY, false);
            if (eastMask && SeenData_IsSeenBitTrue(eastMask, 0, y))
                ++count;
        } else if (centerMask && SeenData_IsSeenBitTrue(centerMask, x + 1, y))
            ++count;
        if (crossesNorth) {
            if (crossesEast) {
                VisibilityMask* cornerMask = TESObjectCELL_GetIntSeenSection(grid, cellX + 1, cellY + 1, false);
                if (cornerMask && SeenData_IsSeenBitTrue(cornerMask, 0, 0))
                    ++count;
            } else if (northMask && SeenData_IsSeenBitTrue(northMask, x + 1, 0))
                ++count;
        } else if (crossesEast) {
            if (eastMask && SeenData_IsSeenBitTrue(eastMask, 0, y + 1))
                ++count;
        } else if (centerMask && SeenData_IsSeenBitTrue(centerMask, x + 1, y + 1))
            ++count;
    } else {
        CellTable* table = TES_GetWorldSpace(tes_2);
        if (table) {
            int cellX = CellCoordinate(aCoord.x);
            int cellY = CellCoordinate(aCoord.y);
            unsigned x = 0, y = 0;
            SeenData_GetPosForCoord(&aCoord, false, &x, &y);
            unsigned column = static_cast<unsigned>(static_cast<short>(cellX)) << 16;
            unsigned row = static_cast<unsigned short>(cellY);
            Cell* centerCell = TESWorldSpace_GetCellFromKey(table, (column | row));
            VisibilityMask* centerMask = centerCell ? ExtraDataList_GetSeenData(centerCell->extra) : 0;
            if ((centerMask && SeenData_IsSeenBitTrue(centerMask, x, y)) || (centerCell && (centerCell->flags & 1)))
                ++count;
            VisibilityMask* northMask = 0;
            Cell* northCell = 0;
            bool crossesNorth = false;
            if (y == 15) {
                crossesNorth = true;
                northCell = TESWorldSpace_GetCellFromKey(table, (column | static_cast<unsigned short>(cellY + 1)));
                northMask = northCell ? ExtraDataList_GetSeenData(northCell->extra) : 0;
                if ((northMask && SeenData_IsSeenBitTrue(northMask, x, 0)) || (northCell && (northCell->flags & 1)))
                    ++count;
            } else if ((centerMask && SeenData_IsSeenBitTrue(centerMask, x, y + 1)) || (centerCell && (centerCell->flags & 1)))
                ++count;
            VisibilityMask* eastMask = 0;
            Cell* eastCell = 0;
            bool crossesEast = false;
            if (x == 15) {
                crossesEast = true;
                eastCell = TESWorldSpace_GetCellFromKey(table, ((column + 0x10000u) | row));
                eastMask = eastCell ? ExtraDataList_GetSeenData(eastCell->extra) : 0;
                if ((eastMask && SeenData_IsSeenBitTrue(eastMask, 0, y)) || (eastCell && (eastCell->flags & 1)))
                    ++count;
            } else if ((centerMask && SeenData_IsSeenBitTrue(centerMask, x + 1, y)) || (centerCell && (centerCell->flags & 1)))
                ++count;
            if (crossesNorth) {
                if (crossesEast) {
                    Cell* cornerCell = TESWorldSpace_GetCellFromKey(table, ((column + 0x10000u) | static_cast<unsigned short>(cellY + 1)));
                    VisibilityMask* cornerMask = cornerCell ? ExtraDataList_GetSeenData(cornerCell->extra) : 0;
                    if ((cornerMask && SeenData_IsSeenBitTrue(cornerMask, 0, 0)) || (cornerCell && (cornerCell->flags & 1)))
                        ++count;
                } else if ((northMask && SeenData_IsSeenBitTrue(northMask, x + 1, 0)) || (northCell && (northCell->flags & 1)))
                    ++count;
            } else if (crossesEast) {
                if ((eastMask && SeenData_IsSeenBitTrue(eastMask, 0, y + 1)) || (eastCell && (eastCell->flags & 1)))
                    ++count;
            } else if ((centerMask && SeenData_IsSeenBitTrue(centerMask, x + 1, y + 1)) || (centerCell && (centerCell->flags & 1)))
                ++count;
        }
    }
    return count;
}
}   // namespace ns_TESObjectCELL_GetSeenValue

// @f4 0x1403c1ff0  shared/tesforms/world/TESObjectCELL.cpp:12144
// Reasoned: whether the count at 0xc4 is nonzero.
struct TESObjectCELL_IsRefListLocked_Object
{
    bool TESObjectCELL_IsRefListLocked() const;

    uint8_t  unk00[0xc4];
    volatile uint32_t count; // 0xc4, updated by other threads
};

bool TESObjectCELL_IsRefListLocked_Object::TESObjectCELL_IsRefListLocked() const
{
    return count != 0;
}

// @f4 0x1403c2010  shared/tesforms/world/TESObjectCELL.cpp:9529
void TESObjectREFR_Events_SendCellFullyLoaded();
void TESObjectREFR_Events_SendCellReadyToApplyDecals(uint64_t);

void TESObjectCELL_UpdateAllRefsLoaded(int64_t self)

{

  int64_t pLoadedData2;

  pLoadedData2 = *(int64_t *)&((fields::TESObjectCELL *)self)->pLoadedData;

  if ((pLoadedData2 != 0) && ((*(char *)(pLoadedData2 + 0x215) == '\0' || (*(char *)(pLoadedData2 + 0x214) != '\0')))) {

    if ((*(int *)(pLoadedData2 + 0x204) == 0) &&

       (((*(int *)(pLoadedData2 + 0x200) == 0 && (*(int *)(pLoadedData2 + 0x210) != 0)) &&

        (*(int *)(pLoadedData2 + 0x20c) == 0)))) {

      if (*(char *)(pLoadedData2 + 0x215) == '\0') {

        TESObjectREFR_Events_SendCellFullyLoaded();

      }

      if (*(char *)(*(int64_t *)&((fields::TESObjectCELL *)self)->pLoadedData + 0x214) != '\0') {

        TESObjectREFR_Events_SendCellReadyToApplyDecals((uint64_t)(self));

      }

      *(uint8_t *)(*(int64_t *)&((fields::TESObjectCELL *)self)->pLoadedData + 0x215) = 1;

      *(uint8_t *)(*(int64_t *)&((fields::TESObjectCELL *)self)->pLoadedData + 0x214) = 0;

      return;

    }

    if (*(int *)(pLoadedData2 + 0x20c) != 0) {

      *(int *)(pLoadedData2 + 0x20c) = *(int *)(pLoadedData2 + 0x20c) + -1;

    }

  }

  return;

}

// @f4 0x1403c20f0  shared/tesforms/world/TESObjectCELL.cpp:9566
namespace ns_TESObjectCELL_SetAllRefsLoaded {
// A loaded-cell record: flags byte at 0x215 marks the cell's references as fully loaded.
struct LOADED_CELL_DATA
{
    char pad00[0x215];
    bool bRefsFullyLoaded; // src: reasoned name (set once every reference has loaded)
};

struct TESObjectCELL
{
    char pad00[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    void SetAllRefsLoaded();
};

// src: reasoned name (marks every reference of a cell as loaded)
void TESObjectCELL::SetAllRefsLoaded()
{
    LOADED_CELL_DATA* pLoadedData = this->pLoadedData;
    if (pLoadedData != NULL)
        pLoadedData->bRefsFullyLoaded = true;
}
}   // namespace ns_TESObjectCELL_SetAllRefsLoaded

// @f4 0x1403c2110  shared/tesforms/world/TESObjectCELL.cpp:9573
namespace ns_TESObjectCELL_GetQueuedRefCount {
class LOADED_CELL_DATA;
struct TESObjectCELL {
    uint8_t unk00[0xd0];
    LOADED_CELL_DATA* pLoadedData;
};

struct TargetStruct {
    uint8_t unk00[0x204];
    uint32_t unk204;
};

extern "C" uint32_t TESObjectCELL_GetQueuedRefCount(const TESObjectCELL* self)
{
    void* target = self->pLoadedData;

    if (target != nullptr)
    {
        TargetStruct* data = (TargetStruct*)target;
        return data->unk204;
    }

    return 0;
}
}   // namespace ns_TESObjectCELL_GetQueuedRefCount

// @f4 0x1403c2130  shared/tesforms/world/TESObjectCELL.cpp:9576
namespace ns_TESObjectCELL_ClearQueuedRefCount {
// The part's setting at +0x204.  src: reasoned name
struct LOADED_CELL_DATA {
    char unknown000[0x204];
    uint32_t setting;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct TESObjectCELL {
    char unknown000[0xd0];
    LOADED_CELL_DATA* pLoadedData;

    void TESObjectCELL_ClearQueuedRefCount();
};

// Sets the part's setting to 0, if there is a part.
void TESObjectCELL::TESObjectCELL_ClearQueuedRefCount()
{
    if (pLoadedData)
        pLoadedData->setting = 0;
}
}   // namespace ns_TESObjectCELL_ClearQueuedRefCount

// @f4 0x1403c2150  shared/tesforms/world/TESObjectCELL.cpp:9579
struct TESObjectCELL_IncQueuedRefCount_Shared
{
    uint8_t       unk000[0x204];
    volatile long counter; // 0x204
};

// Reasoned: increments a counter in the shared data at 0xd0.
struct TESObjectCELL_IncQueuedRefCount_Owner
{
    void TESObjectCELL_IncQueuedRefCount();

    uint8_t         unk00[0xd0];
    TESObjectCELL_IncQueuedRefCount_Shared* shared; // 0xd0
};

void TESObjectCELL_IncQueuedRefCount_Owner::TESObjectCELL_IncQueuedRefCount()
{
    _InterlockedIncrement(&shared->counter);
}

// @f4 0x1403c2170  shared/tesforms/world/TESObjectCELL.cpp:9582
// Shared runtime data with a use counter at 0x204.
struct SharedRuntime
{
    uint8_t headerData[0x204];
    long useCount;  // 0x204
};

// Object holding the shared runtime data.
struct RuntimeUser
{
    uint8_t headerData[0xd0];
    SharedRuntime* runtime;  // 0xd0

    void TESObjectCELL_DecQueuedRefCount();
};

// Drops one use of the shared data, clamping the counter at zero.
void RuntimeUser::TESObjectCELL_DecQueuedRefCount()
{
    if (runtime)
    {
        _InterlockedDecrement(&runtime->useCount);
        if (runtime->useCount < 0)
            runtime->useCount = 0;
    }
}

// @f4 0x1403c21b0  shared/tesforms/world/TESObjectCELL.cpp:9656
namespace ns_TESObjectCELL_GetCriticalQueuedRefCount {
class LOADED_CELL_DATA;
struct TESObjectCELL {
    uint8_t unk00[0xd0];
    LOADED_CELL_DATA* pLoadedData;
};

struct DataStruct {
    uint8_t unk00[0x200];
    uint32_t unk200;
};

extern "C" uint32_t TESObjectCELL_GetCriticalQueuedRefCount(const TESObjectCELL* self)
{
    void* data = self->pLoadedData;

    if (data != nullptr)
    {
        DataStruct* d = (DataStruct*)data;
        return d->unk200;
    }

    return 0;
}
}   // namespace ns_TESObjectCELL_GetCriticalQueuedRefCount

// @f4 0x1403c21d0  shared/tesforms/world/TESObjectCELL.cpp:9658
namespace ns_TESObjectCELL_ClearCriticalQueuedRefCount {
// The part's setting at +0x200.  src: reasoned name
struct LOADED_CELL_DATA {
    char unknown000[0x200];
    uint32_t setting;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct TESObjectCELL {
    char unknown000[0xd0];
    LOADED_CELL_DATA* pLoadedData;

    void TESObjectCELL_ClearCriticalQueuedRefCount();
};

// Sets the part's setting to 0, if there is a part.
void TESObjectCELL::TESObjectCELL_ClearCriticalQueuedRefCount()
{
    if (pLoadedData)
        pLoadedData->setting = 0;
}
}   // namespace ns_TESObjectCELL_ClearCriticalQueuedRefCount

// @f4 0x1403c21f0  shared/tesforms/world/TESObjectCELL.cpp:9660
struct TESObjectCELL_IncCriticalQueuedRefCount_Shared
{
    uint8_t       unk000[0x200];
    volatile long counter; // 0x200
};

// Reasoned: increments a counter in the shared data at 0xd0.
struct TESObjectCELL_IncCriticalQueuedRefCount_Owner
{
    void TESObjectCELL_IncCriticalQueuedRefCount();

    uint8_t         unk00[0xd0];
    TESObjectCELL_IncCriticalQueuedRefCount_Shared* shared; // 0xd0
};

void TESObjectCELL_IncCriticalQueuedRefCount_Owner::TESObjectCELL_IncCriticalQueuedRefCount()
{
    _InterlockedIncrement(&shared->counter);
}

// @f4 0x1403c2210  shared/tesforms/world/TESObjectCELL.cpp:9662
// Shared state whose use count sits at 0x200.
struct SharedState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    long useCount;
};

struct StateOwner {
    void TESObjectCELL_DecCriticalQueuedRefCount();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    SharedState* state;
};

// Drops one use of the shared state, never letting the count go below zero.
void StateOwner::TESObjectCELL_DecCriticalQueuedRefCount()
{
    if (state) {
        _InterlockedDecrement(&state->useCount);
        if (state->useCount < 0) {
            state->useCount = 0;
        }
    }
}

// @f4 0x1403c2250  shared/tesforms/world/TESObjectCELL.cpp:9593
namespace ns_TESObjectCELL_GetQueuedDistantRefCount {
class LOADED_CELL_DATA;
struct TESObjectCELL {
    uint8_t unk00[0xd0];
    LOADED_CELL_DATA* pLoadedData;
};

struct TargetStruct {
    uint8_t unk00[0x208];
    uint32_t unk208;
};

extern "C" uint32_t TESObjectCELL_GetQueuedDistantRefCount(const TESObjectCELL* self)
{
    void* target = self->pLoadedData;

    if (target != nullptr)
    {
        TargetStruct* data = (TargetStruct*)target;
        return data->unk208;
    }

    return 0;
}
}   // namespace ns_TESObjectCELL_GetQueuedDistantRefCount

// @f4 0x1403c2270  shared/tesforms/world/TESObjectCELL.cpp:9597
namespace ns_TESObjectCELL_ClearQueuedDistantRefCount {
struct LOADED_CELL_DATA
{
    char pad00[0x208];
    uint32_t value;             // 0x208
};

class TESObjectCELL
{
public:
    void TESObjectCELL_ClearQueuedDistantRefCount();

    char pad00[0xD0];
    LOADED_CELL_DATA* pLoadedData;     // 0xD0
};

void TESObjectCELL::TESObjectCELL_ClearQueuedDistantRefCount()
{
    if (pLoadedData)
        pLoadedData->value = 0;
}
}   // namespace ns_TESObjectCELL_ClearQueuedDistantRefCount

// @f4 0x1403c2290  shared/tesforms/world/TESObjectCELL.cpp:9602
namespace ns_TESObjectCELL_IncQueuedDistantRefCount {
// Follows the chain of objects that defer to a parent (flag bit 13 of +0x10): each step looks the parent up in the
// object's parent list (+0xc8, none when bit 0 of +0x40 is set) by the key at +0xd0 of the argument (TESWorldSpace_GetCellFromWorldCoord);
// the walk stops silently if a step fails or isn't of type 8 (+0x44). The final object's data (+0xd0) gets its
// counter (+0x208) bumped and its slot (+0x1f8) reset. Real names unknown.

struct Data
{
    char unk000[0x1f8];
    uint64_t slot;         // 1f8
    char unk200[0x208 - 0x200];
    volatile long counter; // 208
};

struct ParentList;

struct Object
{
    bool DefersToParent() const { return (flags >> 13) & 1; }
    void Touch();

    char unk00[0x10];
    uint32_t flags;               // 10
    char unk14[0x40 - 0x14];
    uint8_t listFlags;            // 40
    char unk41[0x44 - 0x41];
    uint8_t type;                 // 44
    char unk45[0xc8 - 0x45];
    ParentList* parents; // c8
    Data* data;          // d0
};

Object* TESWorldSpace_GetCellFromWorldCoord(ParentList* parents, void* key);

struct Argument
{
    char unk00[0xd0];
    char key[8];   // d0
};

void LocalTouch(Object* object, Argument* apRef)
{
    while (object->DefersToParent()) {
        object = TESWorldSpace_GetCellFromWorldCoord((object->listFlags & 1) ? 0 : object->parents, apRef->key);
        if (!object || object->type != 8)
            return;
    }
    _InterlockedIncrement(&object->data->counter);
    object->data->slot = 0xffffffff;
}
}   // namespace ns_TESObjectCELL_IncQueuedDistantRefCount

// @f4 0x1403c2310  shared/tesforms/world/TESObjectCELL.cpp:9625
namespace ns_TESObjectCELL_DecQueuedDistantRefCount {
// What a node counts its activity on.
struct LOADED_CELL_DATA {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t EmittanceSourceRefMap_pTerminator;
    uint64_t unk20;
    uint64_t EmittanceSourceRefMap_pTable;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t EmittanceLightRefMap_pTerminator;
    uint64_t unk50;
    uint64_t EmittanceLightRefMap_pTable;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t MultiboundRefMap_pTerminator;
    uint64_t unk80;
    uint64_t MultiboundRefMap_pTable;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t RefMultiboundMap_pTerminator;
    uint64_t unkB0;
    uint64_t RefMultiboundMap_pTable;
    uint64_t PreCombinedA_pBuffer;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t AttachedTransitionCellA_pBuffer;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t AnimatedRefA_pBuffer;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t FlickeringLightA_pBuffer;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t MovingRefs_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t DecalRefsA_pBuffer;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t SkyActorsA_pBuffer;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t FlightAvoidAreasA_pBuffer;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t kWaterLock;
    uint64_t hCombinedGeometry;
    uint64_t spCombinedGeometryTask;
    uint64_t unk198;
    uint64_t ActivatingRefs_m_pkNext;
    uint64_t unk1A8;
    uint64_t WaterRefs_m_pkNext;
    uint64_t spPortalGraph;
    uint64_t spCell3D;
    uint64_t spLightMarkerNode;
    uint64_t spSoundMarkerNode;
    uint64_t spMultiBoundNode;
    uint64_t spCombinedObjects;
    uint64_t spCombinedStaticCollision;
    uint64_t pEncounterZone;
    uint64_t uiVisibleDistantFadeInTime;
    uint64_t unk200;
    long iQueuedDistantRefCount;
};

struct TESObjectCELL {
    bool IsActive() const throw() { return (iFormFlags >> 13) & 1; }

    void TESObjectCELL_DecQueuedDistantRefCount(TESObjectCELL* other) throw();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint8_t detached;
    uint8_t unk41;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    uint8_t bAutoWaterLoaded;
    uint16_t unk46;
    uint64_t spExtraList;
    uint64_t pCellData;
    uint64_t pCellLand;
    uint64_t unk60;
    uint64_t pNavMeshes;
    uint64_t ReferencesA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t spAutoWater;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t WaterSet_pTerminator;
    uint64_t unkB0;
    uint64_t WaterSet_pTable;
    uint64_t kSpinLock;
    TESObjectCELL* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

TESObjectCELL* TESWorldSpace_GetCellFromWorldCoord(TESObjectCELL* parent, LOADED_CELL_DATA** owner) throw();

extern float BSFadeNode_fFadeInTime;
extern const float real_447a0000;
extern uint64_t appTimer_uiLastTime;

// Walks up through active nodes to the first one that stops being active, then counts one activity off its owner.
void TESObjectCELL::TESObjectCELL_DecQueuedDistantRefCount(TESObjectCELL* apRef) throw()
{
    TESObjectCELL* node = this;
    while (node->pLoadedData) {
        if (node->IsActive()) {
            TESObjectCELL* parent = (node->detached & 1) ? 0 : node->pWorldSpace;
            node = TESWorldSpace_GetCellFromWorldCoord(parent, &apRef->pLoadedData);
            if (!node || node->cCellState != 8) {
                return;
            }
        } else {
            _InterlockedDecrement(&node->pLoadedData->iQueuedDistantRefCount);
            if (node->pLoadedData->iQueuedDistantRefCount < 0) {
                node->pLoadedData->iQueuedDistantRefCount = 0;
            }
            if (node->pLoadedData->iQueuedDistantRefCount == 0) {
                node->pLoadedData->uiVisibleDistantFadeInTime = static_cast<uint32_t>(real_447a0000 * BSFadeNode_fFadeInTime) + appTimer_uiLastTime;
            }
            return;
        }
    }
}
}   // namespace ns_TESObjectCELL_DecQueuedDistantRefCount

// @f4 0x1403c2730  shared/tesforms/world/TESObjectCELL.cpp:12621
namespace ns_TESObjectCELL_CullChildrenOfMultibounds {
// TESObjectCELL::CullChildrenOfMultibounds  // src: PDB 1.10.155

struct NiNode;

// NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >  // src: PDB 1.10.155
struct NiNodeChildrenArray
{
    void* m_vftable;            // 0x00
    NiNode** m_pBase;           // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// NiAVObject vtable prefix  // src: CommonLibF4
struct NiAVObject
{
    virtual ~NiAVObject();                     // 0x00
    virtual void DeleteThis();                 // 0x08
    virtual const void* GetRTTI() const;       // 0x10
    virtual const NiNode* IsNodeConst() const; // 0x18  IsNode() const
    virtual NiNode* IsNode();                  // 0x20
};

// NiNode  // src: PDB 1.10.155
struct NiNode : NiAVObject
{
    unsigned char m_pad00[0x118];    // 0x00 .. 0x11F
    NiNodeChildrenArray m_kChildren; // 0x120  // src: PDB 1.10.155
};

// BSHandleRefObject : NiRefObject  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject(); // 0x00
    virtual void DeleteThis();    // 0x08
    unsigned int m_uiRefCount;    // 0x08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char m_pad00[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20  // src: PDB 1.10.155
};

// LOADED_CELL_DATA  // src: PDB 1.10.155
struct LOADED_CELL_DATA
{
    unsigned char m_pad00[0x1c0];
    NiNode* spCell3D; // 0x1c0  // src: PDB 1.10.155
};

// TESObjectCELL  // src: PDB 1.10.155
struct TESObjectCELL
{
    unsigned char m_pad00[0xd0];
    LOADED_CELL_DATA* pLoadedData; // 0xd0  // src: PDB 1.10.155
};

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AlwaysRenderChildrenIterator
{
    NiAVObject** pCurrent;
};

struct AlwaysRenderChildrenArray : BSTArrayHeapAllocator, BSTArrayBase
{
    AlwaysRenderChildrenIterator begin() const
    {
        AlwaysRenderChildrenIterator it;
        it.pCurrent = size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data);
        return it;
    }

    NiAVObject** end() const
    {
        return size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data) + size;
    }
};

// BSPortalGraph  // src: PDB 1.10.155
struct BSPortalGraph
{
    unsigned char m_pad00[0x58];
    AlwaysRenderChildrenArray m_kAlwaysRenderChildren; // 0x58  // src: PDB 1.10.155
};

// ShadowSceneNode  // src: PDB 1.10.155
struct ShadowSceneNode
{
    unsigned char m_pad00[0x238];
    BSPortalGraph* pBSPortalGraph; // 0x238  // src: PDB 1.10.155
};

typedef int CELL_CULL_NODE; // TESObjectCELL::CELL_CULL_NODE  // src: PDB 1.10.155

// TESObjectCELL::CullChildrenOfMultibounds::__l15::<lambda>  // src: PDB 1.10.155
struct ShowHideRefFunctor
{
    CELL_CULL_NODE* aeAsProxyForNode;
    bool* abCull;
};

// TESObjectCELL::CullChildrenOfMultibounds::__l45::<lambda>  // src: PDB 1.10.155
struct CullChildFunctor
{
    ShowHideRefFunctor* fnShowHideRef;
};

void TESObjectCELL_lambda_4406c6e1_operator_call(ShowHideRefFunctor* apFunctor, TESObjectREFR* apRef); // <lambda>::operator()
void NiNode_ForEachChild_lambda_838016af(NiNode* apNode, CullChildFunctor* apFunctor);        // NiNode::ForEachChild<...>
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apObject);                     // TESObjectREFR::FindReferenceFor3D

extern ShadowSceneNode* BSShaderManager_St; // BSShaderManager::St.pShadowSceneNode[0]  // src: PDB 1.10.155

void TESObjectCELL_CullChildrenOfMultibounds(TESObjectCELL* apCell, bool abCull, CELL_CULL_NODE aeAsProxyForNode)
{
    ShowHideRefFunctor fnShowHideRef;
    fnShowHideRef.aeAsProxyForNode = &aeAsProxyForNode;
    fnShowHideRef.abCull = &abCull;

    LOADED_CELL_DATA* pLoadedData = apCell->pLoadedData;
    if (pLoadedData != nullptr) {
        NiNode* pCell3D = pLoadedData->spCell3D;
        if (pCell3D != nullptr && 7 < pCell3D->m_kChildren.m_usSize) {
            NiNode* pMultiBound = pCell3D->m_kChildren.m_pBase[7];
            if (pMultiBound != nullptr) {
                for (unsigned int i = 0; i < pMultiBound->m_kChildren.m_usSize; ++i) {
                    NiNode* pRoom = pMultiBound->m_kChildren.m_pBase[i];
                    if (pRoom != nullptr) {
                        for (unsigned int j = 0; j < pRoom->m_kChildren.m_usSize; ++j) {
                            NiNode* pChild = pRoom->m_kChildren.m_pBase[j];
                            if (pChild != nullptr) {
                                TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(pChild);
                                if (pRef != nullptr) {
                                    pRef->BSHandleRefObject.IncRefCount();
                                    TESObjectCELL_lambda_4406c6e1_operator_call(&fnShowHideRef, pRef);
                                    pRef->BSHandleRefObject.DecRefCount();
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    pLoadedData = apCell->pLoadedData;
    if (pLoadedData != nullptr) {
        NiNode* pCell3D = pLoadedData->spCell3D;
        if (pCell3D != nullptr && 6 < pCell3D->m_kChildren.m_usSize) {
            NiNode* pNode = pCell3D->m_kChildren.m_pBase[6];
            if (pNode != nullptr && pNode->m_kChildren.m_usESize != 0 && pNode->m_kChildren.m_usSize > 0) {
                NiAVObject* pFirstChild = pNode->m_kChildren.m_pBase[0];
                if (pFirstChild != nullptr) {
                    NiNode* pFirstNode = pFirstChild->IsNode();
                    if (pFirstNode != nullptr) {
                        CullChildFunctor aFunctor;
                        aFunctor.fnShowHideRef = &fnShowHideRef;
                        NiNode_ForEachChild_lambda_838016af(pFirstNode, &aFunctor);
                    }
                }
            }
        }
    }

    BSPortalGraph* pPortalGraph = BSShaderManager_St->pBSPortalGraph;
    if (pPortalGraph != nullptr) {
        AlwaysRenderChildrenArray* pChildren = &pPortalGraph->m_kAlwaysRenderChildren;
        AlwaysRenderChildrenIterator it[1];
        it[0] = pChildren->begin();
        NiAVObject** itEnd = pChildren->end();
        for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
            TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(*it[0].pCurrent);
            if (pRef != nullptr) {
                pRef->BSHandleRefObject.IncRefCount();
                TESObjectCELL_lambda_4406c6e1_operator_call(&fnShowHideRef, pRef);
                pRef->BSHandleRefObject.DecRefCount();
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_CullChildrenOfMultibounds

// @f4 0x1403c2980  shared/tesforms/world/TESObjectCELL.cpp:3976
namespace ns_TESObjectCELL_GetPortalGraph {
extern "C" void* TESWorldSpace_GetPortalGraph(void* self);

class LOADED_CELL_DATA;
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x87];
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

extern "C" void* TESObjectCELL_GetPortalGraph(const TESObjectCELL* self)
{
    void* result = self->pLoadedData;
    if (result != nullptr) {
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x1B8);
        if (result != nullptr) {
            return result;
        }
    }
    if ((self->flags40 & 1) != 0) {
        return nullptr;
    }
    void* p = self->pWorldSpace;
    if (p != nullptr) {
        return TESWorldSpace_GetPortalGraph(p);
    }
    return nullptr;
}
}   // namespace ns_TESObjectCELL_GetPortalGraph

// @f4 0x1403c29c0  shared/tesforms/world/TESObjectCELL.cpp:3987
namespace ns_TESObjectCELL_SetPortalGraph {
struct BSPortalGraph
{
    virtual void Unk00();
    virtual void Release();
    long m_uiRefCount;
};

struct LOADED_CELL_DATA
{
    uint8_t unk00[0x1B8];
    BSPortalGraph* spPortalGraph;
};

struct TESObjectCELL
{
    uint8_t unk00[0xD0];
    LOADED_CELL_DATA* pLoadedData;
    void SetPortalGraph(BSPortalGraph* object);
};

void TESObjectCELL::SetPortalGraph(BSPortalGraph* apPortalGraph)
{
    LOADED_CELL_DATA* holder = pLoadedData;
    BSPortalGraph* previous = holder->spPortalGraph;

    if (previous != apPortalGraph)
    {
        if (apPortalGraph != 0)
            _InterlockedIncrement(&apPortalGraph->m_uiRefCount);

        holder->spPortalGraph = apPortalGraph;

        if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
            previous->Release();
    }
}
}   // namespace ns_TESObjectCELL_SetPortalGraph

// @f4 0x1403c2c10  shared/tesforms/world/TESObjectCELL.cpp:4044
namespace ns_TESObjectCELL_GetMultiboundRefMap {
// src: reasoned name
struct LOADED_CELL_DATA {
    char unknown000[0x60];
    char block[1];
};

struct TESWorldSpace {
    char unknown000[0x168];
    void* value;
};

// src: reasoned name
struct TESObjectCELL {
    char unknown000[0x40];
    uint8_t flags;
    char unknown041[0x87];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* data;

    void* TESObjectCELL_GetMultiboundRefMap() const;
};

// The data block when flag 1 is set, else the other object's value.
void* TESObjectCELL::TESObjectCELL_GetMultiboundRefMap() const
{
    if (flags & 1)
        return data->block;
    return pWorldSpace->value;
}
}   // namespace ns_TESObjectCELL_GetMultiboundRefMap

// @f4 0x1403c2c40  shared/tesforms/world/TESObjectCELL.cpp:4051
namespace ns_TESObjectCELL_GetRefMultiboundMap {
struct Settings {
    void* unk00;
};

struct LOADED_CELL_DATA {
    uint8_t unk00[0x90];
    Settings RefMultiboundMap;
};

struct TESWorldSpace {
    uint8_t unk000[0x170];
    Settings* pRefMultiboundMap;
};

struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    Settings* GetRefMultiboundMap();
};

// The object's own settings when flag bit 0 is set, otherwise the settings of its source.
Settings* TESObjectCELL::GetRefMultiboundMap()
{
    if (flags & 1)
        return &pLoadedData->RefMultiboundMap;
    return pWorldSpace->pRefMultiboundMap;
}
}   // namespace ns_TESObjectCELL_GetRefMultiboundMap

// @f4 0x1403c2c70  shared/tesforms/world/TESObjectCELL.cpp:13218
namespace ns_TESObjectCELL_SetLightingTemplate {
class BGSLightingTemplate;
struct TESObjectCELL {
    char m_pad_0x0[0xd8];
    void* pLightingTemplate;
    void SetLightingTemplate(BGSLightingTemplate* v);
};

void TESObjectCELL::SetLightingTemplate(BGSLightingTemplate* apTemplate) { pLightingTemplate = apTemplate; }
}   // namespace ns_TESObjectCELL_SetLightingTemplate

// @f4 0x1403c2c80  shared/tesforms/world/TESObjectCELL.cpp:13212
namespace ns_TESObjectCELL_GetLightingTemplate {
class BGSLightingTemplate;
struct TESObjectCELL {
    uint8_t pad0[0xd8];
    BGSLightingTemplate* pLightingTemplate;
    BGSLightingTemplate* GetLightingTemplate();
};

BGSLightingTemplate* TESObjectCELL::GetLightingTemplate()
{
    return pLightingTemplate;
}
}   // namespace ns_TESObjectCELL_GetLightingTemplate

// @f4 0x1403c2c90  shared/tesforms/world/TESObjectCELL.cpp:13258
namespace ns_TESObjectCELL_GetLightingTemplateInheritanceFlags {
struct DataStruct
{
    uint8_t unk00[0x58];
    int32_t value;
};

struct TESObjectCELL
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xf];
    DataStruct* pCellData;
};

extern "C" int32_t TESObjectCELL_GetLightingTemplateInheritanceFlags(TESObjectCELL* self)
{
    if (self->flag & 1)
    {
        if (self->pCellData != nullptr)
        {
            return self->pCellData->value;
        }
    }

    return 0;
}
}   // namespace ns_TESObjectCELL_GetLightingTemplateInheritanceFlags

// @f4 0x1403c2cb0  shared/tesforms/world/TESObjectCELL.cpp:13251
namespace ns_TESObjectCELL_GetLightingTemplateInheritanceFlag {
struct SubData
{
    uint8_t unk00[0x58];
    uint32_t mask;
};

struct TESObjectCELL
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xF];
    SubData* pCellData;
};

extern "C" bool TESObjectCELL_GetLightingTemplateInheritanceFlag(const TESObjectCELL* self, uint32_t aiFlag)
{
    if (self->flag & 1)
    {
        if (self->pCellData != nullptr)
        {
            if ((self->pCellData->mask & aiFlag) != 0)
            {
                return true;
            }
        }
    }

    return false;
}
}   // namespace ns_TESObjectCELL_GetLightingTemplateInheritanceFlag

// @f4 0x1403c2cd0  shared/tesforms/world/TESObjectCELL.cpp:13234
namespace ns_TESObjectCELL_SetLightingTemplateInheritanceFlag {
// Object owned through the +0x50 pointer; a bit mask lives at +0x58.
struct FlaggedData {
    uint8_t unk00[0x58];
    uint32_t flags; // +0x58
};

// Owner: status byte at +0x40, object pointer at +0x50.
struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t status;      // +0x40
    uint8_t unk41[0x0F]; // +0x41..+0x4F
    FlaggedData* data;   // +0x50

    // src: reasoned name from byte pattern (set/clear a bit on the owned object)
    void TESObjectCELL_SetLightingTemplateInheritanceFlag(uint32_t mask, bool set);
};

void TESObjectCELL::TESObjectCELL_SetLightingTemplateInheritanceFlag(uint32_t aiFlag, bool abVal) {
    if ((status & 1) != 0 && data != nullptr) {
        if (abVal)
            data->flags |= aiFlag;
        else
            data->flags &= ~aiFlag;
    }
}
}   // namespace ns_TESObjectCELL_SetLightingTemplateInheritanceFlag

// @f4 0x1403c2d00  shared/tesforms/world/TESObjectCELL.cpp:13893
struct TESObjectCELL_GetVisibilityData_Data
{
    uint8_t unk00[0x10];
    void*   value; // 0x10
};

// Reasoned: the value of the data at 0x50, or NULL while flag 1 (at 0x40) is set.
struct TESObjectCELL_GetVisibilityData_Object
{
    void* TESObjectCELL_GetVisibilityData() const;

    uint8_t             unk00[0x40];
    uint8_t             flags; // 0x40
    uint8_t             unk41[0xf];
    TESObjectCELL_GetVisibilityData_Data* data;  // 0x50
};

void* TESObjectCELL_GetVisibilityData_Object::TESObjectCELL_GetVisibilityData() const
{
    if (!(flags & 1))
        return data->value;
    return NULL;
}

// @f4 0x1403c2d20  shared/tesforms/world/TESObjectCELL.cpp:15752
namespace ns_TESObjectCELL_GetPrecomputedVisibilityData {
// A form whose type sits in bits 28-30 of its flags.
struct Form
{
    uint8_t  unk00[0xc];
    volatile uint32_t flags; // 0x0c
    uint8_t  unk10[0x10];
    uint8_t  data[8]; // 0x20

    bool IsType3or4() const
    {
        uint32_t type = flags & 0x70000000;
        return type == 0x30000000 || type == 0x40000000;
    }
};

void BSTSmartPointer_operator_assign_TESObjectCELL(void* target, void* data);

struct TESObjectCELL
{
    void TESObjectCELL_GetPrecomputedVisibilityData(void* target);
    bool HasType3or4Form() const { return form && form->IsType3or4(); }

    uint8_t         unk00[0xe0];
    Form* form; // 0xe0
};

// Passes the form's data on when the form is of type 3 or 4.
void TESObjectCELL::TESObjectCELL_GetPrecomputedVisibilityData(void* arspOUTVisibilityData)
{
    if (HasType3or4Form())
    {
        BSTSmartPointer_operator_assign_TESObjectCELL(arspOUTVisibilityData, form->data);
    }
}
}   // namespace ns_TESObjectCELL_GetPrecomputedVisibilityData

// @f4 0x1403c2d60  shared/tesforms/world/TESObjectCELL.cpp:15770
namespace ns_TESObjectCELL_HasPrecomputedVisibilityData {
struct T
{
    uint8_t  m_auGap00[0xc];
    uint32_t m_uField0c;
    uint8_t  m_auGap10[0x10];
    void*    m_pField20;
};

struct TESObjectCELL
{
    uint8_t  m_auGap00[0xe0];
    volatile T* hVisibilityData;
    bool HasPrecomputedVisibilityData();
};

bool TESObjectCELL::HasPrecomputedVisibilityData()
{
    if (hVisibilityData)
    {
        switch (hVisibilityData->m_uField0c & 0x70000000)
        {
        case 0x30000000:
        case 0x40000000:
            T* p = (T*)hVisibilityData;
            if (p->m_pField20)
                return true;
            break;
        }
    }
    return false;
}
}   // namespace ns_TESObjectCELL_HasPrecomputedVisibilityData

// @f4 0x1403c2da0  shared/tesforms/world/TESObjectCELL.cpp:13279
namespace ns_TESObjectCELL_ActivateAllSubmergedReferencesIslands {
// src: modding community
class NiAVObject;
class Actor;
class TESObjectREFR;
class TESObjectLAND;
class NavMeshArray;
class hknpBSWorld;
class bhkWorld;

// src: PC_PDB_2019 0x140094f80
class ExtraDataList {
public:
    bhkWorld* GetbhkWorld() const;
};

// src: modding community
enum FormType : uint8_t {
    kDoor = 0x20,
    kActor = 0x41
};

// src: modding community
class TESFileArray;
class TESForm {
public:
    const void* const* virtualFunctions;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        // src: reasoned name for the count bits in the reference handle.
        enum { kRefCountMask = 0x3ff };
        if ((_InterlockedDecrement(&refCount) & kRefCountMask) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: modding community
class TESObjectREFR : public TESForm {
public:
    NiAVObject* Get3D() const {
        // src: PC_PDB_2019 0x140405e50
        enum { kGet3DSlot = 140 };
        typedef NiAVObject* (*Get3DFunction)(const TESObjectREFR*);
        return reinterpret_cast<Get3DFunction>(virtualFunctions[kGet3DSlot])(this);
    }

    Actor* AsActor() {
        return formType == kActor ? reinterpret_cast<Actor*>(this) : nullptr;
    }

    // src: reasoned name for the reference flag that selects island activation.
    bool IsSubmerged() const { return (formFlags >> 6) & 1; }

    BSHandleRefObject handleRef;

    // Intervening reference fields are outside this partial declaration.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    TESForm* baseObject;
};

// src: modding community
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x141d710f0
class bhkWorld {
public:
    static bool Activate(NiAVObject*, bool, bool, bool);

    // Intervening wrapper fields are outside this partial declaration.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    hknpBSWorld* world;
};

// src: PC_PDB_2019 0x1403c2da0
struct ExteriorCellSingleton {
    bhkWorld* world;
};
extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS; // src: PC_PDB_2019, pInstanceS

// src: reasoned name for the thread-local flag that defers physics commands.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: reasoned roles for the world mark and its corresponding releases.
void hknpBSWorld_markForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

// src: reasoned name for the scoped physics world lock
class PhysicsWorldLock {
public:
    enum Mode { kRead, kWrite, kUnlocked };

    PhysicsWorldLock() : world(nullptr), mode(kUnlocked) {}

    explicit PhysicsWorldLock(bhkWorld* wrapper) : mode(kWrite) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (wrapper) {
                world = wrapper->world;
                if (world) {
                    hknpBSWorld_markForWrite(world);
                }
            } else {
                world = nullptr;
            }
            return;
        }
        mode = kUnlocked;
        world = nullptr;
    }

    void Release() {
        if (world) {
            if (mode == kRead) {
                hknpBSWorld_unmarkForRead(world);
            } else {
                hknpBSWorld_unmarkForWrite(world);
            }
        }
    }

    void Replace(PhysicsWorldLock other) {
        if (world != other.world) {
            if (world) {
                if (mode == kRead) {
                    hknpBSWorld_unmarkForRead(world);
                } else {
                    hknpBSWorld_unmarkForWrite(world);
                }
            }
            world = other.world;
            mode = other.mode;
        } else {
            // The current lock already covers this world. Drop the extra mark.
            other.Release();
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: modding community
class TESFullName {
    const void* virtualFunctions;
    const char* fullName;
};

// src: PC_PDB_2019 0x1403c2da0
class INTERIOR_DATA;
class TESObjectCELL : public TESForm, public TESFullName {
public:
    void ActivateAllSubmergedReferencesIslands();

private:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;

    // src: PC_PDB_2019, element type and allocator for ReferencesA.
    struct ReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {
        const NiPointer<TESObjectREFR>& operator[](ptrdiff_t index) const {
            return static_cast<const NiPointer<TESObjectREFR>*>(data)[index];
        }
    } ReferencesA;
};

// src: PC_PDB_2019 0x1403c2da0
void TESObjectCELL::ActivateAllSubmergedReferencesIslands() {
    PhysicsWorldLock lock;
    // src: modding community
    enum { kInterior = 1 };
    bhkWorld* world =
        (sCellFlags & kInterior) ? spExtraList->GetbhkWorld() : BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->world;

    for (ptrdiff_t index = static_cast<int>(ReferencesA.size - 1); index >= 0; --index) {
        TESObjectREFR* reference = ReferencesA[index];
        if (reference) {
            reference->handleRef.IncRefCount();
            if (reference->Get3D() && !reference->AsActor() &&
                reference->baseObject->formType != kDoor && reference->IsSubmerged()) {
                lock.Replace(PhysicsWorldLock(world));
                bhkWorld::Activate(reference->Get3D(), true, true, true);
            }
            reference->handleRef.DecRefCount();
        }
    }
    lock.Release();
}
}   // namespace ns_TESObjectCELL_ActivateAllSubmergedReferencesIslands

// @f4 0x1403c2f70  shared/tesforms/world/TESObjectCELL.cpp:13313
namespace ns_TESObjectCELL_QueueGrassData {
// TESObjectCELL_QueueGrassData: when the object has both of its parts, hands it to the manager while the
// manager is active, otherwise to the fallback handler.

class TESObjectLAND;
class LOADED_CELL_DATA;
struct TESObjectCELL
{
    unsigned char pad00[0x58];
    TESObjectLAND* pCellLand;
    unsigned char pad60[0x70];
    LOADED_CELL_DATA* pLoadedData;
    void QueueGrassData();
};

struct BGSGrassManager
{
    bool unk00;
    bool bSavingData;
};

extern BGSGrassManager* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;

void BGSGrassManager_AddCellGrass(BGSGrassManager* a_manager, TESObjectCELL* a_object, bool* a_result);
void AddCellGrassTask_CreateGrassLoadTaskForCell(TESObjectCELL* a_object);

void TESObjectCELL::QueueGrassData()
{
    if (pCellLand && pLoadedData) {
        BGSGrassManager* manager = BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
        if (manager->bSavingData) {
            bool bcancel = false;
            BGSGrassManager_AddCellGrass(manager, this, &bcancel);
        } else {
            AddCellGrassTask_CreateGrassLoadTaskForCell(this);
        }
    }
}
}   // namespace ns_TESObjectCELL_QueueGrassData

// @f4 0x1403c2fc0  shared/tesforms/world/TESObjectCELL.cpp:13337
namespace ns_TESObjectCELL_LoadGrassData {
class BSExtraData;
struct ExtraDataList
{
    void* records;
    BSExtraData* presenceBits;
    uint32_t count;
};

struct BSReadWriteLock
{
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

struct ReferenceExtraData
{
    uint64_t unknown00;
    ExtraDataList extraData;
    BSReadWriteLock lock;
};

class TESFileArray;
struct TESObjectCELL
{
    void* virtualFunctions;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint64_t unknown40;
    ReferenceExtraData* spExtraList;
    bool LoadGrassData();
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
bool BaseExtraList_HasExtra(ExtraDataList* list, uint8_t type);

struct ExtraDataLockScope
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock* acquired)
    {
        lock = acquired;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

bool TESObjectCELL::LoadGrassData()
{
    ReferenceExtraData* data = spExtraList;
    ExtraDataLockScope scope;
    scope.Enter(&data->lock);
    bool hasRecord = BaseExtraList_HasExtra(&data->extraData, 0xb2);
    scope.Leave();
    return hasRecord;
}
}   // namespace ns_TESObjectCELL_LoadGrassData

// @f4 0x1403c3010  shared/tesforms/world/TESObjectCELL.cpp:13394
namespace ns_TESObjectCELL_GetGrassData {
class BSInstanceTriShape;
struct Entry
{
    uint8_t unknown000[0x10];
    void* key;
};

struct Table
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

class ExtraDataList;
struct TESObjectCELL
{
    uint8_t unknown000[0x48];
    ExtraDataList* spExtraList;
    Entry* GetGrassData(BSInstanceTriShape* key);
};

Table* ExtraDataList_GetGrassHandleArray(void* source, uint32_t index);

Entry* TESObjectCELL::GetGrassData(BSInstanceTriShape* apTriShape)
{
    Table* table = ExtraDataList_GetGrassHandleArray(spExtraList, 0);
    if (table != NULL)
    {
        uint32_t count = table->count;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (table->entries[index]->key == apTriShape)
                return table->entries[index];
        }
    }
    return NULL;
}
}   // namespace ns_TESObjectCELL_GetGrassData

// @f4 0x1403c3070  shared/tesforms/world/TESObjectCELL.cpp:13415
namespace ns_TESObjectCELL_ShowGrass {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct TESObjectCELL;
struct LOADED_CELL_DATA;

struct TESObjectCELL
{
    uint8_t pad0[0xd0];
    LOADED_CELL_DATA* pLoadedData; // +0xd0
    void* ShowGrass(bool apArg2);
};

struct LOADED_CELL_DATA
{
    uint8_t pad0[0x217];
    unsigned char bGrassIsShown; // +0x217
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
void* BGSGrassManager_ShowCellGrass(void*, TESObjectCELL*, int);

void* TESObjectCELL::ShowGrass(bool abShow)
{
    if (pLoadedData != 0 && pLoadedData->bGrassIsShown != abShow)
    {
        pLoadedData->bGrassIsShown = abShow;
        return BGSGrassManager_ShowCellGrass(BSTSingletonSDMBase_pinstanceS_BGSGrassManager, this, abShow);
    }
    return pLoadedData;
}
}   // namespace ns_TESObjectCELL_ShowGrass

// @f4 0x1403c30b0  shared/tesforms/world/TESObjectCELL.cpp:14134
namespace ns_TESObjectCELL_SetAddGrassTask {
// TESObjectCELL_SetAddGrassTask: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_SetAddGrassTask();
};

struct TESObjectCELL {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t GrassCreateLock;  // 30
    uint64_t GrassTaskLock;  // 38
    uint64_t unk40;  // 40
    ExtraDataList* inner;  // 48

    void TESObjectCELL_SetAddGrassTask();
};

void TESObjectCELL::TESObjectCELL_SetAddGrassTask()
{
    inner->ExtraDataList_SetAddGrassTask();
}
}   // namespace ns_TESObjectCELL_SetAddGrassTask

// @f4 0x1403c30c0  shared/tesforms/world/TESObjectCELL.cpp:14145
namespace ns_TESObjectCELL_GetAutoWaterLinearVelocity {
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
extern "C" void ExtraDataList_GetWaterCurrentLinearVelocity(void* p);

struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
};

struct Out { float a; float b; float c; };

Out* TESObjectCELL_GetAutoWaterLinearVelocity(Self* self, Out* out)
{
    out->a = NiPoint3_ZERO;
    out->b = NiPoint3_ZERO_y;
    out->c = NiPoint3_ZERO_z;
    ExtraDataList_GetWaterCurrentLinearVelocity(self->f48);
    return out;
}
}   // namespace ns_TESObjectCELL_GetAutoWaterLinearVelocity

// @f4 0x1403c3110  shared/tesforms/world/TESObjectCELL.cpp:14153
namespace ns_TESObjectCELL_GetAutoWaterRotationalVelocity {
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
extern "C" void ExtraDataList_GetWaterCurrentAngularVelocity(void* p);

struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
};

struct Out { float a; float b; float c; };

Out* TESObjectCELL_GetAutoWaterRotationalVelocity(Self* self, Out* out)
{
    out->a = NiPoint3_ZERO;
    out->b = NiPoint3_ZERO_y;
    out->c = NiPoint3_ZERO_z;
    ExtraDataList_GetWaterCurrentAngularVelocity(self->f48);
    return out;
}
}   // namespace ns_TESObjectCELL_GetAutoWaterRotationalVelocity

// @f4 0x1403c3160  shared/tesforms/world/TESObjectCELL.cpp:15870
namespace ns_TESObjectCELL_KillSDM {
struct Object;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};


extern int CELLJobs_AnimatedRefJobDataA_iSize;
extern void* CELLJobs_AnimatedRefJobDataA;
void TESObjectCELL_KillQueuedAttachSystem();
void BSTArrayHeapAllocator_Deallocate(void*);

void TESObjectCELL_KillSDM()
{
    Object* value9 = (Object*)CELLJobs_AnimatedRefJobDataA;
    if (CELLJobs_AnimatedRefJobDataA != 0)
    {
        Object* value7 = (Object*)CELLJobs_AnimatedRefJobDataA;
        if (CELLJobs_AnimatedRefJobDataA_iSize != 0)
        {
            void* value = CELLJobs_AnimatedRefJobDataA;
            int value2 = CELLJobs_AnimatedRefJobDataA_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&CELLJobs_AnimatedRefJobDataA);
        CELLJobs_AnimatedRefJobDataA_iSize = 0;
        value9 = value7;
    }
    TESObjectCELL_KillQueuedAttachSystem();
}
}   // namespace ns_TESObjectCELL_KillSDM

// @f4 0x1403c31d0  shared/tesforms/world/TESObjectCELL.cpp:10404
namespace ns_TESObjectCELL_DetachHavokForReferences {
class TESObjectCELL;
// Callees at 0x1403c4720 and 0x140093a10, declared by their addresses.
void TESObjectCELL_CellRefLockEnter(void* self);
void* ExtraDataList_GetPrimitive(void* item);

// Walks the pointer array at offset 0x70 (element count at 0x80), releasing each live entry,
// then drops the spin lock stored at offset 0xc0.
void TESObjectCELL_DetachHavokForReferences(TESObjectCELL* self)
{
    uint8_t* base = (uint8_t*)self;
    TESObjectCELL_CellRefLockEnter(self);

    for (uint32_t i = 0; i < ((BSTArrayBase*)(base + 0x80))->size; ++i) {
        uint8_t* item = (uint8_t*)((void**)((BSTArrayHeapAllocator*)(base + 0x70))->data)[i];
        if (item == NULL) {
            continue;
        }

        _InterlockedIncrement((long*)(item + 0x28));

        uint8_t* pending = (item[0x1a] == 0x41) ? item : NULL;
        if (pending == NULL) {
            bool invoke = true;
            if (base[0x40] & 1) {
                invoke = false;
                if (ExtraDataList_GetPrimitive(*(void**)(item + 0x100)) != NULL) {
                    uint8_t* linked = *(uint8_t**)(item + 0xe0);
                    if (linked != NULL && linked[0x1a] == 0x1b) {
                        invoke = true;
                    }
                }
            }
            if (invoke) {
                void** vtbl = *(void***)item;
                ((void (*)(void*, uint32_t))vtbl[0x420 / sizeof(void*)])(item, 0);
            }
        }

        uint8_t* inner = item + 0x20;
        long previous = _InterlockedExchangeAdd((long*)(inner + 8), -1);
        if (((previous - 1) & 0x3ff) == 0) {
            void** vtbl = *(void***)inner;
            reinterpret_cast<TESObjectREFR*>(inner)->GetFormComponentType();
        }
    }

    BSSpinLock* lock = (BSSpinLock*)(base + 0xc0);
    lock->Unlock();
}
}   // namespace ns_TESObjectCELL_DetachHavokForReferences

// @f4 0x1403c32d0  shared/tesforms/world/TESObjectCELL.cpp:10422
namespace ns_TESObjectCELL_DetachHavokForActors {
// The intrusive reference count base at +0x20 of an entry.  src: reasoned name
class NiRefObject
{
public:
    virtual void Slot0();      // 0x00
    virtual void DeleteThis(); // 0x08

    uint32_t m_uiRefCount;     // 0x08

    void AddRef()
    {
        _InterlockedIncrement((long*)&m_uiRefCount);
    }

    void DecRef()
    {
        uint32_t uiNew = (uint32_t)_InterlockedExchangeAdd((long*)&m_uiRefCount, -1) - 1;
        if ((uiNew & 0x3FF) == 0)
            DeleteThis();
    }
};

// One entry in the array.  src: reasoned name
struct Entry
{
    void* m_pVtable;           // 0x00
    uint8_t m_auUnk008[0x12];
    uint8_t m_uiType;          // 0x1a
    uint8_t m_auUnk01B[0x05];
    NiRefObject m_kRef;           // 0x20
    uint8_t m_auUnk030[0xb0];
    void* m_pE0;               // 0xe0
    uint8_t m_auUnk0E8[0x18];
    void* m_p100;              // 0x100
};

// The owner of the array and its recursive lock.  src: reasoned name
struct TESObjectCELL
{
    uint8_t m_auUnk000[0x40];
    uint8_t m_uiFlags;         // 0x40
    uint8_t m_auUnk041[0x2f];
    Entry** ReferencesA_pBuffer;          // 0x70
    uint8_t m_auUnk078[0x08];
    uint32_t ReferencesA_iSize;        // 0x80
    uint8_t m_auUnk084[0x3c];
    uint32_t kSpinLock_OwningThread;   // 0xc0
    uint32_t kSpinLock_uiLockCount;    // 0xc4
    void DetachHavokForActors();
};

extern "C" void TESObjectCELL_CellRefLockEnter(void* pOwner);
extern "C" void* ExtraDataList_GetPrimitive(void* pObject);

// Processes the entries of type 0x41.  src: reasoned name
void TESObjectCELL::DetachHavokForActors()
{
    TESObjectCELL_CellRefLockEnter(this);
    for (uint32_t i = 0; i < ReferencesA_iSize; ++i)
    {
        Entry* pEntry = ReferencesA_pBuffer[i];
        if (pEntry == NULL)
            continue;
        pEntry->m_kRef.AddRef();
        Entry* pMatch = (pEntry->m_uiType == 0x41) ? pEntry : NULL;
        if (pMatch == NULL)
        {
            pEntry->m_kRef.DecRef();
            continue;
        }
        if ((m_uiFlags & 1) != 0)
        {
            if (ExtraDataList_GetPrimitive(pEntry->m_p100) == NULL)
            {
                pEntry->m_kRef.DecRef();
                continue;
            }
            Entry* pE0 = (Entry*)pEntry->m_pE0;
            if (pE0 == NULL || pE0->m_uiType != 0x1b)
            {
                pEntry->m_kRef.DecRef();
                continue;
            }
        }
        (*(void (**)(void*, uint32_t))((char*)*(void***)pEntry + 0x420))(pEntry, 0);
        pEntry->m_kRef.DecRef();
    }
    // Release the recursive lock.
    uint32_t uiOldCount = kSpinLock_uiLockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        kSpinLock_OwningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&kSpinLock_uiLockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&kSpinLock_uiLockCount);
    }
}
}   // namespace ns_TESObjectCELL_DetachHavokForActors

// @f4 0x1403c4460  shared/tesforms/world/TESObjectCELL.cpp:5787
namespace ns_TESObjectCELL_AttemptNearbyRoomAttach {
// src: PC_PDB_2019 0x1403c4460

class NiAVObject;
class HandleManager;
class TESObjectREFR;

template <int A, int B> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class H> class BSPointerHandle : public H {
public:
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class ExtraDataList {
public:
    TESObjectREFR* GetMultiBoundRef() const;
    BSSimpleList<RefHandle>* GetRoomLinkedPortalRefList();
    RefHandle GetPortalLinkedRoomRef(int aiIndex);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    char pad08[0x20 - 8];
    BSHandleRefObject kHandle;      // 0x20
    char pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;      // 0x100
    RefHandle GetHandle();
};

template <class T> class NiPointer {
public:
    void Release()
    {
        if (pObject)
            pObject->kHandle.DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const RefHandle& arHandle, NiPointer<T>& arPtr);
};

struct BSTObjectArenaScrapAlloc;

template <class K, class V, class E, class A, int N, int F> class BSTBTreePolicy {
public:
    bool SetAtImpl(const K& arKey, const V& arValue);
};

template <class T> class BSTScrapSet {
public:
    struct Entry;
    class Tree : public BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> {
    public:
        char pad[32];
    };
    bool SetAt(const T& arKey) { return Map.SetAtImpl(arKey, arKey); }
    Tree Map;
};

template <class T> __forceinline bool GetRefSmartPointer(const RefHandle& arHandle, NiPointer<T>& arPtr)
{
    arPtr.pObject = 0;
    return BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, arPtr);
}

class TESObjectCELL {
public:
    bool AttemptNearbyRoomAttach(TESObjectREFR* apRef, NiAVObject* apRef3D, BSTScrapSet<RefHandle>& arMultiboundsExamined, bool& arFoundRoom);
private:
    bool AttachObjectToRoom(TESObjectREFR* apRef, NiAVObject* apRef3D, TESObjectREFR* apRoom, bool& arFoundRoom, bool abFlag);
};

bool TESObjectCELL::AttemptNearbyRoomAttach(TESObjectREFR* apRef, NiAVObject* apRef3D, BSTScrapSet<RefHandle>& arMultiboundsExamined, bool& arFoundRoom)
{
    bool bAttached = false;
    TESObjectREFR* pMultiBound = apRef->pExtraList->GetMultiBoundRef();
    if (pMultiBound) {
        arMultiboundsExamined.SetAt(pMultiBound->GetHandle());
        bAttached = AttachObjectToRoom(apRef, apRef3D, pMultiBound, arFoundRoom, false);
        if (!bAttached) {
            BSSimpleList<RefHandle>* pList = pMultiBound->pExtraList->GetRoomLinkedPortalRefList();
            while (pList) {
                NiPointer<TESObjectREFR> spportalRef;
                GetRefSmartPointer(pList->m_item, spportalRef);
                if (spportalRef) {
                    for (unsigned int i = 0; i < 2 && !bAttached; ++i) {
                        NiPointer<TESObjectREFR> sptestRef;
                        GetRefSmartPointer(spportalRef->pExtraList->GetPortalLinkedRoomRef(i), sptestRef);
                        TESObjectREFR* pTest = sptestRef.pObject;
                        if (pTest) {
                            arMultiboundsExamined.SetAt(pTest->GetHandle());
                            bAttached = AttachObjectToRoom(apRef, apRef3D, pTest, arFoundRoom, bAttached);
                            pTest->kHandle.DecRefCount();
                        }
                    }
                }
                pList = pList->m_pkNext;
                spportalRef.Release();
            }
        }
    }
    return bAttached;
}
}   // namespace ns_TESObjectCELL_AttemptNearbyRoomAttach

// @f4 0x1403c4670  shared/tesforms/world/TESObjectCELL.cpp:5834
namespace ns_TESObjectCELL_AttemptMultiboundRefMapAttach {
class NiAVObject;
class TESObjectREFR;
// src: reasoned (lambda closure passed to the multibound table ForEach)
struct RefMapClosure {
    void* pExamined;
    bool* pForceRoomTest;
    bool* pFindMultibound;
    void** pRef;
    void** pRef3D;
    void* pCell;
    bool* pFound;
    bool* pFoundRoom;
    bool* pMultipleRoomTest;
};

struct TESObjectCELL {
    char pad0[0x40];
    unsigned short sCellFlags;
    char pad1[0xc8 - 0x42];
    char* pWorldSpace;
    char* pLoadedData;
    bool AttemptMultiboundRefMapAttach(void* apRef, void* apRef3D, bool aFindMultibound, bool aForceRoomTest, bool aMultipleRoomTest, void* arMultiboundsExamined, bool& arFoundRoom);
};

void BSTScatterTableBase_ForEachImpl_BSMultiBoundNode(void* table, RefMapClosure* fn);

bool TESObjectCELL::AttemptMultiboundRefMapAttach(void* apRef, void* apRef3D, bool aFindMultibound, bool aForceRoomTest, bool aMultipleRoomTest, void* arMultiboundsExamined, bool& arFoundRoom) {
    bool foundAttach = false;
    RefMapClosure c;
    c.pExamined = arMultiboundsExamined;
    c.pForceRoomTest = &aForceRoomTest;
    c.pFindMultibound = &aFindMultibound;
    c.pRef = &apRef;
    c.pRef3D = &apRef3D;
    c.pCell = this;
    c.pFound = &foundAttach;
    c.pFoundRoom = &arFoundRoom;
    c.pMultipleRoomTest = &aMultipleRoomTest;
    char* table;
    if (sCellFlags & 1)
        table = pLoadedData + 0x60;
    else
        table = *(char**)(pWorldSpace + 0x168);
    BSTScatterTableBase_ForEachImpl_BSMultiBoundNode(table + 8, &c);
    return foundAttach;
}
}   // namespace ns_TESObjectCELL_AttemptMultiboundRefMapAttach

// @f4 0x1403c4720  shared/tesforms/world/TESObjectCELL.cpp:1166
namespace ns_TESObjectCELL_CellRefLockEnter {
extern unsigned long (__stdcall *imp_GetCurrentThreadId)();
extern void (__stdcall *imp_Sleep)(unsigned long ms);

class Locker {
public:
    uint8_t pad[0xc0];
    uint32_t owner;
    long count;

    void Lock();
};

void Locker::Lock()
{
    uint32_t tid = imp_GetCurrentThreadId();
    if (owner == tid) {
        _InterlockedIncrement(&count);
        return;
    }
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&count, 1, 0) != 0) {
        unsigned long ms;
        if (spins < 10000) {
            ++spins;
            ms = 0;
        } else {
            ms = 1;
        }
        imp_Sleep(ms);
    }
    owner = tid;
    _mm_mfence();
}
}   // namespace ns_TESObjectCELL_CellRefLockEnter

// @f4 0x1403c47c0  shared/tesforms/world/TESObjectCELL.cpp:1172
class RecursiveLockOwner {
public:
    void ReleaseLock();

    uint8_t pad0[0xc0];
    uint32_t threadID;
    long lockValue;
};

void RecursiveLockOwner::ReleaseLock()
{
    long current = lockValue;
    long next = current - 1;
    if (next == 0) {
        threadID = (uint32_t)next;
        _mm_mfence();
        _InterlockedCompareExchange(&lockValue, next, current);
        return;
    }
    _InterlockedDecrement(&lockValue);
}

// @f4 0x1403c5080  shared/tesforms/world/TESObjectCELL.cpp:15832
namespace ns_TESObjectCELL_InitStatics {
// src: PC_PDB_2019 0x1403c5080
// Shared/TESForms/World/TESObjectCELL.cpp

class bhkWorld
{
public:
    virtual void Unused(); // vtable slot 0

    long m_refCount; // +0x08

    void IncRef() { _InterlockedIncrement(&m_refCount); }
};

class MemoryContext
{
public:
    explicit MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

extern "C"
{
    void CELLJobs_Init(); // CELLJobs::Init
    void BGSCombinedCellGeometryDB_InitSDM(); // BGSCombinedCellGeometryDB::InitSDM
    void TESObjectCELL_InitQueuedAttachSystem(); // TESObjectCELL::InitQueuedAttachSystem
    bhkWorld* TESObjectCELL_CreateWorld(NiPoint3* apCenter, void* apCell); // CreateWorld
    void SettingHandlerMap_SettingUpdated(void* apSetting);                       // SettingUpdated
    void* MemoryManager_Allocate(void* apManager, uint64_t aSize, unsigned int aAlign,
                        bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern float NiPoint3_ZERO;
    extern float NiPoint3_ZERO_y;
    extern float NiPoint3_ZERO_z;
    extern unsigned int TESObjectCELL_iNodeCullFlags;
    extern void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
    extern void* pExteriorCellSingleton;
    extern float real_45000000;
    extern char TESObjectCELL_fSeenDataUpdateRadius[]; // TESObjectCELL::fSeenDataUpdateRadius
}

inline void* AllocateMemory(uint64_t aSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, aSize, 0, false);
}

class TESObjectCELL
{
private:
    static void InitStatics();
};

void TESObjectCELL::InitStatics()
{
    MemoryContext context(0x67);

    CELLJobs_Init();
    BGSCombinedCellGeometryDB_InitSDM();
    TESObjectCELL_InitQueuedAttachSystem();

    NiPoint3 center;
    center.x = NiPoint3_ZERO;
    center.y = NiPoint3_ZERO_y;
    center.z = NiPoint3_ZERO_z;
    TESObjectCELL_iNodeCullFlags = 0;

    void* pMemory = AllocateMemory(8);
    if (pMemory)
    {
        bhkWorld* pWorld = TESObjectCELL_CreateWorld(&center, 0);
        BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS = pMemory;
        *(bhkWorld**)pMemory = pWorld;
        if (pWorld)
            pWorld->IncRef();
        pExteriorCellSingleton = pMemory;
    }
    else
    {
        pExteriorCellSingleton = 0;
    }

    if (*(float*)(TESObjectCELL_fSeenDataUpdateRadius + 8) > real_45000000)
    {
        *(unsigned int*)(TESObjectCELL_fSeenDataUpdateRadius + 8) = 0x45000000;
        SettingHandlerMap_SettingUpdated(TESObjectCELL_fSeenDataUpdateRadius);
    }
}
}   // namespace ns_TESObjectCELL_InitStatics

// @f4 0x1403c51b0  shared/tesforms/world/TESObjectCELL.cpp:15857
namespace ns_TESObjectCELL_KillStatics {
// addr: 0x1403c51b0
// src: reasoned; PC_PDB_2019 0x1403c51b0 (TESObjectCELL::KillStatics)

class bhkWorld;

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int DecRefCount() {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    long m_uiRefCount;
};

struct WorldHolder;
extern WorldHolder* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

struct MemoryManager;
void MemoryManager_Deallocate(MemoryManager* apManager, void* apMem, bool abAligned);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct StaticsHolder {
    NiRefObject* m_pObject;
    ~StaticsHolder()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
        BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS = 0;
    }
    void operator delete(void* apMem)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((MemoryManager*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((MemoryManager*)&MemoryManager_Instance_cbuffer, apMem, false);
    }
};

struct WorldHolder {
    bhkWorld* pWorld;
};

extern __declspec(thread) unsigned int etMemContextS;
extern StaticsHolder* pExteriorCellSingleton;

void FOIslandActivationListener_RemoveFromWorld(bhkWorld* apWorld);
void BGSCombinedCellGeometryDB_KillSDM();

struct ContextGuard {
    unsigned int saved;
    ContextGuard(unsigned int id) : saved(etMemContextS) { etMemContextS = id; }
    void Leave() { etMemContextS = saved; }
};

struct Unit {
    static void TESObjectCELL_KillStatics();
};

void Unit::TESObjectCELL_KillStatics()
{
    ContextGuard guard(0x67);
    FOIslandActivationListener_RemoveFromWorld(BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pWorld);
    BGSCombinedCellGeometryDB_KillSDM();
    delete pExteriorCellSingleton;
    guard.Leave();
    pExteriorCellSingleton = 0;
}
}   // namespace ns_TESObjectCELL_KillStatics

// @f4 0x1403c57e0  shared/tesforms/world/TESObjectCELL.cpp:10385
namespace ns_TESObjectCELL_DetachHavok_NiPointer {
extern "C" void* ExtraDataList_GetPrimitive(void* self);

struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flags40;
};

struct Cls_arg {
    void* vtable;
};

extern "C" void TESObjectCELL_DetachHavok_NiPointer(const TESObjectCELL* self, Cls_arg* arspRef)
{
    if (self->flags40 & 1) {
        void* vtable = arspRef->vtable;
        void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(vtable) + 0x100);
        void* r = ExtraDataList_GetPrimitive(p);
        if (r == nullptr) {
            return;
        }
        void* vtable2 = arspRef->vtable;
        void* q = *reinterpret_cast<void**>(static_cast<uint8_t*>(vtable2) + 0xe0);
        if (q == nullptr) {
            return;
        }
        if (*(static_cast<uint8_t*>(q) + 0x1a) != 0x1b) {
            return;
        }
    }
    void* vtable3 = arspRef->vtable;
    void** fn = *reinterpret_cast<void***>(vtable3);
    reinterpret_cast<void(*)(void*, int)>(fn[0x420 / 8])(vtable3, 0);
}
}   // namespace ns_TESObjectCELL_DetachHavok_NiPointer

// @f4 0x1403c5840  shared/tesforms/world/TESObjectCELL.cpp:12512
namespace ns_TESObjectCELL_ProcessAddonNodesForRefs {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual NiNode* IsNode();
};


struct LOADED_REF_DATA
{
    uint64_t HandleList;
    uint64_t m_spData3D;
    uint64_t pCurrentWaterType;
    uint64_t unk18;
    uint8_t bit0 : 1;
    bool hasAddonNodes : 1;
};

class TESObjectREFR
{
public:
    virtual void VFunc000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void VFunc005(); virtual void VFunc006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void VFunc050(); virtual void VFunc051();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void VFunc076(); virtual void VFunc077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void VFunc112(); virtual void VFunc113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void VFunc139();
    virtual NiAVObject* Get3D(); // +0x460

    static bool AddMasterParticleAddonNodes(NiNode* node, bool flag);
    static bool RemoveMasterParticleAddonNodes(NiNode* node);

    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
    BSHandleRefObject refHandle; // +0x20
    uint64_t ref30;
    uint64_t ref38;
    uint64_t ref40;
    uint64_t ref48;
    uint64_t ref50;
    uint64_t ref58;
    uint64_t ref60;
    uint64_t ref68;
    uint64_t ref70;
    uint64_t ref78;
    uint64_t ref80;
    uint64_t ref88;
    uint64_t ref90;
    uint64_t ref98;
    uint64_t refA0;
    uint64_t refA8;
    uint64_t refB0;
    uint64_t refB8;
    uint64_t refC0;
    uint64_t refC8;
    uint64_t refD0;
    uint64_t refD8;
    uint64_t refE0;
    uint64_t refE8;
    LOADED_REF_DATA* loadedData; // +0xF0
};

struct RefArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    TESObjectREFR* operator[](int32_t index) const
    {
        return static_cast<TESObjectREFR**>(allocator.data)[index];
    }
};

class ExtraDataList;
class INTERIOR_DATA;
class TESObjectLAND;
class NavMeshArray;
class TESObjectCELL
{
    uint64_t form00;
    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
    uint64_t fullName20;
    uint64_t fullName28;
    BSSpinLock GrassCreateLock;   // 0x30
    BSSpinLock GrassTaskLock;     // 0x38
    uint16_t sCellFlags;          // 0x40
    uint16_t sCellGameFlags;      // 0x42
    uint8_t cCellState;           // 0x44
    bool bAutoWaterLoaded;        // 0x45
    bool bCellDetached;           // 0x46
    ExtraDataList* spExtraList;            // 0x48
    INTERIOR_DATA* pCellData;              // 0x50
    TESObjectLAND* pCellLand;              // 0x58
    float fWaterHeight;           // 0x60
    NavMeshArray* pNavMeshes;             // 0x68
    RefArray ReferencesA;         // 0x70
    void* spAutoWater;            // 0x88
    uint64_t waterSet90;
    uint64_t waterSet98;
    uint64_t waterSetA0;
    uint64_t waterSetA8;
    uint64_t waterSetB0;
    uint64_t waterSetB8;
    BSSpinLock kSpinLock;         // 0xC0

    void CellRefLockEnter();
    void ProcessAddonNodesForRefs(bool abAttach);
};

// src: PC_PDB_2019 0x1403c5840
void TESObjectCELL::ProcessAddonNodesForRefs(bool abAttach)
{
    CellRefLockEnter();
    if (abAttach)
    {
        for (int32_t i = static_cast<int32_t>(ReferencesA.base.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* ref = ReferencesA[i];
            if (ref)
            {
                ref->refHandle.IncRefCount();
                if (ref->loadedData ? ref->loadedData->hasAddonNodes : false)
                {
                    if (ref->Get3D())
                    {
                        TESObjectREFR::AddMasterParticleAddonNodes(ref->Get3D()->IsNode(), false);
                    }
                }
                ref->refHandle.DecRefCount();
            }
        }
    }
    else
    {
        for (int32_t i = static_cast<int32_t>(ReferencesA.base.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* ref = ReferencesA[i];
            if (ref)
            {
                ref->refHandle.IncRefCount();
                if (ref->loadedData ? ref->loadedData->hasAddonNodes : false)
                {
                    if (ref->Get3D())
                    {
                        TESObjectREFR::RemoveMasterParticleAddonNodes(ref->Get3D()->IsNode());
                    }
                }
                ref->refHandle.DecRefCount();
            }
        }
    }
    kSpinLock.Unlock();
}
}   // namespace ns_TESObjectCELL_ProcessAddonNodesForRefs

// @f4 0x1403c5a20  shared/tesforms/world/TESObjectCELL.cpp:279
namespace ns_LOADED_CELL_DATA_ctor {
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <const uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    const uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the four maps (0xDEADBEEF).  src: PC_PDB_2019 (deadbeef)
extern const uint32_t BSTScatterTableKernel_deadbeef_BSPointerHandle_TESForm;
extern const uint32_t BSTScatterTableKernel_deadbeef_BSPointerHandle_NiNode;
extern const uint32_t BSTScatterTableKernel_deadbeef_BSPointerHandle_BSMultiBoundNode;
extern const uint32_t BSTScatterTableKernel_deadbeef_BSMultiBoundNode_BSPointerHandle;

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// A dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};
// A list of handles.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class T>
class BSSimpleList {
public:
    BSSimpleList() : kItem(0), pNext(0) {}
    T kItem;
    BSSimpleList* pNext;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};
// A resource handle.  src: PC_PDB_2019 (class name RHandleType); layout src: reasoned
class CombinedGeometryHandle {
public:
    CombinedGeometryHandle() : pEntry(0) {}
    void* pEntry;
};
// A value changed with atomic operations.  src: PC_PDB_2019 (class name)
template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue() : value(0) {}
    T value;
};
class NiNode;
class QueuedFile;
class BSPortalGraph;
class BGSEncounterZone;

// What a loaded cell keeps while it is loaded.  src: PC_PDB_2019 (struct, field names and types); the map and
// array element types are left out (src: reasoned)
struct LOADED_CELL_DATA {
    // src: PC_PDB_2019 (bound name)
    LOADED_CELL_DATA();

    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSPointerHandle_TESForm> EmittanceSourceRefMap;     // +00
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSPointerHandle_NiNode> EmittanceLightRefMap;      // +30
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSPointerHandle_BSMultiBoundNode> MultiboundRefMap;          // +60
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSMultiBoundNode_BSPointerHandle> RefMultiboundMap;          // +90
    BSTArray<NiPointer<NiNode> > PreCombinedA;            // +C0
    BSTArray<NiPointer<NiNode> > AttachedTransitionCellA; // +D8
    BSTArray<void*> AnimatedRefA;                         // +F0
    BSTArray<uint32_t> FlickeringLightA;                  // +108
    BSTArray<uint32_t> MovingRefs;                        // +120
    BSTArray<uint32_t> DecalRefsA;                        // +138
    BSTArray<uint32_t> SkyActorsA;                        // +150
    BSTArray<uint32_t> FlightAvoidAreasA;                 // +168
    BSReadWriteLock kWaterLock;                           // +180
    CombinedGeometryHandle hCombinedGeometry;             // +188
    NiPointer<QueuedFile> spCombinedGeometryTask;         // +190
    BSSimpleList<uint32_t> ActivatingRefs;                // +198
    BSSimpleList<uint32_t> WaterRefs;                     // +1A8
    NiPointer<BSPortalGraph> spPortalGraph;               // +1B8
    NiPointer<NiNode> spCell3D;                           // +1C0
    NiPointer<NiNode> spLightMarkerNode;                  // +1C8
    NiPointer<NiNode> spSoundMarkerNode;                  // +1D0
    NiPointer<NiNode> spMultiBoundNode;                   // +1D8
    NiPointer<NiNode> spCombinedObjects;                  // +1E0
    NiPointer<NiNode> spCombinedStaticCollision;          // +1E8
    BGSEncounterZone* pEncounterZone;                     // +1F0
    unsigned __int64 uiVisibleDistantFadeInTime;          // +1F8
    int iCriticalQueuedRefCount;                          // +200
    int iQueuedRefCount;                                  // +204
    int iQueuedDistantRefCount;                           // +208
    unsigned int RefsAttachedDelay;                       // +20C
    BSTAtomicValue<unsigned int> CombinedObjectsAttached; // +210
    bool bDecalsQueued;                                   // +214
    bool bRefsFullyLoaded;                                // +215
    bool bCombinedObjectsRegistered;                      // +216
    bool bGrassIsShown;                                   // +217
};

// Starts empty: no references, nothing loaded, grass shown.  src: PC_PDB_2019 0x1403c5a20
LOADED_CELL_DATA::LOADED_CELL_DATA() : pEncounterZone(0), uiVisibleDistantFadeInTime(0xffffffffffffffff),
    iCriticalQueuedRefCount(0), iQueuedRefCount(0), iQueuedDistantRefCount(0), bDecalsQueued(false),
    bRefsFullyLoaded(false), bCombinedObjectsRegistered(false), bGrassIsShown(true)
{
}
}   // namespace ns_LOADED_CELL_DATA_ctor

// @f4 0x1403c5cd0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_TESObjectCELL {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}

struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1403c5cd0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_TESObjectCELL

// @f4 0x1403c6730  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESObjectCELL {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpShape;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_TESObjectCELL(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query.shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESObjectCELL

// @f4 0x1403c6970  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_TESObjectCELL {
class hknpCollisionQueryCollector;
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};


// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};


struct hknpClosestPointsQuery {
    uint64_t m_filter;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t m_body;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*shape); iter.isValid(); iter.next()) {
        const hknpShapeInstance& instance = shape->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        queryChildToTarget.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransformf queryChildToWorld;
        SetMul(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), shape->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_TESObjectCELL

// @f4 0x1403c6cb0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESObjectCELL {
struct CollisionContext;
struct ShapeInfo;
struct ShapeTransform;
struct ClosestPointsCollector;

struct hknpShape
{
    void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t flags;
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
};

struct hknpClosestPointsQuery
{
    unsigned char queryFilter[0x20];
    hknpShape* m_shape;
};

void hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL(CollisionContext* context, const hknpClosestPointsQuery& query,
                   const ShapeInfo& queryInfo, const hknpShape* target,
                   const void* targetFilter, const ShapeInfo& targetInfo,
                   const ShapeTransform& queryToTarget, bool swapped, ClosestPointsCollector* collector);

void hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(CollisionContext* context, const hknpClosestPointsQuery& query,
                   const ShapeInfo& queryInfo, const hknpShape* target,
                   const void* targetFilter, const ShapeInfo& targetInfo,
                   const ShapeTransform& queryToTarget, bool swapped, ClosestPointsCollector* collector);

void hknpClosestPointFuncs_compoundVsCompound_TESObjectCELL(CollisionContext* queryContext, const hknpClosestPointsQuery& query,
                  const ShapeInfo& queryShapeInfo, const hknpShape* targetShape,
                  const void* targetShapeFilterData, const ShapeInfo& targetShapeInfo,
                  const ShapeTransform& queryToTarget, bool queryAndTargetSwapped, ClosestPointsCollector* collector)
{
    if (query.m_shape->m_numShapeKeyBits > targetShape->m_numShapeKeyBits)
        hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESObjectCELL

// @f4 0x1403c6d20  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_TESObjectCELL {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04
};

class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};

class hkcdVertex : public hkVector4f {
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}

class hknpCollisionQueryContext;

extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(e, *&hkMath_hkSse_floatHalf);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(*&hkMath_hkSse_floatThree, ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());
        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f b0; b0.setMul(curBToA.getColumn<0>(), queryVerts[0].getComponent<0>());
    hkVector4f b1; b1.setMul(curBToA.getColumn<1>(), queryVerts[0].getComponent<1>());
    hkVector4f b2; b2.setMul(curBToA.getColumn<2>(), queryVerts[0].getComponent<2>());
    hkVector4f p;
    p.setAdd(b0, b1);
    p.add(b2);
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            const __m128 sc = _mm_load_ps(reinterpret_cast<const float*>(&info.m_scale));
            const hkcdVertex cur = *src;
            hkVector4f v;
            v.m_quad = _mm_mul_ps(sc, cur.m_quad);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, cur);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x141544ed0
void hknpCastShapeFuncs_castShapeConvex_hknpStaticCompoundShape(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = queryToTarget;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput result;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, result);
            hkSimdFloat32 dist;
            dist.setSub(result.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(result.m_closestPointOnA, result.m_normalInA, radB);
            hitNormal.setNeg<4>(result.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot3(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(queryToTarget.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_TESObjectCELL
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1403c78f0  shared/tesforms/world/TESObjectCELL.cpp:426
namespace ns_ShouldUpdateFadeNode {
class NiTimeController;
class BSFadeNode;
class TESObjectREFR;

class NiObjectNET
{
public:
    NiTimeController* GetController(const NiRTTI* apRTTI) const;
};


class BSFadeNode : public NiObjectNET
{
public:
    uint8_t pad00[0x28];
    NiNode* pParent;                 // +0x28
    uint8_t pad30[0x108 - 0x30];
    uint64_t uiFlags;                // +0x108
    uint8_t pad110[0x1b0 - 0x110];
    int32_t iLastVisibleFrame;       // +0x1b0
    bool GetBit(unsigned int n) const { return ((uiFlags >> n) & 1) != 0; }
    bool GetBitU(unsigned int n) const { return static_cast<bool>((uiFlags >> n) & 1); }
    uint8_t GetBitB(unsigned int n) const { return static_cast<uint8_t>((uiFlags >> n) & 1); }

};

struct LOADED_REF_DATA
{
    uint8_t pad00[0x20];
    uint16_t iFlags;                // +0x20
    bool GetBit(unsigned int n) const { return ((iFlags >> n) & 1) != 0; }
    bool GetBitU(unsigned int n) const { return static_cast<bool>((iFlags >> n) & 1); }
    uint8_t GetBitB(unsigned int n) const { return static_cast<uint8_t>((iFlags >> n) & 1); }
};

class TESObjectREFR
{
public:
    virtual void unk000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void unk028(); virtual void unk030(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void unk190(); virtual void unk198(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void unk260(); virtual void unk268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void unk380(); virtual void unk388(); virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D();
    virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void unk458();
    virtual BSFadeNode* GetFadeNode() const;   // slot 0x460
    uint8_t pad08[0xf0 - 0x08];
    LOADED_REF_DATA* pLoadedData;   // +0xf0
    bool Has13A() const { return pLoadedData && pLoadedData->GetBit(13); }
    bool Has13B() const { return pLoadedData ? pLoadedData->GetBitU(13) : false; }
    bool Has13C() const { if (pLoadedData) return pLoadedData->GetBitB(13) != 0; return false; }
    bool Has13D() const { LOADED_REF_DATA* p = pLoadedData; return p != 0 && ((p->iFlags >> 13) & 1); }
};

class NiTimeController
{
public:
    uint8_t pad00[0x90];
    TESObjectREFR* pTarget;          // +0x90
};

extern int32_t BSFadeNode_iFadeCounter;
extern Main* appMain;
extern bool bUseAttachRefController_uValue_str;
extern NiRTTI BSAttachRefController_ms_RTTI;

// Q14: the game's last step re-enters this function through its full entry (a tail jump, prologue run again), not
// the loop the compiler makes from a call it can see is to itself; the same function declared once more under
// another scope gives that call. It is ShouldUpdateFadeNode, at this address.
namespace reenter { bool ShouldUpdateFadeNode_TESObjectREFR_BSFadeNode(TESObjectREFR const& arRef, BSFadeNode& arFadeNode); }

namespace {

// src: PC_PDB_2019 0x1403c78f0
bool ShouldUpdateFadeNode(TESObjectREFR const& arRef, BSFadeNode& arFadeNode)
{
    if (arFadeNode.GetBit(25) || arFadeNode.GetBit(28) || arFadeNode.iLastVisibleFrame >= BSFadeNode_iFadeCounter - 1
        || appMain->IsRoomVisible(arFadeNode.pParent))
        return true;

    if (arRef.Has13B() && bUseAttachRefController_uValue_str)
    {
        if (NiTimeController* controller = arFadeNode.GetController(&BSAttachRefController_ms_RTTI))
        {
            if (BSFadeNode* fadeNode = controller->pTarget->GetFadeNode())
                return reenter::ShouldUpdateFadeNode_TESObjectREFR_BSFadeNode(*controller->pTarget, *fadeNode);
        }
    }
    return false;
}

}
}   // namespace ns_ShouldUpdateFadeNode

// @f4 0x1403c79e0  shared/tesforms/world/TESObjectCELL.cpp:462
namespace ns_UpdateKeyframedPhysicsVelocities {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class TESObjectREFR;
class BSFadeNode;
class NiObjectNET;
class bhkNPCollisionObject;
class bhkAutoWorldMark;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (NiAVObject: its flags at 0x108; slot 6 is IsFadeNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI() const;
    virtual void* IsNode() const;
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();   // slot 6

    bool GetKeyframed() const { return ((uiFlags >> 14) & 1) != 0; }   // name assumed

    char cData08[0x108 - 8];
    uint64_t uiFlags;   // 0x108
};

// src: PC_PDB_2019 (BSXFlags: the flags at 0x18)
class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject) throw();

    char cExtraData[0x18];
    unsigned int uiFlags;   // 0x18
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject) throw();
    void UpdateBodyVelocities(NiAVObject* apObject, bhkAutoWorldMark* apWorldMark) throw();
}

// src: PC_PDB_2019 (LOADED_REF_DATA: its flags at 0x20)
struct LOADED_REF_DATA
{
    char cData00[0x20];
    unsigned short usFlags;   // 0x20

    bool GetFlag13() const { return ((usFlags >> 13) & 1) != 0; }   // name assumed
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the loaded data at 0xf0)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xf0 - 0x30];
    LOADED_REF_DATA* pLoadedData;         // 0xf0
};

extern bool bUseAttachRefController_uValue_str;   // a physics setting that turns on velocity updates for flagged references

namespace
{
    // Updates the physics body velocities of a keyframed fade node when its flags (or its reference) ask for it.
    // src: PC_PDB_2019 0x1403c79e0
    void UpdateKeyframedPhysicsVelocities(BSPointerHandle<TESObjectREFR> aHandle, NiAVObject* apNode)
    {
        if (apNode->GetKeyframed() && apNode->IsFadeNode())
        {
            NiPointer<TESObjectREFR> sphRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, sphRef);
            const bool bRefWants = sphRef && (sphRef->pLoadedData ? sphRef->pLoadedData->GetFlag13() : false) && bUseAttachRefController_uValue_str;
            BSXFlags* pFlags = BSXFlags::Find(reinterpret_cast<NiObjectNET*>(apNode));
            const unsigned int uiFlags = pFlags ? pFlags->uiFlags & 3 : 0;
            if ((uiFlags & 1) || bRefWants)
            {
                if ((uiFlags & 2) || bhkUtilFunctions::FindFirstCollisionObject(apNode))
                    bhkUtilFunctions::UpdateBodyVelocities(apNode, 0);
            }
        }
    }
}
}   // namespace ns_UpdateKeyframedPhysicsVelocities

// @f4 0x1403c7ae0  shared/tesforms/world/TESObjectCELL.cpp:492
namespace ns_QueueCellReference {
extern "C" bool TESObjectREFR_HasTemp3D(void* self);
extern "C" bool TESObjectCELL_CheckRefWants3D(void* self, void* refr);
extern "C" bool TESObjectREFR_Is3DHighPriority(void* refr);
extern "C" void ModelLoader_QueueReference(void* self, void* refr, uint32_t a, uint8_t b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ModelLoader;

extern "C" void QueueCellReference(void* apCell, void** arspRef, uint32_t aPriority, uint8_t aHighPriorityOnly)
{
    void* refr = *arspRef;
    void** vtbl = *reinterpret_cast<void***>(refr);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(refr);
    if (rax == nullptr || TESObjectREFR_HasTemp3D(*arspRef)) {
        if (TESObjectCELL_CheckRefWants3D(apCell, *arspRef)) {
            if (aHighPriorityOnly != 0) {
                if (!TESObjectREFR_Is3DHighPriority(*arspRef)) {
                    return;
                }
            }
            ModelLoader_QueueReference(BSTSingletonSDMBase_pinstanceS_ModelLoader, *arspRef, aPriority, 1);
        }
    } else {
        if (!TESObjectCELL_CheckRefWants3D(apCell, *arspRef)) {
            void* r = *arspRef;
            void** vt = *reinterpret_cast<void***>(r);
            reinterpret_cast<void(*)(void*, uint32_t, uint8_t)>(vt[0x88])(r, 0, 1);
        }
    }
}
}   // namespace ns_QueueCellReference

// @f4 0x1403c7b90  shared/tesforms/world/TESObjectCELL.cpp:560
namespace ns_CELLJobs_RunMPS {
extern "C" float Main_fFrameAnimTime;
extern "C" void* BSParticleSystemManager_spInstance;
extern "C" void BSParticleSystemManager_UpdateChild(void* a, void* b, uint32_t c);

extern "C" void CELLJobs_RunMPS(uint32_t apData)
{
    struct {
        float f00;
        uint32_t pad04;
        void* p08;
        uint64_t q10;
        uint32_t d18;
        uint32_t pad1c;
    } UpdateData;
    UpdateData.f00 = Main_fFrameAnimTime;
    UpdateData.p08 = nullptr;
    UpdateData.q10 = 1;
    UpdateData.d18 = 0;
    BSParticleSystemManager_UpdateChild(BSParticleSystemManager_spInstance, &UpdateData, apData);
}
}   // namespace ns_CELLJobs_RunMPS

// @f4 0x1403c7d00  shared/tesforms/world/TESObjectCELL.cpp:716
namespace ns_CELLJobs_SceneGraphUpdateJob {
struct Target;

struct Entry
{
    Target* target;   // 0x00
    uint32_t id;                // 0x08
    float value;                // 0x0C
    uint32_t flags;             // 0x10
    uint32_t pad14;
};

struct NiUpdateData
{
    float fTime;                // 0x00
    uint64_t pCamera;         // 0x08
    uint64_t flags;             // 0x10
    uint32_t FadeNodeDepth;         // 0x18
};

struct Handle
{
    void UpdateKeyframedPhysicsVelocities_BSPointerHandle_TESObjectREFR(Target* target);

    uint32_t id;
};

extern Entry* CELLJobs_AnimatedRefJobDataA;

void NiAVObject_UpdateSelected(Target* target, NiUpdateData* request);
void hknpBSWorld_DeferPhysicsCommands(bool enable);

void CELLJobs_SceneGraphUpdateJob(uint32_t index)
{
    Entry* entries = CELLJobs_AnimatedRefJobDataA;
    Entry& entry = entries[index];
    Target* target = entry.target;
    if (target)
    {
        NiUpdateData UpdateData;
        UpdateData.fTime = entry.value;
        UpdateData.pCamera = 0;
        UpdateData.flags = 0x202;
        UpdateData.FadeNodeDepth = 0;
        NiAVObject_UpdateSelected(target, &UpdateData);
        entry.flags = (uint32_t)UpdateData.flags & 0x30000;
        hknpBSWorld_DeferPhysicsCommands(true);
        Handle handle;
        handle.id = entry.id;
        handle.UpdateKeyframedPhysicsVelocities_BSPointerHandle_TESObjectREFR(target);
        hknpBSWorld_DeferPhysicsCommands(false);
    }
}
}   // namespace ns_CELLJobs_SceneGraphUpdateJob

// @f4 0x1403c7da0  shared/tesforms/world/TESObjectCELL.cpp:746
namespace ns_CELLJobs_UpdateAnimationJob {
struct AnimJobEntry
{
    void* pSceneGraphJob;
    uint32_t uiRefHandle;
    uint32_t uiPad0C;
    uint64_t uiPad10;
};

extern "C" AnimJobEntry* CELLJobs_AnimatedRefJobDataA;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t& arHandle, TESObjectREFR*& arRef);
extern "C" void TESObjectREFR_UpdateAnimation(TESObjectREFR* apRef);
extern "C" void CELLJobs_SceneGraphUpdateJob(void* apData);

namespace CELLJobs
{
    // src: PC_PDB_2019 0x1403c7da0
    void UpdateAnimationJob(void* apData)
    {
        uint32_t uiIndex = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apData));
        AnimJobEntry& rEntry = CELLJobs_AnimatedRefJobDataA[uiIndex];
        TESObjectREFR* spref = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(rEntry.uiRefHandle, spref);
        TESObjectREFR* pRef = spref;
        if (pRef)
        {
            TESObjectREFR_UpdateAnimation(pRef);
            if (rEntry.pSceneGraphJob)
            {
                CELLJobs_SceneGraphUpdateJob(apData);
            }
            pRef->DecRefCount();
        }
    }
}
}   // namespace ns_CELLJobs_UpdateAnimationJob

// @f4 0x1403c80b0  shared/tesforms/world/TESObjectCELL.cpp:954
namespace ns_CELLJobs_QueuePostRenderUpdate {
struct Local10;
struct RunAnimationsParams;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

struct RunAnimationsParams
{
	char pad00[0x4];
	float fElapsedTime;
	char pad08[0x8];
	unsigned __int64 pPostRenderJobList;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern __declspec(thread) unsigned int etMemContextS;
unsigned int CELLJobs_AddJobData(float, void*, unsigned __int64, unsigned int);
void CELLJobs_PostRenderUpdateJob();
void BSJobs_JobList_AddJob(unsigned __int64, void*, unsigned int, unsigned int);

void CELLJobs_QueuePostRenderUpdate(unsigned __int64 ap3D, const RunAnimationsParams& apArg1)
{
	Local10 kLocal10;
	unsigned int v0 = BSUntypedPointerHandle_21_5_hNull;
	unsigned int v1 = etMemContextS;
	etMemContextS = 0x67;
	float v2 = apArg1.fElapsedTime;
	kLocal10.u0 = v0;
	unsigned int addJobData = CELLJobs_AddJobData(v2, &kLocal10, ap3D, 0);
	BSJobs_JobList_AddJob(apArg1.pPostRenderJobList, CELLJobs_PostRenderUpdateJob, (unsigned int)addJobData, 0);
	etMemContextS = v1;
}
}   // namespace ns_CELLJobs_QueuePostRenderUpdate

// @f4 0x1403c8330  shared/tesforms/world/TESObjectCELL.cpp:999
// addr: 0x1403c8330
// src: reasoned from BSTArray layout and TLS memory context save/restore

extern __declspec(thread) unsigned int etMemContextS;
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
extern BSTArrayHeapAllocator CELLJobs_AnimatedRefJobDataA;
extern BSTArrayBase CELLJobs_AnimatedRefJobDataA_iSize;

void CELLJobs_Init()
{
    unsigned int saved = etMemContextS;
    etMemContextS = 0x3e;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&CELLJobs_AnimatedRefJobDataA);
    BSTArrayBase_SetAllocSize(&CELLJobs_AnimatedRefJobDataA_iSize, functor, CELLJobs_AnimatedRefJobDataA.capacity, 0x400, 0x18);
    etMemContextS = saved;
}

// @f4 0x1403c83b0  shared/tesforms/world/TESObjectCELL.cpp:1643
namespace ns_TESObjectCELL_lambda_e6907606_operator_call {
uint64_t TESForm_InitItem(uint64_t);

uint32_t TESObjectCELL_lambda_e6907606_operator_call(uint64_t self, uint64_t apRef)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apRef + 0x10);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return BSContainer::Continue;
    }
    TESForm_InitItem(apRef);
    *reinterpret_cast<uint32_t*>(apRef + 0x10) = (*reinterpret_cast<const uint32_t*>(apRef + 0x10) & 0xffdfffffu);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_e6907606_operator_call

// @f4 0x1403c83f0  shared/tesforms/world/TESObjectCELL.cpp:1652
namespace ns_TESObjectCELL_lambda_e6907606_helper_func_cdecl {
uint64_t TESForm_InitItem();

uint32_t TESObjectCELL_lambda_e6907606_helper_func_cdecl(uint64_t apRef)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apRef + 0x10);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return BSContainer::Continue;
    }
    TESForm_InitItem();
    *reinterpret_cast<uint32_t*>(apRef + 0x10) = (*reinterpret_cast<const uint32_t*>(apRef + 0x10) & 0xffdfffffu);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_e6907606_helper_func_cdecl

// @f4 0x1403c8430  shared/tesforms/world/TESObjectCELL.cpp:3949
namespace ns_TESObjectCELL_lambda_5848695d_operator_call {
uint64_t BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

uint32_t TESObjectCELL_lambda_5848695d_operator_call(uint64_t self, uint64_t arspNode)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspNode);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(value2, value1);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_5848695d_operator_call

// @f4 0x1403c8460  shared/tesforms/world/TESObjectCELL.cpp:3955
uint64_t BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

uint32_t TESObjectCELL_lambda_5848695d_helper_func_cdecl(uint64_t arspNode)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspNode);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(value2, value1);
    return 1;
}

// @f4 0x1403c84b0  shared/tesforms/world/TESObjectCELL.cpp:5034
extern "C" bool bhkNPCollisionObject_HasInstance(void* self);
extern "C" void* bhkNPCollisionObject_GetBody(void* self);

extern "C" int TESObjectCELL_lambda_5939b18c_operator_call(void** out, void* obj)
{
    if (obj != nullptr &&
        bhkNPCollisionObject_HasInstance(obj) &&
        bhkNPCollisionObject_GetBody(obj) != nullptr)
    {
        void* rax = bhkNPCollisionObject_GetBody(obj);
        uint32_t ecx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x44) & 0x7f;
        if (ecx == 0xb) {
            *reinterpret_cast<void**>(*out) = obj;
            return static_cast<int>(ecx - 0xa);
        }
    }
    return 0;
}

// @f4 0x1403c8550  shared/tesforms/world/TESObjectCELL.cpp:5147
namespace ns_TESObjectCELL_lambda_9d229b4f_operator_call {
struct Target
{
    char pad00[0x40];
    uint32_t flags;         // 0x40
    uint32_t pad44;
    void* owner;            // 0x48
    char pad50[0xd0 - 0x50];
    void* handle;           // 0xd0
};

void* ExtraDataList_GetbhkWorld(void* owner);
extern void** BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
bool TESObjectCELL_GetWaterHeightForLoadedData(void* a, void* handle, void* name, void* c, void* d, void* e);

class Closure
{
public:
    bool TESObjectCELL_lambda_9d229b4f_operator_call(Target* target);

    void* first;        // 0x00
    bool* result;       // 0x08
    void* third;        // 0x10
    void* fourth;       // 0x18
    void** fifth;       // 0x20
};

bool Closure::TESObjectCELL_lambda_9d229b4f_operator_call(Target* arCell)
{
    if (arCell != first && arCell->handle)
    {
        void* name;
        if (arCell->flags & 1)
            name = ExtraDataList_GetbhkWorld(arCell->owner);
        else
            name = *BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
        *result = TESObjectCELL_GetWaterHeightForLoadedData(first, arCell->handle, name, third, fourth, *fifth);
    }
    return !*result;
}
}   // namespace ns_TESObjectCELL_lambda_9d229b4f_operator_call

// @f4 0x1403c8600  shared/tesforms/world/TESObjectCELL.cpp:5374
namespace ns_AttachTo {
extern "C" void BSPortalGraph_DetachAlwaysRenderChild(void* a, void* b, void* c);
extern "C" void TESObjectCELL_QueueAttachChild(void* a, void* b, void* c);

extern "C" void AttachTo(void* apCell, void* apRef, void* apNewParent, NiAVObject* apChild, void* apPortalGraph)
{
    if (apChild->m_pkParent != apNewParent) {
        BSPortalGraph_DetachAlwaysRenderChild(apPortalGraph, apChild, apNewParent);
        TESObjectCELL_QueueAttachChild(apRef, apNewParent, nullptr);
    }
}
}   // namespace ns_AttachTo

// @f4 0x1403c8650  shared/tesforms/world/TESObjectCELL.cpp:5406
namespace ns_MoveToAlwaysRender {
struct Ref {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Arg {
    uint8_t pad0[0x28];
    void* field;
};

struct Inner {
    uint8_t pad0[0x128];
    void** items;
    uint8_t pad130[0x2];
    uint16_t count;
};

struct Mid {
    uint8_t pad0[0x1c0];
    Inner* inner;
};

struct Holder {
    uint8_t pad0[0xd0];
    Mid* mid;
    void MoveToAlwaysRender_TESObjectCELL_TESObjectREFR(Ref* ref, Arg* arg, void* other);
};

void BSPortalGraph_AttachAlwaysRenderChild(void* a, void* b);
void TESObjectCELL_QueueAttachChild(void* a, void* b, int c);

void Holder::MoveToAlwaysRender_TESObjectCELL_TESObjectREFR(Ref* apRef, Arg* apChild, void* apPortalGraph)
{
    Ref* checked = (apRef->type == 0x41) ? apRef : nullptr;
    if (!checked)
    {
        void* f = apChild->field;
        BSPortalGraph_AttachAlwaysRenderChild(apPortalGraph, apChild);
        if (f)
        {
            TESObjectCELL_QueueAttachChild(apRef, nullptr, 0);
        }
        return;
    }
    if (mid)
    {
        Inner* inner = mid->inner;
        if (inner)
        {
            if (0 < inner->count)
            {
                void* first = inner->items[0];
                if (first)
                {
                    TESObjectCELL_QueueAttachChild(apRef, first, 0);
                }
            }
        }
    }
}
}   // namespace ns_MoveToAlwaysRender

// @f4 0x1403c86f0  shared/tesforms/world/TESObjectCELL.cpp:5456
namespace ns_AttachToPortalInRoom {

class NiPlane {
public:
  NiPoint3 m_kNormal;
  float m_fConstant;
  NiPlane();
};

class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned int m_uiActivePlanes;
  unsigned int m_uiBasePlaneStates;
  NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
};

template <class T> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  T &GetAt(unsigned short usIndex) const { return m_pBase[usIndex]; }
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  char m_objectNET[0x20];
  NiNode *m_pkParent;      // 0x28
  char m_transforms[0x80]; // 0x30 m_kLocal, m_kWorld
  NiBound m_kWorldBound;   // 0xb0
  char m_rest[0x60];
  NiNode *GetParent() const { return m_pkParent; }
};

class NiNode : public NiAVObject {
public:
  NiTArray<NiAVObject *> m_kChildren; // 0x120
  NiAVObject *GetAt(unsigned int i) const {
    if (i < m_kChildren.GetSize())
      return m_kChildren.GetAt(i);
    return 0;
  }
};

template <class T> class NiTListItem {
public:
  NiTListItem *m_pkNext;
  NiTListItem *m_pkPrev;
  T m_element;
};
typedef void *NiTListIterator;

template <class T> class NiTPointerList {
public:
  NiTListItem<T> *m_pkHead;
  NiTListItem<T> *m_pkTail;
  unsigned int m_uiCount;
  unsigned int GetSize() const { return m_uiCount; }
  NiTListIterator GetHeadPos() const { return m_pkHead; }
  T GetNext(NiTListIterator &kPos) const {
    const T &element = static_cast<NiTListItem<T> *>(kPos)->m_element;
    kPos = static_cast<NiTListItem<T> *>(kPos)->m_pkNext;
    return element;
  }
};

class BSOcclusionPlane {
public:
  char m_occlusionPlane[0x130];
  bool TestIntersection(const NiBound &aBound);
};

class BSPortal : public BSOcclusionPlane {
public:
  class BSMultiBoundRoom *pMultiBoundRoom[2]; // 0x130
  NiNode *spSharedGeometry;                   // 0x140 (NiPointer<BSPortalSharedNode>)
};

class BSMultiBoundRoom;
class BSMultiBoundNode : public NiNode {
public:
  struct Methods {
    void *inherited[67];
    BSMultiBoundRoom *(*GetMultiBoundRoom)(BSMultiBoundNode *); // slot 67 (+0x218)
  };
  char m_multiBound[0x150 - sizeof(NiNode)];
  BSMultiBoundRoom *GetMultiBoundRoom() { return (*reinterpret_cast<Methods **>(this))->GetMultiBoundRoom(this); }
};

class BSMultiBoundRoom : public BSMultiBoundNode {
public:
  NiTPointerList<BSPortal *> lPortalList; // 0x150
};

class BSPortalGraph {
public:
  void AttachAlwaysRenderChild(NiAVObject *pkChild);
  void DetachAlwaysRenderChild(NiAVObject *pkChild);
};

struct LOADED_CELL_DATA {
  char m_maps[0x1c0];
  NiNode *spCell3D; // 0x1c0 (NiPointer<NiNode>)
};

class TESObjectCELL : public TESForm {
public:
  char m_cellData[0xd0 - sizeof(TESForm)];
  LOADED_CELL_DATA *pLoadedData; // 0xd0
  NiNode *ActorNode() const;
  NiNode *DynamicNode() const;
  static void QueueAttachChild(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest);
};

// Clears the reference's multibound before choosing its new parent.
extern void TESObjectREFR_SetMultiBoundRef(TESObjectREFR *self, TESObjectREFR *apRef);

static inline Actor *AsActor(TESObjectREFR *apRef) {
  return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0; // ACHR
}

// src: PC_PDB_2019 0x1403c86f0
bool AttachToPortalInRoom(TESObjectCELL *const apCell, BSMultiBoundNode *const apRoomNode,
                          TESObjectREFR *const apRef, NiAVObject *const apChild,
                          BSPortalGraph *const apPortalGraph) {
  bool bAttached = false;
  bool bFoundPortal = false;
  BSMultiBoundRoom *pRoom = apRoomNode->GetMultiBoundRoom();
  NiTPointerList<BSPortal *> &portals = pRoom->lPortalList;
  if (portals.GetSize() > 0) {
    NiFrustumPlanes boxPlanes;
    NiTListIterator kPos = portals.GetHeadPos();
    BSPortal *pFirstPortal = 0;
    bool bIsActor = AsActor(apRef) != 0;
    while (kPos && !bAttached) {
      BSPortal *pPortal = portals.GetNext(kPos);
      if (pPortal && pPortal->TestIntersection(apChild->m_kWorldBound)) {
        TESObjectREFR_SetMultiBoundRef(apRef, 0);
        if (!bFoundPortal) {
          pFirstPortal = pPortal;
          bFoundPortal = true;
        } else {
          NiNode *pParent = apChild->GetParent();
          bAttached = true;
          if ((!bIsActor && pParent != apCell->DynamicNode()) || (bIsActor && pParent != apCell->ActorNode())) {
            if (!AsActor(apRef)) {
              apPortalGraph->AttachAlwaysRenderChild(apChild);
              if (pParent)
                TESObjectCELL::QueueAttachChild(apRef, 0, false);
            } else {
              NiNode *pCell3D = apCell->pLoadedData ? apCell->pLoadedData->spCell3D : 0;
              if (pCell3D) {
                NiNode *pNode = static_cast<NiNode *>(pCell3D->GetAt(0));
                if (pNode)
                  TESObjectCELL::QueueAttachChild(apRef, pNode, false);
              }
            }
          }
        }
      }
    }
    if (bFoundPortal && !bAttached) {
      NiNode *pPortalNode = pFirstPortal->spSharedGeometry;
      if (apChild->GetParent() != pPortalNode) {
        apPortalGraph->DetachAlwaysRenderChild(apChild);
        TESObjectCELL::QueueAttachChild(apRef, pPortalNode, false);
      }
    }
  }
  if (!bFoundPortal && apChild->GetParent() != apRoomNode) {
    apPortalGraph->DetachAlwaysRenderChild(apChild);
    TESObjectCELL::QueueAttachChild(apRef, apRoomNode, false);
  }
  return bAttached;
}
}   // namespace ns_AttachToPortalInRoom

// @f4 0x1403c88f0  shared/tesforms/world/TESObjectCELL.cpp:5546
uint64_t TESObjectREFR_QBoundInsideMultibound(uint64_t, uint64_t);

bool CheckRefAgainstBound(uint64_t apRef, uint64_t aspBoundRef, uint64_t aspBoundNode)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aspBoundNode);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x140);
    if (!(value2 == 0)) {
        const uint64_t callResult1 = TESObjectREFR_QBoundInsideMultibound(apRef, value2);
        return static_cast<uint8_t>(callResult1) != 0;
    }
    return static_cast<bool>(0);
}

// @f4 0x1403c8920  shared/tesforms/world/TESObjectCELL.cpp:5599
namespace ns_AttemptPortalListAttach {
class NiNode;
class TESObjectCELL;
class TESWorldSpace;
class BSPortal;
class BSPortalGraph;
class BSMultiBoundRoom;
struct LOADED_CELL_DATA;
class NiCollisionObject;


class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();

    unsigned char unk010[0x18];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();

    void* m_kChildrenVftable;
    NiAVObject** m_pChildrenBase;
    unsigned short m_usChildrenMaxSize;
    unsigned short m_usChildrenSize;
    unsigned short m_usChildrenESize;
    unsigned short m_usChildrenGrowBy;
    unsigned char unk138[0x8];

    unsigned int GetArrayCount() const { return m_usChildrenSize; }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_pChildrenBase[auiIndex]; }
};

typedef void* NiTListIterator;

template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T GetNext(NiTListIterator& kPos) const
    {
        // Q14: binding m_element by reference before advancing kPos matches the dead lea [rbx+0x10]
        // and argument-move order emitted by the original NiTPointerListBase::GetNext.
        const T& element = static_cast<NiTListItem<T>*>(kPos)->m_element;
        kPos = static_cast<NiTListItem<T>*>(kPos)->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

class BSOcclusionPlane : public NiRefObject
{
public:
    virtual ~BSOcclusionPlane();

    bool TestIntersection(const NiBound& aBound);

private:
    unsigned char unk010[0x120];
};

class BSPortal : public BSOcclusionPlane
{
public:
    BSMultiBoundRoom* pMultiBoundRoom[2];
    NiNode* spSharedGeometry;
};

class BSPortalGraph : public NiRefObject
{
public:
    virtual ~BSPortalGraph();

    void DetachAlwaysRenderChild(NiAVObject* pkChild);

    unsigned char unk010[0x18];
    NiTPointerList<BSPortal*> lPortalList;
    unsigned char unk040[0x88];
};

struct LOADED_CELL_DATA
{
    unsigned char unk000[0x1b8];
    BSPortalGraph* spPortalGraph;
    NiNode* spCell3D;
    unsigned char unk1c8[0x50];
};

class TESWorldSpace
{
public:
    BSPortalGraph* GetPortalGraph();
};

class TESObjectCELL : public TESForm
{
public:
    enum CELL_CULL_NODE
    {
        CCN_ACTOR = 0,
        CCN_MARKER = 1,
        CCN_LAND = 2,
        CCN_STATIC = 3,
        CCN_DYNAMIC = 4,
        CCN_OCCLUSION_PLANE = 5,
        CCN_PORTAL = 6,
        CCN_MULTIBOUND = 7,
        CCN_COLLISION = 8,
        CCN_LIGHT_MARKER = 9,
        CCN_SOUND_MARKER = 10,
        CCN_WATER = 11,
        NUM_CCN = 12
    };

    unsigned char unk020[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned char unk042[0x86];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unk0d8[0x18];

    static void QueueAttachChild(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest);
};

namespace
{
void MoveToAlwaysRender(TESObjectCELL* const apCell, TESObjectREFR* const apRef, NiAVObject* const apChild,
                        BSPortalGraph* const apPortalGraph);

// src: PC_PDB_2019 0x1403c8920
bool AttemptPortalListAttach(TESObjectCELL* const apCell, TESObjectREFR* const apRef, NiAVObject* const apChild)
{
    BSPortalGraph* apPortalGraph;
    if (apCell->pLoadedData && apCell->pLoadedData->spPortalGraph)
        apPortalGraph = apCell->pLoadedData->spPortalGraph;
    else if ((apCell->sCellFlags & 1) == 0 && apCell->pWorldSpace)
        apPortalGraph = apCell->pWorldSpace->GetPortalGraph();
    else
        apPortalGraph = 0;

    NiTListIterator kPos = apPortalGraph->lPortalList.GetHeadPos();
    bool bFoundSecond = false;
    // Q14: taking the world bound reference before the loop hoists lea [r12+0xb0] and matches register allocation.
    const NiBound& kWorldBound = apChild->m_kWorldBound;
    BSPortal* apFirstPortal = 0;
    if (kPos)
    {
        do
        {
            if (bFoundSecond)
                break;
            BSPortal* apPortal = apPortalGraph->lPortalList.GetNext(kPos);
            if (apPortal->TestIntersection(kWorldBound))
            {
                if (!apFirstPortal)
                    apFirstPortal = apPortal;
                else
                    bFoundSecond = true;
            }
        } while (kPos);
    }

    bool bAttached = false;
    if (bFoundSecond)
    {
        NiAVObject* apCellNode;
        if (apCell->pLoadedData && apCell->pLoadedData->spCell3D &&
            TESObjectCELL::CCN_DYNAMIC < apCell->pLoadedData->spCell3D->GetArrayCount())
            apCellNode = apCell->pLoadedData->spCell3D->GetAt(TESObjectCELL::CCN_DYNAMIC);
        else
            apCellNode = 0;

        if (apChild->m_pkParent == apCellNode)
            bAttached = true;
        else
        {
            // Q14: ternary null-check mirrors inline AsActor() (kFormType_ACHR = 0x41) to produce cmove+test.
            TESObjectREFR* apActorRef = apRef->cFormType == 0x41 ? apRef : 0;
            if (!apActorRef)
                MoveToAlwaysRender(apCell, apRef, apChild, apPortalGraph);
            bAttached = true;
        }
    }
    else if (apFirstPortal)
    {
        NiNode* apPortalNode = apFirstPortal->spSharedGeometry;
        if (apChild->m_pkParent == apPortalNode)
            bAttached = true;
        else
        {
            apPortalGraph->DetachAlwaysRenderChild(apChild);
            TESObjectCELL::QueueAttachChild(apRef, apPortalNode, false);
            bAttached = true;
        }
    }
    return bAttached;
}
}
}   // namespace ns_AttemptPortalListAttach

// @f4 0x1403c8df0  shared/tesforms/world/TESObjectCELL.cpp:6551
extern void* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
void DynamicNavmesh_ApplyActivePrecutsToNavmesh(void*);

int TESObjectCELL_lambda_d93f6496_operator_call()
{
    DynamicNavmesh_ApplyActivePrecutsToNavmesh(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh);
    return 1;
}

// @f4 0x1403c8e10  shared/tesforms/world/TESObjectCELL.cpp:6554
namespace ns_TESObjectCELL_lambda_d93f6496_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
void DynamicNavmesh_ApplyActivePrecutsToNavmesh(void*, void*);

int TESObjectCELL_lambda_d93f6496_helper_func_cdecl(void* arspNavmesh)
{
    DynamicNavmesh_ApplyActivePrecutsToNavmesh(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh, arspNavmesh);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_d93f6496_helper_func_cdecl

// @f4 0x1403c92a0  shared/tesforms/world/TESObjectCELL.cpp:7840
// src: reasoned name (unknown) - element activation dispatch

struct Obj;

struct VTable
{
    void* slots[0xB1];                      // +0x000 .. +0x587
    void (*fn588)(Obj* self, bool flag);    // +0x588
};

struct Obj
{
    VTable* vtbl;                 // +0x000
    uint8_t pad1[0x1A - 8];
    uint8_t type;                 // +0x01A
    uint8_t pad2[0xE0 - 0x1B];
    Obj*    other;                // +0x0E0
    uint8_t pad3[0x478 - 0x0E8];
    int32_t field478;             // +0x478
};

void TESObjectREFR_InitFromLeveledItemBase(Obj* a1, uint32_t a2);
bool TESObjectREFR_GetRefRespawns(Obj* self);
bool TESObjectREFR_HasNonStartsEnabledAlias(Obj* self);
bool Actor_ShouldActorReset(Obj* self, int32_t which, bool flag);
void Actor_RecalcLeveledActor(Obj* self, int32_t idx);

void TESObjectCELL_lambda_a53cbaf1_operator_call(int32_t* self, Obj* arRef)
{
    int32_t kind = arRef->other->type;

    if (kind == 0x1F || kind == 0x2A)
    {
        arRef->vtbl->fn588(arRef, TESObjectREFR_GetRefRespawns(arRef) == 0);
        return;
    }
    if (kind != 0x2D)
    {
        TESObjectREFR_InitFromLeveledItemBase(arRef, kind);
        return;
    }

    Obj* target = (arRef->type == 0x41) ? arRef : 0;
    if (target->field478 != 0)
    {
        if (!Actor_ShouldActorReset(target, *self, true))
            return;
    }
    if (TESObjectREFR_HasNonStartsEnabledAlias(target))
        return;

    Actor_RecalcLeveledActor(target, -1);
    target->vtbl->fn588(target, TESObjectREFR_GetRefRespawns(target) == 0);
}

// @f4 0x1403c93b0  shared/tesforms/world/TESObjectCELL.cpp:8769
namespace ns_RefUnloadHelper {
class TESObjectREFR
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Notify();                  // 0x5e0 (index 188)
    virtual void Slot189();
    virtual void Slot190();
    virtual void Detach(uint32_t flags);     // 0x5f8 (index 191)
};

struct BGSSaveLoadGame
{
    char pad00[0x360];
    uint32_t iGlobalFlags;
};

bool BGSSaveLoadGame_GetOldChange(BGSSaveLoadGame* world, TESObjectREFR* object, uint32_t mode);
void BGSSaveLoadGame_UnloadForm(BGSSaveLoadGame* world, TESObjectREFR* object, uint32_t mode);
bool TESObjectREFR_MoveToEditorLocation(TESObjectREFR* object, void* arg, uint32_t mode);
void* TESObjectREFR_GetHandle(TESObjectREFR* object, void* out);
void DeferredDeleter_Add_BSPointerHandle(void* value);

extern BGSSaveLoadGame* pSaveLoadGame;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

void RefUnloadHelper(TESObjectREFR* object, void* apCell)
{
    object->Notify();
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, object, 0);
    bool handled = false;
    if (bool(pSaveLoadGame->iGlobalFlags >> 1 & 1))
    {
        if (BGSSaveLoadGame_GetOldChange(pSaveLoadGame, object, 8))
            handled = TESObjectREFR_MoveToEditorLocation(object, apCell, 0);
    }
    if (!handled && object != TESObjectREFR_pPlayerRefr)
    {
        object->Detach(0);
        char buffer[8];
        DeferredDeleter_Add_BSPointerHandle(TESObjectREFR_GetHandle(object, buffer));
    }
}
}   // namespace ns_RefUnloadHelper

// @f4 0x1403c9460  shared/tesforms/world/TESObjectCELL.cpp:8832
namespace ns_TESObjectCELL_lambda_b592087f_operator_call {
extern "C" void* BSTObjectArena_Reserve_TESObjectREFR_64(void* self);

struct TESObjectCELL_lambda_b592087f_operator_call_Struct {
    void* unk00;
};

struct TESObjectCELL_lambda_b592087f_operator_call_Ref {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    volatile long refCount;
};

extern "C" int TESObjectCELL_lambda_b592087f_operator_call(TESObjectCELL_lambda_b592087f_operator_call_Struct* self, void* apRef)
{
    void* result = BSTObjectArena_Reserve_TESObjectREFR_64(self->unk00);
    if (result != nullptr) {
        *reinterpret_cast<void**>(result) = apRef;
        if (apRef != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<TESObjectCELL_lambda_b592087f_operator_call_Ref*>(apRef)->refCount);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_b592087f_operator_call

// @f4 0x1403c94b0  shared/tesforms/world/TESObjectCELL.cpp:8845
namespace ns_TESObjectCELL_lambda_0a52b60d_operator_call {
class AIProcess;
struct Actor
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    volatile long refCount;
    uint8_t unk2C[0x2D4];
    AIProcess* pCurrentProcess;
};

struct Settings
{
    uint8_t unk000[0x360];
    uint32_t flags;
};

struct GameConfig
{
    uint8_t unk000[0x100D];
    uint8_t allowAttach;
};

struct Owner
{
    void* item;
};

struct RefPtr
{
    Actor* object;
};

extern Settings* pSaveLoadGame;
extern GameConfig* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

bool TESObjectREFR_GetRefPersists(Actor* object);
Actor* TESForm_GetFile(Actor* object, int32_t index);
bool TESFile_GetMaster(Actor* object);
RefPtr* BSTObjectArena_Reserve_TESObjectREFR_64(void* item);
void Actor_MovetoLow(Actor* object, bool enable);

int32_t TESObjectCELL_lambda_0a52b60d_operator_call(Owner* owner, Actor** spref, uint8_t* abRemove)
{
    int32_t value = (*spref != 0 && !TESObjectREFR_GetRefPersists(*spref)
        && (TESForm_GetFile(*spref, -1) == 0
            || TESFile_GetMaster(TESForm_GetFile(*spref, -1)))) ? 1 : 0;
    *abRemove = (uint8_t)value;
    if (*abRemove)
    {
        Actor* found = *spref;
        Actor* form = found->cFormType == 0x41 ? found : 0;
        bool blocked = (pSaveLoadGame->flags >> 1) & 1;
        if (form != 0 && form->pCurrentProcess != 0
            && !blocked
            && BSTSingletonSDMBase_pinstanceS_TESDataHandler->allowAttach == 0)
        {
            Actor_MovetoLow(form, true);
            *abRemove = TESObjectREFR_GetRefPersists(form) ? 0 : 1;
        }
        if (*abRemove)
        {
            RefPtr* target = BSTObjectArena_Reserve_TESObjectREFR_64(owner->item);
            if (target != 0)
            {
                target->object = *spref;
                Actor* object = *spref;
                if (object != 0)
                    _InterlockedIncrement(&object->refCount);
                target->object = object;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_0a52b60d_operator_call

// @f4 0x1403c95c0  shared/tesforms/world/TESObjectCELL.cpp:9973
namespace ns_ResetParticleUpdates {
// addr: 0x1403c95c0
// src: reasoned from disassembly
extern "C" void BSParticleSystemManager_FlushAddQueue(void* mgr);
struct ParticleEvent { float f; unsigned long long a; unsigned long long b; unsigned int c; };
struct Saved { unsigned int old; };
extern void* BSParticleSystemManager_spInstance;
extern __declspec(thread) unsigned int etMemContextS;
void ResetParticleUpdates() {
    Saved s; s.old = etMemContextS;
    etMemContextS = 0x3e;
    if (BSParticleSystemManager_spInstance) {
        BSParticleSystemManager_FlushAddQueue(BSParticleSystemManager_spInstance);
        ParticleEvent data;
        data.a = 0; data.b = 0; data.c = 0; data.f = 0.0f;
        (*(void(***)(void*, void*))BSParticleSystemManager_spInstance)[0x210/8](BSParticleSystemManager_spInstance, &data);
    }
    etMemContextS = s.old;
}
}   // namespace ns_ResetParticleUpdates

// @f4 0x1403c9660  shared/tesforms/world/TESObjectCELL.cpp:10368
namespace ns_TESObjectCELL_lambda_6fc55f35_operator_call {
extern "C" void BSPortalGraph_AttachQAlwaysRenderChild(void* a, void* b);
extern "C" void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

struct RefCounted {
    void** vtable;
    long refCount;
};

extern "C" int TESObjectCELL_lambda_6fc55f35_operator_call(void** self, RefCounted** aspNode)
{
    RefCounted* obj = *aspNode;
    if (obj != nullptr) {
        BSPortalGraph_AttachQAlwaysRenderChild(*self, obj);
        BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, *aspNode);
    }
    RefCounted* p = *aspNode;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = p->vtable;
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(p);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_6fc55f35_operator_call

// @f4 0x1403c96c0  shared/tesforms/world/TESObjectCELL.cpp:10661
namespace ns_TESObjectCELL_lambda_f046df7c_operator_call {
extern "C" void BSPortalGraph_DetachQAlwaysRenderChild(void* a, void* b);
extern "C" void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

struct RefCounted {
    void** vtable;
    long refCount;
};

extern "C" int TESObjectCELL_lambda_f046df7c_operator_call(void** self, RefCounted** aspNode)
{
    RefCounted* obj = *aspNode;
    if (obj != nullptr) {
        BSPortalGraph_DetachQAlwaysRenderChild(*self, obj);
        BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, *aspNode);
    }
    RefCounted* p = *aspNode;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = p->vtable;
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(p);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_f046df7c_operator_call

// @f4 0x1403c9a60  shared/tesforms/world/TESObjectCELL.cpp:10885
namespace ns_TESObjectCELL_lambda_7da93d17_operator_call {
extern unsigned char g_vectorfConstants_2_m128_f32_0[];
void bhkNPCollisionObject_SetVelocity(void*, void*, void*);

int TESObjectCELL_lambda_7da93d17_operator_call(void* apArg1, void* apColObj)
{
    bhkNPCollisionObject_SetVelocity(apColObj, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_7da93d17_operator_call

// @f4 0x1403c9a90  shared/tesforms/world/TESObjectCELL.cpp:10885
namespace ns_TESObjectCELL_lambda_7da93d17_helper_func_cdecl {
extern unsigned char g_vectorfConstants_2_m128_f32_0[];
void bhkNPCollisionObject_SetVelocity(void*, void*, void*);

int TESObjectCELL_lambda_7da93d17_helper_func_cdecl(void* apColObj)
{
    bhkNPCollisionObject_SetVelocity(apColObj, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_7da93d17_helper_func_cdecl

// @f4 0x1403c9c90  shared/tesforms/world/TESObjectCELL.cpp:10993
namespace ns_TESObjectCELL_lambda_756b4062_operator_call {
extern "C" void CELLJobs_Queue3D(void* self, void* a, bool flag);

struct Cls {
    uint8_t unk00[0x110];
    void* ptr110;
};

extern "C" int TESObjectCELL_lambda_756b4062_operator_call(void* self, Cls* apObject)
{
    void* p = apObject->ptr110;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn)(void*);
        void* r = reinterpret_cast<Fn>(vt[0x5b0 / 8])(p);
        if (r != nullptr) {
            return BSContainer::Continue;
        }
    }
    CELLJobs_Queue3D(apObject, *reinterpret_cast<void**>(self), true);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_756b4062_operator_call

// @f4 0x1403c9cf0  shared/tesforms/world/TESObjectCELL.cpp:11017
namespace ns_TESObjectCELL_lambda_acd994bc_operator_call {
struct NiAVObject;
// addr: 0x1403c9cf0
// src: reasoned

struct NiRTTI;
struct NiObjectNET;
struct RunAnimationsParams;

struct BSPointerHandle {
    uint32_t handle;
    BSPointerHandle() : handle(0) {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};

extern NiRTTI BSAttachRefController_ms_RTTI;
extern "C" void* NiObjectNET_GetController(const NiObjectNET* self, const NiRTTI* rtti);
extern "C" int32_t CELLJobs_QueueRef(BSPointerHandle refHandle, const RunAnimationsParams& params);

struct NiTimeController {
    uint8_t unk00[0x90];
    struct NiAVObject* targetObject;
};

struct NiObjectNET {
    uint8_t unk00[0x10];
};

struct CollisionObject {
    uint8_t unk00[0x20];
    uint16_t flags;

    bool HasFlagBit13() const {
        return ((uint8_t)(flags >> 13) & 1) != 0;
    }
};

struct NiAVObjectVtable {
    uint8_t pad[0x460];
    NiObjectNET* (*getControllerTarget)(NiAVObject*);
};

struct NiAVObject {
    NiAVObjectVtable* vtable;
    uint8_t unk08[0xe8];
    CollisionObject* collisionObject;
};

struct RefHandleData {
    BSPointerHandle handle;
    int32_t queuedResult;
};

struct AttachedRefData {
    RefHandleData* refData;
    NiAVObject* object;
};

struct RunAnimVisitor {
    const RunAnimationsParams* params;

    int32_t TESObjectCELL_lambda_acd994bc_operator_call(AttachedRefData* data, uint8_t* outFlag) const;
};

int32_t RunAnimVisitor::TESObjectCELL_lambda_acd994bc_operator_call(AttachedRefData* data, uint8_t* arRemove) const {
    *arRemove = 1;
    NiAVObject* obj = data->object;
    bool useController = false;
    if (obj->collisionObject) {
        useController = obj->collisionObject->HasFlagBit13();
    }
    if (useController) {
        NiObjectNET* target = obj->vtable->getControllerTarget(obj);
        NiTimeController* controller = static_cast<NiTimeController*>(NiObjectNET_GetController(target, &BSAttachRefController_ms_RTTI));
        if (controller) {
            data->object = controller->targetObject;
            *arRemove = 0;
            return BSContainer::Continue;
        }
    } else {
        data->refData->queuedResult = CELLJobs_QueueRef(data->refData->handle, *params);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_acd994bc_operator_call

// @f4 0x1403c9db0  shared/tesforms/world/TESObjectCELL.cpp:11051
namespace ns_TESObjectCELL_lambda_30017407_operator_call {
// Flickering-light filter of TESObjectCELL::RunAnimations.  // src: PC_PDB_2019 0x1403c9db0

struct NiPoint3 {
    float x;
    float y;
    float z;
};

class NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }

    NiPoint3A operator-(const NiPoint3A& pt) const
    {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
        return r;
    }

    float SqrLength() const { return y * y + x * x + z * z; }

    union {
        __m128 m_quad;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };
};

class BSHandleRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            ((void(__fastcall*)(BSHandleRefObject*))m_vtable[1])(this);
    }

    void** m_vtable;
    volatile long m_uiRefCount;
};

class TESObjectREFR {
public:
    char pad00[0x20];
    BSHandleRefObject handleRef;
    char pad30[0xd0 - 0x30];
    NiPoint3A location;
};

struct BSPointerHandle {
    unsigned int iBits;
};

struct RunAnimationsParams;

struct SmartPtr {
    TESObjectREFR* m_pObject;
};

class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    operator TESObjectREFR*() const { return m_pObject; }
    TESObjectREFR* operator->() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle* handle, SmartPtr* out);
void CELLJobs_QueueFlickeringLight(BSPointerHandle* handle, const RunAnimationsParams* params);
}

struct FlickerFunctor {
    const NiPoint3& cameraPos;
    const float& maxDistanceSq;
    const RunAnimationsParams& params;
};

int TESObjectCELL_lambda_30017407_operator_call(const FlickerFunctor* self,
    const BSPointerHandle* arHandle, bool* abRemove)
{
    SmartPtr resolved;
    resolved.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, &resolved);
    NiPointer spref;
    spref.m_pObject = resolved.m_pObject;
    bool missing = (spref.m_pObject == nullptr);
    TESObjectREFR* object = spref.m_pObject;
    *abRemove = missing;

    if (!missing)
    {
        NiPoint3A delta = object->location - NiPoint3A(self->cameraPos);
        if (!(delta.SqrLength() >= self->maxDistanceSq))
        {
            BSPointerHandle handle = *arHandle;
            CELLJobs_QueueFlickeringLight(&handle, &self->params);
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_30017407_operator_call

// @f4 0x1403c9ea0  shared/tesforms/world/TESObjectCELL.cpp:12269
struct ObjectFlagBits
{
    uint64_t lowFlags : 32;
    uint64_t middleFlags : 5;
    uint64_t hasUnitWeights : 1;
};

struct WeightedObject;

struct SceneObject
{
    virtual void Destroy();
    virtual void Delete();
    virtual const void* GetType() const;
    virtual void* AsGeometry();
    virtual void* AsNode();
    virtual void* AsSwitchNode();
    virtual WeightedObject* AsWeightedObject();

    ObjectFlagBits& Flags()
    {
        return *reinterpret_cast<ObjectFlagBits*>(reinterpret_cast<char*>(this) + 0x108);
    }
};

struct ObjectWeights
{
    float primary;
    float secondary;
    float animationWeight;
    float animationRate;
    float blendTime;
    float blendWeight;
};

struct WeightedObject : SceneObject
{
    ObjectWeights& Weights()
    {
        return *reinterpret_cast<ObjectWeights*>(reinterpret_cast<char*>(this) + 0x1a0);
    }
};

int TESObjectCELL_lambda_bda5cc1b_operator_call(void*, SceneObject* object)
{
    const unsigned enabledBit = 14;
    if (object && static_cast<uint8_t>((object->Flags().lowFlags >> enabledBit) & 1))
    {
        WeightedObject* weighted = object->AsWeightedObject();
        if (weighted)
        {
            weighted->Weights().blendWeight = 1.0f;
            weighted->Weights().secondary = 1.0f;
            weighted->Weights().primary = 1.0f;
            weighted->Flags().hasUnitWeights = 1;
        }
    }
    return 1;
}

// @f4 0x1403c9f10  shared/tesforms/world/TESObjectCELL.cpp:12274
struct SceneNode;

struct SceneNodeBase {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual SceneNode* GetNodeObject();
};

struct SceneNode : SceneNodeBase {
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t flags108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    float    scaleA0;
    float    unk1A4_f;
    float    unk1A8;
    float    unk1AC;
    float    unk1B0;
    float    unk1B4_f;
};

int TESObjectCELL_lambda_bda5cc1b_helper_func_cdecl(SceneNode* node)
{
    if (node == 0)
        return 1;

    uint32_t flags = (uint32_t)(node->flags108 >> 14);
    if ((flags & 1) == 0)
        return 1;

    SceneNode* target = node->GetNodeObject();
    if (target == 0)
        return 1;

    uint64_t bit37 = 0x2000000000ULL;
    target->unk1B4_f = 1.0f;
    target->unk1A4_f = 1.0f;
    (&target->scaleA0)[0] = 1.0f;
    target->flags108 |= bit37;
    return 1;
}

// @f4 0x1403c9fb0  shared/tesforms/world/TESObjectCELL.cpp:12622
namespace ns_TESObjectCELL_lambda_4406c6e1_operator_call {
// src: PC_PDB_2019 0x1403c9fb0

extern "C" bool TESObjectREFR_IsMarker(void* apRef);
extern "C" void* ExtraDataList_GetPrimitive(void* apList);
extern const void* pPlaneMarker;

typedef void* (__fastcall* PFN_460)(void*);
typedef void (__fastcall* PFN_168)(void*, unsigned char);

void ProcessReference(void* aThis, void* apRef)
{
    int kind = ((int*)((void**)aThis)[0])[0];
    if (kind != 0)
    {
        if (kind != 4)
            return;
        void* base = ((void**)apRef)[0xe0 / 8];
        if (((unsigned char*)base)[0x1a] == 0x22)
            return;
        if (TESObjectREFR_IsMarker(apRef))
            return;
        if (ExtraDataList_GetPrimitive(((void**)apRef)[0x100 / 8]))
            return;
        if (base == pPlaneMarker)
            return;
        void** vt = *(void***)apRef;
        void* obj = ((PFN_460)vt[0x460 / 8])(apRef);
        void** ovt = *(void***)obj;
        ((PFN_168)ovt[0x168 / 8])(obj, *(unsigned char*)((void**)aThis)[1]);
        return;
    }
    void* match = ((unsigned char*)apRef)[0x1a] == 0x41 ? apRef : 0;
    if (!match)
        return;
    void** vt = *(void***)apRef;
    void* obj = ((PFN_460)vt[0x460 / 8])(apRef);
    void** ovt = *(void***)obj;
    ((PFN_168)ovt[0x168 / 8])(obj, *(unsigned char*)((void**)aThis)[1]);
}
}   // namespace ns_TESObjectCELL_lambda_4406c6e1_operator_call

// @f4 0x1403ca090  shared/tesforms/world/TESObjectCELL.cpp:12719
namespace ns_TESObjectCELL_lambda_838016af_operator_call {
extern "C" void NiNode_ForEachChild_lambda_2d4453cd(void* self, void* value);

struct Cls {
    void* vtable;
};

extern "C" int TESObjectCELL_lambda_838016af_operator_call(Cls* self, Cls* other)
{
    if (other != nullptr) {
        void* vtable = *reinterpret_cast<void**>(other);
        void* result = reinterpret_cast<void*(*)(Cls*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x20))(other);
        if (result != nullptr) {
            void* value = self->vtable;
            void* vtable2 = *reinterpret_cast<void**>(other);
            void* result2 = reinterpret_cast<void*(*)(Cls*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable2) + 0x20))(other);
            NiNode_ForEachChild_lambda_2d4453cd(result2, &value);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_838016af_operator_call

// @f4 0x1403ca100  shared/tesforms/world/TESObjectCELL.cpp:12739
namespace ns_TESObjectCELL_lambda_6544b12f_operator_call {
// A reference-counted engine object: the vtable, then the shared count.  src: reasoned name
class NiRefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();
    void IncRef();
    void DecRef();

    volatile long refCount;   // 0x08
};

inline void NiRefObject::IncRef()
{
    _InterlockedIncrement(&refCount);
}

inline void NiRefObject::DecRef()
{
    if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
        DeleteThis();
}

class TESForm {
public:
    uint8_t unknown00[0x20];
    NiRefObject ref;
};

struct FormList {
    void* owner;
};

void* TESObjectREFR_FindReferenceFor3D(uint64_t formID);
void TESObjectCELL_lambda_4406c6e1_operator_call(void* owner, TESForm* form);

// Looks a form up by id, hands it to the list's owner and drops the temporary reference.  src: reasoned name
int32_t AddForm(FormList* list, uint64_t apChild)
{
    TESForm* form = (TESForm*)TESObjectREFR_FindReferenceFor3D(apChild);
    if (form) {
        form->ref.IncRef();
        TESObjectCELL_lambda_4406c6e1_operator_call(list->owner, form);
        form->ref.DecRef();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_6544b12f_operator_call

// @f4 0x1403ca170  shared/tesforms/world/TESObjectCELL.cpp:12722
namespace ns_TESObjectCELL_lambda_2d4453cd_operator_call {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

struct NiRefObject
{
    virtual void unk0();
    virtual void* unk8();
    int m_uiRefCount; // +0x8
};


void* TESObjectCELL_lambda_4406c6e1_operator_call(void*, Object*);
Object* TESObjectREFR_FindReferenceFor3D(void*);

int TESObjectCELL_lambda_2d4453cd_operator_call(Object2* apArg1, void* apObjRoot)
{
    Object* result = TESObjectREFR_FindReferenceFor3D(apObjRoot);
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m28);
        TESObjectCELL_lambda_4406c6e1_operator_call(apArg1->m0, result);
        NiRefObject* sub = (NiRefObject*)&result->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_2d4453cd_operator_call

// @f4 0x1403ca1d0  shared/tesforms/world/TESObjectCELL.cpp:14005
namespace ns_SkipVisibleDistantFadeFunc {
class BSFadeNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const NiAVObject* IsNode() const;
    virtual NiAVObject* IsNode();
    virtual NiAVObject* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();

    bool HasFadeNodeFlag() const
    {
        const uint8_t fadeFlags = static_cast<uint8_t>(flags >> 14);
        return (fadeFlags & 1) ? true : false;
    }

    uint8_t unk008[0x100];  // 008
    uint64_t flags;         // 108
};

class BSFadeNode : public NiAVObject
{
public:
    uint8_t unk110[0x90];     // 110
    float currentFade;        // 1A0
    float currentDecalFade;   // 1A4
    float fBoundRadius;             // 1A8
    float fTimeSinceUpdate;             // 1AC
    float iFrameCounter;             // 1B0
    float previousMaxAlpha;   // 1B4
};

struct ReferenceVisit
{
    TESObjectREFR* reference;
};

bool TESObjectREFR_GetVisibleDistant(const TESObjectREFR* reference);
NiAVObject* TESObjectREFR_Get3D(const TESObjectREFR* reference);

// Resets the fade of the reference's loaded fade node to fully visible and marks it for a fade update.
uint32_t SkipVisibleDistantFadeFunc(const ReferenceVisit* aspRef)
{
    if (aspRef->reference && TESObjectREFR_GetVisibleDistant(aspRef->reference))
    {
        NiAVObject* model = TESObjectREFR_Get3D(aspRef->reference);
        if (model && model->HasFadeNodeFlag())
        {
            if (BSFadeNode* node = model->IsFadeNode())
            {
                node->previousMaxAlpha = 1.0f;
                node->currentDecalFade = 1.0f;
                node->currentFade = 1.0f;
                uint64_t& nodeFlags = node->flags;
                nodeFlags |= uint64_t(1) << 37;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_SkipVisibleDistantFadeFunc

// @f4 0x1403ca270  shared/tesforms/world/TESObjectCELL.cpp:14170
struct Target;
void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(Target* target, uint8_t key);

// Hands the target the captured key; always continues.
int TESObjectCELL_lambda_2057632d_operator_call(const uint8_t* key, Target* const* target)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(*target, *key);
    return 1;
}

// @f4 0x1403ca490  shared/tesforms/world/TESObjectCELL.cpp:14492
namespace ns_TESObjectCELL_lambda_b622a7c2_operator_call {
void* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_AddReference(void*, void*);

uint32_t TESObjectCELL_lambda_b622a7c2_operator_call(void*, void* arRef)
{
    BGSObjectVisibilityManager_AddReference(BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(), arRef);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_b622a7c2_operator_call

// @f4 0x1403ca4c0  shared/tesforms/world/TESObjectCELL.cpp:14492
namespace ns_TESObjectCELL_lambda_b622a7c2_helper_func_cdecl {
void* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(void*);
void BGSObjectVisibilityManager_AddReference(void*, void*);

uint32_t TESObjectCELL_lambda_b622a7c2_helper_func_cdecl(void* arRef)
{
    BGSObjectVisibilityManager_AddReference(BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(arRef), arRef);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_b622a7c2_helper_func_cdecl

// @f4 0x1403ca500  shared/tesforms/world/TESObjectCELL.cpp:14525
namespace ns_TESObjectCELL_lambda_d5143600_operator_call {
void bhkNPCollisionObject_ReleaseSystemInstance(void*, void*);

int TESObjectCELL_lambda_d5143600_operator_call(void* apArg1, void* apColObj)
{
    bhkNPCollisionObject_ReleaseSystemInstance(apColObj, apColObj);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_d5143600_operator_call

// @f4 0x1403ca520  shared/tesforms/world/TESObjectCELL.cpp:14525
void bhkNPCollisionObject_ReleaseSystemInstance();

int TESObjectCELL_lambda_d5143600_helper_func_cdecl()
{
    bhkNPCollisionObject_ReleaseSystemInstance();
    return 0;
}

// @f4 0x1403ca550  shared/tesforms/world/TESObjectCELL.cpp:14540
namespace ns_TESObjectCELL_lambda_82343323_operator_call {
void bhkNPCollisionObject_ReleaseSystemInstance(void*, void*);

int TESObjectCELL_lambda_82343323_operator_call(void* apArg1, void* apColObj)
{
    bhkNPCollisionObject_ReleaseSystemInstance(apColObj, apColObj);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_82343323_operator_call

// @f4 0x1403ca570  shared/tesforms/world/TESObjectCELL.cpp:14543
namespace ns_TESObjectCELL_lambda_82343323_helper_func_cdecl {
void bhkNPCollisionObject_ReleaseSystemInstance();

int TESObjectCELL_lambda_82343323_helper_func_cdecl()
{
    bhkNPCollisionObject_ReleaseSystemInstance();
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_82343323_helper_func_cdecl

// @f4 0x1403ca5a0  shared/tesforms/world/TESObjectCELL.cpp:14553
namespace ns_TESObjectCELL_lambda_30bdec80_operator_call {
void* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_RemoveReference(void*, void*);

uint32_t TESObjectCELL_lambda_30bdec80_operator_call(void*, void* arRef)
{
    BGSObjectVisibilityManager_RemoveReference(BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(), arRef);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_30bdec80_operator_call

// @f4 0x1403ca5d0  shared/tesforms/world/TESObjectCELL.cpp:14553
void* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(void*);
void BGSObjectVisibilityManager_RemoveReference(void*, void*);

uint32_t TESObjectCELL_lambda_30bdec80_helper_func_cdecl(void* object)
{
    BGSObjectVisibilityManager_RemoveReference(BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(object), object);
    return 1;
}

// @f4 0x1403ca610  shared/tesforms/world/TESObjectCELL.cpp:14572
namespace ns_TESObjectCELL_lambda_2f03e60b_operator_call {
uint64_t TESObjectCELL_AddReference_TESObjectCELL_Reference(uint64_t, uint64_t, uint32_t);

uint32_t TESObjectCELL_lambda_2f03e60b_operator_call(uint64_t self, uint64_t apRef)
{
    if (apRef == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apRef + 0xb8);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    TESObjectCELL_AddReference_TESObjectCELL_Reference(value1, apRef, 0);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_2f03e60b_operator_call

// @f4 0x1403ca640  shared/tesforms/world/TESObjectCELL.cpp:14578
namespace ns_TESObjectCELL_lambda_2f03e60b_helper_func_cdecl {
uint64_t TESObjectCELL_AddReference_TESObjectCELL_Reference(uint64_t, uint64_t, uint32_t);

uint32_t TESObjectCELL_lambda_2f03e60b_helper_func_cdecl(uint64_t apRef)
{
    if (apRef == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apRef + 0xb8);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    TESObjectCELL_AddReference_TESObjectCELL_Reference(value1, apRef, 0);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_2f03e60b_helper_func_cdecl

// @f4 0x1403ca6b0  shared/tesforms/world/TESObjectCELL.cpp:14662
namespace ns_TESObjectCELL_lambda_e34f493e_operator_call {
class NiNode : public NiRefObject {};
struct NodeRef {
    NiNode* ptr;
    NodeRef(NiNode* p) : ptr(p) { if (p) p->IncRefCount(); }
    ~NodeRef() { if(ptr) ptr->DecRefCount(); }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
extern RefHandle* TESObjectREFR_GetHandle(TESObjectREFR*, RefHandle*);
struct BSPortal {
    char shape[0x140];
    NiNode* node;
};
extern BSPortal* ExtraDataList_GetPortal(ExtraDataList*);
extern TESBoundObject* pBoundMarker;
extern TESBoundObject* pRoomMarker;
extern TESBoundObject* pPortalMarker;
extern void BSCRC32_GenerateCRC_uint64(unsigned&, uint64_t, unsigned) throw();
extern void BSCRC32_GenerateCRC_2(unsigned&, unsigned, unsigned) throw();
struct NodeToRef;
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(NodeToRef*, void*, unsigned, NiNode* const&, TESObjectREFR* const&, NoOpPreviousValueFunctor&) throw();
extern void BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(NodeToRef*) throw();
struct NodeToRef {
    char tableState[0x20];
    void* entries;
    static unsigned Hash(NiNode* key) {
        unsigned crc;
        BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
    __forceinline void Insert(NiNode* const& key, TESObjectREFR* const& value) {
        unsigned hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(this, entries, hash, key, value, previous))
            BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(this);
    }
};
struct NodeMap { void* traits; NodeToRef kernel; };
struct MultiboundMap {
    struct Entry { RefHandle handle; NiNode* node; Entry* next; };
    char traits[12];
    unsigned capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline Entry* Find(const RefHandle& key) const {
        unsigned hash;
        BSCRC32_GenerateCRC_2(hash, key.iBits, 0);
        Entry* found = 0;
        if (entries) {
            Entry* slot = entries + (hash & (capacity - 1));
            if (slot && slot->next) {
                do {
                    if (slot->handle.iBits == key.iBits) { found = slot; break; }
                    slot = slot->next;
                } while (slot && slot != sentinel);
            }
        }
        return found;
    }
};
struct LOADED_CELL_DATA { char nodes[0x60]; MultiboundMap multibounds; };
class TESWorldSpace {
public:
    char worldData[0x168];
    MultiboundMap* pMultiboundRefMap;
};
class TESObjectCELL : public TESForm {
public:
    char cellComponents[0x20];
    unsigned short sCellFlags;
    char references[0x86];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};
struct RefMethods {
    void* inherited[0x8c];
    NiNode* (*Get3D)(TESObjectREFR*);
};
struct lambda_e34f493e14e947691d8305b3f5562f5b {
    TESObjectCELL* cell;
    NodeMap* map;
    int operator()(TESObjectREFR* apRef) const;
};
// src: PC_PDB_2019 0x1403ca6b0
int lambda_e34f493e14e947691d8305b3f5562f5b::operator()(TESObjectREFR* apRef) const {
    TESObjectREFR* reference = apRef;
    if ((*reinterpret_cast<RefMethods**>(reference))->Get3D(reference)) {
        TESBoundObject* base = reference->data.pObjectReference;
        if (base == pBoundMarker || base == pRoomMarker) {
            MultiboundMap* multibounds = (cell->sCellFlags & 1) ? &cell->pLoadedData->multibounds : cell->pWorldSpace->pMultiboundRefMap;
            RefHandle handle;
            const MultiboundMap::Entry* entry = multibounds->Find(*TESObjectREFR_GetHandle(reference, &handle));
            if (entry) {
                NodeRef node(entry->node);
                if(node.ptr) { NiNode* key = node.ptr; map->kernel.Insert(key, apRef); }
            }
        } else if (base == pPortalMarker) {
            NiNode* node = ExtraDataList_GetPortal(reference->spExtraList.pPtr)->node;
            if (node) { NiNode* key = node; map->kernel.Insert(key, apRef); }
        }
    }
    return 1;
}
}   // namespace ns_TESObjectCELL_lambda_e34f493e_operator_call

// @f4 0x1403cad10  shared/tesforms/world/TESObjectCELL.cpp:15269
namespace ns_TESObjectCELL_lambda_47e2fdd8_operator_call {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

extern const float real_3f800000;   // 1.0f

class TESObjectREFR
{
public:
	char pad000[0xd0];
	float locationX;   // data.location
	float locationY;
};

struct EXTERIOR_DATA
{
	int cellX;
	int cellY;
};

class TESObjectCELL
{
public:
	enum
	{
		CF_INTERIOR = 1
	};

	bool IsInterior() const { return (cellFlags & CF_INTERIOR) != 0; }

	int GetDataX() const
	{
		if (!IsInterior() && pCellDataExterior)
			return pCellDataExterior->cellX;
		return 0;
	}

	int GetDataY() const
	{
		if (!IsInterior() && pCellDataExterior)
			return pCellDataExterior->cellY;
		return 0;
	}

	char pad000[0x40];
	unsigned char cellFlags;
	char pad041[0xf];
	EXTERIOR_DATA* pCellDataExterior;
};

inline int FloorToInt(float v)
{
	float r = (float)(int)v;
	if (!(v - r >= 0.0f))
		r -= real_3f800000;
	return (int)r;
}

struct InnerLambda;
BSContainer::ForEachResult TESObjectCELL_lambda_40eac6fc_operator_call(const InnerLambda* lambda, TESObjectREFR* apRef);

// Captures of the lambda: the cell and the per-reference lambda it forwards to.
struct CellRefLambda
{
	TESObjectCELL* pCell;
	const InnerLambda* pFunc;
};

// src: PC_PDB_2019 0x1403cad10 (<lambda_47e2fdd8333c67c157fc3f37063e8e0a>::operator(), TESObjectCELL.cpp)
BSContainer::ForEachResult TESObjectCELL_lambda_47e2fdd8_operator_call(const CellRefLambda* captures, TESObjectREFR* apRef)
{
	if (apRef)
	{
		int x = FloorToInt(apRef->locationX) >> 12;
		int y = FloorToInt(apRef->locationY) >> 12;
		if (x == captures->pCell->GetDataX() && y == captures->pCell->GetDataY())
			TESObjectCELL_lambda_40eac6fc_operator_call(captures->pFunc, apRef);
	}
	return BSContainer::kContinue;
}
}   // namespace ns_TESObjectCELL_lambda_47e2fdd8_operator_call

// @f4 0x1403cc0d0  shared/tesforms/world/TESObjectCELL.cpp:15564
namespace ns_TESObjectCELL_lambda_dd194855_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CollectedObjectData;
struct AttachData;

struct ObjectDataMap;
struct FormIDSet;
struct InnerLambda;

bool BSTBTreePolicy_GetAtImpl_uint(const ObjectDataMap* apMap, const unsigned int& arKey, CollectedObjectData*& arOut);
bool BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(FormIDSet* apSet, const unsigned int& arKey, const unsigned int& arValue);
BSContainer::ForEachResult TESObjectCELL_lambda_d9f67374_operator_call(const InnerLambda* apLambda, unsigned int auiFormID, CollectedObjectData* apData, AttachData* apAttach);

inline bool LookupObjectData(const ObjectDataMap* apMap, unsigned int auiKey, CollectedObjectData*& arOut)
{
    return BSTBTreePolicy_GetAtImpl_uint(apMap, auiKey, arOut);
}

inline bool InsertFormID(FormIDSet* apSet, unsigned int auiKey)
{
    return BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(apSet, auiKey, auiKey);
}

struct CollectRefLambda
{
    const ObjectDataMap* pObjectDataMap;
    CollectedObjectData** ppCollectedData;
    FormIDSet* pVisitedIDs;
    const InnerLambda* pInnerLambda;

    // src: PC_PDB_2019 0x1403cc0d0
    BSContainer::ForEachResult operator()(AttachData* apAttach, TESObjectREFR* apRef) const;
};

BSContainer::ForEachResult CollectRefLambda::operator()(AttachData* apAttach, TESObjectREFR* apRef) const
{
    if (LookupObjectData(pObjectDataMap, apRef->iFormID, *ppCollectedData))
    {
        InsertFormID(pVisitedIDs, apRef->iFormID);
        return TESObjectCELL_lambda_d9f67374_operator_call(pInnerLambda, apRef->iFormID, *ppCollectedData, apAttach);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESObjectCELL_lambda_dd194855_operator_call

// @f4 0x1403cc180  shared/tesforms/world/TESObjectCELL.cpp:15576
namespace ns_TESObjectCELL_lambda_cf5dae61_operator_call {
class NiNode;
struct TESObjectCELL;

// One node of the second key tree the visitor consults: the sorted keys, one child pointer more than there are
// keys, then the key count (the layout the game's own B-tree code walks).
struct CombinedObjectKeyNode {
    uint32_t keys[8];
    CombinedObjectKeyNode* children[9];
    uint32_t count;
};

// The second tree the visitor consults, keyed like the collected objects; its root node lives at +0x10.
struct CombinedObjectKeyTree {
    uint64_t unk00;
    uint64_t unk08;
    CombinedObjectKeyNode* root;

    bool QContainsKeyImpl(const uint32_t& key) const;
};

// The visitor the cell's collected-object tree is walked with. Captures, in order: that second key tree, the
// functor that adds one object, and the cell.
struct lambda_cf5dae61d3609b09902aea2664c088d3 {
    CombinedObjectKeyTree* knownKeys;
    void* addFunctor;
    TESObjectCELL* cell;

    uint32_t operator()(uint32_t auiKey, const void* apData) const;
};

NiNode* TESObjectCELL_CombinedObjectNode(const TESObjectCELL* cell);
void TESObjectCELL_lambda_d9f67374_operator_call(void* functor, uint32_t key, const void* data, NiNode* node);

// Whether the tree holds a key: top down, a lower bound among each node's keys, a hit ends the walk, otherwise the
// child at that index. The empty tree answers before the flag is initialised, as in the helper's out-of-line copies.
inline bool CombinedObjectKeyTree::QContainsKeyImpl(const uint32_t& key) const
{
    if (!root)
        return false;
    const CombinedObjectKeyNode* node = root;
    bool result = false;
    while (node) {
        // Q14: count, low and high are declared in this order on purpose; it is what gives the walk its registers
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t high = count;
        while (low < high) {
            uint32_t mid = (high + low) >> 1;
            if (key <= node->keys[mid])
                high = mid;
            else
                low = mid + 1;
        }
        if (high < count && node->keys[high] == key) {
            result = true;
            break;
        }
        node = node->children[high];
    }
    return result;
}

// Adds one collected object unless its key is already in the second tree: under the cell's combined object node,
// or straight to the functor when bit 30 of the key is set. Always answers "continue" (1).
// src: PC_PDB_2019 0x1403cc180
uint32_t lambda_cf5dae61d3609b09902aea2664c088d3::operator()(uint32_t auiKey, const void* apData) const
{
    if (!knownKeys->QContainsKeyImpl(auiKey)) {
        NiNode* objectNode;
        if ((auiKey & 0x40000000u) == 0) {
            objectNode = TESObjectCELL_CombinedObjectNode(cell);
            TESObjectCELL_lambda_d9f67374_operator_call(addFunctor, auiKey, apData, objectNode);
        } else {
            TESObjectCELL_lambda_d9f67374_operator_call(addFunctor, auiKey, apData, 0);
        }
    }
    return 1;
}
}   // namespace ns_TESObjectCELL_lambda_cf5dae61_operator_call

// @f4 0x1403cc260  shared/tesforms/world/TESObjectCELL.cpp:15591
namespace ns_TESObjectCELL_lambda_e4265967_operator_call {
extern "C" void* TESObjectCELL_CombinedObjectNode(void* self);
extern "C" void TESObjectCELL_lambda_d9f67374_operator_call(void* self, uint32_t flags, void* a, void* b);

struct Cls {
    void* vtable;
    void* unk08;
};

extern "C" void TESObjectCELL_lambda_e4265967_operator_call(Cls* self, uint32_t auiKey, void* apData)
{
    void* r9;
    if ((auiKey & 0x40000000U) != 0) {
        void* q = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->unk08) + 0xd0);
        if (q != nullptr) {
            void* r = *reinterpret_cast<void**>(static_cast<uint8_t*>(q) + 0x1c0);
            if (r != nullptr && static_cast<uint16_t>(9) < *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(r) + 0x132)) {
                void* s = *reinterpret_cast<void**>(static_cast<uint8_t*>(r) + 0x128);
                r9 = *reinterpret_cast<void**>(static_cast<uint8_t*>(s) + 0x48);
            } else {
                r9 = nullptr;
            }
        } else {
            r9 = nullptr;
        }
    } else {
        r9 = TESObjectCELL_CombinedObjectNode(self->unk08);
    }
    TESObjectCELL_lambda_d9f67374_operator_call(self->vtable, auiKey, apData, r9);
}
}   // namespace ns_TESObjectCELL_lambda_e4265967_operator_call

// @f4 0x1403cc300  shared/tesforms/world/TESObjectCELL.cpp:15218
namespace ns_TESObjectCELL_lambda_c8770e55_operator_call {
struct SourceObject;
struct ObjectForm;
struct LinkedForm;
struct Destination;
struct PendingObjects;
struct VisitorState;

struct LinkedForm
{
    struct Dispatch
    {
        void (*precedingMethods[0x220 / sizeof(void*)])();
        Destination* (*GetDestination)(LinkedForm* form);
    };
    const Dispatch* dispatch;
    Destination* GetDestination() { return dispatch->GetDestination(this); }
};

struct ObjectForm
{
    struct Dispatch
    {
        void (*precedingMethods[0x30 / sizeof(void*)])();
        LinkedForm* (*GetLinkedForm)(ObjectForm* form);
    };
    const Dispatch* dispatch;
    LinkedForm* GetLinkedForm() { return dispatch->GetLinkedForm(this); }
};

struct SourceObject
{
    struct Dispatch
    {
        void (*precedingMethods[4])();
        ObjectForm* (*GetForm)(SourceObject* source);
        void (*otherMethods[5])();
        void* (*GetPendingData)(SourceObject* source);
    };
    const Dispatch* dispatch;
    long references;

    ObjectForm* GetForm() { return dispatch->GetForm(this); }
    void* GetPendingData() { return dispatch->GetPendingData(this); }
};

struct ObjectCollector
{
    uint8_t collectorState[0x80];
    PendingObjects& Destinations()
    {
        return *reinterpret_cast<PendingObjects*>(reinterpret_cast<char*>(this) + sizeof(collectorState));
    }
};

SourceObject** BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(ObjectCollector* collector);
void BSTObjectArena_Add_BSLeafAnimNode(PendingObjects* destinations, Destination* destination);

struct ObjectVisitor
{
    ObjectCollector** collector;
    uint32_t TESObjectCELL_lambda_c8770e55_operator_call(SourceObject* source);
};

uint32_t ObjectVisitor::TESObjectCELL_lambda_c8770e55_operator_call(SourceObject* ap3D)
{
    if (ap3D->GetPendingData())
    {
        SourceObject** slot = BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(*collector);
        if (slot)
        {
            *slot = ap3D;
            _InterlockedIncrement(&ap3D->references);
        }
        return BSVisit::Continue;
    }
    if (ap3D->GetForm() && ap3D->GetForm()->GetLinkedForm())
    {
        Destination* destination = ap3D->GetForm()->GetLinkedForm()->GetDestination();
        if (destination)
        {
            BSTObjectArena_Add_BSLeafAnimNode(&(*collector)->Destinations(), destination);
            return BSVisit::SkipChildren;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_c8770e55_operator_call

// @f4 0x1403cc3e0  shared/tesforms/world/TESObjectCELL.cpp:15333
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSMeshCombiner_AddTriShape(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t);
uint64_t BSMeshCombiner_AddLODTriShape(uint64_t, uint64_t, uint32_t, uint64_t);

uint32_t TESObjectCELL_lambda_9ff6a16c_operator_call(uint64_t self, uint64_t apGeometry)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_f*>(apGeometry)->Invoke();
    if (!(callResult1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x158);
        if (!(value3 != 5)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult2 = BSMeshCombiner_AddLODTriShape(value5, callResult1, 0, value6);
            return 0;
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x160);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t callResult2 = BSMeshCombiner_AddTriShape(value7, callResult1, 0, 0, value6, 0, value5, static_cast<uint64_t>(0));
        return 0;
    }
    return 0;
}

// @f4 0x1403cc480  shared/tesforms/world/TESObjectCELL.cpp:15375
namespace ns_TESObjectCELL_lambda_afb79482_operator_call {
struct PhysicsSystem;
struct Shape;
struct bhkNPCollisionObject;
struct FilterInfo;
struct hknpBodyCinfo;
struct hknpMaterial;
struct LambdaState;

bhkNPCollisionObject** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve(void* arena);
hknpBodyCinfo* bhkPhysicsSystem_GetBodyCinfo(PhysicsSystem* physics, uint32_t info);
FilterInfo* bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject* self, FilterInfo* result);
bool bhkNPCollisionObject_IsTrigger(bhkNPCollisionObject* self);
uint32_t bhkPhysicsSystem_GetNumMotionCinfo(PhysicsSystem* physics);
hknpMaterial* bhkPhysicsSystem_GetMaterialCinfo(PhysicsSystem* physics, uint16_t index);
int hkString_strCmp(const char* left, const char* right);
int hkString_memCmp(const void* left, const void* right, int count);
Shape* bhkNPCollisionObject_GetShape(bhkNPCollisionObject* self);
bool bhkUtilFunctions_CanAddToCombinedShape(Shape* shape);

struct FilterInfo {
    uint32_t flags;
};

struct hknpBodyCinfo {
    uint64_t m_shape;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t m_materialId;
};

struct hknpMaterial {
    void* m_name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_surfaceVelocity;
    uint64_t unk38;
    uint64_t m_userData;
};

struct bhkNPCollisionObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
    uint64_t unk18;
    PhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;
};

struct LambdaState {
    uint8_t* result;
    void* arena;
    hknpMaterial* expected;
};

static inline int compareNames(const char* left, const char* right)
{
    if (left != 0)
    {
        if (right == 0)
            return 1;
        return hkString_strCmp(left, right);
    }
    return right != 0 ? -1 : 0;
}


// src: PC_PDB_2019 0x1403cc480
int TESObjectCELL_lambda_afb79482_operator_call(LambdaState* self, bhkNPCollisionObject* apColObj)
{
    bhkNPCollisionObject** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve(self->arena);
    if (slot != 0)
        *slot = apColObj;

    hknpBodyCinfo* info = bhkPhysicsSystem_GetBodyCinfo(apColObj->spSystem, apColObj->uiSystemBodyIdx);

    int accepted;
    if (*self->result)
    {
        FilterInfo filter;
        if ((bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &filter)->flags & 0x7f) == 1)
        {
            if (!bhkNPCollisionObject_IsTrigger(apColObj))
            {
                if (bhkPhysicsSystem_GetNumMotionCinfo(apColObj->spSystem) == 0)
                {
                    hknpMaterial* actual = bhkPhysicsSystem_GetMaterialCinfo(apColObj->spSystem, info->m_materialId);
                    hknpMaterial* expected = self->expected;
                    const char* left = (const char*)((uintptr_t)expected->m_name & ~(uintptr_t)1);
                    const char* right = (const char*)((uintptr_t)actual->m_name & ~(uintptr_t)1);
                    if (compareNames(left, right) == 0)
                    {
                        if (hkString_memCmp(&expected->unk08, &actual->unk08, 64) == 0)
                        {
                            Shape* shape = bhkNPCollisionObject_GetShape(apColObj);
                            if (bhkUtilFunctions_CanAddToCombinedShape(shape))
                            {
                                accepted = 1;
                                goto done;
                            }
                        }
                    }
                }
            }
        }
    }
    accepted = 0;
done:
    *self->result = accepted;
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_afb79482_operator_call

// @f4 0x1403cc930  shared/tesforms/world/TESObjectCELL.cpp:15787
namespace ns_TESObjectCELL_lambda_ae3f7c92_operator_call {
// src: PC_PDB_2019 0x1403cc930

class BSFadeNode;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual BSFadeNode* IsFadeNode();

    bool GetFlagBit(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    char pUnknown008[0x108 - 0x8];
    unsigned __int64 uiFlags;
};

namespace BSPreCulledObjects {
void UpdateIDto3DMap(unsigned int auiID, NiAVObject* apObject);
}

namespace BSVisit {
enum BSVisitControl {
    kStop = 0,
    kContinue = 1,
};
}

// The lambda in TESObjectCELL.cpp that gives each pre-culled fade node of a cell an ID: 0xFD000000, the cell's
// grid X and Y (mod 32) and a running counter.
struct TESObjectCELL_lambda_ae3f7c92_operator_call_Lambda {
    BSVisit::BSVisitControl TESObjectCELL_lambda_ae3f7c92_operator_call(NiAVObject*& arNode) const;

    const int* piCellX;
    const int* piCellY;
    unsigned int* puiCounter;
};

BSVisit::BSVisitControl TESObjectCELL_lambda_ae3f7c92_operator_call_Lambda::TESObjectCELL_lambda_ae3f7c92_operator_call(NiAVObject*& arNode) const
{
    if (arNode->GetFlagBit(14) && arNode->IsFadeNode()) {
        const unsigned int uiCounter = *puiCounter;
        const unsigned int uiBase = (uiCounter & 0x3FFF) | 0xFD000000;
        int iX = *piCellX % 32;
        int iY = *piCellY % 32;
        if (iX < 0) iX += 32;
        if (iY < 0) iY += 32;
        *puiCounter = uiCounter + 1;
        BSPreCulledObjects::UpdateIDto3DMap((((iX << 5) | iY) << 14) | uiBase, arNode);
    }
    return BSVisit::kContinue;
}
}   // namespace ns_TESObjectCELL_lambda_ae3f7c92_operator_call

// @f4 0x1403cca00  shared/tesforms/world/TESObjectCELL.cpp:15812
namespace ns_TESObjectCELL_lambda_51433d86_operator_call {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;


struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
};

namespace BSPreCulledObjects
{
    void UpdateIDto3DMap(unsigned int, NiAVObject*);
}

// Capture names inferred from the cell coordinates and object index.
struct lambda_51433d86e0ddbec6246f4d88a4553331
{
    int& cellX;
    int& cellY;
    unsigned int& index;
    int operator()(NiAVObject* const& arNode) const;
};

// src: PC_PDB_2019 0x1403cca00
int lambda_51433d86e0ddbec6246f4d88a4553331::operator()(NiAVObject* const& arNode) const
{
    if (static_cast<bool>((arNode->m_uFlags >> 14) & 1) && arNode->IsFadeNode()) {
        unsigned int id = (index & 0x3fff) | 0xfd000000;
        int x = cellX % 32;
        int y = cellY % 32;
        if (x < 0) x += 32;
        if (y < 0) y += 32;
        id |= ((x << 5) | y) << 14;
        ++index;
        BSPreCulledObjects::UpdateIDto3DMap(id, 0);
    }
    return 1;
}
}   // namespace ns_TESObjectCELL_lambda_51433d86_operator_call

// @f4 0x1403ccab0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCELL_lambda_59306e80_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCELL_lambda_59306e80_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCELL_lambda_59306e80_operator_call

// @f4 0x1403ccb30  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCELL_lambda_3919f954_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1403ccbb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCELL_lambda_ab960232_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCELL_lambda_ab960232_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCELL_lambda_ab960232_operator_call

// @f4 0x1403ccc30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCELL_lambda_42d163ea_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCELL_lambda_42d163ea_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCELL_lambda_42d163ea_operator_call

// @f4 0x1403ccd00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_lambda_879e4fc7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectCELL_lambda_879e4fc7_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectCELL_lambda_879e4fc7_operator_call

// @f4 0x1403ccd20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESObjectCELL_lambda_879e4fc7_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1403ccd70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_lambda_2d4f3138_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(DispatchSink* sink, Record* record);

bool TESObjectCELL_lambda_2d4f3138_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_ModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectCELL_lambda_2d4f3138_operator_call

// @f4 0x1403ccdc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_lambda_2d4f3138_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectCELL_lambda_2d4f3138_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectCELL_lambda_2d4f3138_helper_func_cdecl

// @f4 0x1403cce60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_lambda_1fc641a6_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectCELL_lambda_1fc641a6_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectCELL_lambda_1fc641a6_operator_call

// @f4 0x1403cceb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_lambda_1fc641a6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectCELL_lambda_1fc641a6_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectCELL_lambda_1fc641a6_helper_func_cdecl

// @f4 0x1403ccf30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_lambda_c78ea2bf_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectCELL_lambda_c78ea2bf_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectCELL_lambda_c78ea2bf_operator_call

// @f4 0x1403ccf80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_lambda_c78ea2bf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectCELL_lambda_c78ea2bf_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectCELL_lambda_c78ea2bf_helper_func_cdecl

// @f4 0x1403ccff0  shared/tesforms/world/TESObjectCELL.h:833
void* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_AddReference(void*, void*);

uint32_t TESObjectCELL_lambda_bb39035f_operator_call(void*, void* object)
{
    BGSObjectVisibilityManager_AddReference(BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(), object);
    return 1;
}

// @f4 0x1403cd030  shared/tesforms/world/TESObjectCELL.h:833
namespace ns_TESObjectCELL_lambda_27a055d1_operator_call {
void* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_RemoveReference(void*, void*);

uint32_t TESObjectCELL_lambda_27a055d1_operator_call(void*, void* apRef)
{
    BGSObjectVisibilityManager_RemoveReference(BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(), apRef);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_27a055d1_operator_call

// @f4 0x1403cd060  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_TESObjectCELL_lambda_d3d174a3_operator_call {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* TESObjectCELL_lambda_d3d174a3_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_TESObjectCELL_lambda_d3d174a3_operator_call

// @f4 0x1403cd0c0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_TESObjectCELL_lambda_d3d174a3_helper_func_cdecl {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* TESObjectCELL_lambda_d3d174a3_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_TESObjectCELL_lambda_d3d174a3_helper_func_cdecl

// @f4 0x1403cd180  bscore/BSTObjectArena.h:195
// The reference-counted value that is installed.  src: reasoned name
struct RefValue
{
    void* m_pVtable;           // +0x00
    char pad08[0x20];
    volatile long m_refCount;  // +0x28
};

// The owner of the slot.  src: reasoned name
struct SlotOwner
{
    char pad0[0x38];
    int m_iField38;  // +0x38
};

RefValue** BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Reserve(SlotOwner* aOwner, RefValue* aValue);

// Installs the value in the owner's slot.  src: reasoned name
int BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Add_Actor(SlotOwner* self, RefValue* aValue)
{
    RefValue** slot = BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Reserve(self, aValue);
    if (slot)
    {
        *slot = aValue;
        if (aValue)
            _InterlockedIncrement(&aValue->m_refCount);
    }
    return self->m_iField38 - 1;
}

// @f4 0x1403cd1c0  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_BSLeafAnimNode {
extern "C" void* BSTObjectArena_Reserve_BSLeafAnimNode(void* self);

struct BSTObjectArena_Add_BSSubIndexTriShape_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct BSTObjectArena_Add_BSSubIndexTriShape_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_BSLeafAnimNode(BSTObjectArena_Add_BSSubIndexTriShape_Struct* self, void* aP0)
{
    void** slot = reinterpret_cast<void**>(BSTObjectArena_Reserve_BSLeafAnimNode(self));
    if (slot != nullptr) {
        *slot = aP0;
        if (aP0 != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<BSTObjectArena_Add_BSSubIndexTriShape_Ref*>(aP0)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSLeafAnimNode

// @f4 0x1403cd200  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_BSTriShape {
extern "C" void* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(void* self);

struct BSTObjectArena_Add_BSSubIndexTriShape_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct BSTObjectArena_Add_BSSubIndexTriShape_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_BSTriShape(BSTObjectArena_Add_BSSubIndexTriShape_Struct* self, void* aP0)
{
    void** slot = reinterpret_cast<void**>(BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(self));
    if (slot != nullptr) {
        *slot = aP0;
        if (aP0 != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<BSTObjectArena_Add_BSSubIndexTriShape_Ref*>(aP0)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTriShape

// @f4 0x1403cd240  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiNode {

struct RefPointer {
    RefPointer(NiNode* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    NiNode* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiNode(RefArray* array, NiNode* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiNode

// @f4 0x1403cd2b0  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_TESObjectREFR_64 {
uint64_t BSTObjectArena_Reserve_TESObjectREFR_64();
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint32_t BSTObjectArena_Add_TESObjectREFR_64(uint64_t self, uint64_t aP0)
{
    const uint64_t callResult161 = BSTObjectArena_Reserve_TESObjectREFR_64();
    if (!(callResult161 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult161) = aP0;
        if (!(aP0 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(aP0)->value);
        }
    }
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(self + 0x38);
    return (value381 - 1);
}
}   // namespace ns_BSTObjectArena_Add_TESObjectREFR_64

// @f4 0x1403cd2f0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator {
// addr: 0x140354cd0
// src: RTTI BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable, reasoned from disassembly

class BSScrapArrayAllocator;

struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;  // 0x08
};

struct TESForm
{
    virtual void slot0();
    unsigned char pad08[0x18];
};

struct LocalProjectile : public TESForm, public BSHandleRefObject
{
};

struct ProjectileSmartPtr
{
    LocalProjectile* m_pObject;
};

struct ProjectileArray
{
    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...> >
uint32_t BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator(ProjectileArray* arr, ProjectileSmartPtr* aP0)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        LocalProjectile* tmp = aP0->m_pObject;
        if (tmp)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject*>(tmp)->m_uiRefCount));
        LocalProjectile** element = reinterpret_cast<LocalProjectile**>(arr->data) + index;
        if (element)
        {
            *element = tmp;
            if (tmp)
                _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject*>(tmp)->m_uiRefCount));
            *element = tmp;
        }
        if (tmp)
        {
            BSHandleRefObject* ref = tmp;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    if (aP0->m_pObject)
    {
        BSHandleRefObject* ref = aP0->m_pObject;
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return index;
}
}   // namespace ns_BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator

// @f4 0x1403cd480  bscore/BSTArray.inl:629
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add_NiPointer_TESObjectREFR {
struct RefCount {
    void** methods;
    volatile long references;

    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(void*);
            reinterpret_cast<Destroy>(methods[1])(this);
        }
    }
};

struct Ref {
    char pad[0x20];
    RefCount count;

    void AddRef() { _InterlockedIncrement(&count.references); }
    void Release() { count.Release(); }
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    Ref** data;
    uint32_t capacity;
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
};

struct RefPtr { Ref* p; };

uint32_t BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add_NiPointer_TESObjectREFR(ScrapArray* array, RefPtr* aP0)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Ref* p = aP0->p;
        if (p)
            p->AddRef();
        Ref** slot = &array->data[index];
        if (slot)
            *slot = p;
        if (p)
            p->Release();
    }
    if (aP0->p)
        aP0->p->Release();
    return index;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add_NiPointer_TESObjectREFR

// @f4 0x1403cd540  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_TESObjectREFR_NiPointer {
extern "C" void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* self);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_TESObjectREFR_NiPointer(Cls* self, void** aP0)
{
    void* rax = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(self);
    if (rax != nullptr) {
        *static_cast<void**>(rax) = *aP0;
    }
    uint32_t ebx = self->unk38 - 1;
    RefCounted* rcx = static_cast<RefCounted*>(*aP0);
    if (rcx != nullptr) {
        rcx = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long edx = _InterlockedExchangeAdd(&rcx->refCount, -1);
        if (((edx - 1) & 0x3ff) == 0) {
            void** vt = static_cast<void**>(rcx->vtable);
            typedef void (*Fn)(RefCounted*);
            Fn fn = reinterpret_cast<Fn>(vt[1]);
            fn(rcx);
        }
    }
    return ebx;
}
}   // namespace ns_BSTObjectArena_Add_TESObjectREFR_NiPointer

// @f4 0x1403cd600  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_NiNode_TESObjectCELL: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_NiNode_TESObjectCELL(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1403cd620  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_NiNode_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_NiNode_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_NiNode_BSIntToType

// @f4 0x1403cd640  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_bhkPhysicsSystem_TESObjectCELL: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_bhkPhysicsSystem_TESObjectCELL(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1403cd660  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_bhkPhysicsSystem_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_bhkPhysicsSystem_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_bhkPhysicsSystem_BSIntToType

// @f4 0x1403cd680  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESObjectCELL: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESObjectCELL(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1403cd6a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount_uint_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount_uint_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount_uint_BSIntToType

// @f4 0x1403cd6c0  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_CollectedObjectData {
extern void BSTBTreePolicy_ClearNode_CollectedObjectData(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_CollectedObjectData(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_CollectedObjectData(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0xa0);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_CollectedObjectData

// @f4 0x1403cd720  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_CollectedObjectData {
struct Node {
    uint8_t unk00[0xa0];
    union {
        Node* children[11];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_ClearNode_CollectedObjectData(Node*& nodeRef, void* scratch, bool releaseMem);
};

void Tree::BSTBTreePolicy_ClearNode_CollectedObjectData(Node*& appNode, void* arFunctor, bool abFreeMemory) {
    Node* node = appNode;
    if (node != nullptr) {
        uint32_t n = node->count;
        if (n != 0) {
            Node** p = node->children;
            do {
                BSTBTreePolicy_ClearNode_CollectedObjectData(*p, arFunctor, abFreeMemory);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_CollectedObjectData(*p, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, node);
            cap -= 10;
            appNode = nullptr;
            return;
        }
        node->next = freeList;
        node->count = 0;
        freeList = node;
        appNode = nullptr;
        return;
    }
    appNode = nullptr;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_CollectedObjectData

// @f4 0x1403cd910  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_LOADED_CELL_DATA {
extern "C" int TESObjectCELL_lambda_1aedf1d0_operator_call(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter {
    uint64_t* ptr;
    UInt64EndIter(const UInt64Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = TESObjectCELL_lambda_1aedf1d0_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_LOADED_CELL_DATA

// @f4 0x1403cda80  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_30017407 {
extern "C" int TESObjectCELL_lambda_30017407_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = TESObjectCELL_lambda_30017407_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_30017407

// @f4 0x1403cdbf0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_TESObjectCELL {
// src: PC_PDB_2019 0x1403cdbf0
struct RunAnimationsParams;
class TESObjectREFR;

// src: PC_PDB_2019 0x1403c7e30
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    BSUntypedPointerHandle(uint32_t handleValue) : value(0) { value = handleValue; }
    ~BSUntypedPointerHandle() { value = 0; }

    uint32_t value;
};

template <class Object, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle.value) {}
    Handle handle;
};

namespace CELLJobs {
int QueueRef(BSPointerHandle<TESObjectREFR> ref, const RunAnimationsParams& params);  // src: PC_PDB_2019 0x1403c7e30
}

class NiRTTI;
extern "C" const NiRTTI BSAttachRefController_ms_RTTI;

// src: reasoned names for the fields read when selecting and retrieving the animation controller.
class NiTimeController {
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;

public:
    void* animationData;
};

class NiObjectNET {
public:
    NiTimeController* GetController(const NiRTTI* type) const;  // src: PC_PDB_2019 0x141b97e00
};

struct LOADED_REF_DATA {
    uint64_t : 64, : 64, : 64, : 64;

    uint16_t iFlags;

    bool UsesSceneController() const { return ((iFlags >> 13) & 1) == 1; }
};

class TESObjectREFR {
    typedef NiObjectNET* (*Get3DFunction)(const TESObjectREFR*);

    const void* const* virtualFunctions;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;

public:
    uint64_t : 64;
    LOADED_REF_DATA* animationState;

    NiObjectNET* Get3D() const {
        return reinterpret_cast<Get3DFunction>(virtualFunctions[140])(this);
    }
};

// src: PC_PDB_2019 0x1403cdbf0 (local type and array allocator).
struct AttachedRefData {
    struct AnimationJob {
        BSPointerHandle<TESObjectREFR> ref;
        int queueIndex;
    };

    AnimationJob* job;
    union {
        TESObjectREFR* ref;
        void* animationData;
    };
};

struct SelectAnimationJob {
    const RunAnimationsParams& params;

    bool operator()(AttachedRefData& entry) const {
        TESObjectREFR* ref = entry.ref;
        LOADED_REF_DATA* state = ref->animationState;
        const bool useSceneController = state ? state->UsesSceneController() : false;
        if (useSceneController) {
            NiTimeController* controller = ref->Get3D()->GetController(&BSAttachRefController_ms_RTTI);
            if (controller) {
                entry.animationData = controller->animationData;
                return false;
            }
        } else {
            entry.job->queueIndex = CELLJobs::QueueRef(entry.job->ref, params);
        }

        return true;
    }
};

class BSScrapArrayAllocator {
    class ScrapHeap* heap;

protected:
    AttachedRefData* data;

private:
    uint32_t capacity;
};

class BSTArrayIterator {
public:
    BSTArrayIterator(AttachedRefData* item = nullptr) : item(item) {}
    BSTArrayIterator(AttachedRefData* const& items, uint32_t count, uint32_t index)
        : item(count == 0 ? nullptr : items + index) {}

    ~BSTArrayIterator() {}

    bool operator!=(BSTArrayIterator other) const { return item != other.item; }
    AttachedRefData& operator*() const { return *item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

    AttachedRefData* item;
};

class AttachedRefArray : BSScrapArrayAllocator, BSTArrayBase {
    AttachedRefData* FirstItem() const {
        return size == 0 ? nullptr : data;
    }

    bool HasMoreBefore(const BSTArrayIterator& pos, uint32_t stopIndex) const {
        return pos != (stopIndex <= size ? BSTArrayIterator(data, size, stopIndex).item : nullptr);
    }

public:
    void BSTArray_ConditionalRemove_TESObjectCELL(const SelectAnimationJob& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1403cdbf0
void AttachedRefArray::BSTArray_ConditionalRemove_TESObjectCELL(const SelectAnimationJob& aFunctor, bool abRemoveFast) {
    BSTArrayIterator pos(FirstItem());
    while (HasMoreBefore(pos, size)) {
        if (!aFunctor(*pos)) {
            ++pos;
            continue;
        }

        AttachedRefData* items = data;
        const uint32_t index = static_cast<uint32_t>(pos.item - items);
        if (abRemoveFast) {
            const uint32_t tailCount = size - index - 1;
            const uint32_t moveCount = tailCount < 1 ? tailCount : 1;
            MoveItems(items, index, size - moveCount, moveCount, sizeof(AttachedRefData));
            if (--size == 0) {
                pos.item = nullptr;
                continue;
            }
        } else if (size == 1) {
            if (items) {
                size = 0;
                pos.item = nullptr;
                continue;
            }
        } else {
            MoveItems(items, index, index + 1, size - index - 1, sizeof(AttachedRefData));
            --size;
        }
        if (!abRemoveFast && size == 0) {
            pos.item = nullptr;
            continue;
        }
        pos.item = data + index;
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_TESObjectCELL

// @f4 0x1403cdd90  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_ecfda5c3 {
extern "C" int TESObjectCELL_lambda_ecfda5c3_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = TESObjectCELL_lambda_ecfda5c3_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ecfda5c3

// @f4 0x1403cdf00  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager {
struct BGSWaterUpdateI {
    virtual ~BGSWaterUpdateI();
    volatile long refCount;
};

struct SmartPtr {
    BGSWaterUpdateI* ptr;
    __forceinline ~SmartPtr() {
        BGSWaterUpdateI* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry {
    SmartPtr key;
    ScatterEntry* next;
    __forceinline ~ScatterEntry() { next = 0; }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const SmartPtr* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x1403cdf00
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const SmartPtr* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key.ptr == arKey->ptr) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager

// @f4 0x1403ce0d0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ConstructItems_NiPoint3 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1403ce0d0
void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ConstructItems_NiPoint3

// @f4 0x1403ce4e0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESObjectCELL(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1403ce610  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_BGSWaterCollisionManager {
// BSTScatterTableEntry of the water-update set: item pointer, next pointer. // src: PDB 1.10.155
struct WaterUpdateEntry
{
    void* item;
    WaterUpdateEntry* pNext;
};

// BSTSetBase of water-update callbacks: uiSize at 0x0C, table at 0x28. // src: PDB 1.10.155
struct WaterUpdateSet
{
    char gap0[0x0C];
    uint32_t uiSize;
    char gap10[0x18];
    WaterUpdateEntry* pTable;

    WaterUpdateEntry* end() const { return pTable != nullptr ? pTable + uiSize : nullptr; }
};

// The disabled flag captured by TESObjectCELL::SetWaterObjectsDisabled's lambda. // src: PDB 1.10.155
struct SetDisabledFunctor
{
    unsigned char abDisabled;
};

// BGSWaterCollisionManager::BGSWaterUpdateI::SetDisabled. // src: PDB 1.10.155
extern "C" void __fastcall BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(void* apObject, unsigned char aDisabled);

// An unused slot stops the scan; used ones are handed to the functor. // src: PDB 1.10.155
static bool IsEmpty(const WaterUpdateEntry* cur, const WaterUpdateEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// BSTSetBase<...>::ForEach<lambda> // src: PDB 1.10.155
extern "C" void __fastcall BSTSetBase_ForEach_BGSWaterCollisionManager(WaterUpdateSet* aSet, const SetDisabledFunctor* arFunctor)
{
    WaterUpdateEntry* pTable = aSet->pTable;
    WaterUpdateEntry* entry = nullptr;
    WaterUpdateEntry* last = nullptr;
    WaterUpdateEntry* scanEnd = nullptr;

    if (pTable != nullptr)
    {
        entry = pTable;
        scanEnd = aSet->end();
        while (IsEmpty(entry, scanEnd))
            ++entry;
    }
    last = aSet->end();

    while (entry != last)
    {
        BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(entry->item, arFunctor->abDisabled);
        do
            ++entry;
        while (entry < scanEnd && entry->pNext == nullptr);
    }
}
}   // namespace ns_BSTSetBase_ForEach_BGSWaterCollisionManager

// @f4 0x1403ce6b0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_27a055d1 {
// Walks a table of 16-byte reference entries and drops the manager's reference
// to each live entry.  src: reasoned from the disassembly

struct RefEntry {
    void* object;
    uint64_t count;
};

struct RefTable {
    uint8_t unknown0[0xc];
    uint32_t capacity;
    uint8_t unknown1[0x18];
    RefEntry* entries;
};

void* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_RemoveReference(void* manager, void* object);

static bool IsEmpty(const RefEntry* cur, const RefEntry* end) {
    return cur < end && cur->count == 0;
}

void BSTSetBase_ForEach_lambda_27a055d1(RefTable* table) {
    RefEntry* last = 0;
    RefEntry* it = 0;
    RefEntry* end = 0;
    if (table->entries) {
        it = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    if (table->entries) {
        last = table->entries + table->capacity;
    }
    while (it != last) {
        void* object = it->object;
        BGSObjectVisibilityManager_RemoveReference(BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(), object);
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_27a055d1

// @f4 0x1403ce760  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_2f03e60b {
class TESObjectREFR;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};

class TESObjectCELL
{
public:
    void AddReference(TESObjectREFR* apRef, bool abSkipList);
};
// src: reasoned names (only the parent cell at +0xb8 is used here)
class TESObjectREFR
{
public:
    char cRefData[0xb8];
    TESObjectCELL* pParentCell;
};

// The lambda passed to ForEach: add every reference back to its parent cell.
struct AddToParentCellFunctor
{
    BSContainer::ForEachResult operator()(TESObjectREFR* const& arpRef) const
    {
        if (arpRef && arpRef->pParentCell)
            arpRef->pParentCell->AddReference(arpRef, false);
        return BSContainer::kContinue;
    }
};

typedef BSTSetBase<BSTSetTraits<TESObjectREFR*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<AddToParentCellFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1403ce760
void BSTSetBase_ForEach_lambda_2f03e60b(const TargetSet* apSet, const AddToParentCellFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_2f03e60b

// @f4 0x1403ce800  bscore/BSTArray.h:700
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_51433d86 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int TESObjectCELL_lambda_51433d86_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_51433d86(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = TESObjectCELL_lambda_51433d86_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_51433d86

// @f4 0x1403ce870  bscore/BSTArray.h:700
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_5848695d {
// Hands every non-null pointer in the array to BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject on the global manager BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData; returns 1.
// Real name unknown.

struct GlobalManager;
extern GlobalManager* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

struct ArrayEntry;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(GlobalManager* manager, ArrayEntry* entry);

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayEntry** begin() { ArrayEntry** p = 0; if (size) p = (ArrayEntry**)data; return p; }
    ArrayEntry** end() { ArrayEntry** p = 0; if (size) p = (ArrayEntry**)data + size; return p; }
};

int BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_5848695d(EntryArray& entries)
{
    for (ArrayEntry** it = entries.begin(), **last = entries.end(); it != last; ++it) {
        if (*it)
            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, *it);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_5848695d

// @f4 0x1403ce8d0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_6544b12f {
// TESObjectCELL::CullChildrenOfMultibounds  // src: PDB 1.10.155


// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char m_pad00[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20  // src: PDB 1.10.155
};

typedef int CELL_CULL_NODE; // TESObjectCELL::CELL_CULL_NODE  // src: PDB 1.10.155

// TESObjectCELL::CullChildrenOfMultibounds::__l15::<lambda>  // src: PDB 1.10.155
struct ShowHideRefFunctor
{
    CELL_CULL_NODE* aeAsProxyForNode;
    bool* abCull;
};

// TESObjectCELL::CullChildrenOfMultibounds::__l45::<lambda>  // src: PDB 1.10.155
struct CullChildFunctor
{
    ShowHideRefFunctor* fnShowHideRef;
};

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AlwaysRenderChildrenIterator
{
    NiAVObject** pCurrent;
};

struct AlwaysRenderChildrenArray : BSTArrayHeapAllocator, BSTArrayBase
{
    AlwaysRenderChildrenIterator begin() const
    {
        AlwaysRenderChildrenIterator it;
        it.pCurrent = size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data);
        return it;
    }

    NiAVObject** end() const
    {
        return size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data) + size;
    }
};

void TESObjectCELL_lambda_4406c6e1_operator_call(ShowHideRefFunctor* apFunctor, TESObjectREFR* apRef); // <lambda>::operator()
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apObject);                     // TESObjectREFR::FindReferenceFor3D

// BSContainer::ForEachResult (BSVisit::BSVisitControl)  // src: PDB 1.10.155
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
};
}

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::ForEach<cull lambda>  // src: PDB 1.10.155
BSContainer::ForEachResult BSTArray_ForEach_lambda_6544b12f(AlwaysRenderChildrenArray* apChildren, const CullChildFunctor* functor)
{
    AlwaysRenderChildrenIterator it[1];
    it[0] = apChildren->begin();
    NiAVObject** itEnd = apChildren->end();
    for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
        TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(*it[0].pCurrent);
        if (pRef != nullptr) {
            pRef->BSHandleRefObject.IncRefCount();
            TESObjectCELL_lambda_4406c6e1_operator_call(functor->fnShowHideRef, pRef);
            pRef->BSHandleRefObject.DecRefCount();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_6544b12f

// @f4 0x1403cea20  bscore/BSTArray.h:700
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_ae3f7c92 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int TESObjectCELL_lambda_ae3f7c92_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_ae3f7c92(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = TESObjectCELL_lambda_ae3f7c92_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_ae3f7c92

// @f4 0x1403cea90  bscore/bstset.h:102
void BSTScatterTableBase_ForEachImpl_lambda_b592087f(void* self, void** value);

void BSTSetBase_ForEach_lambda_b592087f(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_b592087f((uint8_t*)self + 8, &saved);
}

// @f4 0x1403ceab0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_bb39035f {
// Walks a table of 16-byte reference entries and drops the manager's reference
// to each live entry.  src: reasoned from the disassembly

struct RefEntry {
    void* object;
    uint64_t count;
};

struct RefTable {
    uint8_t unknown0[0xc];
    uint32_t capacity;
    uint8_t unknown1[0x18];
    RefEntry* entries;
};

void* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_AddReference(void* manager, void* object);

static bool IsEmpty(const RefEntry* cur, const RefEntry* end) {
    return cur < end && cur->count == 0;
}

void BSTSetBase_ForEach_lambda_bb39035f(RefTable* table) {
    RefEntry* last = 0;
    RefEntry* it = 0;
    RefEntry* end = 0;
    if (table->entries) {
        it = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    if (table->entries) {
        last = table->entries + table->capacity;
    }
    while (it != last) {
        void* object = it->object;
        BGSObjectVisibilityManager_AddReference(BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(), object);
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_bb39035f

// @f4 0x1403ceb50  bscore/BSTArray.h:700
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_bda5cc1b {
// addr: 0x1403ceb50
// src: public symbols PC_PDB_2019 0x1403ceb50
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::ForEach instantiated for a lambda in TESObjectCELL.cpp

class BSFadeNode;

struct Flags
{
    unsigned __int64 uFlags;
    bool GetBit(unsigned __int64 auiMask) const { return (uFlags & auiMask) != 0; }
    void SetBit(bool abSet, unsigned __int64 auiMask) { if (abSet) uFlags |= auiMask; else uFlags &= ~auiMask; }
};

class NiAVObject
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();

    bool GetFlag14() const { return kFlags.GetBit(0x4000); }


    char pad008[0x100];
    Flags kFlags;   // 0x108
};

class BSFadeNode : public NiAVObject
{
public:
    char pad110[0x90];
    float fCurrentFade;      // 0x1A0
    float fCurrentDecalFade; // 0x1A4
    char pad1A8[0xC];
    float fFadeScale;        // 0x1B4
};

struct LocalNiPointer
{
    NiAVObject* _ptr;
    operator NiAVObject*() const { return _ptr; }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct FadeLambda
{
    void operator()(const LocalNiPointer& aspNode) const
    {
        NiAVObject* pNode = aspNode;
        if (pNode && pNode->GetFlag14())
        {
            BSFadeNode* pFade = pNode->IsFadeNode();
            if (pFade)
            {
                pFade->fFadeScale = 1.0f;
                pFade->fCurrentDecalFade = 1.0f;
                pFade->fCurrentFade = 1.0f;
                pFade->kFlags.SetBit(true, 0x2000000000ui64);
            }
        }
    }
};

class NodeArray
{
public:
    LocalNiPointer* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;

    bool empty() const { return uiSize == 0; }
    LocalNiPointer* begin() { return empty() ? 0 : pData; }
    LocalNiPointer* end() { return empty() ? 0 : pData + uiSize; }

    BSContainer::ForEachResult BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_bda5cc1b(const FadeLambda& aFunc);
};

BSContainer::ForEachResult NodeArray::BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_bda5cc1b(const FadeLambda& functor)
{
    LocalNiPointer* pIt = begin();
    LocalNiPointer* pEnd = end();
    for (; pIt != pEnd; ++pIt)
        functor(*pIt);
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_bda5cc1b

// @f4 0x1403cec00  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_d93f6496 {
// Hands every entry of the array (by address) to the manager in BSTSingletonSDMBase_pinstanceS_DynamicNavmesh (DynamicNavmesh_ApplyActivePrecutsToNavmesh); returns 1. Real
// names unknown.

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
void DynamicNavmesh_ApplyActivePrecutsToNavmesh(Manager* manager, void** entry);

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void** begin() { void** p = 0; if (size) p = (void**)data; return p; }
    void** end() { void** p = 0; if (size) p = (void**)data + size; return p; }
};

int BSTArray_ForEach_lambda_d93f6496(EntryArray& entries)
{
    for (void** it = entries.begin(), **last = entries.end(); it != last; ++it)
        DynamicNavmesh_ApplyActivePrecutsToNavmesh(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh, it);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_d93f6496

// @f4 0x1403cec60  shared/pathfinding/navmesh/NavMeshArray.h:108
namespace ns_NavMeshArray_ForEach_lambda_d93f6496 {
extern BSSpinLock NavMeshArray_ArrayAccessLock;
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

struct Entry;
struct EntryProcessor;
extern EntryProcessor* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
void DynamicNavmesh_ApplyActivePrecutsToNavmesh(EntryProcessor* processor, Entry*& entry);

// Walks the items of an EntryArray.
class EntryIterator {
public:
    EntryIterator() : position(0) {}
    Entry*& operator*() const { return *position; }
    EntryIterator& operator++() {
        ++position;
        return *this;
    }
    bool operator!=(const EntryIterator& other) const { return position != other.position; }

    Entry** position;
};

// A BSTArray of entries on the heap.
struct NavMeshArray : BSTArrayHeapAllocator, BSTArrayBase {
    EntryIterator begin() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry**>(data);
        }
        return it;
    }
    EntryIterator end() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry**>(data) + size;
        }
        return it;
    }
    void ForEach();
};

// Hands every entry to the global processor under the global lock.
void NavMeshArray::ForEach() {
    BSReadWriteLock_LockForRead(&NavMeshArray_ArrayAccessLock);
    for (Entry*& entry : *this) {
        DynamicNavmesh_ApplyActivePrecutsToNavmesh(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh, entry);
    }
    BSReadWriteLock_UnlockRead(&NavMeshArray_ArrayAccessLock);
}
}   // namespace ns_NavMeshArray_ForEach_lambda_d93f6496

// @f4 0x1403ced00  bscore/bstset.h:102
void BSTScatterTableBase_ForEachImpl_lambda_e6907606(void* self, void** value);

void BSTSetBase_ForEach_lambda_e6907606(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_e6907606((uint8_t*)self + 8, &saved);
}

// @f4 0x1403cedd0  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_9d229b4f {
// An entry stored in a grid cell; the byte at 0x44 holds its kind.
struct TESObjectCELL
{
    uint8_t pad00[0x44];
    uint8_t cCellState;  // 0x44
};

// A square grid of entries, size cells on each side.
struct GridCellArray
{
    uint8_t pad00[0x10];
    uint32_t iDimension;  // 0x10
};

struct EntryVisitor;

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t x, uint32_t y);
int TESObjectCELL_lambda_9d229b4f_operator_call(EntryVisitor* visitor, TESObjectCELL* entry);

// Visits every grid entry of kind 8, starting at startEntry when one is given, until the visitor stops returning 1.
int GridCellArray_ForEachAttachedCell_lambda_9d229b4f(GridCellArray* grid, EntryVisitor* arFunctor, TESObjectCELL* apStartCell)
{
    int result = 1;
    for (uint32_t x = 0; x < grid->iDimension && result == 1; ++x)
    {
        for (uint32_t y = 0; y < grid->iDimension && result == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                    {
                        continue;
                    }
                    apStartCell = 0;
                }
                result = TESObjectCELL_lambda_9d229b4f_operator_call(arFunctor, entry);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_9d229b4f

// @f4 0x1403cee80  shared/tesforms/world/TESObjectCELL.h:640
namespace ns_TESObjectCELL_ForEachAttachedTransitionCell_lambda_5848695d {
struct ItemArray
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct LOADED_CELL_DATA
{
    char pad00[0xd8];
    ItemArray AttachedTransitionCellA;  // 0xd8
};

struct TESObjectCELL
{
    char pad00[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0

    void TESObjectCELL_ForEachAttachedTransitionCell_lambda_5848695d();
};

extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* manager, void* item);

void TESObjectCELL::TESObjectCELL_ForEachAttachedTransitionCell_lambda_5848695d()
{
    LOADED_CELL_DATA* h = pLoadedData;
    if (h)
    {
        ItemArray& a = h->AttachedTransitionCellA;
        void** it = a.begin();
        void** last = a.end();
        for (; it != last; ++it)
            if (*it) BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, *it);
    }
}
}   // namespace ns_TESObjectCELL_ForEachAttachedTransitionCell_lambda_5848695d

// @f4 0x1403cef30  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_2d4453cd {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Handle
{
    char pad00[0x20];
    struct Ref
    {
        virtual ~Ref();
        virtual void DeleteThis();
        long refs;              // 0x08
    } ref;                      // 0x20 (refs at 0x28)
    char pad30[0x10];
};

struct Child;
Handle* TESObjectREFR_FindReferenceFor3D(Child* child);
void TESObjectCELL_lambda_4406c6e1_operator_call(void* ctx, Handle* handle);

struct NiNode
{
    char pad00[0x128];
    Child** m_kChildren_m_pBase;     // 0x128
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;                 // 0x132

    int NiNode_ForEachChild_lambda_2d4453cd(void** ctx);
};

int NiNode::NiNode_ForEachChild_lambda_2d4453cd(void** aFunctor)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= m_kChildren_m_usSize)
        {
            done = true;
        }
        else
        {
            Child* child = m_kChildren_m_pBase[i];
            if (child)
            {
                Handle* h = TESObjectREFR_FindReferenceFor3D(child);
                if (h)
                {
                    _InterlockedIncrement(&h->ref.refs);
                    TESObjectCELL_lambda_4406c6e1_operator_call(*aFunctor, h);
                    Handle::Ref* r = &h->ref;
                    if ((AtomicDecrement(&r->refs) & 0x3ff) == 0)
                        r->DeleteThis();
                }
            }
            ++i;
        }
    }
    return true;
}
}   // namespace ns_NiNode_ForEachChild_lambda_2d4453cd
