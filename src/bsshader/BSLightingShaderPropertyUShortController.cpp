// Functions of bsshader/BSLightingShaderPropertyUShortController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include "types/BSLightingShaderPropertyUShortController.h"

// @f4 0x1428c4ef0  bsshader/BSLightingShaderPropertyUShortController.cpp:23
namespace ns_BSLightingShaderPropertyUShortController_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const BSLightingShaderPropertyUShortController_vftable[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSLightingShaderPropertyUShortController;
extern void NiFloatInterpController_ctor(BSLightingShaderPropertyUShortController* controller) throw();
extern void NiFloatInterpController_CopyMembers(BSLightingShaderPropertyUShortController* source, BSLightingShaderPropertyUShortController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSLightingShaderPropertyUShortController {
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
    BSLightingShaderPropertyUShortController()
    {
        NiFloatInterpController_ctor(this);
        controlledVariable = 0;
        vtable = BSLightingShaderPropertyUShortController_vftable;
    }
    BSLightingShaderPropertyUShortController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSLightingShaderPropertyUShortController, NiObject clone)
BSLightingShaderPropertyUShortController* BSLightingShaderPropertyUShortController::CreateClone(void* kCloning)
{
    ScopedMemoryContext context(0x3b);
    BSLightingShaderPropertyUShortController* clone = new BSLightingShaderPropertyUShortController;
    NiFloatInterpController_CopyMembers(this, clone, kCloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_CreateClone

// @f4 0x1428c4fd0  bsshader/BSLightingShaderPropertyUShortController.cpp:31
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

void BSLightingShaderPropertyUShortController_CopyMembers(TargetObject* self, TargetObject* target) {
    NiFloatInterpController_CopyMembers(self);
    target->unk_field_50 = self->unk_field_50;
}

// @f4 0x1428c5000  bsshader/BSLightingShaderPropertyUShortController.cpp:44
namespace ns_BSLightingShaderPropertyUShortController_LoadBinary {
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
struct BSLightingShaderPropertyUShortController {
    char unknown000[0x50];
    uint32_t uiType;

    void BSLightingShaderPropertyUShortController_LoadBinary(NiStream& file);
};

void NiFloatInterpController_LoadBinary(BSLightingShaderPropertyUShortController* record, NiStream* file);

// Reads the field from the file after the shared setup.
void BSLightingShaderPropertyUShortController::BSLightingShaderPropertyUShortController_LoadBinary(NiStream& kStream)
{
    NiFloatInterpController_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&uiType, 4);
}
}   // namespace ns_BSLightingShaderPropertyUShortController_LoadBinary

// @f4 0x1428c5050  bsshader/BSLightingShaderPropertyUShortController.cpp:56
namespace ns_BSLightingShaderPropertyUShortController_LinkObject {
struct BSLightingShaderPropertyUShortController;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS;
void NiFloatInterpController_LinkObject(BSLightingShaderPropertyUShortController* controller, NiStream* stream) throw();

void BSLightingShaderPropertyUShortController_LinkObject(BSLightingShaderPropertyUShortController* controller, NiStream& kStream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = etMemContextS;
    etMemContextS = kShaderControllerContext;
    NiFloatInterpController_LinkObject(controller, &kStream);
    etMemContextS = previousContext;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_LinkObject

// @f4 0x1428c50a0  bsshader/BSLightingShaderPropertyUShortController.cpp:67
void NiFloatInterpController_RegisterStreamables();

void BSLightingShaderPropertyUShortController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}

// @f4 0x1428c50b0  bsshader/BSLightingShaderPropertyUShortController.cpp:78
namespace ns_BSLightingShaderPropertyUShortController_SaveBinary {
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
struct BSLightingShaderPropertyUShortController {
    char unknown000[0x50];
    uint32_t uiType;

    void BSLightingShaderPropertyUShortController_SaveBinary(NiStream& file);
};

void NiFloatInterpController_SaveBinary(BSLightingShaderPropertyUShortController* record, NiStream* file);

// Reads the field from the file after the shared setup.
void BSLightingShaderPropertyUShortController::BSLightingShaderPropertyUShortController_SaveBinary(NiStream& kStream)
{
    NiFloatInterpController_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&uiType, 4);
}
}   // namespace ns_BSLightingShaderPropertyUShortController_SaveBinary

// @f4 0x1428c5100  bsshader/BSLightingShaderPropertyUShortController.cpp:90
void NiFloatInterpController_IsEqual();

void BSLightingShaderPropertyUShortController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}

// @f4 0x1428c5110  bsshader/BSLightingShaderPropertyUShortController.cpp:24
namespace ns_BSLightingShaderPropertyUShortController_CreateObject {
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

// src: RTTI BSLightingShaderPropertyUShortController
extern void* BSLightingShaderPropertyUShortController_vftable[];

// src: RTTI BSLightingShaderPropertyUShortController
struct BSLightingShaderPropertyUShortController : ObjectBase {
    BSLightingShaderPropertyUShortController()
    {
        NiFloatInterpController_ctor(this);
        vtable = BSLightingShaderPropertyUShortController_vftable;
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

// Creates a BSLightingShaderPropertyUShortController with the thread context set to 0x3b.
BSLightingShaderPropertyUShortController* BSLightingShaderPropertyUShortController_CreateObject()
{
    ContextScope scope(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSLightingShaderPropertyUShortController), 0, false);
    if (memory)
        return new (memory) BSLightingShaderPropertyUShortController();
    return nullptr;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_CreateObject

// @f4 0x1428c51d0  bsshader/BSLightingShaderPropertyUShortController.cpp:112
namespace ns_BSLightingShaderPropertyUShortController_ctor {
// The constructor of BSLightingShaderPropertyUShortController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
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
class BSLightingShaderPropertyUShortController : public Base {
public:
    BSLightingShaderPropertyUShortController();
    virtual ~BSLightingShaderPropertyUShortController();

    uint32_t value;  // 50
};

BSLightingShaderPropertyUShortController::BSLightingShaderPropertyUShortController() : value(0)
{
}
}   // namespace ns_BSLightingShaderPropertyUShortController_ctor

// @f4 0x1428c5200  bsshader/BSLightingShaderPropertyUShortController.cpp:141
class BSLightingShaderPropertyUShortController;

void BSLightingShaderPropertyUShortController_Update(BSLightingShaderPropertyUShortController*)
{
}

// @f4 0x1428c5210  bsshader/BSLightingShaderPropertyUShortController.cpp:150

extern uint32_t BSLightingShaderPropertyUShortController_uiUShortOffsetTableA;
extern uint32_t BSLightingShaderPropertyUShortController_uiUShortOffsetTableA_1;

void BSLightingShaderPropertyUShortController::InitSDM()
{
    BSLightingShaderPropertyUShortController_uiUShortOffsetTableA >>= 1;
    BSLightingShaderPropertyUShortController_uiUShortOffsetTableA_1 = 0x7fffffff;
}


// @f4 0x1428c5230  bsshader/BSLightingShaderPropertyUShortController.cpp:122
namespace ns_BSLightingShaderPropertyUShortController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo BSLightingShaderProperty_ms_RTTI;
struct NiObjectNET { virtual void slot0(); virtual void DeleteThis(); virtual TypeInfo* getType(); };
struct BSLightingShaderPropertyUShortController { bool BSLightingShaderPropertyUShortController_InterpTargetIsCorrectType(NiObjectNET* object) const; };
// Checks the object's runtime type and its ancestors.
bool BSLightingShaderPropertyUShortController::BSLightingShaderPropertyUShortController_InterpTargetIsCorrectType(NiObjectNET* pkTarget) const {
 if(pkTarget) {
  TypeInfo* type=pkTarget->getType();
  if(type) { do { if(type==&BSLightingShaderProperty_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_InterpTargetIsCorrectType

// @f4 0x1428c5280  bsshader/BSLightingShaderPropertyUShortController.cpp:132
namespace ns_BSLightingShaderPropertyUShortController_GetTargetFloatValue {
struct Inner { uint8_t unknown0[0x58]; uint16_t* f58; };
struct BSLightingShaderPropertyUShortController { uint8_t unknown0[0x38]; Inner* f38; uint8_t unknown40[0x10]; uint32_t f50; };
extern uint32_t BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[];
// Looks up the indexed word and writes it to out as a float.
void BSLightingShaderPropertyUShortController_GetTargetFloatValue(BSLightingShaderPropertyUShortController* a, float* fValue)
{
    uint32_t idx = BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[a->f50];
    uint16_t v = a->f38->f58[idx];
    *fValue = (float)v;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_GetTargetFloatValue

// @f4 0x1428c52b0  bsshader/BSLightingShaderPropertyUShortController.cpp:24
namespace ns_CreateNS_BSLightingShaderPropertyUShortController_Create {
void BSLightingShaderPropertyUShortController_CreateObject();

void CreateNS_BSLightingShaderPropertyUShortController_Create(void)
{
    BSLightingShaderPropertyUShortController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSLightingShaderPropertyUShortController_Create

// @f4 0x1428c52c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSLightingShaderPropertyUShortController_lambda_37ed298a_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1428c52d0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSLightingShaderPropertyUShortController_lambda_37ed298a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1428c5360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLightingShaderPropertyUShortController_lambda_60c118ec_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSLightingShaderPropertyUShortController_lambda_60c118ec_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_lambda_60c118ec_operator_call

// @f4 0x1428c5380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLightingShaderPropertyUShortController_lambda_60c118ec_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSLightingShaderPropertyUShortController_lambda_60c118ec_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_lambda_60c118ec_helper_func_cdecl

// @f4 0x1428c53b0
namespace ns_BSLightingShaderPropertyUShortController_dtor {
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

struct BSLightingShaderPropertyUShortController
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

void BSLightingShaderPropertyUShortController_dtor(BSLightingShaderPropertyUShortController* container)
{
	NiInterpolator* ptr = container->m_spInterpolator;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_BSLightingShaderPropertyUShortController_dtor

// @f4 0x1428c53e0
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

void* BSLightingShaderPropertyUShortController_scalar_deleting_dtor(void** self, uint32_t flags) {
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

// @f4 0x1428c5450  bsshader/BSLightingShaderPropertyUShortController.h:63
namespace ns_BSLightingShaderPropertyUShortController_GetCtlrID {
extern void* BSLightingShaderPropertyUShortController_GetCtlrID_pID2Str[];
struct BSLightingShaderPropertyUShortController {
    char pad00[0x50];
    uint32_t uiType;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb110.
void* BSLightingShaderPropertyUShortController_GetCtlrID(BSLightingShaderPropertyUShortController* object)
{
    return BSLightingShaderPropertyUShortController_GetCtlrID_pID2Str[object->uiType];
}
}   // namespace ns_BSLightingShaderPropertyUShortController_GetCtlrID

// @f4 0x1428c5460  bsshader/BSLightingShaderPropertyUShortController.h:32
namespace ns_BSLightingShaderPropertyUShortController_GetRTTI {
class NiRTTI;
class BSLightingShaderPropertyUShortController;
extern const NiRTTI BSLightingShaderPropertyUShortController_ms_RTTI;

// src: RTTI identifies the receiver of BSLightingShaderPropertyUShortController_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderPropertyUShortController_GetRTTI(const BSLightingShaderPropertyUShortController*)
{
    return &BSLightingShaderPropertyUShortController_ms_RTTI;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_GetRTTI

// @f4 0x1428c5470  bsshader/BSLightingShaderPropertyUShortController.h:106
namespace ns_BSLightingShaderPropertyUShortController_QTarget {
extern uint32_t BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[];
struct Inner {
    char pad00[0x58];
    uint16_t* base;  // 58
};
struct BSLightingShaderPropertyUShortController {
    char pad00[0x38];
    Inner* m_pkTarget;  // 38
    char pad40[0x10];
    uint32_t uiType;           // 50
    uint16_t* QTarget();
};

// The inner object's 16-bit element the table at 0x146733270 gives for the kind.
uint16_t* BSLightingShaderPropertyUShortController::QTarget()
{
    uint32_t index = BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[uiType];
    return &m_pkTarget->base[index];
}
}   // namespace ns_BSLightingShaderPropertyUShortController_QTarget

// @f4 0x1428c5490  bsshader/BSLightingShaderPropertyUShortController.h:94
namespace ns_BSLightingShaderPropertyUShortController_QType {
struct BSLightingShaderPropertyUShortController {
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

int BSLightingShaderPropertyUShortController::QType() {
    return uiType;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_QType

// @f4 0x1428c54a0  bsshader/BSLightingShaderPropertyUShortController.h:100
namespace ns_BSLightingShaderPropertyUShortController_SetType {
struct BSLightingShaderPropertyUShortController {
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

void BSLightingShaderPropertyUShortController::SetType(unsigned int auiType) {
    uiType = auiType;
}
}   // namespace ns_BSLightingShaderPropertyUShortController_SetType

// @f4 0x142b4fb80  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyUShortController;

void init_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyUShortController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyUShortController);
}

// @f4 0x142b4fb90  bsshader/BSLightingShaderPropertyUShortController.cpp:22
namespace ns_init_BSLightingShaderPropertyUShortController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyUShortController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyUShortController type by name.  src: STRING "BSLightingShaderPropertyUShortController"
void init_BSLightingShaderPropertyUShortController_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyUShortController_ms_RTTI, "BSLightingShaderPropertyUShortController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace ns_init_BSLightingShaderPropertyUShortController_ms_RTTI

// @f4 0x142c0b860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyUShortController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyUShortController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSLightingShaderPropertyUShortController
