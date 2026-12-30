// Functions of shared/tesforms/gameplay/BGSCameraPathManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiTMallocInterface.h"
#include "TESObjectREFR.h"
#include "types/BGSCameraPath.h"

// @f4 0x1404a1ce0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCameraPathManager_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCameraPathManager_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSCameraPathManager_lambda_3917b636_operator_call

// @f4 0x1404a1d30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCameraPathManager_lambda_4b841932_operator_call {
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

bool BGSCameraPathManager_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSCameraPathManager_lambda_4b841932_operator_call

// @f4 0x1404a1d80  shared/tesforms/gameplay/BGSCameraPathManager.cpp:29
namespace ns_BGSCameraPathManager_ctor {

// src: RTTI (vtable ??_7NiFormArray@@6B@)
class NiFormArray
{
public:
    NiFormArray()
    {
        capacity = 0;
        growBy = 1;
        count = 0;
        forms = 0;
    }
    virtual ~NiFormArray();

    void* forms;
    void* capacity;
    uint32_t count;
    uint32_t growBy;
};

// src: RTTI (vtable ??_7?$NiTPrimitiveArray@PEAVBGSCameraPath@@@@6B@)
template <class T>
class NiTPrimitiveArray
{
public:
    NiTPrimitiveArray()
    {
        maxSize = 0;
        growBy = 1;
        size = 0;
        firstEmpty = 0;
        base = 0;
    }
    virtual ~NiTPrimitiveArray();

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t firstEmpty;
    uint16_t growBy;
};

class CameraPathCollection
{
public:
    CameraPathCollection();

    NiFormArray forms;
    NiTPrimitiveArray<BGSCameraPath*> paths;
    void* current;
};

// src: reasoned name (constructor of the holder of a NiFormArray and a camera path array)
CameraPathCollection::CameraPathCollection() : current(0)
{
}
}   // namespace ns_BGSCameraPathManager_ctor

// @f4 0x1404a1dd0  shared/tesforms/gameplay/BGSCameraPathManager.cpp:35
namespace ns_BGSCameraPathManager_dtor {
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void* NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable;
extern "C" void* NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;

struct BGSCameraPathManager {
    void* vtable;
    void* PathArray_m_pBase;
    uint32_t PathArray_m_uiMaxSize;
    uint32_t PathArray_m_uiSize;
    uint32_t unk18;
    uint32_t unk1c;
    void* vtable20;
    void* unk28;
};

extern "C" void BGSCameraPathManager_dtor(BGSCameraPathManager* self)
{
    self->vtable20 = &NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable;
    NiFree_NiMemoryDefines(self->unk28);
    void* ptr = self->PathArray_m_pBase;
    self->vtable = &NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_NiMemoryDefines(ptr);
}
}   // namespace ns_BGSCameraPathManager_dtor

