// Functions of bsmain/BSMultiBoundCapsule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/ConstructedObject.h"
#include "fields/BSMultiBoundCapsule.h"
#include "types/NiCloningProcess.h"
#include "types/BSMultiBoundShape.h"

// @f4 0x141cfd060  bsmain/BSMultiBoundCapsule.cpp:42
namespace ns_BSMultiBoundCapsule_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the shape base class; its constructor is BSMultiBoundShape_ctor.
class BSMultiBoundShape_ctor_
{
public:
    BSMultiBoundShape_ctor_() throw();
    virtual ~BSMultiBoundShape_ctor_();

    char pad08[0x18 - 0x8];
};

void BSMultiBoundShape_CopyMembers(void* source, void* clone, void* arg) throw();   // copies the base part


// src: RTTI (class name)
class BSMultiBoundCapsule : public BSMultiBoundShape_ctor_
{
public:
    BSMultiBoundCapsule() throw() {}
    virtual ~BSMultiBoundCapsule();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void v04(); virtual void v05(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual BSMultiBoundCapsule* Clone(void* arg);      // slot 26

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    NiPoint3 pointA;   // 0x18
    NiPoint3 pointB;   // 0x24
    float radius;                // 0x30
};

BSMultiBoundCapsule* BSMultiBoundCapsule::Clone(void* arCloneData)
{
    BSMultiBoundCapsule* clone = new BSMultiBoundCapsule();
    BSMultiBoundShape_CopyMembers(this, clone, arCloneData);
    clone->pointA = pointA;
    clone->pointB = pointB;
    clone->radius = radius;
    return clone;
}
}   // namespace ns_BSMultiBoundCapsule_CreateClone

// @f4 0x141cfd120  bsmain/BSMultiBoundCapsule.cpp:54
namespace ns_BSMultiBoundCapsule_CopyMembers {
class NiCloningProcess;
// BSMultiBoundShape::CopyMembers (src: PDB 1.10.155)
void BSMultiBoundShape_CopyMembers(void* thisPtr, void* pDest, void* arCloneData);



struct BSMultiBoundCapsule  // src: PDB 1.10.155
{
    BSMultiBoundShape base;
    NiPoint3 PointA;
    NiPoint3 PointB;
    float Radius;
    void CopyMembers(BSMultiBoundCapsule* pDest, NiCloningProcess& arCloneData);
};

// BSMultiBoundCapsule::CopyMembers (src: PDB 1.10.155)
void BSMultiBoundCapsule::CopyMembers(BSMultiBoundCapsule* pDest, NiCloningProcess& arCloneData)
{
    BSMultiBoundShape_CopyMembers(this, pDest, &arCloneData);
    pDest->PointA = PointA;
    pDest->PointB = PointB;
    pDest->Radius = Radius;
}
}   // namespace ns_BSMultiBoundCapsule_CopyMembers

// @f4 0x141cfd170  bsmain/BSMultiBoundCapsule.cpp:71
extern "C" void BSMultiBoundShape_LoadBinary(void* self);
extern "C" void NiPoint3_LoadBinary(void* self, void* src);

struct Cls {
    uint8_t unk00[0x18];
    uint8_t unk18[0xc];
    uint8_t unk24[0xc];
    uint8_t unk30[0x8];
};

struct Cls_arg {
    uint8_t unk00[0x398];
    void* ptr398;
};

extern "C" void BSMultiBoundCapsule_LoadBinary(Cls* self, Cls_arg* arg)
{
    BSMultiBoundShape_LoadBinary(self);
    NiPoint3_LoadBinary(self->unk18, arg);
    NiPoint3_LoadBinary(self->unk24, arg);
    void* p = arg->ptr398;
    void** vtbl = *reinterpret_cast<void***>(p);
    uint64_t r = reinterpret_cast<uint64_t (__fastcall*)(void*, void*, uint32_t)>(vtbl[5])(p, self->unk30, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p) + 8) += r;
}

// @f4 0x141cfd1d0  bsmain/BSMultiBoundCapsule.cpp:84
void BSMultiBoundShape_LinkObject();

