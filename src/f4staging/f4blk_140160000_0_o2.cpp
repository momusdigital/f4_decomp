// src/f4staging/f4blk_140160000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140160010
namespace f4m_140160010 {
struct FixedString
{
    const char* text;
};

struct ModelMaterialSwap
{
    void* vtable;
    FixedString modelPath;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

FixedString* FUN_141b41e70(FixedString* string, const char* text);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_140160010(ModelMaterialSwap* model, const char* path)
{
    AllocationContextScope scope;
    scope.Enter(0x62);
    FUN_141b41e70(&model->modelPath, path);
    scope.Leave();
}
}   // namespace f4m_140160010

// @f4 0x140160060
namespace f4m_140160060 {
struct ModelComponent;
typedef const char* (*GetModelPath)(const ModelComponent* model);

struct ModelComponent
{
    const GetModelPath* virtualMethods;

    const char* ModelPath() const
    {
        const size_t modelPathIndex = 7;
        return virtualMethods[modelPathIndex](this);
    }
};

void FUN_140160060(const ModelComponent* model, char* path)
{
    const size_t pathCapacity = 260;
    strcpy_s(path, pathCapacity, model->ModelPath());
    if (char* extension = strrchr(path, '.'))
        strcpy_s(extension, pathCapacity - (extension - path), "_far.NIF");
}
}   // namespace f4m_140160060

// @f4 0x1401601e0
namespace f4m_1401601e0 {
extern "C" void FUN_140160240(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h);

extern "C" void FUN_1401601e0(void* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* p = static_cast<uint8_t*>(self);
    FUN_140160240(p + 0x10, p + 0x28, p + 0x29, p + 0x20, p + 0x2A, p + 0x18, p + 0x2B, arg);
}
}   // namespace f4m_1401601e0

// @f4 0x140160230
namespace f4m_140160230 {
// src: PC_PDB_2019 0x140160230
namespace BSResource {
    struct ID;
}
class TESFile;

namespace {
    template <class Allocator>
    void LoadModelChildDataChunkIntoArrays_Helper(
        BSTArray<BSResource::ID, Allocator>& arTextureA,
        unsigned char& aruiNumTexturesSRGB,
        BSTArray<unsigned int, Allocator>& arAddOnsA,
        BSTArray<BSResource::ID, Allocator>& arMaterialsA,
        TESFile* apFile);
}

class TESModel
{
public:
    static void LoadModelChildDataChunkIntoArrays(
        BSTArray<BSResource::ID, BSTArrayHeapAllocator>& arTextureA,
        unsigned char& aruiNumTexturesSRGB,
        BSTArray<unsigned int, BSTArrayHeapAllocator>& arAddOnsA,
        BSTArray<BSResource::ID, BSTArrayHeapAllocator>& arMaterialsA,
        TESFile* apFile);
};

// src: PC_PDB_2019 0x140160230
void TESModel::LoadModelChildDataChunkIntoArrays(
    BSTArray<BSResource::ID, BSTArrayHeapAllocator>& arTextureA,
    unsigned char& aruiNumTexturesSRGB,
    BSTArray<unsigned int, BSTArrayHeapAllocator>& arAddOnsA,
    BSTArray<BSResource::ID, BSTArrayHeapAllocator>& arMaterialsA,
    TESFile* apFile)
{
    LoadModelChildDataChunkIntoArrays_Helper(
        arTextureA, aruiNumTexturesSRGB, arAddOnsA, arMaterialsA, apFile);
}
}   // namespace f4m_140160230

// @f4 0x140160560
namespace f4m_140160560 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_141b42170(uint64_t);
uint64_t FUN_14014dad0(uint64_t, uint64_t);

extern unsigned char DAT_1436ce358[];
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cb328[];

uint64_t FUN_140160560(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_142936c62(arg1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce358), 0);
    if (!(callResult1 != 0)) {
        const uint64_t callResult2 = FUN_142936c62(arg1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cb328), static_cast<uint32_t>(callResult1));
        const uint64_t callResult3 = FUN_14014dad0(arg1, callResult2);
        if (!(callResult3 != 0)) {
            return callResult3;
        }
        return FUN_141b42170(callResult3 + 0x8);
    }
    return FUN_141b42170(callResult1 + 0x8);
}
}   // namespace f4m_140160560

