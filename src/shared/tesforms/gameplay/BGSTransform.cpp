// Functions of shared/tesforms/gameplay/BGSTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "shared/IFormFactory.h"

// @f4 0x1402e0990  shared/tesforms/gameplay/BGSTransform.cpp:25
namespace ns_BGSTransform_ctor {
extern "C" {
extern const unsigned char BGSTransform_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void TESForm_ctor(void* self);   // TESForm base constructor  // src: PDB 1.10.155
void BGSTransform_InitializeData(void* self);   // transform setup  // src: PDB 1.10.155
}

struct TransformData
{
    NiPoint3 Position;
    NiPoint3 Rotation;
    float fScale;
    float MinZoom;
    float MaxZoom;
};

struct BGSTransform
{
    const unsigned char* vftable;
    unsigned char gap[0x12];
    unsigned char cFormType;
    unsigned char gap2[5];
    TransformData Data;

    BGSTransform();
};

BGSTransform::BGSTransform()   // src: PDB 1.10.155
{
    TESForm_ctor(this);
    vftable = BGSTransform_vftable;
    Data.Position.x = NiPoint3_ZERO;
    Data.Position.y = NiPoint3_ZERO_y;
    Data.Position.z = NiPoint3_ZERO_z;
    Data.Rotation.x = NiPoint3_ZERO;
    Data.Rotation.y = NiPoint3_ZERO_y;
    Data.Rotation.z = NiPoint3_ZERO_z;
    float* zoom = &Data.fScale;
    zoom[0] = 1.0f;
    zoom[1] = -1.0f;
    zoom[2] = 1.0f;
    BGSTransform_InitializeData(this);
    cFormType = 7;
}
}   // namespace ns_BGSTransform_ctor

// @f4 0x1402e0a30  shared/tesforms/gameplay/BGSTransform.cpp:32
namespace ns_BGSTransform_InitializeData {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct TransformData
{
    float Position_x;
    float Position_y;
    float Position_z;
    float Rotation_x;
    float Rotation_y;
    float Rotation_z;
    float fScale;
    float MinZoom;
    float MaxZoom;
};

struct BGSTransform
{
    uint8_t unknown000[0x20];
    TransformData Data;
};

void BGSTransform_InitializeData(BGSTransform* object)
{
    TransformData* values = &object->Data;
    if (values == nullptr)
        return;

    float* fields = &values->Position_x;
    fields[0] = NiPoint3_ZERO;
    fields[1] = NiPoint3_ZERO_y;
    fields[2] = NiPoint3_ZERO_z;
    fields[3] = NiPoint3_ZERO;
    fields[4] = NiPoint3_ZERO_y;
    fields[5] = NiPoint3_ZERO_z;
    values->fScale = 1.0f;
    values->MinZoom = -1.0f;
    values->MaxZoom = 1.0f;
}
}   // namespace ns_BGSTransform_InitializeData

// @f4 0x1402e0db0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTransform_lambda_ae0c2dea_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTransform_lambda_ae0c2dea_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSTransform_lambda_ae0c2dea_operator_call

// @f4 0x1402e0e40  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSTransform_lambda_ba6c15d3_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1402e0e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTransform_lambda_ba6c15d3_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTransform_lambda_ba6c15d3_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTransform_lambda_ba6c15d3_helper_func_cdecl

// @f4 0x1402e0ea0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSTransform_7_ctor {
class BGSTransform;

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
ConcreteFormFactory<BGSTransform, 7>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(7, this);
}
}   // namespace ns_ConcreteFormFactory_BGSTransform_7_ctor

// @f4 0x1402e0f80  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSTransform_7_dtor {
class BGSTransform;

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
ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(7);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSTransform_7_dtor

// @f4 0x1402e0ff0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSTransform_7_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTransform;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSTransform, 7>* ConcreteFormFactory_BGSTransform_7_scalar_deleting_dtor(ConcreteFormFactory<BGSTransform, 7>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSTransform_7_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e1060
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSTransform_7_112_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTransform;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSTransform, 7>* ConcreteObjectFormFactory_BGSTransform_7_112_4_scalar_deleting_dtor(ConcreteFormFactory<BGSTransform, 7>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTransform_7_112_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e10d0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTransform_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESForm_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1402e1130  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSTransform_7_Create {
class MemoryManager;
class BGSTransform;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSTransform* BGSTransform_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTransform, static_cast<ENUM_FORM_ID>(7)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSTransform* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSTransform* ConcreteFormFactory<BGSTransform, static_cast<ENUM_FORM_ID>(7)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x48;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSTransform_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSTransform_7_Create

// @f4 0x1402e1180  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTransform factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTransformFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x7);
}

// @f4 0x1402e1190  shared/formcomponents/TESForm.h:215
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_BGSTransform_7_GetFormName(const Object* object)
{
    return object->value;
}

// @f4 0x1402e11a0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSTransform_7_112_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSTransform factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSTransformFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTransform_7_112_4_GetObjectCategory

// @f4 0x1402e11b0  shared/formcomponents/TESForm.h:233
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSTransform_7_112_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}

// @f4 0x1402e11c0  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSTransform factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSTransformFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x70);
}

// @f4 0x1429c0e40  shared/tesforms/gameplay/BGSTransform.cpp:20
extern void* sTransformFactory;
extern void* ConcreteObjectFormFactory_BGSTransform_7_112_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sTransformFactory();
int atexit_atonexit(void (*apFunc)());

void init_sTransformFactory()
{
	IFormFactory_RegisterFormFactory(7, &sTransformFactory);
	sTransformFactory = ConcreteObjectFormFactory_BGSTransform_7_112_4_vftable;
	atexit_atonexit(atexit_sTransformFactory);
}