void BSMultiBoundCapsule_LinkObject(void)
{
    BSMultiBoundShape_LinkObject();
    return;
}

// @f4 0x141cfd1e0  bsmain/BSMultiBoundCapsule.cpp:96
unsigned char BSMultiBoundShape_RegisterStreamables();

bool BSMultiBoundCapsule_RegisterStreamables()
{
    unsigned char result = BSMultiBoundShape_RegisterStreamables();
    return result != 0;
}

// @f4 0x141cfd200  bsmain/BSMultiBoundCapsule.cpp:110
uint64_t BSMultiBoundShape_SaveBinary();
uint64_t NiPoint3_SaveBinary(uint64_t, uint64_t);
class DispatchInterface_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSMultiBoundCapsule_SaveBinary(uint64_t self, uint64_t arStream)
{
    BSMultiBoundShape_SaveBinary();
    NiPoint3_SaveBinary(self + 0x18, arStream);
    NiPoint3_SaveBinary(self + 0x24, arStream);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_44*>(value4)->Invoke(self + 0x30, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult4);
    return callResult4;
}

// @f4 0x141cfd2f0  bsmain/BSMultiBoundCapsule.cpp:143
namespace ns_BSMultiBoundCapsule_CreateObject {
struct NiObject;

struct NiObject
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSMultiBoundCapsule_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundShape_ctor(NiObject*);

NiObject* BSMultiBoundCapsule_CreateObject()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	NiObject* r1 = static_cast<NiObject*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	BSMultiBoundShape_ctor(r1);
	r1->pVtable = BSMultiBoundCapsule_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSMultiBoundCapsule_CreateObject

// @f4 0x141cfd360  bsmain/BSMultiBoundCapsule.cpp:31
namespace ns_BSMultiBoundCapsule_ctor {
// Base constructor of the object.
void BSMultiBoundShape_ctor(ConstructedObject* object);

extern const char BSMultiBoundCapsule_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSMultiBoundCapsule_ctor(ConstructedObject* object)
{
    BSMultiBoundShape_ctor(object);
    object->vtable = &BSMultiBoundCapsule_vftable;
    return object;
}
}   // namespace ns_BSMultiBoundCapsule_ctor

// @f4 0x141cfd390  bsmain/BSMultiBoundCapsule.cpp:176
class BSMultiBoundCapsule;

unsigned int BSMultiBoundCapsule_QType(const BSMultiBoundCapsule*)
{
    return 0x4u;
}

// @f4 0x141cfd3a0  bsmain/BSMultiBoundCapsule.cpp:189
namespace ns_BSMultiBoundCapsule_CheckBound_NiBound {
class BSMultiBoundCapsule;

int BSMultiBoundCapsule_CheckBound_NiBound(const BSMultiBoundCapsule*)
{
    return BSMultiBoundShape::BS_INTERSECT_NONE;
}
}   // namespace ns_BSMultiBoundCapsule_CheckBound_NiBound

// @f4 0x141cfd3b0  bsmain/BSMultiBoundCapsule.cpp:201
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
};

struct Object {
    char unk00[0x18];
    Target* target;  // 18
};

// src: reasoned; vtable slot 40 of the object target, returning 0 (a visitor). Name unknown.
int BSMultiBoundCapsule_CheckBound_BSMultiBound(void* unused, const Object* object)
{
    object->target->Slot40();
    return 0;
}

// @f4 0x141cfd3d0  bsmain/BSMultiBoundCapsule.cpp:233
class BSMultiBoundCapsule;

bool BSMultiBoundCapsule_WithinFrustum(const BSMultiBoundCapsule*)
{
    return false;
}

// @f4 0x141cfd3e0  bsmain/BSMultiBoundCapsule.cpp:246
namespace ns_BSMultiBoundCapsule_CompletelyWithinFrustum {
class BSMultiBoundCapsule;

bool BSMultiBoundCapsule_CompletelyWithinFrustum(const BSMultiBoundCapsule*)
{
    return false;
}
}   // namespace ns_BSMultiBoundCapsule_CompletelyWithinFrustum

// @f4 0x141cfd3f0  bsmain/BSMultiBoundCapsule.cpp:256
class BSMultiBoundCapsule;

void BSMultiBoundCapsule_GetNiBound(BSMultiBoundCapsule*)
{
}

// @f4 0x141cfd400  bsmain/BSMultiBoundCapsule.cpp:146
namespace ns_CreateNS_BSMultiBoundCapsule_Create {
struct NiObject;

struct NiObject
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSMultiBoundCapsule_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundShape_ctor(NiObject*);

NiObject* CreateNS_BSMultiBoundCapsule_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	NiObject* r1 = static_cast<NiObject*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	BSMultiBoundShape_ctor(r1);
	r1->pVtable = BSMultiBoundCapsule_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_CreateNS_BSMultiBoundCapsule_Create

// @f4 0x141cfd490
namespace ns_BSMultiBoundCapsule_scalar_deleting_dtor {
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSMultiBoundCapsule; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSMultiBoundCapsule(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSMultiBoundCapsule_scalar_deleting_dtor

// @f4 0x141cfd4f0  bsmain/BSMultiBoundCapsule.h:41
class NiRTTI;
class BSMultiBoundCapsule;
extern const NiRTTI BSMultiBoundCapsule_ms_RTTI;

// src: RTTI identifies the receiver of BSMultiBoundCapsule_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundCapsule_GetRTTI(const BSMultiBoundCapsule*)
{
    return &BSMultiBoundCapsule_ms_RTTI;
}

// @f4 0x141cfd500  bsmain/BSMultiBoundCapsule.h:85
// movss xmm0, dword ptr [rcx + 0x30]. // src: reasoned name

float BSMultiBoundCapsule_QMultiBoundRadius(void* self, void* a2)
{
    return ((fields::BSMultiBoundCapsule *)self)->Radius;
}

// @f4 0x141cfd510  bsmain/BSMultiBoundCapsule.h:52
// lea rax, [rcx + 0x18]. // src: reasoned name

void* BSMultiBoundCapsule_QPointA(void* self)
{
    return (char*)self + 0x18;
}

// @f4 0x141cfd520  bsmain/BSMultiBoundCapsule.h:55
// lea rax, [rcx + 0x24]. // src: reasoned name

void* BSMultiBoundCapsule_QPointB(void* self)
{
    return (char*)self + 0x24;
}

// @f4 0x141cfd530  bsmain/BSMultiBoundCapsule.h:58
// movss xmm0, dword ptr [rcx + 0x30]. // src: reasoned name

float BSMultiBoundCapsule_QRadius(void* self, void* a2)
{
    return ((fields::BSMultiBoundCapsule *)self)->Radius;
}

// @f4 0x141cfd540  bsmain/BSMultiBoundCapsule.h:62
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void BSMultiBoundCapsule_SetPointA(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}

// @f4 0x141cfd560  bsmain/BSMultiBoundCapsule.h:66
// Copies three 32-bit words from the source record into the object at offset 0x24.
void BSMultiBoundCapsule_SetPointB(void* self, const void* src)
{
    const uint32_t* s = static_cast<const uint32_t*>(src);
    uint32_t* d = reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x24);
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

// @f4 0x141cfd580  bsmain/BSMultiBoundCapsule.h:70
// movss dword ptr [rcx + 0x30], xmm1. // src: reasoned name

void BSMultiBoundCapsule_SetRadius(void* self, float afRadius)
{
    ((fields::BSMultiBoundCapsule *)self)->Radius = afRadius;
}

// @f4 0x142af5960  bsmain/BSMultiBoundCapsule.cpp:25
namespace ns_init_BSMultiBoundCapsule_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundCapsule_ms_RTTI;
extern TypeInfo BSMultiBoundShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundCapsule type by name.  src: STRING "BSMultiBoundCapsule"
void init_BSMultiBoundCapsule_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundCapsule_ms_RTTI, "BSMultiBoundCapsule", &BSMultiBoundShape_ms_RTTI);
}
}   // namespace ns_init_BSMultiBoundCapsule_ms_RTTI
