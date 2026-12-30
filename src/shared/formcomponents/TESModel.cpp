// Functions of shared/formcomponents/TESModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "shared/ArrayCount.h"
#include "shared/ManagedObject.h"
#include "BaseFormComponent.h"
#include "shared/FixedString.h"
#include "TESObjectREFR.h"
#include "types/TESModel.h"

// @f4 0x14015fd20  shared/formcomponents/TESModel.cpp:67
namespace ns_TESModel_ctor {

struct TESModel
{
	void** pVtable;
	BSFixedString cModel;
};
extern void* TESModel_vftable[];
void BSFixedString_ctor(void* apThis);
void TESModel_InitializeDataComponent(TESModel* apThis);

TESModel* TESModel_ctor(TESModel* apThis)
{
	apThis->pVtable = TESModel_vftable;
	BSFixedString_ctor(&apThis->cModel);
	TESModel_InitializeDataComponent(apThis);
	return apThis;
}
}   // namespace ns_TESModel_ctor

// @f4 0x14015fd60  shared/formcomponents/TESModel.cpp:95
namespace ns_TESModel_dtor {
// src: RTTI - the two addresses this stores into the object's first word are, by the
// executable's own symbols, ??_7TESModel@@6B@ and ??_7BaseFormComponent@@6B@, and the function
// it calls in between is a slot of the first of those. So this is the part of a TESModel that
// belongs to TESModel: it runs while the object still answers as a TESModel, releases the
// string the class owns, and ends by leaving the object answering as its base. Its callers are
// the destructors of the forms that derive from it, which is why so many functions call it.
//
// The real name of this function is a destructor, and it cannot be spelled here: reproducing
// the mangled name of a virtual destructor needs a polymorphic class, and a polymorphic class
// owns its own vptr, so neither of the two vptr writes below could be written. It stays the
// placeholder with its provenance.

// A pooled string handle: one machine word, released through the shared five-byte destructor
// thunk. The type is not in include/ yet (Q5).
struct BSFixedString
{
    ~BSFixedString();

    const char* text; // +0x00
};

// A vtable, insofar as this function knows about one: it only ever stores the address of one.
struct Vftable
{
    const void* slot00; // +0x00
};

// src: RTTI (??_7TESModel@@6B@)
extern const Vftable TESModel_vftable;
// src: RTTI (??_7BaseFormComponent@@6B@)
extern const Vftable BaseFormComponent_vftable;

// What a TESModel gives up before the class is done with the object. Not in include/, and no
// name for it here (Q5).
struct TESModel
{
    const Vftable* vftable; // +0x00
    BSFixedString modelPath; // +0x08
};

extern void TESModel_ClearDataComponent(TESModel* model);

void TESModel_dtor(TESModel* model)
{
    model->vftable = &TESModel_vftable;
    TESModel_ClearDataComponent(model);
    model->modelPath.~BSFixedString();
    model->vftable = &BaseFormComponent_vftable;
}
}   // namespace ns_TESModel_dtor

// @f4 0x14015fda0  shared/formcomponents/TESModel.cpp:72
namespace ns_TESModel_InitializeDataComponent {
namespace BSResource
{
    struct ID;
}

void BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* a_this, const BSFixedString* a_other);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*a_function)());

struct Saved { unsigned int value; };


class TESModel : public BaseFormComponent
{
public:
    virtual void InitializeDataComponent();

    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

extern __declspec(thread) unsigned int etMemContextS;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// src: PC_PDB_2019 0x14015fda0
void TESModel::InitializeDataComponent()
{
    Saved previous = { etMemContextS };
    etMemContextS = 0x62;

    unsigned int flags = BSFixedString_QEmptyString_local_static_guard;
    if (!(flags & 1))
    {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    BSFixedString_operator_assign(&cModel, &BSFixedString_QEmptyString_empty);
    pTexturesA = 0;
    pAddonsA = 0;
    pMaterialsA = 0;
    uiNumTextures = 0;
    uiNumTexturesSRGB = 0;
    uiNumAddons = 0;
    NumMaterials = 0;
    cFlags = 0;
    etMemContextS = previous.value;
}
}   // namespace ns_TESModel_InitializeDataComponent

// @f4 0x14015fe50  shared/formcomponents/TESModel.cpp:103
namespace ns_TESModel_ClearDataComponent {
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    int32_t saved;
};


class TESModel : public BaseFormComponent {
public:
    virtual void ClearDataComponent();

