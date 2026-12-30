// Functions of bsmain/BSMultiBoundSphere in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "NiObject.h"
#include "types/BSMultiBoundShape.h"

// @f4 0x141cc7320  bsmain/BSMultiBoundSphere.cpp:58
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48(void*);
	char pad08[0x1c];
	unsigned int u24;
};

struct Member18_Object
{
	char data[0xc];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	unsigned int u24;
};

void BSMultiBoundShape_CopyMembers();

void BSMultiBoundSphere_CopyMembers(Object* apThis, Arg1* apArg1)
{
	BSMultiBoundShape_CopyMembers();
	apArg1->V48(&apThis->k18);
	unsigned int u242 = apThis->u24;
	apArg1->u24 = u242;
}

// @f4 0x141cc7360  bsmain/BSMultiBoundSphere.cpp:74
extern "C" void BSMultiBoundShape_LoadBinary(void* self);
extern "C" void NiPoint3_LoadBinary(void* self, void* arg);

struct VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint64_t (*unk28)(void* self, void* out, uint32_t size);
};

struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void BSMultiBoundSphere_LoadBinary(Obj* self, void* arg)
{
    BSMultiBoundShape_LoadBinary(self);
    NiPoint3_LoadBinary(reinterpret_cast<uint8_t*>(self) + 0x18, arg);
    void* stream = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x398);
    VTable* vtbl = *reinterpret_cast<VTable**>(stream);
    uint64_t written = vtbl->unk28(stream, reinterpret_cast<uint8_t*>(self) + 0x24, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(stream) + 8) += written;
}

// @f4 0x141cc73b0  bsmain/BSMultiBoundSphere.cpp:86
void BSMultiBoundShape_LinkObject();

void BSMultiBoundSphere_LinkObject(void)
{
    BSMultiBoundShape_LinkObject();
    return;
}

// @f4 0x141cc73c0  bsmain/BSMultiBoundSphere.cpp:98
unsigned char BSMultiBoundShape_RegisterStreamables();

bool BSMultiBoundSphere_RegisterStreamables()
{
    unsigned char result = BSMultiBoundShape_RegisterStreamables();
    return result != 0;
}

// @f4 0x141cc73e0  bsmain/BSMultiBoundSphere.cpp:112
namespace ns_BSMultiBoundSphere_SaveBinary {
// Real name: BSMultiBoundSphere::SaveBinary  // src: PDB 1.10.155

struct NiBinaryStream;

struct NiBinaryStreamVtbl
{
    char pad0[0x30];
    uint64_t (*DoWrite)(NiBinaryStream* this_, void* buffer, uint32_t byteCount);
};

struct NiBinaryStream
{
    NiBinaryStreamVtbl* vtbl;
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    char pad0[0x3a0];
    NiBinaryStream* m_pkOstr;
};

struct BSMultiBoundSphere
{
    char pad0[0x18];
    NiPoint3 Center;
    float Radius;
};

void BSMultiBoundShape_SaveBinary(BSMultiBoundSphere* this_, NiStream* stream);
void NiPoint3_SaveBinary(NiPoint3* this_, NiStream* stream);

void BSMultiBoundSphere_SaveBinary(BSMultiBoundSphere* this_, NiStream& arStream)
{
    BSMultiBoundShape_SaveBinary(this_, &arStream);
    NiPoint3_SaveBinary(&this_->Center, &arStream);
    NiBinaryStream* output = arStream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->vtbl->DoWrite(output, &this_->Radius, 4u);
}
}   // namespace ns_BSMultiBoundSphere_SaveBinary

// @f4 0x141cc74b0  bsmain/BSMultiBoundSphere.cpp:143
namespace ns_BSMultiBoundSphere_CreateObject {
// src: RTTI (??_7BSMultiBoundSphere@@6B@ in the executable) and the
// BSMultiBoundSphere/BSMultiBoundShape class pair exposed by the shared symbols.
//
// Create a BSMultiBoundSphere from the engine's small-object heap. The heap is
// lazily initialised on first use, then a 0x28-byte block is allocated, the
// BSMultiBoundShape base is constructed in place, and the derived vtable is
// installed by the placement construction.

extern "C" {
    void MemoryManager_UpdateInitState(void* heap, void* state);       // lazy heap initialiser
    void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags); // heap allocate
    void BSMultiBoundShape_ctor(void* object);                  // BSMultiBoundShape ctor
}

extern int32_t MemoryManager_Instance_uiinitFence;      // heap initialisation state
extern uint8_t MemoryManager_Instance_cbuffer[];    // the heap descriptor

struct BSMultiBoundSphere {
    virtual void GetRTTI() const;  // declared in the game; only the vtable is needed here
    BSMultiBoundSphere() {}        // installs the BSMultiBoundSphere vtable
};

// src: RTTI / reasoned name - factory that allocates and constructs a BSMultiBoundSphere
BSMultiBoundSphere* CreateBSMultiBoundSphere()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28u, 0u, 0u);
    if (block) {
        BSMultiBoundShape_ctor(block);
        new (block) BSMultiBoundSphere();
        return static_cast<BSMultiBoundSphere*>(block);
    }
    return nullptr;
}
}   // namespace ns_BSMultiBoundSphere_CreateObject