// @f4 0x1404a1e10  shared/tesforms/gameplay/BGSCameraPathManager.cpp:41
namespace ns_BGSCameraPathManager_CreateDefaultPath {
// The singleton is a camera-path form that is looked up lazily.  src: RTTI names
// BGSCameraPath / TESForm and the string literal "DefaultCameraPath" in the image.

struct CameraPathObj {
    void* vtable;
};

struct BGSCameraPathManager {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    void CreateDefaultPath();
};

extern "C" {
extern CameraPathObj* BGSCameraPathManager_pDefaultPath;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char TESForm_RTTI_Type_Descriptor;
extern char BGSCameraPath_RTTI_Type_Descriptor;

void* TESForm_GetFormByNumericID(int);
void* RTDynamicCast(void*, int, const void*, const void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* BGSCameraPath_ctor(void*);
void NiFormArray_InsertFormAt(void*, int, void*);
}

typedef void (*SetPathFn)(void*, int, bool);
typedef void (*LoadPathFn)(void*, const char*);

void BGSCameraPathManager::CreateDefaultPath()
{
    if (BGSCameraPathManager_pDefaultPath == nullptr) {
        CameraPathObj* path;
        void* form = TESForm_GetFormByNumericID(0x16);
        path = nullptr;
        CameraPathObj* cast = (CameraPathObj*)RTDynamicCast(form, 0, &TESForm_RTTI_Type_Descriptor, &BGSCameraPath_RTTI_Type_Descriptor, 0);
        BGSCameraPathManager_pDefaultPath = cast;
        if (cast == nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* found = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, 0);
            if (found != nullptr) {
                path = (CameraPathObj*)BGSCameraPath_ctor(found);
                BGSCameraPathManager_pDefaultPath = path;
            } else {
                BGSCameraPathManager_pDefaultPath = path;
            }
            void** vt = (void**)path->vtable;
            ((SetPathFn)vt[0x208 / 8])(path, 0x16, true);
            CameraPathObj* singleton = BGSCameraPathManager_pDefaultPath;
            void** vt2 = (void**)singleton->vtable;
            ((LoadPathFn)vt2[0x1d8 / 8])(singleton, "DefaultCameraPath");
            NiFormArray_InsertFormAt(this, unk14, BGSCameraPathManager_pDefaultPath);
        }
    }
}
}   // namespace ns_BGSCameraPathManager_CreateDefaultPath

// @f4 0x1404a1f10  shared/tesforms/gameplay/BGSCameraPathManager.cpp:58
extern void* BGSCameraPathManager_pDefaultPath;

void* BGSCameraPathManager_GetDefaultPath()
{
    return BGSCameraPathManager_pDefaultPath;
}

// @f4 0x1404a1f20  shared/tesforms/gameplay/BGSCameraPathManager.cpp:66
// src: PC_PDB_2019 0x1404a1f20



// A small dynamic array owned by an engine object.
template <class T, class ALLOC>
class NiTArray {
public:
    void SetSize(uint32_t uiNewSize);

public:
    void* m_vtable;
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usNumUsed;
    uint16_t m_usGrowBy;
};

class BGSCameraPathManager {
public:
    void AddLoadedPath(BGSCameraPath* apPath);

public:
    void* m_vtable;                                                             // 0x00
    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> m_paths;       // 0x08
    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> m_loadedPaths; // 0x20
};

void BGSCameraPathManager::AddLoadedPath(BGSCameraPath* apPath)
{
    if (!apPath)
        return;

    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>>& paths = m_loadedPaths;
    uint32_t uiIndex = paths.m_usSize;
    if (uiIndex >= paths.m_usMaxSize)
        paths.SetSize(uiIndex + paths.m_usGrowBy);
    if (uiIndex >= paths.m_usSize)
    {
        paths.m_usSize = static_cast<uint16_t>(uiIndex + 1);
        ++paths.m_usNumUsed;
    }
    else if (!paths.m_pBase[uiIndex])
    {
        ++paths.m_usNumUsed;
    }
    paths.m_pBase[uiIndex] = apPath;
}

// @f4 0x1404a2010  shared/tesforms/gameplay/BGSCameraPathManager.cpp:81
namespace ns_BGSCameraPathManager_InitLoadedPaths {
class TESFileArray;
struct BGSCameraPath
{
    void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;

    bool IsInitialized() const
    {
        return (iFormFlags & 8) ? true : false;
    }
};

void TESForm_InitItem(BGSCameraPath* shot);
bool BGSCameraPath_InitParents(BGSCameraPath* shot, bool linkNextShot);

struct CameraShotArray
{
    void* vtable;
    BGSCameraPath** entries;
    uint16_t capacity;
    uint16_t length;
    uint16_t count;
    uint16_t growth;

    void ClearAt(uint32_t index)
    {
        if (index >= length)
            length = static_cast<uint16_t>(index + 1);
        else if (entries[index])
            count += static_cast<uint16_t>(-1);
        entries[index] = 0;
    }
};
void NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_Compact(CameraShotArray* shots);

struct BGSCameraPathManager
{
    void* vtable;
    void* PathArray_m_pBase;
    void* shotData;
    void* sourceData;
    CameraShotArray shots;