    void* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
};

// src: PC_PDB_2019 0x14015fe50
void TESModel::ClearDataComponent()
{
    MemoryContextScope scope(0x62);
    void* a = pTexturesA;
    GetMemoryManager().Deallocate(a, false);
    void* b = pAddonsA;
    pTexturesA = 0;
    uiNumTextures = 0;
    uiNumTexturesSRGB = 0;
    GetMemoryManager().Deallocate(b, false);
    void* c = pMaterialsA;
    pAddonsA = 0;
    uiNumAddons = 0;
    GetMemoryManager().Deallocate(c, false);
    pMaterialsA = 0;
    NumMaterials = 0;
    scope.Restore();
}
}   // namespace ns_TESModel_ClearDataComponent

// @f4 0x14015ff70  shared/formcomponents/TESModel.cpp:542
namespace ns_TESModel_CopyComponent {

// Form component naming a model file.  src: RTTI
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();            // slot 7
    virtual void SetModel(const char* model);  // slot 8
};

// Model component of a weapon/armor addon.  src: RTTI
class TESModelRDT : public TESModel
{
public:
    void TESModel_CopyComponent(BaseFormComponent* other);
};

// CopyComponent: takes the model path from another model component.
void TESModelRDT::TESModel_CopyComponent(BaseFormComponent* apCopyFC)
{
    TESModel* model = dynamic_cast<TESModel*>(apCopyFC);
    if (model)
        SetModel(model->GetModel());
}
}   // namespace ns_TESModel_CopyComponent

// @f4 0x14015ffd0  shared/formcomponents/TESModel.cpp:345
uint64_t TESFile_GetChunkData_uint(uint64_t, uint64_t, uint32_t);

uint32_t TESModel_LoadFlags(uint64_t apModel, uint64_t apFile)
{
    uint8_t outputValue1;
    TESFile_GetChunkData_uint(apFile, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    const uint8_t value2 = outputValue1;
    *reinterpret_cast<uint8_t*>(apModel + 0x2c) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return static_cast<uint32_t>(value2);
}

// @f4 0x140160010  shared/formcomponents/TESModel.cpp:122
namespace ns_TESModel_SetModel {

struct TESModel
{
    void* vtable;
    FixedString modelPath;
};

extern __declspec(thread) int32_t etMemContextS;

FixedString* BSFixedString_operator_shl(FixedString* string, const char* text);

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

void TESModel_SetModel(TESModel* model, const char* apModel)
{
    AllocationContextScope scope;
    scope.Enter(0x62);
    BSFixedString_operator_shl(&model->modelPath, apModel);
    scope.Leave();
}
}   // namespace ns_TESModel_SetModel

// @f4 0x140160060  shared/formcomponents/TESModel.cpp:133
namespace ns_TESModel_GetDistantModelName {
struct TESModel;
typedef const char* (*GetModelPath)(const TESModel* model);

struct TESModel
{
    const GetModelPath* virtualMethods;

    const char* ModelPath() const
    {
        const size_t modelPathIndex = 7;
        return virtualMethods[modelPathIndex](this);
    }
    void GetDistantModelName(char* path);
};

void TESModel::GetDistantModelName(char* apModelName)
{
    const size_t pathCapacity = 260;
    strcpy_s(apModelName, pathCapacity, ModelPath());
    if (char* extension = strrchr(apModelName, '.'))
        strcpy_s(extension, pathCapacity - (extension - apModelName), "_far.NIF");
}
}   // namespace ns_TESModel_GetDistantModelName

// @f4 0x1401601e0  shared/formcomponents/TESModel.cpp:409
extern "C" void TESModel_LoadModelChildDataChunkIntoArrays(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h);

extern "C" void TESModel_LoadModelChildDataChunk(void* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* p = static_cast<uint8_t*>(self);
    TESModel_LoadModelChildDataChunkIntoArrays(p + 0x10, p + 0x28, p + 0x29, p + 0x20, p + 0x2A, p + 0x18, p + 0x2B, arg);
}

// @f4 0x140160230  shared/formcomponents/TESModel.cpp:498
namespace ns_TESModel_LoadModelChildDataChunkIntoArrays_BSTArray {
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
}   // namespace ns_TESModel_LoadModelChildDataChunkIntoArrays_BSTArray

// @f4 0x140160560  shared/formcomponents/TESModel.cpp:586
namespace ns_TESModel_GetModelLength {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t BSFixedString_QLength(uint64_t);
uint64_t TESBipedModelForm_GetWorldTESModel_TESForm(uint64_t, uint64_t);

extern unsigned char TESModel_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];

uint64_t TESModel_GetModelLength(uint64_t apObj)
{
    const uint64_t callResult1 = RTDynamicCast(apObj, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESModel_RTTI_Type_Descriptor), 0);
    if (!(callResult1 != 0)) {
        const uint64_t callResult2 = RTDynamicCast(apObj, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESObjectREFR_RTTI_Type_Descriptor), static_cast<uint32_t>(callResult1));
        const uint64_t callResult3 = TESBipedModelForm_GetWorldTESModel_TESForm(apObj, callResult2);
        if (!(callResult3 != 0)) {
            return callResult3;
        }
        return BSFixedString_QLength(callResult3 + 0x8);
    }
    return BSFixedString_QLength(callResult1 + 0x8);
}
}   // namespace ns_TESModel_GetModelLength

