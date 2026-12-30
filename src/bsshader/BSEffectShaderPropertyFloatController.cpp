// Functions of bsshader/BSEffectShaderPropertyFloatController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include "NiObject.h"
#include "types/BSEffectShaderPropertyFloatController.h"

// @f4 0x1428c5b20  bsshader/BSEffectShaderPropertyFloatController.cpp:23
namespace ns_BSEffectShaderPropertyFloatController_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const BSEffectShaderPropertyFloatController_vftable[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSEffectShaderPropertyFloatController;
extern void NiFloatInterpController_ctor(BSEffectShaderPropertyFloatController* controller) throw();
extern void NiFloatInterpController_CopyMembers(BSEffectShaderPropertyFloatController* source, BSEffectShaderPropertyFloatController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSEffectShaderPropertyFloatController {
public:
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
    BSEffectShaderPropertyFloatController()
    {
        NiFloatInterpController_ctor(this);
        controlledVariable = 0;
        vtable = BSEffectShaderPropertyFloatController_vftable;
    }
    BSEffectShaderPropertyFloatController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSEffectShaderPropertyFloatController, NiObject clone)
BSEffectShaderPropertyFloatController* BSEffectShaderPropertyFloatController::CreateClone(void* kCloning)
{
    ScopedMemoryContext context(0x3b);
    BSEffectShaderPropertyFloatController* clone = new BSEffectShaderPropertyFloatController;
    NiFloatInterpController_CopyMembers(this, clone, kCloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_CreateClone

// @f4 0x1428c5c00  bsshader/BSEffectShaderPropertyFloatController.cpp:31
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

void BSEffectShaderPropertyFloatController_CopyMembers(TargetObject* self, TargetObject* target) {
    NiFloatInterpController_CopyMembers(self);
    target->unk_field_50 = self->unk_field_50;
}

// @f4 0x1428c5c30  bsshader/BSEffectShaderPropertyFloatController.cpp:44
namespace ns_BSEffectShaderPropertyFloatController_LoadBinary {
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
struct BSEffectShaderPropertyFloatController {
    char unknown000[0x50];
    uint32_t uiType;

    void BSEffectShaderPropertyFloatController_LoadBinary(NiStream& file);
};

void NiFloatInterpController_LoadBinary(BSEffectShaderPropertyFloatController* record, NiStream* file);

// Reads the field from the file after the shared setup.
void BSEffectShaderPropertyFloatController::BSEffectShaderPropertyFloatController_LoadBinary(NiStream& kStream)
{
    NiFloatInterpController_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&uiType, 4);
}
}   // namespace ns_BSEffectShaderPropertyFloatController_LoadBinary

// @f4 0x1428c5c80  bsshader/BSEffectShaderPropertyFloatController.cpp:56
namespace ns_BSEffectShaderPropertyFloatController_LinkObject {
struct BSEffectShaderPropertyFloatController;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS;
void NiFloatInterpController_LinkObject(BSEffectShaderPropertyFloatController* controller, NiStream* stream) throw();

void BSEffectShaderPropertyFloatController_LinkObject(BSEffectShaderPropertyFloatController* controller, NiStream& kStream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = etMemContextS;
    etMemContextS = kShaderControllerContext;
    NiFloatInterpController_LinkObject(controller, &kStream);
    etMemContextS = previousContext;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_LinkObject

// @f4 0x1428c5cd0  bsshader/BSEffectShaderPropertyFloatController.cpp:67
void NiFloatInterpController_RegisterStreamables();

void BSEffectShaderPropertyFloatController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}

// @f4 0x1428c5ce0  bsshader/BSEffectShaderPropertyFloatController.cpp:78
namespace ns_BSEffectShaderPropertyFloatController_SaveBinary {
class NiBinaryStream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual size_t Write(const void* data, uint32_t size);

    size_t m_uiAbsoluteCurrentPos;                // 0x08
};

struct NiStream
{
    char pad000[0x3a0];
    NiBinaryStream* m_pkOstr; // 0x3a0
};

class BSEffectShaderPropertyFloatController
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void BSEffectShaderPropertyFloatController_SaveBinary(NiStream& stream);

    void NiFloatInterpController_SaveBinary(NiStream* stream);

    char pad08[0x50 - 0x8];
    float uiType;                    // 0x50
};

void BSEffectShaderPropertyFloatController::BSEffectShaderPropertyFloatController_SaveBinary(NiStream& kStream)
{
    NiFloatInterpController_SaveBinary(&kStream);
    NiBinaryStream* out = kStream.m_pkOstr;
    out->m_uiAbsoluteCurrentPos += out->Write(&uiType, 4);
}
}   // namespace ns_BSEffectShaderPropertyFloatController_SaveBinary

// @f4 0x1428c5d30  bsshader/BSEffectShaderPropertyFloatController.cpp:90
namespace ns_BSEffectShaderPropertyFloatController_IsEqual {
class BSEffectShaderPropertyFloatController;

extern bool NiFloatInterpController_IsEqual(BSEffectShaderPropertyFloatController* self, NiObject* pkObject);

class BSEffectShaderPropertyFloatController {
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: PC_PDB_2019 0x1428c5d30
bool BSEffectShaderPropertyFloatController::IsEqual(NiObject* pkObject) {
    return NiFloatInterpController_IsEqual(this, pkObject);
}
}   // namespace ns_BSEffectShaderPropertyFloatController_IsEqual

// @f4 0x1428c5e00  bsshader/BSEffectShaderPropertyFloatController.cpp:112
namespace ns_BSEffectShaderPropertyFloatController_ctor {
// The constructor of BSEffectShaderPropertyFloatController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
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
class BSEffectShaderPropertyFloatController : public Base {
public:
    BSEffectShaderPropertyFloatController();
    virtual ~BSEffectShaderPropertyFloatController();

    uint32_t value;  // 50
};

BSEffectShaderPropertyFloatController::BSEffectShaderPropertyFloatController() : value(0)
{
}
}   // namespace ns_BSEffectShaderPropertyFloatController_ctor

// @f4 0x1428c5e30  bsshader/BSEffectShaderPropertyFloatController.cpp:141
namespace ns_BSEffectShaderPropertyFloatController_Update {
// src: RTTI (BSEffectShaderPropertyFloatController, virtual slot 42 = Update).
// Samples the float interpolator and writes the value into the effect shader
// material's float slot picked by the controlled variable.

struct NiInterpolator;
struct BSEffectShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[44];
    bool (*Update)(NiInterpolator* self, float time, BSEffectShaderProperty* target, float* value); // +0x160
    void* slots45[12];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSEffectShaderPropertyVtbl
{
    void* slots0[50];
    void (*SetAlpha)(BSEffectShaderProperty* self, float value); // +0x190
};

struct BSEffectShaderMaterial
{
    float values[1];    // float fields, indexed by dword
};

struct BSEffectShaderProperty
{
    BSEffectShaderPropertyVtbl* vtbl;
    uint8_t pad8[0x50];
    BSEffectShaderMaterial* material;   // +0x58
};

struct NiUpdateData
{
    float time;
};

struct BSEffectShaderPropertyFloatController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSEffectShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float NiInterpController_INVALID_TIME;
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern uint32_t BSShaderManager_St_uiTextureTransformFlipMode;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSEffectShaderPropertyFloatController* self, float time);

void BSEffectShaderPropertyFloatController::Update(NiUpdateData& UpdateData)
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
        if (var == 5)
        {
            target->vtbl->SetAlpha(target, fValue);
        }
        else
        {
            float v = fValue;
            size_t slot;
            if (var >= 6)
            {
                slot = (size_t)BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[var] + (size_t)((BSShaderManager_St_uiTextureTransformFlipMode ^ BSShaderManager_St_uiTextureTransformCurrentBuffer) * 2);
            }
            else
            {
                if (var == 1 || var == 2)
                    v = cosf(v * 0.017453292f);
                slot = BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[var];
            }
            target->material->values[slot] = v;
        }
    }
}
}   // namespace ns_BSEffectShaderPropertyFloatController_Update