    void BGSCameraPathManager_InitLoadedPaths();
};

void BGSCameraPathManager::BGSCameraPathManager_InitLoadedPaths()
{
    const uint32_t length = shots.length;
    for (uint32_t index = 0; index < length; ++index)
    {
        BGSCameraPath* shot = shots.entries[index];
        if (shot && !shot->IsInitialized())
        {
            TESForm_InitItem(shot);
            if (!BGSCameraPath_InitParents(shot, false))
                continue;
        }
        shots.ClearAt(index);
    }
    return NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_Compact(&shots);
}
}   // namespace ns_BGSCameraPathManager_InitLoadedPaths

// @f4 0x1404a20e0  shared/tesforms/gameplay/BGSCameraPathManager.cpp:131
namespace ns_BGSCameraPathManager_DestroyRootPathArrayForms {


// Gamebryo NiTArray (16-bit sizes)
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();

    unsigned short GetSize() const { return m_usSize; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAll()
    {
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = 0;
        m_usSize = 0;
        m_usESize = 0;
    }

    T* m_pBase;                 // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// Gamebryo NiTLargeArray (32-bit sizes)
template <class T>
class NiTLargePrimitiveArray
{
public:
    virtual ~NiTLargePrimitiveArray();

    unsigned int GetSize() const { return m_uiSize; }
    void RemoveAll()
    {
        for (unsigned int i = 0; i < m_uiSize; i++)
            m_pBase[i] = 0;
        m_uiSize = 0;
        m_uiESize = 0;
    }

    T* m_pBase;                 // 0x08
    unsigned int m_uiMaxSize;   // 0x10
    unsigned int m_uiSize;      // 0x14
    unsigned int m_uiESize;     // 0x18
    unsigned int m_uiGrowBy;    // 0x1c
};

class NiFormArray : public NiTLargePrimitiveArray<TESForm*>
{
public:
    TESForm* GetFormAt(unsigned int uiIndex) const;
};

extern TESForm* BGSCameraPathManager_pDefaultPath;

class BGSCameraPathManager
{
public:
    void DestroyRootPathArrayForms();

    NiFormArray PathArray;                              // 0x00
    NiTPrimitiveArray<BGSCameraPath*> LoadedPathArray;  // 0x20
    TESObjectREFR* pEvaluatingActionRef;                // 0x38
};

// src: PC_PDB_2019 0x1404a20e0
void BGSCameraPathManager::DestroyRootPathArrayForms()
{
    unsigned int uiCount = PathArray.GetSize();
    for (unsigned int i = 0; i < uiCount; i++)
    {
        BGSCameraPath* pPath = dynamic_cast<BGSCameraPath*>(PathArray.GetFormAt(i));
        if (pPath)
            delete pPath;
    }
    unsigned int uiLoaded = LoadedPathArray.GetSize();
    for (unsigned int i = 0; i < uiLoaded; i++)
    {
        BGSCameraPath* pPath = LoadedPathArray.GetAt(i);
        if (pPath)
            delete pPath;
    }
    LoadedPathArray.RemoveAll();
    BGSCameraPathManager_pDefaultPath = 0;
    PathArray.RemoveAll();
}
}   // namespace ns_BGSCameraPathManager_DestroyRootPathArrayForms

// @f4 0x1404a21e0  shared/tesforms/gameplay/BGSCameraPathManager.cpp:160
// Returns the object itself.
void* BGSCameraPathManager_GetRootPathArray(void* self) { return self; }

// @f4 0x1404a21f0  shared/tesforms/gameplay/BGSCameraPathManager.cpp:170
namespace ns_BGSCameraPathManager_GetCameraPathToPlay {
struct ConditionItem;
struct CameraTarget;
struct CameraContext;

struct FormHeader
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct BGSCameraPath
{
    FormHeader form;
    ConditionItem* conditions;
    BGSCameraPath* parentPath;
    BGSCameraPath* previousPath;
};

struct BGSCameraPathManager
{
    void* allocator;
    BGSCameraPath** PathArray_m_pBase;
    uint32_t PathArray_m_uiMaxSize;
    uint32_t PathArray_m_uiSize;
    CameraContext* selectionContext;
    CameraTarget* dialogueSubject;
    CameraTarget* LoadedPathArray_m_pBase;
    CameraTarget* previousTarget;
    CameraTarget* pEvaluatingActionRef;
    BGSCameraPath* GetCameraPathToPlay(CameraTarget* target, CameraContext* context, uint32_t* selection);
};

BGSCameraPath* NiFormArray_GetFormAt(BGSCameraPathManager* collection, uint32_t index);
BGSCameraPath* BGSCameraPath_GetCameraPathToPlay(BGSCameraPath* path, CameraTarget* target, CameraContext* context);
bool BGSCameraPath_GetAllowNoShots(const BGSCameraPath* path);

BGSCameraPath* BGSCameraPathManager::GetCameraPathToPlay(CameraTarget* apActionRef, CameraContext* apTargetRef, uint32_t* afMaxTime)
{
    pEvaluatingActionRef = apActionRef;
    BGSCameraPath* selected = nullptr;
    if (apActionRef)
    {
        const uint32_t count = PathArray_m_uiSize;
        bool searching = true;
        for (uint32_t index = 0; index < count && searching; ++index)
        {
            BGSCameraPath* path = NiFormArray_GetFormAt(this, index);
            if (path)
            {
                selected = BGSCameraPath_GetCameraPathToPlay(path, apActionRef, apTargetRef);
            }
            if (selected)
            {
                searching = false;
            }
        }
        if (selected && BGSCameraPath_GetAllowNoShots(selected) && (selected->previousPath || selected->parentPath))
        {
            selected = nullptr;
        }
    }
    if (!selected)
    {
        *afMaxTime = 0;
    }
    pEvaluatingActionRef = nullptr;
    return selected;
}
}   // namespace ns_BGSCameraPathManager_GetCameraPathToPlay

// @f4 0x1404a22e0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCameraPathManager_lambda_5195af63_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1404a2360  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCameraPathManager_lambda_ab133951_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCameraPathManager_lambda_ab133951_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSCameraPathManager_lambda_ab133951_operator_call

// @f4 0x1404a23f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCameraPathManager_lambda_aab047e1_operator_call {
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

bool BGSCameraPathManager_lambda_aab047e1_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSCameraPathManager_lambda_aab047e1_operator_call

// @f4 0x1404a2440  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCameraPathManager_lambda_aab047e1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1404a24c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCameraPathManager_lambda_ea9478a6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSCameraPathManager_lambda_ea9478a6_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSCameraPathManager_lambda_ea9478a6_operator_call

// @f4 0x1404a24e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSCameraPathManager_lambda_ea9478a6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1404a2510  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_ctor {
// NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> (Gamebryo array of 8-byte BGSCameraPath* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_BGSCameraPath {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> (src: RTTI)
extern const void* const NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>>(maxSize, growBy)
NiTArray_BGSCameraPath* ConstructNiTArray_BGSCameraPath(NiTArray_BGSCameraPath* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_ctor

// @f4 0x1404a2560  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_BGSCameraPath_ctor {
// NiTPrimitiveArray<BGSCameraPath*>, a NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_BGSCameraPath {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> base and of NiTPrimitiveArray<BGSCameraPath*> (src: RTTI)
extern const void* const NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable[];
extern const void* const NiTPrimitiveArray_BGSCameraPath_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<BGSCameraPath*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_BGSCameraPath* ConstructNiTPrimitiveArray_BGSCameraPath(NiTPrimitiveArray_BGSCameraPath* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_BGSCameraPath_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_BGSCameraPath_ctor

// @f4 0x1404a2600
namespace ns_NiTArray_scalar_deleting_dtor_BGSCameraPath {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTArray_scalar_deleting_dtor_BGSCameraPath(void** self, uint32_t flags) {
    self[0] = NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_BGSCameraPath

// @f4 0x1404a2670
// NiTPrimitiveArray<BGSCameraPath *> scalar deleting destructor // src: PDB 1.10.155

extern const void *NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void *NiFree_NiMemoryDefines(void *ptr);
void MemoryManager_UpdateInitState(unsigned char *cbuffer, unsigned int *uiinitFence);
void MemoryManager_Deallocate(unsigned char *cbuffer, void *ptr, int a3);

void *NiTPrimitiveArray_BGSCameraPath_scalar_deleting_dtor(void *pThis, int a2)
{
    *(const void **)(pThis) = NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_vftable;
    NiFree_NiMemoryDefines(*(void **)((char *)pThis + 8));
    if ((a2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pThis, 0);
    }
    return pThis;
}

// @f4 0x1404a26e0  gamebryo/corelibs/nimain/NiTArray.inl:203
namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_Add {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetSize(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAt(Object* object, uint32_t count, void* source);

uint32_t NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_Add(Object* object, void* element)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetSize(object, count + object->unknown016, capacity);
    NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAt(object, count, element);
    return count;
}
}   // namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_Add

// @f4 0x1404a2740  gamebryo/corelibs/nimain/NiTArray.inl:400
namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_Compact {
extern "C" void* NiMalloc_uint64(uint64_t size);
extern "C" void NiFree_NiMemoryDefines(void* ptr);

struct Cls {
    uint8_t unk00[8];
    void** data;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
};

extern "C" void NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_Compact(Cls* self)
{
    uint16_t ax = self->unk14;
    uint16_t dx = self->unk12;
    if (ax == dx) {
        return;
    }
    uint16_t di = 0;
    if (ax != 0) {
        uint16_t cx = di;
        uint16_t r8w = di;
        if (di < dx) {
            do {
                void** data2 = self->data;
                void* rdx = data2[cx];
                if (rdx != nullptr) {
                    if (data2[r8w] != rdx) {
                        data2[r8w] = rdx;
                    }
                    ++r8w;
                }
                ++cx;
            } while (cx < self->unk12);
        }
    }
    uint16_t ax2 = self->unk14;
    void** rsi = self->data;
    self->unk12 = ax2;
    self->unk10 = ax2;
    if (ax2 != 0) {
        void** rax = static_cast<void**>(NiMalloc_uint64(static_cast<uint64_t>(ax2) << 3));
        self->data = rax;
        if (di < self->unk12) {
            do {
                uint16_t idx = di;
                ++di;
                self->data[idx] = rsi[idx];
            } while (di < self->unk12);
        }
    } else {
        self->data = nullptr;
    }
    NiFree_NiMemoryDefines(rsi);
}
}   // namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_Compact

// @f4 0x1404a2910  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAt {
// src: New Vegas Pointer-array NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAt with occupied-entry count reference.
struct PointerArray {
    virtual ~PointerArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAt(unsigned int uiIndex, char* const& element);
};
void PointerArray::NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAt(unsigned int uiIndex, char* const& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != 0)
                m_usESize++;
        }
        else
        {
            if (element != 0)
            {
                if (m_pBase[uiIndex] == 0)
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != 0)
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
}   // namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAt

// @f4 0x1404a2980  gamebryo/corelibs/nimain/NiTArray.inl:189
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetSize(unsigned int capacity);
    void NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAt(unsigned int index, char* const& element);
    unsigned int NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAtGrow(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAtGrow(unsigned int index, char* const& element)
{
    if (index >= capacity)
        NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetSize(index + growth);
    NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetAt(index, element);
    return index;
}

// @f4 0x1404a29d0  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetSize {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetSize(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_SetSize

// @f4 0x1429cf6a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSCameraPathManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSCameraPathManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSCameraPathManager, 0);
}
