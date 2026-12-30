// Functions of bsshader/BSLightingShaderPropertyColorController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1428c54b0  bsshader/BSLightingShaderPropertyColorController.cpp:23
namespace ns_BSLightingShaderPropertyColorController_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const BSLightingShaderPropertyColorController_vftable[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSLightingShaderPropertyColorController;
extern void NiPoint3InterpController_ctor(BSLightingShaderPropertyColorController* controller) throw();
extern void NiPoint3InterpController_CopyMembers(BSLightingShaderPropertyColorController* source, BSLightingShaderPropertyColorController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSLightingShaderPropertyColorController {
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
    BSLightingShaderPropertyColorController()
    {
        NiPoint3InterpController_ctor(this);
        controlledVariable = 0;
        vtable = BSLightingShaderPropertyColorController_vftable;
    }
    BSLightingShaderPropertyColorController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSLightingShaderPropertyColorController, NiObject clone)
BSLightingShaderPropertyColorController* BSLightingShaderPropertyColorController::CreateClone(void* kCloning)
{
    ScopedMemoryContext context(0x3b);
    BSLightingShaderPropertyColorController* clone = new BSLightingShaderPropertyColorController;
    NiPoint3InterpController_CopyMembers(this, clone, kCloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace ns_BSLightingShaderPropertyColorController_CreateClone

// @f4 0x1428c5590  bsshader/BSLightingShaderPropertyColorController.cpp:31
namespace ns_BSLightingShaderPropertyColorController_CopyMembers {
struct BSLightingShaderPropertyColorController
{
    char pad[0x50];
    uint32_t uiType;
    void CopyMembers(BSLightingShaderPropertyColorController* to);
};

void NiPoint3InterpController_CopyMembers(BSLightingShaderPropertyColorController* from, BSLightingShaderPropertyColorController* to);

void BSLightingShaderPropertyColorController::CopyMembers(BSLightingShaderPropertyColorController* pkDest)
{
    NiPoint3InterpController_CopyMembers(this, pkDest);
    pkDest->uiType = uiType;
}
}   // namespace ns_BSLightingShaderPropertyColorController_CopyMembers

// @f4 0x1428c55c0  bsshader/BSLightingShaderPropertyColorController.cpp:44
namespace ns_BSLightingShaderPropertyColorController_LoadBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct BSLightingShaderPropertyColorController {
    char unknown000[0x50];
    uint32_t uiType;

    void BSLightingShaderPropertyColorController_LoadBinary(NiStream& file);
};

void NiPoint3InterpController_LoadBinary(BSLightingShaderPropertyColorController* record, NiStream* file);

// Reads the field from the file after the shared setup.
void BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController_LoadBinary(NiStream& kStream)
{
    NiPoint3InterpController_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&uiType, 4);
}
}   // namespace ns_BSLightingShaderPropertyColorController_LoadBinary

// @f4 0x1428c5610  bsshader/BSLightingShaderPropertyColorController.cpp:57
void NiPoint3InterpController_LinkObject();

void BSLightingShaderPropertyColorController_LinkObject(void)
{
    NiPoint3InterpController_LinkObject();
    return;
}

// @f4 0x1428c5620  bsshader/BSLightingShaderPropertyColorController.cpp:67
void NiPoint3InterpController_RegisterStreamables();

void BSLightingShaderPropertyColorController_RegisterStreamables(void)
{
    NiPoint3InterpController_RegisterStreamables();
    return;
}

// @f4 0x1428c5630  bsshader/BSLightingShaderPropertyColorController.cpp:78
namespace ns_BSLightingShaderPropertyColorController_SaveBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct BSLightingShaderPropertyColorController {
    char unknown000[0x50];
    uint32_t value;

    void BSLightingShaderPropertyColorController_SaveBinary(NiStream& file);
};

void NiPoint3InterpController_SaveBinary(BSLightingShaderPropertyColorController* record, NiStream* file);

// Reads the field from the file after the shared setup.
void BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController_SaveBinary(NiStream& kStream)
{
    NiPoint3InterpController_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&value, 4);
}
}   // namespace ns_BSLightingShaderPropertyColorController_SaveBinary