// @f4 0x141cc7520  bsmain/BSMultiBoundSphere.cpp:31
namespace ns_BSMultiBoundSphere_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSMultiBoundSphere_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSMultiBoundSphere_ctor();
};
// Base class constructor.
void BSMultiBoundShape_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSMultiBoundSphere_ctor()
{
    BSMultiBoundShape_ctor(this);
    vftable = BSMultiBoundSphere_vftable;
    return this;
}
}   // namespace ns_BSMultiBoundSphere_ctor

// @f4 0x141cc7550  bsmain/BSMultiBoundSphere.cpp:175
class BSMultiBoundSphere;

unsigned int BSMultiBoundSphere_QType(const BSMultiBoundSphere*)
{
    return 0x3u;
}

// @f4 0x141cc7560  bsmain/BSMultiBoundSphere.cpp:35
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

extern "C" void BSMultiBoundSphere_SetCenter(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}

// @f4 0x141cc78e0  bsmain/BSMultiBoundSphere.cpp:348
struct Src {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    float unk24;
};

struct Dest {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    float unk0c;
};

extern "C" void BSMultiBoundSphere_GetNiBound(Src* self, Dest* dest)
{
    float a = self->unk24;
    dest->unk00 = self->unk18;
    dest->unk04 = self->unk1c;
    dest->unk08 = self->unk20;
    dest->unk0c = a;
}

// @f4 0x141cc7960  bsmain/BSMultiBoundSphere.cpp:391
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSMultiBoundSphere_MoveToWorld {
#define NIPOINT3COPY_SPECIAL_MEMBERS



class BSMultiBoundSphere : public BSMultiBoundShape {
public:
    virtual bool MoveToWorld(const NiTransform& akWorld);

    NiPoint3 Center;            // 0x18
    float Radius;               // 0x24
};

// Q14: Inlined NiTransform::operator*(const NiPoint3&) using 16-byte aligned SIMD temporaries
// (shared NiPoint3A.h lacks align(16) and _mm_load_ps/_mm_store_ps operators, and NiTransform.h
// declares operator*(const NiPoint3&) out of line).
struct __declspec(align(16)) BSMultiBoundSphere_AlignedPoint3 : public NiPoint3 {
    BSMultiBoundSphere_AlignedPoint3() {}
    BSMultiBoundSphere_AlignedPoint3(const NiPoint3& akPt) { x = akPt.x; y = akPt.y; z = akPt.z; }
    BSMultiBoundSphere_AlignedPoint3(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
    BSMultiBoundSphere_AlignedPoint3(const __m128& akVec) { _mm_store_ps(&x, akVec); }

    BSMultiBoundSphere_AlignedPoint3 operator+(const BSMultiBoundSphere_AlignedPoint3& akOther) const
    {
        return BSMultiBoundSphere_AlignedPoint3(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&akOther.x)));
    }

    BSMultiBoundSphere_AlignedPoint3 operator*(float afScale) const
    {
        return BSMultiBoundSphere_AlignedPoint3(_mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale)));
    }

    unsigned char pad_000c[0x4];
};

static inline BSMultiBoundSphere_AlignedPoint3 TransformPointToWorld(const NiTransform& akWorld, NiPoint3 akPoint)
{
    return BSMultiBoundSphere_AlignedPoint3(
               akWorld.m_Rotate.m_pEntry[0].v.x * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.x * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.x * akPoint.z,
               akWorld.m_Rotate.m_pEntry[0].v.y * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.y * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.y * akPoint.z,
               akWorld.m_Rotate.m_pEntry[0].v.z * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.z * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.z * akPoint.z) *
               akWorld.m_fScale +
           BSMultiBoundSphere_AlignedPoint3(akWorld.m_Translate);
}

// src: PC_PDB_2019 0x141cc7960
bool BSMultiBoundSphere::MoveToWorld(const NiTransform& akWorld)
{
    SetCenter(TransformPointToWorld(akWorld, Center));
    Radius *= akWorld.m_fScale;
    return true;
}
}   // namespace ns_BSMultiBoundSphere_MoveToWorld
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141cc7a60  bsmain/BSMultiBoundSphere.cpp:146
namespace ns_CreateNS_BSMultiBoundSphere_Create {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of the behaviour-tree node class.
extern char BSMultiBoundSphere_vftable;

// A behaviour-tree node; only its vtable pointer is touched here.
struct NiObject {
    const void* vtable;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void BSMultiBoundShape_ctor(NiObject* node);

// Allocates a 0x28-byte node, runs the base initialiser on it and installs the node's vtable.
NiObject* CreateNS_BSMultiBoundSphere_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    NiObject* node = static_cast<NiObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false));
    if (node != 0)
    {
        BSMultiBoundShape_ctor(node);
        node->vtable = &BSMultiBoundSphere_vftable;
        return node;
    }

    return 0;
}
}   // namespace ns_CreateNS_BSMultiBoundSphere_Create

// @f4 0x142af4aa0  bsmain/BSMultiBoundSphere.cpp:25
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundSphere_ms_RTTI;
extern TypeInfo BSMultiBoundShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundSphere type by name.  src: STRING "BSMultiBoundSphere"
void init_BSMultiBoundSphere_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundSphere_ms_RTTI, "BSMultiBoundSphere", &BSMultiBoundShape_ms_RTTI);
}