// @f4 0x1401605e0  shared/formcomponents/TESModel.cpp:602
namespace ns_TESModel_GetModel_TESForm {
struct TESForm {
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
    virtual const char* GetName();
    uint8_t pad8[0x12];
    uint8_t formType;
};


extern uint8_t str_empty;
extern uint8_t TESModel_RTTI_Type_Descriptor[];
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESObjectREFR_RTTI_Type_Descriptor[];
void* RTDynamicCast(void* obj, int offset, void* from, void* to, int isRef);
TESForm* TESBipedModelForm_GetWorldTESModel_TESForm(TESForm*, TESObjectREFR*);
const char* TESNPC_GetModel(TESForm*, int);

const char* TESModel_GetModel_TESForm(TESForm* apObj)
{
    if (apObj != nullptr)
    {
        TESForm* target = (TESForm*)RTDynamicCast(apObj, 0, TESForm_RTTI_Type_Descriptor, TESModel_RTTI_Type_Descriptor, 0);
        if (target == nullptr)
        {
            TESObjectREFR* refr = (TESObjectREFR*)RTDynamicCast(apObj, 0, TESForm_RTTI_Type_Descriptor, TESObjectREFR_RTTI_Type_Descriptor, 0);
            target = TESBipedModelForm_GetWorldTESModel_TESForm(apObj, refr);
            if (target == nullptr)
            {
                if (apObj->formType == 0x2d)
                {
                    return TESNPC_GetModel(apObj, 0);
                }
                return reinterpret_cast<const char*>(&str_empty);
            }
        }
        return target->GetName();
    }
    return reinterpret_cast<const char*>(&str_empty);
}
}   // namespace ns_TESModel_GetModel_TESForm

// @f4 0x140160680  shared/formcomponents/TESModel.cpp:146
namespace ns_TESModel_GetDistantModelName_TESForm {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t TESModel_GetDistantModelName(uint64_t, uint64_t);

extern unsigned char TESModel_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void TESModel_GetDistantModelName_TESForm(uint64_t apModelName, uint64_t apForm)
{
    if (!(apForm == 0)) {
        const uint64_t callResult431 = RTDynamicCast(apForm, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESModel_RTTI_Type_Descriptor), 0);
        if (!(callResult431 == 0)) {
            TESModel_GetDistantModelName(callResult431, apModelName);
        }
    }
}
}   // namespace ns_TESModel_GetDistantModelName_TESForm

// @f4 0x1401606d0  shared/formcomponents/TESModel.cpp:157
namespace ns_TESModel_GetFacebonesModelAvailability {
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
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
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
        char faceBoneFile[260];
        PathParts filePath(fileName.c_str());

        fileName.Set(filePath.m_filename);
        fileName += "_faceBones";
        strcpy_s(filePath.m_filename, sizeof(filePath.m_filename), fileName.c_str());

        filePath.GetFullPath(faceBoneFile, sizeof(faceBoneFile));
        bFileOkay = BSResource::Exists(faceBoneFile, 0);
    }
    return bFileOkay;
}
}   // namespace ns_TESModel_GetFacebonesModelAvailability