// @f4 0x1428c5f40  bsshader/BSEffectShaderPropertyFloatController.cpp:184
namespace ns_BSEffectShaderPropertyFloatController_InitSDM {
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_1;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_2;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_3;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_4;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_5;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_6;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_7;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_8;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_9;

void BSEffectShaderPropertyFloatController_InitSDM()
{
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA = 33;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_1 = 14;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_2 = 15;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_3 = 16;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_4 = 17;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_5 = 0x3fffffff;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_6 = 3;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_7 = 7;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_8 = 4;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_9 = 8;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_InitSDM

// @f4 0x1428c5fb0  bsshader/BSEffectShaderPropertyFloatController.cpp:122
namespace ns_BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo BSEffectShaderProperty_ms_RTTI;
struct NiObjectNET { virtual void slot0(); virtual void DeleteThis(); virtual TypeInfo* getType(); };
struct BSEffectShaderPropertyFloatController { bool BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType(NiObjectNET* object) const; };
// Checks the object's runtime type and its ancestors.
bool BSEffectShaderPropertyFloatController::BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType(NiObjectNET* pkTarget) const {
 if(pkTarget) {
  TypeInfo* type=pkTarget->getType();
  if(type) { do { if(type==&BSEffectShaderProperty_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType

// @f4 0x1428c6000  bsshader/BSEffectShaderPropertyFloatController.cpp:132
extern unsigned char BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];

uint32_t BSEffectShaderPropertyFloatController_GetTargetFloatValue(uint64_t self, uint64_t fValue)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x50);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(BSEffectShaderPropertyFloatController_uiFloatOffsetTableA) + (static_cast<uint64_t>(value1) * 4));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x58);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + (static_cast<uint64_t>(value2) * 4));
    *reinterpret_cast<uint32_t*>(fValue) = value5;
    return value5;
}

// @f4 0x1428c6030  bsshader/BSEffectShaderPropertyFloatController.cpp:24
// src: PC_PDB_2019 0x1428c6030


namespace CreateNS_BSEffectShaderPropertyFloatController
{
    // src: PC_PDB_2019 0x1428c6030
    NiObject* Create()
    {
        return BSEffectShaderPropertyFloatController::CreateObject();
    }
}

// @f4 0x1428c6040
namespace ns_BSEffectShaderPropertyFloatController_dtor {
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

struct BSEffectShaderPropertyFloatController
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

void BSEffectShaderPropertyFloatController_dtor(BSEffectShaderPropertyFloatController* container)
{
	NiInterpolator* ptr = container->m_spInterpolator;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_BSEffectShaderPropertyFloatController_dtor

// @f4 0x1428c6070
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

void* BSEffectShaderPropertyFloatController_scalar_deleting_dtor(void** self, uint32_t flags) {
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

// @f4 0x1428c60e0  bsshader/BSEffectShaderPropertyFloatController.h:75
extern void* BSEffectShaderPropertyFloatController_GetCtlrID_pID2Str[];

// Looks up the object's kind (+0x50) in the table at 0x1438cb230.
void* BSEffectShaderPropertyFloatController_GetCtlrID(BSEffectShaderPropertyFloatController* object)
{
    return BSEffectShaderPropertyFloatController_GetCtlrID_pID2Str[object->uiType];
}

// @f4 0x1428c60f0  bsshader/BSEffectShaderPropertyFloatController.h:31
namespace ns_BSEffectShaderPropertyFloatController_GetRTTI {
class NiRTTI;
class BSEffectShaderPropertyFloatController;
extern const NiRTTI BSEffectShaderPropertyFloatController_ms_RTTI;

// src: RTTI identifies the receiver of BSEffectShaderPropertyFloatController_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderPropertyFloatController_GetRTTI(const BSEffectShaderPropertyFloatController*)
{
    return &BSEffectShaderPropertyFloatController_ms_RTTI;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_GetRTTI

// @f4 0x1428c6100  bsshader/BSEffectShaderPropertyFloatController.h:118
namespace ns_BSEffectShaderPropertyFloatController_QTarget {
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];
struct Inner {
    char pad00[0x58];
    uint32_t* base;  // 58
};
struct BSEffectShaderPropertyFloatController {
    char pad00[0x38];
    Inner* m_pkTarget;  // 38
    char pad40[0x10];
    uint32_t uiType;           // 50
    uint32_t* QTarget();
};

// The inner object's 32-bit element the table at 0x1467332a0 gives for the kind.
uint32_t* BSEffectShaderPropertyFloatController::QTarget()
{
    uint32_t index = BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[uiType];
    return &m_pkTarget->base[index];
}
}   // namespace ns_BSEffectShaderPropertyFloatController_QTarget

// @f4 0x1428c6120  bsshader/BSEffectShaderPropertyFloatController.h:106
namespace ns_BSEffectShaderPropertyFloatController_QType {
struct BSEffectShaderPropertyFloatController {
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

int BSEffectShaderPropertyFloatController::QType() {
    return uiType;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_QType

// @f4 0x1428c6130  bsshader/BSEffectShaderPropertyFloatController.h:112

void BSEffectShaderPropertyFloatController::SetType(unsigned int value) {
    uiType = value;
}

// @f4 0x142b4fbe0  bsshader/BSEffectShaderPropertyFloatController.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEffectShaderPropertyFloatController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderPropertyFloatController type by name.  src: STRING "BSEffectShaderPropertyFloatController"
void init_BSEffectShaderPropertyFloatController_ms_RTTI()
{
    NiRTTI_ctor(&BSEffectShaderPropertyFloatController_ms_RTTI, "BSEffectShaderPropertyFloatController", &NiFloatInterpController_ms_RTTI);
}