// @f4 0x1428c5680  bsshader/BSLightingShaderPropertyColorController.cpp:90
namespace ns_BSLightingShaderPropertyColorController_IsEqual {
// src: PC_PDB_2019 0x1428c5680
class NiObject;

class BSLightingShaderPropertyColorController;

extern bool NiPoint3InterpController_IsEqual(BSLightingShaderPropertyColorController* controller, NiObject* pkObject);

class BSLightingShaderPropertyColorController
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: PC_PDB_2019 0x1428c5680
bool BSLightingShaderPropertyColorController::IsEqual(NiObject* pkObject)
{
    return NiPoint3InterpController_IsEqual(this, pkObject);
}
}   // namespace ns_BSLightingShaderPropertyColorController_IsEqual

// @f4 0x1428c5690  bsshader/BSLightingShaderPropertyColorController.cpp:24
namespace ns_BSLightingShaderPropertyColorController_CreateObject {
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

void NiPoint3InterpController_ctor(ObjectBase* base) throw();

// src: RTTI BSLightingShaderPropertyColorController
extern void* BSLightingShaderPropertyColorController_vftable[];

// src: RTTI BSLightingShaderPropertyColorController
struct BSLightingShaderPropertyColorController : ObjectBase {
    BSLightingShaderPropertyColorController()
    {
        NiPoint3InterpController_ctor(this);
        vtable = BSLightingShaderPropertyColorController_vftable;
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

// Creates a BSLightingShaderPropertyColorController with the thread context set to 0x3b.
BSLightingShaderPropertyColorController* BSLightingShaderPropertyColorController_CreateObject()
{
    ContextScope scope(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSLightingShaderPropertyColorController), 0, false);
    if (memory)
        return new (memory) BSLightingShaderPropertyColorController();
    return nullptr;
}
}   // namespace ns_BSLightingShaderPropertyColorController_CreateObject

// @f4 0x1428c5750  bsshader/BSLightingShaderPropertyColorController.cpp:112
// The constructor of BSLightingShaderPropertyColorController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c56350, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiPoint3InterpController_ctor(); }
    virtual ~Base();

    void NiPoint3InterpController_ctor();  // the base part's constructor body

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
class BSLightingShaderPropertyColorController : public Base {
public:
    BSLightingShaderPropertyColorController();
    virtual ~BSLightingShaderPropertyColorController();

    uint32_t value;  // 50
};

BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController() : value(0)
{
}

// @f4 0x1428c5780  bsshader/BSLightingShaderPropertyColorController.cpp:141
namespace ns_BSLightingShaderPropertyColorController_Update {
// src: RTTI (BSLightingShaderPropertyColorController, virtual slot 42 = Update).
// Samples the color interpolator and writes the color either to the property's
// emit color or into the lighting shader material at the variable's offset.

struct NiColor
{
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
};

struct NiInterpolator;
struct BSLightingShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[42];
    bool (*Update)(NiInterpolator* self, float time, BSLightingShaderProperty* target, NiColor* value); // +0x150
    void* slots43[14];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSLightingShaderMaterial
{
    uint8_t bytes[1];
};

struct BSLightingShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSLightingShaderMaterial* material;   // +0x58
    uint8_t pad60[0x58];
    NiColor* emitColor;                   // +0xb8
};

struct NiUpdateData
{
    float time;
};

struct BSLightingShaderPropertyColorController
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
extern uint32_t BSLightingShaderPropertyColorController_uiOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSLightingShaderPropertyColorController* self, float time);

void BSLightingShaderPropertyColorController::Update(NiUpdateData& UpdateData)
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
    if (!interp)
        return;
    NiColor col;
    if (interp->vtbl->Update(interp, scaledTime, target, &col))
    {
        uint32_t var = variable;
        if (var == 1)
        {
            *target->emitColor = col;
        }
        else
        {
            uint32_t offset = BSLightingShaderPropertyColorController_uiOffsetTableA[var];
            *(NiColor*)&target->material->bytes[offset] = col;
        }
    }
}
}   // namespace ns_BSLightingShaderPropertyColorController_Update

// @f4 0x1428c5880  bsshader/BSLightingShaderPropertyColorController.cpp:177
namespace ns_BSLightingShaderPropertyColorController_InitSDM {
extern int BSLightingShaderPropertyColorController_uiOffsetTableA;
extern unsigned int BSLightingShaderPropertyColorController_uiOffsetTableA_1;

void BSLightingShaderPropertyColorController_InitSDM()
{
    BSLightingShaderPropertyColorController_uiOffsetTableA = 0x38;
    BSLightingShaderPropertyColorController_uiOffsetTableA_1 = 0xffffffff;
}
}   // namespace ns_BSLightingShaderPropertyColorController_InitSDM

// @f4 0x1428c58a0  bsshader/BSLightingShaderPropertyColorController.cpp:122
namespace ns_BSLightingShaderPropertyColorController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo BSLightingShaderProperty_ms_RTTI;
struct NiObjectNET
{
    virtual void slot0();
    virtual void DeleteThis();
    virtual TypeInfo* GetType();
};
struct BSLightingShaderPropertyColorController
{
    bool BSLightingShaderPropertyColorController_InterpTargetIsCorrectType(NiObjectNET* target) const;
};
bool BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController_InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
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
}   // namespace ns_BSLightingShaderPropertyColorController_InterpTargetIsCorrectType

// @f4 0x1428c58f0  bsshader/BSLightingShaderPropertyColorController.cpp:132
namespace ns_BSLightingShaderPropertyColorController_GetTargetPoint3Value {

extern const uint32_t BSLightingShaderPropertyColorController_uiOffsetTableA[];

struct LightingShaderProperty {
    char unknown[0x58];
    const unsigned char* material;
};

struct BSLightingShaderPropertyColorController {
    char unknown0[0x38];
    const LightingShaderProperty* property;
    char unknown1[0x10];
    uint32_t colorIndex;

    void GetTargetPoint3Value(NiPoint3& color) const;
};

void BSLightingShaderPropertyColorController::GetTargetPoint3Value(NiPoint3& kValue) const
{
    const uint32_t offset = BSLightingShaderPropertyColorController_uiOffsetTableA[colorIndex];
    const NiPoint3& source = *reinterpret_cast<const NiPoint3*>(property->material + offset);
    kValue.x = source.x;
    kValue.y = source.y;
    kValue.z = source.z;
}
}   // namespace ns_BSLightingShaderPropertyColorController_GetTargetPoint3Value

// @f4 0x1428c5920  bsshader/BSLightingShaderPropertyColorController.cpp:24
void BSLightingShaderPropertyColorController_CreateObject();

void CreateNS_BSLightingShaderPropertyColorController_Create(void)
{
    BSLightingShaderPropertyColorController_CreateObject();
    return;
}

// @f4 0x1428c5930  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSLightingShaderPropertyColorController_lambda_147a0f58_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1428c5940  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLightingShaderPropertyColorController_lambda_147a0f58_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSLightingShaderPropertyColorController_lambda_147a0f58_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSLightingShaderPropertyColorController_lambda_147a0f58_operator_call

// @f4 0x1428c59d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLightingShaderPropertyColorController_lambda_8a775754_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSLightingShaderPropertyColorController_lambda_8a775754_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSLightingShaderPropertyColorController_lambda_8a775754_operator_call