// @f4 0x140160810  shared/formcomponents/TESModel.cpp:1436
namespace ns_TESModel_QueueAddons {
class ResourceBatch {
public:
    virtual ~ResourceBatch() throw();
    unsigned char state[0x28];
    volatile long references;
    unsigned char loadState[0x4c];
    bool defer;
};

void QueuedFile_QueueMe(ResourceBatch*) throw();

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
            QueuedFile_QueueMe(batch);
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

struct QueuedFile {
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


extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
ResourceBatch** BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(TextureQueue*) throw();
ModelSource* TESDataHandler_GetAddonNode(void*, uint32_t) throw();
void TESModel_QueueTextures(void*, TextureQueue*, uint32_t) throw();
ResourceBatch** BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(ModelQueue*) throw();
void TESModelDB_TESQueuedHandles_AddRequest(ResourceBatch*, void*, ModelQueueOptions*) throw();
uint32_t BSFixedString_QLength(void**) throw();
void* BSFixedString_QString(void**) throw();
void BSTextureDB_QueuedHandles_AddRequest_char(ResourceBatch*, void*, bool, bool, uint32_t, bool, bool, bool) throw();

void TESModel_QueueAddons(const TESModel& list, QueuedFile* apParent, uint32_t auiLoadLevel) {
    if (list.uiNumAddons <= 0)
        return;

    const uint32_t kind = apParent->kind;
    ModelQueueOptions args;
    args.attributes = 1;
    args.index = auiLoadLevel;
    args.stream = 1;
    args.preload = 0;
    args.queue = 1;
    args.track = 1;
    args.blocking = 0;
    args.fallback = 1;
    ModelQueue queuedmodel(apParent, kind);
    TextureQueue queuedtex(apParent, kind);

    (*BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(&queuedtex))->defer = false;
    for (uint32_t i = 0; i < list.uiNumAddons; ++i) {
        ModelSource* model = TESDataHandler_GetAddonNode(BSTSingletonSDMBase_pinstanceS_TESDataHandler, list.pAddonsA[i]);
        if (model && !(model->flags & 2)) {
            TESModel_QueueTextures(model->model, &queuedtex, auiLoadLevel);
            ResourceBatch* modelBatch = *BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(&queuedmodel);
            TESModelDB_TESQueuedHandles_AddRequest(modelBatch, model->model, &args);
            RecordData* detail = model->detail;
            if (detail && BSFixedString_QLength(&detail->path)) {
                void* path = BSFixedString_QString(&detail->path);
                BSTextureDB_QueuedHandles_AddRequest_char(*BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow(&queuedtex), path, true, false, 0, false, false, true);
            }
        }
    }
}
}   // namespace ns_TESModel_QueueAddons

// @f4 0x140160b60  shared/formcomponents/TESModel.cpp:1492
namespace ns_TESModel_QueueMaterials {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);

// The object the context caches, reference-counted at +0x30.
// src: reasoned name
struct IOTask
{
    virtual void Destroy(int aFlag);  // vtable slot 0
    char pad08[0x28];
    volatile long m_refCount;  // +0x30
};

// The context the elements are built from.  src: reasoned name
struct BuildContext
{
    char pad0[8];
    IOTask* m_pCached;  // +0x08
    void* m_pField10;         // +0x10
    int m_iField18;           // +0x18
};

// The owner of the element data.  src: reasoned name
struct TESModel
{
    char pad0[0x18];
    void* pMaterialsA;             // +0x18
    char pad20[0x0B];
    unsigned char NumMaterials;   // +0x2B
    void QueueMaterials(BuildContext* ctx);
};

void* BSMaterialDB_QueuedHandles_ctor(void* aObject, int aValue, void* aSource);

// One stored element, twelve bytes.  src: reasoned name
struct Element12
{
    char pad0[12];
};
void BSMaterialDB_QueuedHandles_AddRequest(void* aObject, void* aElement, bool aFlag);

// Builds one cached object for each entry and feeds it the element.
// src: reasoned name
void TESModel::QueueMaterials(BuildContext* arQueuedTask)
{
    for (unsigned int i = 0; i < NumMaterials; ++i)
    {
        if (!arQueuedTask->m_pCached)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            IOTask* created = (IOTask*)MemoryManager_Instance_cbuffer.Allocate(0xd0, 0, false);
            if (created)
                created = (IOTask*)BSMaterialDB_QueuedHandles_ctor(created, arQueuedTask->m_iField18, arQueuedTask->m_pField10);

            IOTask* old = arQueuedTask->m_pCached;
            if (created != old)
            {
                if (created)
                    _InterlockedIncrement(&created->m_refCount);
                arQueuedTask->m_pCached = created;
                if (old)
                {
                    long count = _InterlockedDecrement(&old->m_refCount);
                    if (count == 0)
                        old->Destroy(1);
                }
            }
        }
        BSMaterialDB_QueuedHandles_AddRequest(arQueuedTask->m_pCached, &((Element12*)pMaterialsA)[i], 1);
    }
}
}   // namespace ns_TESModel_QueueMaterials