// @f4 0x1401605e0
namespace f4m_1401605e0 {
struct TESForm {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual const char* GetName();
    uint8_t pad8[0x12];
    uint8_t formType;
};

struct TESObjectREFR;

extern uint8_t DAT_142c4bb83;
extern uint8_t DAT_1436ce358[];
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436cb328[];
void* FUN_142936c62(void* obj, int offset, void* from, void* to, int isRef);
TESForm* FUN_14014dad0(TESForm*, TESObjectREFR*);
const char* FUN_1405b2ee0(TESForm*, int);

const char* FUN_1401605e0(TESForm* form)
{
    if (form != nullptr)
    {
        TESForm* target = (TESForm*)FUN_142936c62(form, 0, DAT_1436cb140, DAT_1436ce358, 0);
        if (target == nullptr)
        {
            TESObjectREFR* refr = (TESObjectREFR*)FUN_142936c62(form, 0, DAT_1436cb140, DAT_1436cb328, 0);
            target = FUN_14014dad0(form, refr);
            if (target == nullptr)
            {
                if (form->formType == 0x2d)
                {
                    return FUN_1405b2ee0(form, 0);
                }
                return reinterpret_cast<const char*>(&DAT_142c4bb83);
            }
        }
        return target->GetName();
    }
    return reinterpret_cast<const char*>(&DAT_142c4bb83);
}
}   // namespace f4m_1401605e0

// @f4 0x140160680
namespace f4m_140160680 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_140160060(uint64_t, uint64_t);

extern unsigned char DAT_1436ce358[];
extern unsigned char DAT_1436cb140[];

void FUN_140160680(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult431 = FUN_142936c62(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce358), 0);
        if (!(callResult431 == 0)) {
            FUN_140160060(callResult431, arg1);
        }
    }
}
}   // namespace f4m_140160680

// @f4 0x1401606d0
namespace f4m_1401606d0 {
// src: PC_PDB_2019 0x1401606d0
// Shared/FormComponents/TESModel.cpp

namespace BSResource
{
    class ID;
    class Location;

    bool Exists(const char* apPath, Location* apLocation);
}

namespace BSFaceGenUtils
{
    bool VerifyFileOkay(const char* apPath, bool abCheckPath);
}

class FixedLengthMemoryManagementPol
{
public:
    char Buffer[260];  // 0x000
};

template <class T, unsigned int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    bool Set(const char* apString, unsigned __int64 auiMaxLen = 0);
    BSStringT& operator+=(const char* apString);

    const char* c_str() const { return pString ? pString : ""; }

    char* pString;           // 0x108
    unsigned short sLen;     // 0x110
    unsigned short sMaxLen;  // 0x112
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void Unk08();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void Unk20();
    virtual void Unk28();
    virtual void CopyComponent(BaseFormComponent* apCopy);
    virtual const char* GetModelName() const;
};

class TESModel : public BaseFormComponent
{
public:
    bool GetFacebonesModelAvailability();

    BSFixedString cModel;            // 0x08
    BSResource::ID* pTexturesA;      // 0x10
    BSResource::ID* pMaterialsA;     // 0x18
    unsigned int* pAddonsA;          // 0x20
    unsigned char uiNumTextures;     // 0x28
    unsigned char uiNumTexturesSRGB; // 0x29
    unsigned char uiNumAddons;       // 0x2A
    unsigned char NumMaterials;      // 0x2B
    unsigned char cFlags;            // 0x2C
};