// @f4 0x1428c59f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSLightingShaderPropertyColorController_lambda_8a775754_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x1428c5a20
namespace ns_BSLightingShaderPropertyColorController_dtor {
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

struct BSLightingShaderPropertyColorController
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

void BSLightingShaderPropertyColorController_dtor(BSLightingShaderPropertyColorController* container)
{
	NiInterpolator* ptr = container->m_spInterpolator;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_BSLightingShaderPropertyColorController_dtor

// @f4 0x1428c5a50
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

void* BSLightingShaderPropertyColorController_scalar_deleting_dtor(void** self, uint32_t flags) {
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

// @f4 0x1428c5ac0  bsshader/BSLightingShaderPropertyColorController.h:63
namespace ns_BSLightingShaderPropertyColorController_GetCtlrID {
extern void* BSLightingShaderPropertyColorController_GetCtlrID_pID2Str[];
struct BSLightingShaderPropertyColorController {
    char pad00[0x50];
    uint32_t uiType;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb1a0.
void* BSLightingShaderPropertyColorController_GetCtlrID(BSLightingShaderPropertyColorController* object)
{
    return BSLightingShaderPropertyColorController_GetCtlrID_pID2Str[object->uiType];
}
}   // namespace ns_BSLightingShaderPropertyColorController_GetCtlrID

// @f4 0x1428c5ad0  bsshader/BSLightingShaderPropertyColorController.h:31
namespace ns_BSLightingShaderPropertyColorController_GetRTTI {
class NiRTTI;
class BSLightingShaderPropertyColorController;
extern const NiRTTI BSLightingShaderPropertyColorController_ms_RTTI;

// src: RTTI identifies the receiver of BSLightingShaderPropertyColorController_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderPropertyColorController_GetRTTI(const BSLightingShaderPropertyColorController*)
{
    return &BSLightingShaderPropertyColorController_ms_RTTI;
}
}   // namespace ns_BSLightingShaderPropertyColorController_GetRTTI

// @f4 0x1428c5ae0  bsshader/BSLightingShaderPropertyColorController.h:106
namespace ns_BSLightingShaderPropertyColorController_QTarget {
extern uint32_t BSLightingShaderPropertyColorController_uiOffsetTableA[];
struct Inner {
    char pad00[0x58];
    char* base;  // 58
};
struct BSLightingShaderPropertyColorController {
    char pad00[0x38];
    Inner* m_pkTarget;  // 38
    char pad40[0x10];
    uint32_t uiType;           // 50
    char* QTarget();
};

// The inner object's base (+0x58) plus the offset the table at 0x146733288 gives for the kind.
char* BSLightingShaderPropertyColorController::QTarget()
{
    return m_pkTarget->base + BSLightingShaderPropertyColorController_uiOffsetTableA[uiType];
}
}   // namespace ns_BSLightingShaderPropertyColorController_QTarget

// @f4 0x1428c5b00  bsshader/BSLightingShaderPropertyColorController.h:94
namespace ns_BSLightingShaderPropertyColorController_QType {
struct BSLightingShaderPropertyColorController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext;
    uint64_t m_spInterpolator;
    int uiType;
    int QType();
};

int BSLightingShaderPropertyColorController::QType() {
    return uiType;
}
}   // namespace ns_BSLightingShaderPropertyColorController_QType

// @f4 0x1428c5b10  bsshader/BSLightingShaderPropertyColorController.h:100
namespace ns_BSLightingShaderPropertyColorController_SetType {
struct BSLightingShaderPropertyColorController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext;
    uint64_t m_spInterpolator;
    int uiType;
    void SetType(unsigned int value);
};

void BSLightingShaderPropertyColorController::SetType(unsigned int auiType) {
    uiType = auiType;
}
}   // namespace ns_BSLightingShaderPropertyColorController_SetType

// @f4 0x142b4fbb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyColorController {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyColorController;

void init_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyColorController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyColorController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyColorController

// @f4 0x142b4fbc0  bsshader/BSLightingShaderPropertyColorController.cpp:22
namespace ns_init_BSLightingShaderPropertyColorController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyColorController type by name.  src: STRING "BSLightingShaderPropertyColorController"
void init_BSLightingShaderPropertyColorController_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyColorController_ms_RTTI, "BSLightingShaderPropertyColorController", &NiPoint3InterpController_ms_RTTI);
}
}   // namespace ns_init_BSLightingShaderPropertyColorController_ms_RTTI

// @f4 0x142c0b870
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyColorController()
{
}