// @f4 0x140160db0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESModel_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESModel_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESModel_lambda_3917b636_operator_call

// @f4 0x140160e00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModel_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESModel_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESModel_lambda_4b841932_operator_call

// @f4 0x140160e60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESModel_lambda_0bac997d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESModel_lambda_0bac997d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESModel_lambda_0bac997d_operator_call

// @f4 0x140160ee0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESModel_lambda_96c63bcd_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140160f70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModel_lambda_dc785359_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESModel_lambda_dc785359_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESModel_lambda_dc785359_operator_call

// @f4 0x140160fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModel_lambda_dc785359_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESModel_lambda_dc785359_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESModel_lambda_dc785359_helper_func_cdecl

// @f4 0x140161040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModel_lambda_cb1b9868_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESModel_lambda_cb1b9868_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESModel_lambda_cb1b9868_operator_call

// @f4 0x140161060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESModel_lambda_cb1b9868_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESModel_lambda_cb1b9868_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESModel_lambda_cb1b9868_helper_func_cdecl

// @f4 0x140161090  bscore/bstarrayalg.h:162
#pragma push_macro("F4_SCRAP_ARRAY_GROWTH_TYPES")
namespace ns_AllocateSufficient_unsigned_int_BSScrapArrayAllocator {
#ifndef F4_SCRAP_ARRAY_GROWTH_TYPES
#define F4_SCRAP_ARRAY_GROWTH_TYPES
struct ScrapHeap;

struct ScrapArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct ScrapAllocatorView {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BSTArrayBase_SetAllocSize(uint32_t* size, ScrapAllocatorView* allocator,
                   uint32_t capacity, uint32_t requested, uint32_t elementSize);

#endif

void AllocateSufficient_unsigned_int_BSScrapArrayAllocator(ScrapArray* arArray, uint32_t auiNumToAdd)
{
    const uint32_t elementSize = 4;
    const uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity) {
        ScrapAllocatorView allocator = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, arArray };
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, elementSize);
    }
}
}   // namespace ns_AllocateSufficient_unsigned_int_BSScrapArrayAllocator
#pragma pop_macro("F4_SCRAP_ARRAY_GROWTH_TYPES")

// @f4 0x1401610d0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_unsigned_int_BSTArrayHeapAllocator {
struct WordArrayStorage {
    uint32_t* data;
    uint32_t capacity;
};
struct WordArray : WordArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    WordArray* array;
};
extern "C" const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_unsigned_int_BSTArrayHeapAllocator(WordArray* arArray, uint32_t auiNumToAdd)
{
    const uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity) {
        HeapAllocatorView allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, arArray };
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, sizeof(uint32_t));
    }
}
}   // namespace ns_AllocateSufficient_unsigned_int_BSTArrayHeapAllocator

// @f4 0x140161110  bscore/bstarrayalg.h:162
#pragma push_macro("F4_SCRAP_ARRAY_GROWTH_TYPES")
namespace ns_AllocateSufficient_BSResource_ID_BSScrapArrayAllocator {
#ifndef F4_SCRAP_ARRAY_GROWTH_TYPES
#define F4_SCRAP_ARRAY_GROWTH_TYPES
struct ScrapHeap;

struct ScrapArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct ScrapAllocatorView {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BSTArrayBase_SetAllocSize(uint32_t* size, ScrapAllocatorView* allocator,
                   uint32_t capacity, uint32_t requested, uint32_t elementSize);

#endif

void AllocateSufficient_BSResource_ID_BSScrapArrayAllocator(ScrapArray* arArray, uint32_t auiNumToAdd)
{
    const uint32_t elementSize = 12;
    const uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity) {
        ScrapAllocatorView allocator = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, arArray };
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, elementSize);
    }
}
}   // namespace ns_AllocateSufficient_BSResource_ID_BSScrapArrayAllocator
#pragma pop_macro("F4_SCRAP_ARRAY_GROWTH_TYPES")

