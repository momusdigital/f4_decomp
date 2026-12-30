// Functions of gamebryo/corelibs/nimain/NiTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/DispatchObject.h"
#include "types/NiTriShape.h"
#include "NiPoint3.h"
#include "types/NiRTTI.h"

// @f4 0x141bc9ca0  gamebryo/corelibs/nimain/NiTriShape.cpp:116
namespace ns_NiTriShape_CreateClone {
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
    char unknown008[0x148];
};

void NiTriBasedGeom_ctor(ObjectBase* base) throw();

// src: RTTI NiTriShape
extern void* NiTriShape_vftable[];

// src: RTTI NiTriShape
struct NiTriShape : ObjectBase {
    NiTriShape()
    {
        NiTriBasedGeom_ctor(this);
        vtable = NiTriShape_vftable;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// src: reasoned name
struct ObjectStream;
void NiTriBasedGeom_CopyMembers(ObjectStream* stream, NiTriShape* object, void* arg) throw();

// Creates a NiTriShape with the thread context set to 0x3b and loads it from the stream.
NiTriShape* NiTriShape_CreateClone(ObjectStream* stream, void* kCloning)
{
    ContextScope scope(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiTriShape), 0x10, true);
    NiTriShape* object = memory ? new (memory) NiTriShape() : nullptr;
    NiTriBasedGeom_CopyMembers(stream, object, kCloning);
    return object;
}
}   // namespace ns_NiTriShape_CreateClone

// @f4 0x141bc9d70  gamebryo/corelibs/nimain/NiTriShape.cpp:120
namespace ns_NiTriShape_CopyMembers {
void NiTriBasedGeom_CopyMembers();

void NiTriShape_CopyMembers(void)
{
    NiTriBasedGeom_CopyMembers();
    return;
}
}   // namespace ns_NiTriShape_CopyMembers

// @f4 0x141bc9d80  gamebryo/corelibs/nimain/NiTriShape.cpp:141
void NiTriBasedGeom_LoadBinary();

void NiTriShape_LoadBinary(void)
{
    NiTriBasedGeom_LoadBinary();
    return;
}

// @f4 0x141bc9d90  gamebryo/corelibs/nimain/NiTriShape.cpp:146
void NiTriBasedGeom_LinkObject();

void NiTriShape_LinkObject(void)
{
    NiTriBasedGeom_LinkObject();
    return;
}

// @f4 0x141bc9da0  gamebryo/corelibs/nimain/NiTriShape.cpp:151
void NiTriBasedGeom_RegisterStreamables();

void NiTriShape_RegisterStreamables(void)
{
    NiTriBasedGeom_RegisterStreamables();
    return;
}

// @f4 0x141bc9db0  gamebryo/corelibs/nimain/NiTriShape.cpp:156
void NiTriBasedGeom_SaveBinary();

void NiTriShape_SaveBinary(void)
{
    NiTriBasedGeom_SaveBinary();
    return;
}

// @f4 0x141bc9dc0  gamebryo/corelibs/nimain/NiTriShape.cpp:161
void NiTriBasedGeom_IsEqual();

void NiTriShape_IsEqual(void)
{
    NiTriBasedGeom_IsEqual();
    return;
}

