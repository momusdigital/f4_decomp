// Functions of bsshader/BSLightingShaderPropertyFloatController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "types/BSShaderMaterial.h"

// @f4 0x1428c4710  bsshader/BSLightingShaderPropertyFloatController.cpp:23
namespace ns_BSLightingShaderPropertyFloatController_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const BSLightingShaderPropertyFloatController_vftable[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSLightingShaderPropertyFloatController;
extern void NiFloatInterpController_ctor(BSLightingShaderPropertyFloatController* controller) throw();
extern void NiFloatInterpController_CopyMembers(BSLightingShaderPropertyFloatController* source, BSLightingShaderPropertyFloatController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSLightingShaderPropertyFloatController {
public: // members
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
    }
    BSLightingShaderPropertyFloatController()
    {
        NiFloatInterpController_ctor(this);
        controlledVariable = 0;
        vtable = BSLightingShaderPropertyFloatController_vftable;
    }
    BSLightingShaderPropertyFloatController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSLightingShaderPropertyFloatController, NiObject clone)
BSLightingShaderPropertyFloatController* BSLightingShaderPropertyFloatController::CreateClone(void* kCloning)
{
    ScopedMemoryContext context(0x3b);
    BSLightingShaderPropertyFloatController* clone = new BSLightingShaderPropertyFloatController;
    NiFloatInterpController_CopyMembers(this, clone, kCloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace ns_BSLightingShaderPropertyFloatController_CreateClone

// @f4 0x1428c47f0  bsshader/BSLightingShaderPropertyFloatController.cpp:31
extern "C" {
    void NiFloatInterpController_CopyMembers(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint32_t unk_field_50;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
};

void BSLightingShaderPropertyFloatController_CopyMembers(TargetObject* self, TargetObject* target) {
    NiFloatInterpController_CopyMembers(self);
    target->unk_field_50 = self->unk_field_50;
}

// @f4 0x1428c4820  bsshader/BSLightingShaderPropertyFloatController.cpp:44
namespace ns_BSLightingShaderPropertyFloatController_LoadBinary {
struct BSLightingShaderPropertyFloatController {
    uint8_t unknown000[0x50];
    uint8_t unknown050;
};

struct VirtualObjectBase {
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* source, int count);
};

struct NiBinaryStream : VirtualObjectBase {
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    uint8_t unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

void NiFloatInterpController_LoadBinary(void* source, void* container);

void BSLightingShaderPropertyFloatController_LoadBinary(BSLightingShaderPropertyFloatController* source, NiStream& kStream)
{
    NiFloatInterpController_LoadBinary(source, &kStream);
    NiBinaryStream* object = kStream.m_pkIstr;
    object->m_uiAbsoluteCurrentPos += object->DoRead(&source->unknown050, 4);
}
}   // namespace ns_BSLightingShaderPropertyFloatController_LoadBinary

// @f4 0x1428c4870  bsshader/BSLightingShaderPropertyFloatController.cpp:56
namespace ns_BSLightingShaderPropertyFloatController_LinkObject {
struct BSLightingShaderPropertyFloatController;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS;
void NiFloatInterpController_LinkObject(BSLightingShaderPropertyFloatController* controller, NiStream* stream) throw();

void BSLightingShaderPropertyFloatController_LinkObject(BSLightingShaderPropertyFloatController* controller, NiStream& kStream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = etMemContextS;
    etMemContextS = kShaderControllerContext;
    NiFloatInterpController_LinkObject(controller, &kStream);
    etMemContextS = previousContext;
}
}   // namespace ns_BSLightingShaderPropertyFloatController_LinkObject

// @f4 0x1428c48c0  bsshader/BSLightingShaderPropertyFloatController.cpp:67
void NiFloatInterpController_RegisterStreamables();

void BSLightingShaderPropertyFloatController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}

// @f4 0x1428c48d0  bsshader/BSLightingShaderPropertyFloatController.cpp:78
namespace ns_BSLightingShaderPropertyFloatController_SaveBinary {
struct AccumulatorBase {
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(void* buffer, int count);
};

struct NiBinaryStream : AccumulatorBase {
    uint64_t m_uiAbsoluteCurrentPos;
};

struct BSLightingShaderPropertyFloatController {
    uint8_t unknown000[0x50];
    uint8_t unknown050;
};

struct NiStream {
    uint8_t unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

void NiFloatInterpController_SaveBinary(BSLightingShaderPropertyFloatController* object, NiStream* holder);

void BSLightingShaderPropertyFloatController_SaveBinary(BSLightingShaderPropertyFloatController* object, NiStream& kStream)
{
    NiFloatInterpController_SaveBinary(object, &kStream);
    NiBinaryStream* accumulator = kStream.m_pkOstr;
    void* buffer = &object->unknown050;
    uint64_t amount = accumulator->DoWrite(buffer, 4);
    accumulator->m_uiAbsoluteCurrentPos += amount;
}
}   // namespace ns_BSLightingShaderPropertyFloatController_SaveBinary

// @f4 0x1428c4920  bsshader/BSLightingShaderPropertyFloatController.cpp:90
void NiFloatInterpController_IsEqual();

void BSLightingShaderPropertyFloatController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}

// @f4 0x1428c4930  bsshader/BSLightingShaderPropertyFloatController.cpp:24
namespace ns_BSLightingShaderPropertyFloatController_CreateObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase {
    void** vtable;
    char unknown008[0x48];
};

void NiFloatInterpController_ctor(ObjectBase* base) throw();

// src: RTTI BSLightingShaderPropertyFloatController
extern void* BSLightingShaderPropertyFloatController_vftable[];

// src: RTTI BSLightingShaderPropertyFloatController
struct BSLightingShaderPropertyFloatController : ObjectBase {
    BSLightingShaderPropertyFloatController()
    {
        NiFloatInterpController_ctor(this);
        vtable = BSLightingShaderPropertyFloatController_vftable;
        value = 0;
    }

    uint32_t value;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a BSLightingShaderPropertyFloatController with the thread context set to 0x3b.
BSLightingShaderPropertyFloatController* BSLightingShaderPropertyFloatController_CreateObject()
{
    ContextScope scope(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSLightingShaderPropertyFloatController), 0, false);
    if (memory)
        return new (memory) BSLightingShaderPropertyFloatController();
    return nullptr;
}
}   // namespace ns_BSLightingShaderPropertyFloatController_CreateObject

// @f4 0x1428c49f0  bsshader/BSLightingShaderPropertyFloatController.cpp:112
namespace ns_BSLightingShaderPropertyFloatController_ctor {
// The constructor of BSLightingShaderPropertyFloatController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c565e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiFloatInterpController_ctor(); }
    virtual ~Base();

    void NiFloatInterpController_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class BSLightingShaderPropertyFloatController : public Base {
public:
    BSLightingShaderPropertyFloatController();
    virtual ~BSLightingShaderPropertyFloatController();

    uint32_t value;  // 50
};

BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController() : value(0)
{
}
}   // namespace ns_BSLightingShaderPropertyFloatController_ctor

// @f4 0x1428c4a20  bsshader/BSLightingShaderPropertyFloatController.cpp:141
namespace ns_BSLightingShaderPropertyFloatController_Update {
// src: RTTI (BSLightingShaderPropertyFloatController, virtual slot 42 = Update).
// Samples the float interpolator and writes the value into the lighting shader
// material's float slot picked by the controlled variable. Some variables only
// apply to one material feature type.

struct NiInterpolator;
struct BSLightingShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[44];
    bool (*Update)(NiInterpolator* self, float time, BSLightingShaderProperty* target, float* value); // +0x160
    void* slots45[12];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSLightingShaderMaterial;

struct BSLightingShaderMaterialVtbl
{
    void* slots0[5];
    uint32_t (*GetFeature)(BSLightingShaderMaterial* self); // +0x28
};

struct BSLightingShaderMaterial
{
    BSLightingShaderMaterialVtbl* vtbl;
};

struct BSLightingShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSLightingShaderMaterial* material;   // +0x58
    uint8_t pad60[0x68];
    float alpha;                          // +0xc8
};

struct NiUpdateData
{
    float time;
};

struct BSLightingShaderPropertyFloatController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSLightingShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float NiInterpController_INVALID_TIME;
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern uint32_t BSShaderManager_St_uiTextureTransformFlipMode;
extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSLightingShaderPropertyFloatController* self, float time);

void BSLightingShaderPropertyFloatController::Update(NiUpdateData& UpdateData)
{
    if ((bool)((flags >> 5) & 1))
    {
        scaledTime = NiInterpController_INVALID_TIME;
    }
    else if (NiTimeController_DontDoUpdate(this, UpdateData.time))
    {
        if (!interp || !interp->vtbl->AlwaysUpdate(interp))
            return;
    }
    float fValue;
    if (interp && interp->vtbl->Update(interp, scaledTime, target, &fValue))
    {
        uint32_t var = variable;
        if (var == 11)
        {
            target->alpha = fValue;
            return;
        }
        size_t slot;
        if (var >= 20)
        {
            slot = (size_t)BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[var] + (size_t)((BSShaderManager_St_uiTextureTransformFlipMode ^ BSShaderManager_St_uiTextureTransformCurrentBuffer) * 2);
        }
        else
        {
            uint32_t feature = target->material->vtbl->GetFeature(target->material);
            if (variable == 3 && feature != 7)
                return;
            if (variable - 4 <= 3 && feature != 11)
                return;
            if (variable == 8 && feature != 1)
                return;
            if (variable - 16 <= 3 && feature != 10)
                return;
            slot = BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[variable];
        }
        ((float*)target->material)[slot] = fValue;
    }
}
}   // namespace ns_BSLightingShaderPropertyFloatController_Update