// @f4 0x140161150  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSResource_ID_BSTArrayHeapAllocator {
struct BSTArrayBase {
    struct IAllocatorFunctor {
        const void* dispatch;
    };

    uint32_t size;
    bool BSTArrayBase_SetAllocSize(IAllocatorFunctor& allocator, uint32_t capacity,
                       uint32_t requested, uint32_t elementSize);
};


struct HeapArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct HeapArrayAllocatorFunctor {
    BSTArrayBase::IAllocatorFunctor dispatch;
    BSTArrayHeapAllocator* allocator;
};

extern "C" const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

extern "C" void AllocateSufficient_BSResource_ID_BSTArrayHeapAllocator(HeapArrayStorage& arArray, uint32_t auiNumToAdd)
{
    const uint32_t requested = arArray.elements.size + auiNumToAdd;
    if (requested > arArray.allocator.capacity) {
        HeapArrayAllocatorFunctor allocator = { { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable }, &arArray.allocator };
        arArray.elements.BSTArrayBase_SetAllocSize(allocator.dispatch, arArray.allocator.capacity, requested, 12);
    }
}
}   // namespace ns_AllocateSufficient_BSResource_ID_BSTArrayHeapAllocator

// @f4 0x140161830  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSResource_ID_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSResource_ID_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSResource_ID_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSResource_ID_ctor

// @f4 0x140161860  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSResource_ID_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSResource_ID_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_ctor

// @f4 0x1401618c0
namespace ns_BSScrapArray_BSResource_ID_dtor {
struct BSResource_ID;  // BSResource::ID
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSResource::ID, BSScrapArrayAllocator>
struct BSResource_IDArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSResource_ID_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSResource_IDArrayScrap::BSScrapArray_BSResource_ID_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSResource_ID_dtor

// @f4 0x1401618f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSResource_ID_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSResource_ID_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_dtor

// @f4 0x140161960
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t TESModel_vftable[];
extern uint8_t BaseFormComponent_vftable[];
void TESModel_ClearDataComponent(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* TESModel_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = TESModel_vftable;
    TESModel_ClearDataComponent(self);
    BSFixedString_dtor(self + 1);
    self[0] = BaseFormComponent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1401619e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_Add {
// BSResource::ID
struct ID {
    ID(const ID& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<BSResource::ID, BSScrapArrayAllocator>
struct BSResource_IDArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const ID& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSResource_IDArrayScrap::Add(const ID& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ID));
    if (index != (uint32_t)-1) {
        new (&static_cast<ID*>(data)[index]) ID(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_Add

// @f4 0x140161a60  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_Add_TESModel {
// BSResource::ID
struct ID {
    ID(const ID& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const ID& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSResource_IDArray::Add(const ID& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ID));
    if (index != (uint32_t)-1) {
        new (&static_cast<ID*>(data)[index]) ID(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_Add_TESModel

// @f4 0x140161ae0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_AddUninitialized {
struct BSResource_ID;  // BSResource::ID
class ScrapHeap;

// BSTArray<BSResource::ID, BSScrapArrayAllocator>
struct BSResource_IDArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_IDArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSResource::ID) */);
}
}   // namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140161b20  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_AddUninitialized {
struct BSResource_ID;  // BSResource::ID

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_IDArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSResource::ID) */);
}
}   // namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140161b60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSResource_ID_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSResource_ID_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_Clear

// @f4 0x140161c00  bscore/BSTArray.inl:451
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_unsigned_int_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_unsigned_int_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140161c40  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSResource_ID_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSResource_ID_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_BSResource_ID_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140161c80  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1429ac870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESModel {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESModel;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESModel(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESModel

// @f4 0x1429ac880  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESModel {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESModel;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESModel(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESModel

// @f4 0x1429ac890  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESModel;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESModel(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESModel);
}

// @f4 0x1429ac8a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESModel, 0);
}

// @f4 0x142b58140
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESModel

// @f4 0x142b58150
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESModel

// @f4 0x142b58160
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESModel
