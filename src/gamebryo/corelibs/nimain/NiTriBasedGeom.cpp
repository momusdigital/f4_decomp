// Functions of gamebryo/corelibs/nimain/NiTriBasedGeom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/DispatchObject.h"
#include "types/NiRTTI.h"

// @f4 0x141bc9af0  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:49
void NiGeometry_CopyMembers();

void NiTriBasedGeom_CopyMembers(void)
{
    NiGeometry_CopyMembers();
    return;
}

// @f4 0x141bc9b00  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:58
void NiGeometry_LoadBinary();

void NiTriBasedGeom_LoadBinary(void)
{
    NiGeometry_LoadBinary();
    return;
}

// @f4 0x141bc9b10  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:63
void NiGeometry_LinkObject();

void NiTriBasedGeom_LinkObject(void)
{
    NiGeometry_LinkObject();
    return;
}

// @f4 0x141bc9b20  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:68
void NiGeometry_RegisterStreamables();

void NiTriBasedGeom_RegisterStreamables(void)
{
    NiGeometry_RegisterStreamables();
    return;
}

// @f4 0x141bc9b30  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:73
void NiGeometry_SaveBinary();

void NiTriBasedGeom_SaveBinary(void)
{
    NiGeometry_SaveBinary();
    return;
}

// @f4 0x141bc9b40  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:78
void NiGeometry_IsEqual();

void NiTriBasedGeom_IsEqual(void)
{
    NiGeometry_IsEqual();
    return;
}

// @f4 0x141bc9b50  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:35
namespace ns_NiTriBasedGeom_dtor {
extern const char NiTriBasedGeom_vftable[];
void NiGeometry_dtor(DispatchObject* self);

void NiTriBasedGeom_dtor(DispatchObject* self)
{
    self->dispatch = NiTriBasedGeom_vftable;
    NiGeometry_dtor(self);
}
}   // namespace ns_NiTriBasedGeom_dtor

// @f4 0x141bc9b70  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:39
void NiGeometry_SetModelData();

void NiTriBasedGeom_SetModelData(void)
{
    NiGeometry_SetModelData();
    return;
}

// @f4 0x141bc9b80  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:99
class Inner {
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
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual unsigned short Slot46();
};

struct Object {
    char unk000[0x130];
    Inner* inner;  // 130
};

// src: reasoned; the inner object slot 46 value, widened. Name unknown.
unsigned int NiTriBasedGeom_GetRenderableTris(const Object* object)
{
    return object->inner->Slot46();
}

// @f4 0x141bc9bb0  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:27
namespace ns_NiTriBasedGeom_ctor_NiTriBasedGeomData {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiTriBasedGeom_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTriBasedGeom_ctor_NiTriBasedGeomData();
};
// Base class constructor.
void NiGeometry_ctor_NiGeometryData(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTriBasedGeom_ctor_NiTriBasedGeomData()
{
    NiGeometry_ctor_NiGeometryData(this);
    vftable = NiTriBasedGeom_vftable;
    return this;
}
}   // namespace ns_NiTriBasedGeom_ctor_NiTriBasedGeomData

// @f4 0x141bc9be0  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:31
namespace ns_NiTriBasedGeom_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiTriBasedGeom_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTriBasedGeom_ctor();
};
// Base class constructor.
void NiGeometry_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTriBasedGeom_ctor()
{
    NiGeometry_ctor(this);
    vftable = NiTriBasedGeom_vftable;
    return this;
}
}   // namespace ns_NiTriBasedGeom_ctor

// @f4 0x141bc9c10
namespace ns_NiTriBasedGeom_scalar_deleting_dtor {
extern const void* const NiTriBasedGeom_vftable[];
void NiGeometry_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTriBasedGeom; REASONED; destroys the object and conditionally releases its storage.
void* DeleteNiTriBasedGeom(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTriBasedGeom_vftable;
    NiGeometry_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_NiTriBasedGeom_scalar_deleting_dtor

// @f4 0x141bc9c90  gamebryo/corelibs/nimain/NiTriBasedGeom.h:28
namespace ns_NiTriBasedGeom_GetRTTI {
extern const NiRTTI NiTriBasedGeom_ms_RTTI;

class NiTriBasedGeom {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriBasedGeom::GetRTTI() const
{
    return &NiTriBasedGeom_ms_RTTI;
}
}   // namespace ns_NiTriBasedGeom_GetRTTI

// @f4 0x142aefaf0  gamebryo/corelibs/nimain/NiTriBasedGeom.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriBasedGeom_ms_RTTI;
extern TypeInfo NiGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriBasedGeom type by name.  src: STRING "NiTriBasedGeom"
void init_NiTriBasedGeom_ms_RTTI()
{
    NiRTTI_ctor(&NiTriBasedGeom_ms_RTTI, "NiTriBasedGeom", &NiGeometry_ms_RTTI);
}
