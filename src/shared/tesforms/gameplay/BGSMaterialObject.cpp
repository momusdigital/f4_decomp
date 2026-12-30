// Functions of shared/tesforms/gameplay/BGSMaterialObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/RefBase.h"
#include "TESForm.h"
#include "shared/IFormFactory.h"
#include "NiPointer.h"
#include "types/NiProperty.h"
#include "types/NiAlphaProperty.h"
#include "types/NiShadeProperty.h"
#include "enums/BSContainer.h"

// @f4 0x1404b16a0  shared/tesforms/gameplay/BGSMaterialObject.cpp:33
namespace ns_BGSMaterialObject_ctor {
struct FormVTable;
struct ModelVTable;
struct MaterialVTable;

extern FormVTable BGSMaterialObject_vftable_TESForm;
extern ModelVTable BGSMaterialObject_vftable_TESModel;
extern MaterialVTable BGSMaterialObject_vftable_BSMaterialObject;

class TESFileArray;
struct TESForm
{
    FormVTable* vtable;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t type;
    uint32_t changeFlags;
};

struct TESModel
{
    ModelVTable* vtable;
    const char* path;
    void* textureSwaps;
    void* materialSwaps;
    void* modelData;
    uint32_t flags;
};

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* size);

struct MaterialArray
{
    ArrayStorage storage;
    uint32_t size;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

struct BSMaterialObject
{
    MaterialVTable* vtable;
    float materialParameters[12];
    MaterialArray materials;
};

void TESForm_ctor(TESForm* form);
void TESModel_ctor(TESModel* model);
void BSMaterialObject_ctor(BSMaterialObject* material);

struct BGSMaterialObject
{
    TESForm form;
    TESModel model;
    BSMaterialObject material;
    MaterialArray overrides;

    BGSMaterialObject* BGSMaterialObject_ctor();
};

BGSMaterialObject* BGSMaterialObject::BGSMaterialObject_ctor()
{
    TESForm_ctor(&form);
    TESModel_ctor(&model);
    BSMaterialObject_ctor(&material);
    form.vtable = &BGSMaterialObject_vftable_TESForm;
    model.vtable = &BGSMaterialObject_vftable_TESModel;
    material.vtable = &BGSMaterialObject_vftable_BSMaterialObject;
    overrides.Initialize();
    form.type = 0x82;
    return this;
}
}   // namespace ns_BGSMaterialObject_ctor

// @f4 0x1404b1720  shared/tesforms/gameplay/BGSMaterialObject.cpp:43
namespace ns_BGSMaterialObject_dtor {
struct Membera0
{
	char data[0x8];
};

struct BGSMaterialObject
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x28];
	void** pVtable50;
	char pad58[0x48];
	Membera0 FileDataA;
};
extern void* BGSMaterialObject_vftable_TESForm[];
extern void* BGSMaterialObject_vftable_TESModel[];
extern void* BGSMaterialObject_vftable_BSMaterialObject[];
void BGSMaterialObject_ClearData(BGSMaterialObject* apThis);
void BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_dtor(void* apThis);
void BSMaterialObject_dtor(void* apThis);
void TESModel_dtor(void* apThis);
void TESForm_dtor(BGSMaterialObject* apThis);