class NiFilename
{
public:
    bool GetFullPath(char* apPath, unsigned int auiSize) const;

    char m_directory[256];       // 0x000
    char m_drive[3];             // 0x100
    char m_extension[256];       // 0x103
    char m_filename[256];        // 0x203
    char m_subDirectory[256];    // 0x303
};

class PathParts : public NiFilename
{
public:
    PathParts(const char* apPath);
};

bool TESModel::GetFacebonesModelAvailability()
{
    const char* pModelName = GetModelName();
    if (!pModelName || !*pModelName)
        return false;

    bool bFileOkay = false;

    BSStringT<char, 260, FixedLengthMemoryManagementPol> fileName;
    fileName.Set("Meshes\\");
    fileName += GetModelName();

    bFileOkay = BSFaceGenUtils::VerifyFileOkay(fileName.c_str(), true);
    if (bFileOkay)
    {
        char filePath[260];
        PathParts faceBoneFile(fileName.c_str());

        fileName.Set(faceBoneFile.m_filename);
        fileName += "_faceBones";
        strcpy_s(faceBoneFile.m_filename, sizeof(faceBoneFile.m_filename), fileName.c_str());

        faceBoneFile.GetFullPath(filePath, sizeof(filePath));
        bFileOkay = BSResource::Exists(filePath, 0);
    }
    return bFileOkay;
}
}   // namespace f4m_1401606d0

// @f4 0x140160810
namespace f4m_140160810 {
class ResourceBatch {
public:
    virtual ~ResourceBatch() throw();
    unsigned char state[0x28];
    volatile long references;
    unsigned char loadState[0x4c];
    bool defer;
};

void FUN_141ca7d50(ResourceBatch*) throw();

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles;
}
namespace BSTextureDB {
class QueuedHandles;
}

template <class Handles>
class BSAutoQueuedResourceCollection {
public:
    BSAutoQueuedResourceCollection(void* spec, uint32_t kind) throw()
        : batch(0), specification(spec), kind(kind) {}

    virtual ~BSAutoQueuedResourceCollection() throw() {
        if (batch)
            FUN_141ca7d50(batch);
        ResourceBatch* last = batch;
        if (last)
        {
            long count = _InterlockedDecrement(&last->references);
            if (count == 0)
                delete last;
        }
    }

    ResourceBatch* batch;
    void* specification;
    uint32_t kind;
};

typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> ModelQueue;
typedef BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> TextureQueue;

struct QueueSpec {
    unsigned char state[0xf];
    uint8_t kind;
};

struct RecordData {
    unsigned char data[0x198];
    void* path;
};

struct ModelSource {
    unsigned char base[0x68];
    unsigned char model[0x50];
    RecordData* detail;
    unsigned char state[2];
    uint8_t flags;
};

struct ModelQueueOptions {
    uint32_t attributes;
    uint32_t index;
    uint8_t stream : 1;
    uint8_t preload : 1;
    uint8_t queue : 1;
    uint8_t track : 1;
    uint8_t blocking : 1;
    uint8_t fallback : 1;
};

struct ModelList {
    unsigned char attributes[0x20];
    uint32_t* ids;
    unsigned char flags[2];
    uint8_t count;
};

extern void* DAT_1458cf080;
ResourceBatch** FUN_1400eb450(TextureQueue*) throw();
ModelSource* FUN_1401128c0(void*, uint32_t) throw();
void FUN_140160c40(void*, TextureQueue*, uint32_t) throw();
ResourceBatch** FUN_14007a5e0(ModelQueue*) throw();
void FUN_1401376b0(ResourceBatch*, void*, ModelQueueOptions*) throw();
uint32_t FUN_141b42170(void**) throw();
void* FUN_141b41fe0(void**) throw();
void FUN_141c97ef0(ResourceBatch*, void*, bool, bool, uint32_t, bool, bool, bool) throw();

void FUN_140160810(const ModelList& list, QueueSpec* specification, uint32_t flags) {
    if (list.count <= 0)
        return;

    const uint32_t kind = specification->kind;
    ModelQueueOptions options;
    options.attributes = 1;
    options.index = flags;
    options.stream = 1;
    options.preload = 0;
    options.queue = 1;
    options.track = 1;
    options.blocking = 0;
    options.fallback = 1;
    ModelQueue models(specification, kind);
    TextureQueue textures(specification, kind);

    (*FUN_1400eb450(&textures))->defer = false;
    for (uint32_t i = 0; i < list.count; ++i) {
        ModelSource* model = FUN_1401128c0(DAT_1458cf080, list.ids[i]);
        if (model && !(model->flags & 2)) {
            FUN_140160c40(model->model, &textures, flags);
            ResourceBatch* modelBatch = *FUN_14007a5e0(&models);
            FUN_1401376b0(modelBatch, model->model, &options);
            RecordData* detail = model->detail;
            if (detail && FUN_141b42170(&detail->path)) {
                void* path = FUN_141b41fe0(&detail->path);
                FUN_141c97ef0(*FUN_1400eb450(&textures), path, true, false, 0, false, false, true);
            }
        }
    }
}
}   // namespace f4m_140160810

// @f4 0x140160b60
namespace f4m_140160b60 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(void* once, void* state);

// The object the context caches, reference-counted at +0x30.
// src: reasoned name
struct CachedObject
{
    virtual void Destroy(int aFlag);  // vtable slot 0
    char pad08[0x28];
    volatile long m_refCount;  // +0x30
};

// The context the elements are built from.  src: reasoned name
struct BuildContext
{
    char pad0[8];
    CachedObject* m_pCached;  // +0x08
    void* m_pField10;         // +0x10
    int m_iField18;           // +0x18
};

// The owner of the element data.  src: reasoned name
struct BuildOwner
{
    char pad0[0x18];
    void* m_pData;             // +0x18
    char pad20[0x0B];
    unsigned char m_ucCount;   // +0x2B
};

void* FUN_141c9d210(void* aObject, int aValue, void* aSource);

// One stored element, twelve bytes.  src: reasoned name
struct Element12
{
    char pad0[12];
};
void FUN_141c9d2f0(void* aObject, void* aElement, bool aFlag);

// Builds one cached object for each entry and feeds it the element.
// src: reasoned name
void FUN_140160b60(BuildOwner* self, BuildContext* ctx)
{
    for (unsigned int i = 0; i < self->m_ucCount; ++i)
    {
        if (!ctx->m_pCached)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

            CachedObject* created = (CachedObject*)DAT_1438cc980.Allocate(0xd0, 0, false);
            if (created)
                created = (CachedObject*)FUN_141c9d210(created, ctx->m_iField18, ctx->m_pField10);

            CachedObject* old = ctx->m_pCached;
            if (created != old)
            {
                if (created)
                    _InterlockedIncrement(&created->m_refCount);
                ctx->m_pCached = created;
                if (old)
                {
                    long count = _InterlockedDecrement(&old->m_refCount);
                    if (count == 0)
                        old->Destroy(1);
                }
            }
        }
        FUN_141c9d2f0(ctx->m_pCached, &((Element12*)self->m_pData)[i], 1);
    }
}
}   // namespace f4m_140160b60

// @f4 0x140160db0
namespace f4m_140160db0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140160db0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140160db0

// @f4 0x140160e00
namespace f4m_140160e00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140160e00(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140160e00

// @f4 0x140160e60
namespace f4m_140160e60 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140160e60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140160e60

// @f4 0x140160ee0
namespace f4m_140160ee0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140160ee0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140160ee0

// @f4 0x140160f70
namespace f4m_140160f70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140160f70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140160f70

// @f4 0x140160fc0
namespace f4m_140160fc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140160fc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140160fc0