// @f4 0x1428c4b50  bsshader/BSLightingShaderPropertyFloatController.cpp:189
// Static table of field offsets, set up at start-up then turned from byte
// offsets into dword indices.
extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[24];

void BSLightingShaderPropertyFloatController_InitSDM()
{
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[0] = 0x84;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[1] = 0xac;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[2] = 0xb0;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[3] = 0xcc;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[4] = 0xd8;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[5] = 0xdc;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[6] = 0xe0;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[7] = 0xe4;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[8] = 0xd0;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[9] = 0x88;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[10] = 0x8c;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[11] = 0xffffffff;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[12] = 0x80;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[13] = 0xffffffff;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[14] = 0xffffffff;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[15] = 0xffffffff;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[16] = 0xc0;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[17] = 0xc4;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[18] = 0xc8;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[19] = 0xcc;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[20] = 0xc;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[21] = 0x1c;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[22] = 0x10;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[23] = 0x20;
    uint32_t* p = BSLightingShaderPropertyFloatController_uiFloatOffsetTableA;
    for (size_t n = 24; n; --n)
        *p++ >>= 2;
}

// @f4 0x1428c4c60  bsshader/BSLightingShaderPropertyFloatController.cpp:122
namespace ns_BSLightingShaderPropertyFloatController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo BSLightingShaderProperty_ms_RTTI;
struct NiObjectNET
{
    virtual void slot0();
    virtual void DeleteThis();
    virtual TypeInfo* GetType();
};
struct BSLightingShaderPropertyFloatController
{
    bool BSLightingShaderPropertyFloatController_InterpTargetIsCorrectType(NiObjectNET* target) const;
};
bool BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController_InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (pkTarget)
    {
        const TypeInfo* type = pkTarget->GetType();
        if (type)
        {
            do
            {
                if (type == &BSLightingShaderProperty_ms_RTTI)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace ns_BSLightingShaderPropertyFloatController_InterpTargetIsCorrectType

// @f4 0x1428c4cb0  bsshader/BSLightingShaderPropertyFloatController.cpp:132
// Reads the value a lighting shader property's float controller drives: the controlled variable's float in the
// target property's material, found through the table of each variable's place there.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[];   // the index of each controlled float variable among a lighting material's floats

// Private stand-ins until include/ has the types; target after CommonLibF4 NiTimeController.h, the controlled
// variable as the NIF format names it (NifTools nif.xml).

// src: RTTI (BSShaderProperty)
class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    unsigned char unknown008[0x50];
    BSShaderMaterial* material;
};

// src: RTTI (BSLightingShaderPropertyFloatController)
class BSLightingShaderPropertyFloatController
{
public:
    virtual ~BSLightingShaderPropertyFloatController();
    void GetTargetFloatValue(float& value) const;

    unsigned char unknown008[0x30];
    BSShaderProperty* target;
    unsigned char unknown040[0x10];
    uint32_t controlledVariable;
};

void BSLightingShaderPropertyFloatController::GetTargetFloatValue(float& value) const
{
    uint32_t index = BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[controlledVariable];
    const float* floats = reinterpret_cast<const float*>(target->material);
    value = floats[index];
}

// @f4 0x1428c4ce0  bsshader/BSLightingShaderPropertyFloatController.cpp:24
namespace ns_CreateNS_BSLightingShaderPropertyFloatController_Create {
void BSLightingShaderPropertyFloatController_CreateObject();

void CreateNS_BSLightingShaderPropertyFloatController_Create(void)
{
    BSLightingShaderPropertyFloatController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSLightingShaderPropertyFloatController_Create

// @f4 0x1428c4cf0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSLightingShaderPropertyFloatController_lambda_fb905be0_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1428c4d00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLightingShaderPropertyFloatController_lambda_fb905be0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSLightingShaderPropertyFloatController_lambda_fb905be0_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSLightingShaderPropertyFloatController_lambda_fb905be0_operator_call

// @f4 0x1428c4d90  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSLightingShaderPropertyFloatController_lambda_63340f6c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1428c4db0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLightingShaderPropertyFloatController_lambda_63340f6c_helper_func_cdecl {
struct ResourceRegistry;
struct ResourceEntry;

extern ResourceRegistry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(ResourceRegistry*, ResourceEntry* const&);

bool BSLightingShaderPropertyFloatController_lambda_63340f6c_helper_func_cdecl(ResourceEntry* const& aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSLightingShaderPropertyFloatController_lambda_63340f6c_helper_func_cdecl

// @f4 0x1428c4de0
namespace ns_BSLightingShaderPropertyFloatController_dtor {
struct NiInterpolator
{
	virtual ~NiInterpolator() {}
	virtual void DeleteThis() {}
	long m_uiRefCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &m_uiRefCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct BSLightingShaderPropertyFloatController
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t m_pkTarget;
	uint64_t m_spNext;
	NiInterpolator* m_spInterpolator;
};

extern "C" void NiTimeController_dtor(void* param);

void BSLightingShaderPropertyFloatController_dtor(BSLightingShaderPropertyFloatController* container)
{
	NiInterpolator* ptr = container->m_spInterpolator;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_BSLightingShaderPropertyFloatController_dtor

// @f4 0x1428c4e10
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiTimeController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSLightingShaderPropertyFloatController_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[9]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiTimeController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1428c4e80  bsshader/BSLightingShaderPropertyFloatController.h:88
namespace ns_BSLightingShaderPropertyFloatController_GetCtlrID {
// The controller ID of a lighting shader property's float controller: the name of the variable it controls.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern const char* BSLightingShaderPropertyFloatController_GetCtlrID_pID2Str[];   // the controller ID of each controlled float variable

// Private stand-in until include/ has the type; the field as the NIF format names it (NifTools nif.xml).
// src: RTTI (BSLightingShaderPropertyFloatController)
class BSLightingShaderPropertyFloatController
{
public:
    virtual ~BSLightingShaderPropertyFloatController();
    const char* GetCtlrID();

    unsigned char unknown008[0x48];
    uint32_t controlledVariable;
};

const char* BSLightingShaderPropertyFloatController::GetCtlrID()
{
    return BSLightingShaderPropertyFloatController_GetCtlrID_pID2Str[controlledVariable];
}
}   // namespace ns_BSLightingShaderPropertyFloatController_GetCtlrID

// @f4 0x1428c4e90  bsshader/BSLightingShaderPropertyFloatController.h:31
namespace ns_BSLightingShaderPropertyFloatController_GetRTTI {
class NiRTTI;
class BSLightingShaderPropertyFloatController;
extern const NiRTTI BSLightingShaderPropertyFloatController_ms_RTTI;

// src: RTTI identifies the receiver of BSLightingShaderPropertyFloatController_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderPropertyFloatController_GetRTTI(const BSLightingShaderPropertyFloatController*)
{
    return &BSLightingShaderPropertyFloatController_ms_RTTI;
}
}   // namespace ns_BSLightingShaderPropertyFloatController_GetRTTI

// @f4 0x1428c4ea0  bsshader/BSLightingShaderPropertyFloatController.h:147
namespace ns_BSLightingShaderPropertyFloatController_QTarget {
// A block of float values; the values start at offset 0x58.
struct FloatBlock {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    float* values;
};

// The controller that names a block and a value type inside it.
class NiTimeController;
class NiInterpolator;
struct BSLightingShaderPropertyFloatController {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    FloatBlock* m_pkTarget;
    NiTimeController* m_spNext;
    NiInterpolator* m_spInterpolator;
    uint32_t uiType;
    float* QTarget();
};

extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[];

// The value of this controller's type inside its target's value block.
float* BSLightingShaderPropertyFloatController::QTarget()
{
    return m_pkTarget->values + BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[uiType];
}
}   // namespace ns_BSLightingShaderPropertyFloatController_QTarget

// @f4 0x1428c4ec0  bsshader/BSShaderManager.h:584
// mov eax, dword ptr [rip -> BSShaderManager_St_uiTextureTransformFlipMode]. // src: reasoned name

extern "C" { extern int BSShaderManager_St_uiTextureTransformFlipMode; }

int BSShaderManager_QTextureTransformFlipMode(void)
{
    return BSShaderManager_St_uiTextureTransformFlipMode;
}

// @f4 0x1428c4ed0  bsshader/BSLightingShaderPropertyFloatController.h:135
namespace ns_BSLightingShaderPropertyFloatController_QType {
struct BSLightingShaderPropertyFloatController
{
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0C;
    int unk10;
    int m_fFrequency;
    int m_fPhase;
    int m_fLoKeyTime;
    int m_fHiKeyTime;
    int m_fStartTime;
    int m_fLastTime;
    int m_fWeightedLastTime;
    int m_fScaledTime;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int uiType;
    int QType();
};

// Returns the integer held at offset 0x50.
int BSLightingShaderPropertyFloatController::QType()
{
    return uiType;
}
}   // namespace ns_BSLightingShaderPropertyFloatController_QType

// @f4 0x1428c4ee0  bsshader/BSLightingShaderPropertyFloatController.h:141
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
    int unk50;
};

void BSLightingShaderPropertyFloatController_SetType(UnkObject* self, int value) {
    self->unk50 = value;
}

// @f4 0x142b4fb60  bsshader/BSLightingShaderPropertyFloatController.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyFloatController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyFloatController type by name.  src: STRING "BSLightingShaderPropertyFloatController"
void init_BSLightingShaderPropertyFloatController_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyFloatController_ms_RTTI, "BSLightingShaderPropertyFloatController", &NiFloatInterpController_ms_RTTI);
}