void BGSMaterialObject_dtor(BGSMaterialObject* apThis)
{
	apThis->pVtable = BGSMaterialObject_vftable_TESForm;
	apThis->pVtable20 = BGSMaterialObject_vftable_TESModel;
	apThis->pVtable50 = BGSMaterialObject_vftable_BSMaterialObject;
	BGSMaterialObject_ClearData(apThis);
	BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_dtor(&apThis->FileDataA);
	BSMaterialObject_dtor(&apThis->pVtable50);
	TESModel_dtor(&apThis->pVtable20);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSMaterialObject_dtor

// @f4 0x1404b17a0  shared/tesforms/gameplay/BGSMaterialObject.cpp:49
namespace ns_BGSMaterialObject_ClearData {
// addr: 0x1404b17a0
// src: public symbol name, PC_PDB_2019 0x1404b17a0
// BGSMaterialObject::ClearData -- release the file blocks and the shader references.

extern __declspec(thread) unsigned int etMemContextS;


extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(char* pBuffer, unsigned int* pFence);
extern "C" void BSTArrayHeapAllocator_Deallocate(void* pAllocator);
extern "C" void MemoryManager_Deallocate(void* pManager, void* pMemory, bool aligned);

struct StateGuard
{
    unsigned int saved;
    StateGuard(unsigned int value) throw() : saved(etMemContextS) { etMemContextS = value; }
    ~StateGuard() throw() { etMemContextS = saved; }
};

struct FileData
{
    void* pFile;
    uint64_t rest;
};

struct NiRefObject
{
    virtual void Unused() throw();
    virtual void Release() throw();

    long m_uiRefCount;
};

struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct BGSMaterialObject
{
    virtual void Unused();

    char pad[0x80];
    Array PropertyA;
    Array FileDataA;

    void BGSMaterialObject_ClearData() throw();
};

void BGSMaterialObject::BGSMaterialObject_ClearData() throw()
{
    StateGuard guard(0x62);

    Array* fileArray = &FileDataA;
    FileData* fileData = static_cast<FileData*>(fileArray->data);
    if (fileData)
    {
        if (fileArray->size)
        {
            auto release = [](FileData* pFiles, uint32_t aCount) throw()
            {
                size_t left = aCount;
                do
                {
                    void* block = pFiles->pFile;
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
                    ++pFiles;
                } while (--left);
            };
            release(fileData, fileArray->size);
        }
        BSTArrayHeapAllocator_Deallocate(fileArray);
        fileArray->size = 0;
    }

    Array* shaderArray = &PropertyA;
    NiRefObject** shaderList = static_cast<NiRefObject**>(shaderArray->data);
    if (shaderList)
    {
        if (shaderArray->size)
        {
            auto release = [](NiRefObject** pShaders, uint32_t aCount) throw()
            {
                size_t left = aCount;
                do
                {
                    NiRefObject* shader = *pShaders;
                    if (shader)
                    {
                        uint32_t count = _InterlockedDecrement(&shader->m_uiRefCount);
                        if (count == 0)
                            shader->Release();
                    }
                    ++pShaders;
                } while (--left);
            };
            release(shaderList, shaderArray->size);
        }
        BSTArrayHeapAllocator_Deallocate(shaderArray);
        shaderArray->size = 0;
    }
}
}   // namespace ns_BGSMaterialObject_ClearData

// @f4 0x1404b1d30  shared/tesforms/gameplay/BGSMaterialObject.cpp:124
struct MaterialOwner;

// The part of the object this virtual function belongs to; it sits 0x50 bytes into the whole object.
struct MaterialPart
{
    void BGSMaterialObject_EnsureLoaded();

    uint8_t  unk00[0x48];
    uint32_t state;   // 0x48
    uint8_t  unk4C[0x14];
    uint32_t pending; // 0x60
};

struct MaterialFront
{
    uint8_t unk00[0x50];
};

struct MaterialOwner : MaterialFront, MaterialPart
{
    void BGSMaterialObject_LoadPropertiesFromFileData();
};

// Refreshes the whole object when nothing is in progress and something is pending.
void MaterialPart::BGSMaterialObject_EnsureLoaded()
{
    if (state == 0 && pending != 0)
    {
        static_cast<MaterialOwner&>(*this).BGSMaterialObject_LoadPropertiesFromFileData();
    }
}

// @f4 0x1404b2040  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMaterialObject_lambda_4c2219ac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMaterialObject_lambda_4c2219ac_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMaterialObject_lambda_4c2219ac_operator_call

// @f4 0x1404b20d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMaterialObject_lambda_eb6729d1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSMaterialObject_lambda_eb6729d1_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMaterialObject_lambda_eb6729d1_operator_call

// @f4 0x1404b20f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMaterialObject_lambda_eb6729d1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSMaterialObject_lambda_eb6729d1_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMaterialObject_lambda_eb6729d1_helper_func_cdecl

// @f4 0x1404b2120  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Add_NiAlphaProperty {

struct RefPointer {
    RefPointer(NiAlphaProperty* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    NiAlphaProperty* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Add_NiAlphaProperty(RefArray* array, NiAlphaProperty* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Add_NiAlphaProperty

// @f4 0x1404b2190  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Add_NiShadeProperty {

struct RefPointer {
    RefPointer(NiShadeProperty* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    NiShadeProperty* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Add_NiShadeProperty(RefArray* array, NiShadeProperty* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Add_NiShadeProperty

// @f4 0x1404b22d0  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_BGSMaterialObject_PropertyFreeFunc {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int BGSMaterialObject_PropertyFreeFunc_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && BGSMaterialObject_PropertyFreeFunc_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_BGSMaterialObject_PropertyFreeFunc

// @f4 0x1404b2350  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_ctor

// @f4 0x1404b2370  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_ctor

// @f4 0x1404b2390  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSMaterialObject_130_ctor {
class TESForm_ctor_;
class BGSMaterialObject;

void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    ConcreteFormFactory(void* owner);
    virtual TESForm_ctor_* Create();

    void* owner;   // 0x08
};

template <>
ConcreteFormFactory<BGSMaterialObject, 0x82>::ConcreteFormFactory(void* owner)
{
    this->owner = owner;
    IFormFactory_RegisterFormFactory(0x82, this);
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialObject_130_ctor

// @f4 0x1404b2440  bsmain/BSMaterialObject.h:28
namespace ns_BSMaterialObject_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

struct DIRECTIONAL_DATA
{
    DIRECTIONAL_DATA() : f08(0.4f), f0c(0.4f), f10(512.0f), f14(512.0f), f18(0.0f), ProjectionDir_y(0), f20(-1.0f), f24(1.0f), f28(0.0f) {}
    float f08, f0c, f10, f14, f18;
    uint32_t ProjectionDir_y;
    float f20, f24, f28;
};

struct Tail
{
    Tail() : f2c(0), f30(0), f34(0) {}
    uint32_t f2c, f30, f34;
};

class BSMaterialObject
{
public:
    BSMaterialObject();
    virtual ~BSMaterialObject();

    DIRECTIONAL_DATA params;            // 0x08
    Tail tail;                // 0x2c
    LocalBSTArray<void*> array;    // 0x38
};

BSMaterialObject::BSMaterialObject()
{
}
}   // namespace ns_BSMaterialObject_ctor

// @f4 0x1404b2500  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BufferEntry
{
    void* data;
    uint32_t length;
    uint32_t capacity;

    void Release()
    {
        void* memory = data;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

struct BufferArrayStorage
{
    BufferEntry* entries;
    uint32_t capacity;
};

struct BufferArray
{
    BufferArrayStorage storage;
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(BufferArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(BufferArrayStorage* storage);

void BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_dtor(BufferArray* array)
{
    BufferEntry* entry = array->storage.entries;
    if (entry)
    {
        if (array->count)
        {
            size_t remaining = array->count;
            do
            {
                entry->Release();
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);
    return BSTArrayHeapAllocator_dtor(&array->storage);
}
}   // namespace ns_BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_dtor

// @f4 0x1404b25a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_dtor

// @f4 0x1404b2610  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSMaterialObject_130_dtor {
class BGSMaterialObject;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMaterialObject, 130>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(130);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialObject_130_dtor

// @f4 0x1404b2690  shared/tesforms/gameplay/BGSMaterialObject.h:71
namespace ns_BGSMaterialObject_FILE_DATA_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BGSMaterialObject_FILE_DATA_dtor(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BGSMaterialObject_FILE_DATA_dtor

// @f4 0x1404b26e0  shared/tesforms/gameplay/BGSMaterialObject.h:83
namespace ns_BGSMaterialObject_PropertyFreeFunc_operator_call {
// addr: 0x1404b26e0
// src: PC_PDB_2019 0x1404b26e0
// src: public symbol name BGSMaterialObject::PropertyFreeFunc::operator()


// A pointer that keeps its target alive and releases it when the pointer dies.
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiRefObject* m_pObject; // 0x00
};

// The engine's dynamic array of property pointers: the heap block first, then the element count.
class PropertyArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        NiPointer* item = static_cast<NiPointer*>(this->data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t remaining = aiCount;
        do
        {
            item->~NiPointer();
            ++item;
        } while (--remaining);
    }

    __forceinline void clear()
    {
        if (this->data)
        {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
};

class TESForm
{
public:
    void* m_vtable;               // +0x00
    uint64_t m_sourceFiles;       // +0x08
    uint32_t m_iFormFlags;        // +0x10
    uint32_t m_iFormID;           // +0x14
    uint16_t m_sInGameFormFlags;  // +0x18
    uint8_t m_cFormType;          // +0x1A
    uint8_t m_unk1B;              // +0x1B
    uint32_t m_unk1C;             // +0x1C
};

class LocalBGSMaterialObject : public TESForm
{
public:
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58;
    uint64_t m_unk60, m_unk68, m_unk70, m_unk78;
    uint64_t m_unk80;
    PropertyArray m_properties;  // +0x88
};

// Frees the material properties of every material object form; always continues.
struct LocalPropertyFreeFunc
{
    int BGSMaterialObject_PropertyFreeFunc_operator_call(TESForm* apForm);
};

int LocalPropertyFreeFunc::BGSMaterialObject_PropertyFreeFunc_operator_call(TESForm* apForm)
{
    if (apForm && apForm->m_cFormType == 0x82)
    {
        LocalBGSMaterialObject* pObject = static_cast<LocalBGSMaterialObject*>(apForm);
        pObject->m_properties.clear();
    }

    return BSContainer::Continue;
}
}   // namespace ns_BGSMaterialObject_PropertyFreeFunc_operator_call

// @f4 0x1404b2780
namespace ns_ConcreteFormFactory_BGSMaterialObject_130_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMaterialObject (form type 0x82).
struct BGSMaterialObjectFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSMaterialObject_130_vftable; // ConcreteFormFactory<BGSMaterialObject, 130> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMaterialObjectFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMaterialObject,130> (scalar deleting destructor)
BGSMaterialObjectFormFactory* BGSMaterialObjectFormFactory_DeletingDestructor(BGSMaterialObjectFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSMaterialObject_130_vftable;
    IFormFactory_UnregisterFormFactory(0x82);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialObject_130_scalar_deleting_dtor

// @f4 0x1404b27f0
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSMaterialObject {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSMaterialObject_130_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMaterialObject; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMaterialObject(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSMaterialObject_130_vftable;
    IFormFactory_UnregisterFormFactory(130);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSMaterialObject

// @f4 0x1404b2860
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_NiProperty_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1404b28d0
namespace ns_BGSMaterialObject_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMaterialObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMaterialObject_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMaterialObject_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSMaterialObject_scalar_deleting_dtor

// @f4 0x1404b2930
namespace ns_BSMaterialObject_scalar_deleting_dtor {
// BSMaterialObject::`scalar deleting destructor'  // src: PDB 1.10.155
// Tears the object down and, when asked to, frees it through the memory manager.

class BSMaterialObject;

extern unsigned char MemoryManager_Instance_cbuffer[];  // memory manager initialization buffer
extern unsigned MemoryManager_Instance_uiinitFence;         // memory manager initialization fence

void BSMaterialObject_dtor(BSMaterialObject* obj);  // ~BSMaterialObject
void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);  // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                   // MemoryManager::UpdateInitState

BSMaterialObject* BSMaterialObject_scalar_deleting_dtor(BSMaterialObject* self, int flags)
{
    BSMaterialObject_dtor(self);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSMaterialObject_scalar_deleting_dtor

// @f4 0x1404b2990
namespace ns_BGSMaterialObject_FILE_DATA_scalar_deleting_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

struct FILE_DATA
{
    void* pBuffer;
};

FILE_DATA* BGSMaterialObject_FILE_DATA_scalar_deleting_dtor(FILE_DATA* object, int flags)
{
    void* block = object->pBuffer;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BGSMaterialObject_FILE_DATA_scalar_deleting_dtor

// @f4 0x1404b2a20  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct FILE_DATA
{
    void* pBuffer;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_Add(PairEntryArray* array, const FILE_DATA& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (index != uint32_t(-1))
        ::new (static_cast<FILE_DATA*>(array->data) + index) FILE_DATA(aValue);
    return index;
}
}   // namespace ns_BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_Add

// @f4 0x1404b2a90  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Add {
// NiProperty base class  // src: PDB 1.10.155
struct NiProperty {
    char pad_0[8];
    volatile long m_uiRefCount;
};

// NiPointer<NiProperty>  // src: PDB 1.10.155
struct NiPointer_NiProperty {
    NiProperty* m_pObject;
};

// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PropArray
{
    NiPointer_NiProperty* pBuffer; // +0x00
    uint32_t iAllocSize;           // +0x08
    uint32_t pad;                  // +0x0c
    BSTArrayBase base;             // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    PropArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, HeapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t __fastcall BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Add(PropArray* array, const NiPointer_NiProperty* aValue)
{
    HeapAllocatorFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = array;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->iAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        NiPointer_NiProperty* element = &array->pBuffer[index];
        if (element != nullptr)
        {
            element->m_pObject = aValue->m_pObject;
            NiProperty* obj = aValue->m_pObject;
            if (obj != nullptr)
            {
                _InterlockedIncrement(&obj->m_uiRefCount);
            }
            element->m_pObject = obj;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Add

// @f4 0x1404b2b00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSMaterialObject {
struct BGSMaterialObject_FILE_DATA;  // BGSMaterialObject::FILE_DATA

// BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>
struct BGSMaterialObject_FILE_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMaterialObject_FILE_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSMaterialObject::FILE_DATA) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSMaterialObject

// @f4 0x1404b2b40  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerNiProperty;  // NiPointer<NiProperty>

// BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>
struct NiPointerNiPropertyArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiPropertyArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiProperty>) */);
}
}   // namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1404b2b80  bscore/BSTArray.inl:1188
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  uint64_t value1;
  uint64_t *value2;
  uint64_t value3;

  value2 = (uint64_t *)*self;
  if (value2 != (uint64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *value2;
        if (MemoryManager_Instance_uiinitFence != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
        value2 = value2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}

// @f4 0x1404b2c20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Clear {



// BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>
struct NiPointerNiPropertyArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: releases every item; frees the block too when freeMemory is set.
void NiPointerNiPropertyArray::Clear(bool abFreeMemory)
{
    if (data) {
        NiPointer<NiProperty>* items = (NiPointer<NiProperty>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<NiProperty>();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_Clear

// @f4 0x1404b2ca0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSMaterialObject_130_Create {
struct MemoryManager;
struct BGSMaterialObject;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSMaterialObject* BGSMaterialObject_ctor(void* memory);

BGSMaterialObject* ConcreteFormFactory_BGSMaterialObject_130_Create()
{
    const size_t materialObjectSize = 0xb8;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, materialObjectSize, 0, false);
    return memory ? BGSMaterialObject_ctor(memory) : 0;
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialObject_130_Create

// @f4 0x1404b2cf0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_DestructItems {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);

struct Slot16
{
    void* unk00;
    void* unk08;
};

struct SlotArrayOwner
{
    Slot16* slots;
};

void BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_DestructItems(SlotArrayOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Slot16* slot = &owner->slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        void* block = slot->unk00;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        ++slot;
    }
}
}   // namespace ns_BSTArray_BGSMaterialObject_FILE_DATA_BSTArrayHeapAllocator_DestructItems

// @f4 0x1404b2d60  bscore/BSTArray.inl:1452
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_NiProperty_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}

// @f4 0x1404b2dc0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSMaterialObject_130_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMaterialObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMaterialObjectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x82);
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialObject_130_GetFormID

// @f4 0x1404b2dd0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSMaterialObject_130_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMaterialObject_130_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialObject_130_GetFormName

// @f4 0x1404b2de0  gamebryo/corelibs/nimain/NiStream.inl:83
class NiObject;
// NiStream_GetObjectAt: returns entry a_index of the pointer array whose data is at +0x360.
// src: reasoned (name unknown)
struct NiStream {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t m_kGroups_ExtendedBuffer_Core_Buffer;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t m_pkSearchPath;  // 310
    uint64_t unk318;  // 318
    uint64_t m_kObjects_m_pBase;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t m_kObjectSizes_m_pBase;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    void**   m_kTopObjects_m_pBase;  // 360

    void* NiStream_GetObjectAt(uint32_t a_index);
};

void* NiStream::NiStream_GetObjectAt(uint32_t a_index)
{
    return m_kTopObjects_m_pBase[a_index];
}

// @f4 0x1404b2df0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMaterialObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMaterialObjectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_GetObjectCategory

// @f4 0x1404b2e00  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_GetObjectName

// @f4 0x1404b2e10  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMaterialObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMaterialObjectFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x55);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_GetObjectType

// @f4 0x1404b2e20  gamebryo/corelibs/nimain/BSGeometry.h:116
uintptr_t BSGeometry_QNiShadeProperty(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}

// @f4 0x1429cfe50  shared/tesforms/gameplay/BGSMaterialObject.cpp:28
namespace ns_init_sMaterialObjectFactory {
extern void* sMaterialObjectFactory;
extern void* ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sMaterialObjectFactory();
int atexit_atonexit(void (*apFunc)());

void init_sMaterialObjectFactory()
{
	IFormFactory_RegisterFormFactory(0x82, &sMaterialObjectFactory);
	sMaterialObjectFactory = ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_vftable;
	atexit_atonexit(atexit_sMaterialObjectFactory);
}
}   // namespace ns_init_sMaterialObjectFactory