// @f4 0x141bc9dd0  gamebryo/corelibs/nimain/NiTriShape.cpp:138
namespace ns_NiTriShape_CreateObject {

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char NiTriShape_vftable[];
extern __declspec(thread) int etMemContextS;
void NiTriBasedGeom_ctor(void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* NiTriShape_CreateObject()
{
    ContextGuard guard(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiTriShape* obj = (NiTriShape*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x150, 0x10, true);
    if (obj)
    {
        NiTriBasedGeom_ctor(obj);
        ((void**)obj)[0] = NiTriShape_vftable;
        return obj;
    }
    return obj;
}
}   // namespace ns_NiTriShape_CreateObject

// @f4 0x141bc9e80  gamebryo/corelibs/nimain/NiTriShape.cpp:32
namespace ns_NiTriShape_ctor_NiColorA_NiPoint2_DataFlags {
class NiTriShape;
struct Ptr {
    void* p;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int8_t NiTriShape_vftable[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriShapeData_ctor_NiColorA_NiPoint2(void*, uint16_t, Ptr, Ptr, Ptr, Ptr, uint32_t, int32_t, void*);
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void*, void*) throw();

void* NiTriShape_ctor_NiColorA_NiPoint2(NiTriShape* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, Ptr pkColor, Ptr pkTexture, uint32_t eNBTMethod, uint16_t usTriangles, void* pusTriList)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* data = MemoryManager_Instance_cbuffer.Allocate(0x90, 0, false);
    if (0 != data)
    {
        data = NiTriShapeData_ctor_NiColorA_NiPoint2(data, usVertices, pkVertex, pkNormal, pkColor, pkTexture, eNBTMethod, usTriangles, pusTriList);
    }
    auto t1 = (void**)self;
    NiTriBasedGeom_ctor_NiTriBasedGeomData(self, data);
    (t1)[0] = NiTriShape_vftable;
    return self;
}
}   // namespace ns_NiTriShape_ctor_NiColorA_NiPoint2_DataFlags

// @f4 0x141bca000  gamebryo/corelibs/nimain/NiTriShape.cpp:51
namespace ns_NiTriShape_ctor_NiPoint2_DataFlags {
class NiTriShape;
struct Ptr {
    void* p;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiTriShape_vftable[];

void* NiTriShapeData_ctor_NiPoint2_DataFlags(void*, uint16_t, Ptr, Ptr, void*, uint32_t, int, void*);
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

void* NiTriShape_ctor_NiPoint2_DataFlags(NiTriShape* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, void* pkTexture, uint32_t eNBTMethod, uint16_t usTriangles, void* pusTriList)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* data = MemoryManager_Instance_cbuffer.Allocate(0x90, 0, false);
    if (data)
    {
        data = NiTriShapeData_ctor_NiPoint2_DataFlags(data, usVertices, pkVertex, pkNormal, pkTexture, eNBTMethod, usTriangles, pusTriList);
    }
    NiTriBasedGeom_ctor_NiTriBasedGeomData(self, data);
    ((void**)self)[0] = NiTriShape_vftable;
    return self;
}
}   // namespace ns_NiTriShape_ctor_NiPoint2_DataFlags

// @f4 0x141bca0c0  gamebryo/corelibs/nimain/NiTriShape.cpp:60
namespace ns_NiTriShape_ctor_ushort_NiPoint2 {
class NiTriShape;
struct Ptr {
    void* p;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiTriShape_vftable[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriShapeData_ctor_ushort_NiPoint2(void*, uint16_t, Ptr, Ptr, uint32_t, void*);
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void*, void*) throw();

void* NiTriShape_ctor_ushort_NiPoint2(NiTriShape* self, uint16_t usVertices, Ptr pkVertex, Ptr pkTexture, uint16_t usTriangles, void* pusTriList)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* data = MemoryManager_Instance_cbuffer.Allocate(0x90, 0, false);
    if (data)
    {
        data = NiTriShapeData_ctor_ushort_NiPoint2(data, usVertices, pkVertex, pkTexture, usTriangles, pusTriList);
    }
    NiTriBasedGeom_ctor_NiTriBasedGeomData(self, data);
    ((void**)self)[0] = NiTriShape_vftable;
    return self;
}
}   // namespace ns_NiTriShape_ctor_ushort_NiPoint2

// @f4 0x141bca170  gamebryo/corelibs/nimain/NiTriShape.cpp:69
namespace ns_NiTriShape_ctor_NiColorA_DataFlags {
class NiTriShape;
struct Ptr {
    void* p;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiTriShape_vftable[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriShapeData_ctor_NiColorA_DataFlags(void*, uint16_t, Ptr, Ptr, void*, uint32_t, int, void*);
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void*, void*) throw();

void* NiTriShape_ctor_NiColorA_DataFlags(NiTriShape* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, void* pkColor, uint32_t eNBTMethod, uint16_t usTriangles, void* pusTriList)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* data = MemoryManager_Instance_cbuffer.Allocate(0x90, 0, false);
    if (data)
    {
        data = NiTriShapeData_ctor_NiColorA_DataFlags(data, usVertices, pkVertex, pkNormal, pkColor, eNBTMethod, usTriangles, pusTriList);
    }
    NiTriBasedGeom_ctor_NiTriBasedGeomData(self, data);
    ((void**)self)[0] = NiTriShape_vftable;
    return self;
}
}   // namespace ns_NiTriShape_ctor_NiColorA_DataFlags

// @f4 0x141bca230  gamebryo/corelibs/nimain/NiTriShape.cpp:78
namespace ns_NiTriShape_ctor_ushort_NiColorA {
class NiTriShape;
struct Ptr {
    void* p;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiTriShape_vftable[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriShapeData_ctor_ushort_NiColorA(void*, uint16_t, Ptr, Ptr, uint32_t, void*);
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void*, void*) throw();

void* NiTriShape_ctor_ushort_NiColorA(NiTriShape* self, uint16_t usVertices, Ptr pkVertex, Ptr pkColor, uint16_t usTriangles, void* pusTriList)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* data = MemoryManager_Instance_cbuffer.Allocate(0x90, 0, false);
    if (data)
    {
        data = NiTriShapeData_ctor_ushort_NiColorA(data, usVertices, pkVertex, pkColor, usTriangles, pusTriList);
    }
    NiTriBasedGeom_ctor_NiTriBasedGeomData(self, data);
    ((void**)self)[0] = NiTriShape_vftable;
    return self;
}
}   // namespace ns_NiTriShape_ctor_ushort_NiColorA

// @f4 0x141bca390  gamebryo/corelibs/nimain/NiTriShape.cpp:95
namespace ns_NiTriShape_ctor_ushort_NiGeometryData {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);


class NiGeometryData {
public:
    template <class T>
    class TConstPtrAllocation {
    public:
        T* pointer;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T> {
    };
};

class NiTriShapeData;
class NiTriBasedGeom {
public:
    const void* vtable;
};
class NiTriShape;

extern "C" NiTriShapeData* NiTriShapeData_ctor_ushort_NiGeometryData(void* memory, uint16_t vertexCount,
                                         NiGeometryData::TPtrAllocation<NiPoint3> vertices,
                                         uint16_t triangleCount, uint16_t* triangles);
extern "C" NiTriBasedGeom* NiTriBasedGeom_ctor_NiTriBasedGeomData(NiTriShape* shape, NiTriShapeData* data);

extern const void* const NiTriShape_vftable[];

class NiTriShape : public NiTriBasedGeom {
public:
    NiTriShape(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
               uint16_t usTriangles, uint16_t* pusTriList);
};

// src: PC_PDB_2019 0x141bca390
NiTriShape::NiTriShape(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       uint16_t usTriangles, uint16_t* pusTriList)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x90, 0, false);
    NiTriShapeData* data = memory ? NiTriShapeData_ctor_ushort_NiGeometryData(memory, usVertices, pkVertex, usTriangles, pusTriList) : 0;

    NiTriBasedGeom_ctor_NiTriBasedGeomData(this, data);
    vtable = NiTriShape_vftable;
}
}   // namespace ns_NiTriShape_ctor_ushort_NiGeometryData

// @f4 0x141bca440  gamebryo/corelibs/nimain/NiTriShape.cpp:100
namespace ns_NiTriShape_ctor_NiTriShapeData {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiTriShape_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTriShape_ctor_NiTriShapeData();
};
// Base class constructor.
void NiTriBasedGeom_ctor_NiTriBasedGeomData(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTriShape_ctor_NiTriShapeData()
{
    NiTriBasedGeom_ctor_NiTriBasedGeomData(this);
    vftable = NiTriShape_vftable;
    return this;
}
}   // namespace ns_NiTriShape_ctor_NiTriShapeData

// @f4 0x141bca470  gamebryo/corelibs/nimain/NiTriShape.cpp:108
namespace ns_NiTriShape_dtor {
extern const char NiTriShape_vftable[];
void NiTriBasedGeom_dtor(DispatchObject* self);

void NiTriShape_dtor(DispatchObject* self)
{
    self->dispatch = NiTriShape_vftable;
    NiTriBasedGeom_dtor(self);
}
}   // namespace ns_NiTriShape_dtor

// @f4 0x141bca490  gamebryo/corelibs/nimain/NiTriShape.cpp:131
void NiTriBasedGeom_CopyMembers();

void NiTriShape_CopyTo(void)
{
    NiTriBasedGeom_CopyMembers();
    return;
}

// @f4 0x141bca4a0  gamebryo/corelibs/nimain/NiTriShape.cpp:104
namespace ns_NiTriShape_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiTriShape_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTriShape_ctor();
};
// Base class constructor.
void NiTriBasedGeom_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTriShape_ctor()
{
    NiTriBasedGeom_ctor(this);
    vftable = NiTriShape_vftable;
    return this;
}
}   // namespace ns_NiTriShape_ctor

// @f4 0x141bca4e0
namespace ns_NiTriShape_scalar_deleting_dtor {
extern const void* const NiTriShape_vftable[];
void NiTriBasedGeom_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTriShape; REASONED; destroys the object and conditionally releases its storage.
void* DeleteNiTriShape(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTriShape_vftable;
    NiTriBasedGeom_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_NiTriShape_scalar_deleting_dtor

// @f4 0x141bca540  gamebryo/corelibs/nimain/NiTriShape.h:28
namespace ns_NiTriShape_GetRTTI {
extern const NiRTTI NiTriShape_ms_RTTI;

class NiTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriShape::GetRTTI() const
{
    return &NiTriShape_ms_RTTI;
}
}   // namespace ns_NiTriShape_GetRTTI

// @f4 0x142aefb60  gamebryo/corelibs/nimain/NiTriShape.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriShape_ms_RTTI;
extern TypeInfo NiTriBasedGeom_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriShape type by name.  src: STRING "NiTriShape"
void init_NiTriShape_ms_RTTI()
{
    NiRTTI_ctor(&NiTriShape_ms_RTTI, "NiTriShape", &NiTriBasedGeom_ms_RTTI);
}
