// Functions of gamebryo/corelibs/nimain/NiTriStrips in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "shared/ConstructedObject.h"
#include "shared/DispatchObject.h"

// @f4 0x141bd7420  gamebryo/corelibs/nimain/NiTriStrips.cpp:116
namespace ns_NiTriStrips_CreateClone {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

extern __declspec(thread) uint32_t etMemContextS;

struct ScopedContext
{
    explicit ScopedContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedContext() throw() { etMemContextS = saved; }
    uint32_t saved;
};

class NiTriShape_Base_NiTriBasedGeom_ctor
{
public:
    NiTriShape_Base_NiTriBasedGeom_ctor() throw();
    virtual void Slot0() throw();
    char pad08[0x150 - 8];
};

class NiTriStrips;
void NiTriBasedGeom_CopyMembers(NiTriStrips* self, NiTriStrips* clone, void* process) throw();

class NiTriStrips : public NiTriShape_Base_NiTriBasedGeom_ctor
{
public:
    NiTriStrips() throw() {}
    virtual void DeleteThis() throw();
    virtual void GetRTTI() throw();
    virtual void Slot3() throw();
    virtual void Slot4() throw();
    virtual void IsSwitchNode() throw();
    virtual void IsFadeNode() throw();
    virtual void IsMultiBoundNode() throw();
    virtual void IsGeometry() throw();
    virtual void IsTriStrips() throw();
    virtual void IsTriShape() throw();
    virtual void IsDynamicTriShape() throw();
    virtual void IsSegmentedTriShape() throw();
    virtual void IsSubIndexTriShape() throw();
    virtual void IsNiGeometry() throw();
    virtual void IsNiTriBasedGeom() throw();
    virtual void IsNiTriShape() throw();
    virtual void IsParticlesGeom() throw();
    virtual void IsParticleSystem() throw();
    virtual void IsLinesGeom() throw();
    virtual void IsLight() throw();
    virtual void IsBhkNiCollisionObject() throw();
    virtual void IsBhkBlendCollisionObject() throw();
    virtual void IsBhkRigidBody() throw();
    virtual void IsBhkLimitedHingeConstraint() throw();
    virtual void IsbhkNPCollisionObject() throw();

    NiTriStrips* CreateClone(void* process);

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0x10, true);
    }
};

NiTriStrips* NiTriStrips::CreateClone(void* kCloning)
{
    ScopedContext scope(0x3b);
    NiTriStrips* clone = new NiTriStrips();
    NiTriBasedGeom_CopyMembers(this, clone, kCloning);
    return clone;
}
}   // namespace ns_NiTriStrips_CreateClone

// @f4 0x141bd7500  gamebryo/corelibs/nimain/NiTriStrips.cpp:133
namespace ns_NiTriStrips_LoadBinary {
// src: PC_PDB_2019 0x141bd7500
class NiStream;

// src: PC_PDB_2019 0x141bc9b00
class NiTriBasedGeom
{
public:
    virtual void LoadBinary(NiStream& kStream);
};

class NiTriStrips : public NiTriBasedGeom
{
public:
    virtual void LoadBinary(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141bd7500
void NiTriStrips::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeom::LoadBinary(kStream);
}
}   // namespace ns_NiTriStrips_LoadBinary

// @f4 0x141bd7510  gamebryo/corelibs/nimain/NiTriStrips.cpp:138
void NiTriBasedGeom_LinkObject();

void NiTriStrips_LinkObject(void)
{
    NiTriBasedGeom_LinkObject();
    return;
}

// @f4 0x141bd7520  gamebryo/corelibs/nimain/NiTriStrips.cpp:143
void NiTriBasedGeom_RegisterStreamables();

void NiTriStrips_RegisterStreamables(void)
{
    NiTriBasedGeom_RegisterStreamables();
    return;
}

// @f4 0x141bd7530  gamebryo/corelibs/nimain/NiTriStrips.cpp:148
void NiTriBasedGeom_SaveBinary();

void NiTriStrips_SaveBinary(void)
{
    NiTriBasedGeom_SaveBinary();
    return;
}

// @f4 0x141bd7540  gamebryo/corelibs/nimain/NiTriStrips.cpp:153
void NiTriBasedGeom_IsEqual();

void NiTriStrips_IsEqual(void)
{
    NiTriBasedGeom_IsEqual();
    return;
}

// @f4 0x141bd7550  gamebryo/corelibs/nimain/NiTriStrips.cpp:129
namespace ns_NiTriStrips_CreateObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase {
    void** vtable;
    char unknown008[0x148];
};

void NiTriBasedGeom_ctor(ObjectBase* base) throw();

// src: RTTI NiTriStrips
extern void* NiTriStrips_vftable[];

// src: RTTI NiTriStrips
struct NiTriStrips : ObjectBase {
    NiTriStrips()
    {
        NiTriBasedGeom_ctor(this);
        vtable = NiTriStrips_vftable;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiTriStrips (16-byte aligned) with the thread context set to 0x3b.
NiTriStrips* NiTriStrips_CreateObject()
{
    ContextScope scope(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiTriStrips), 0x10, true);
    if (memory)
        return new (memory) NiTriStrips();
    return nullptr;
}
}   // namespace ns_NiTriStrips_CreateObject

// @f4 0x141bd7600  gamebryo/corelibs/nimain/NiTriStrips.cpp:33
namespace ns_NiTriStrips_ctor_NiColorA_NiPoint2_DataFlags {
class NiTriStrips;
struct Ptr {
    void* p;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiTriStrips_vftable[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* Allocate(void*, int, int, int);
void* NiTriStripsData_ctor_NiColorA_NiPoint2_DataFlags(void*, uint16_t, Ptr, Ptr, Ptr, Ptr, uint32_t, uint16_t, uint16_t, void*, void*);
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void*, void*) throw();

void* NiTriStrips_ctor_NiColorA_DataFlags(NiTriStrips* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, Ptr pkColor, Ptr pkTexture, uint32_t eNBTMethod, uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* data = MemoryManager_Instance_cbuffer.Allocate(0xa0, 0, false);
    NiTriBasedGeom_ctor_NiTriBasedGeomData(self, data ? NiTriStripsData_ctor_NiColorA_NiPoint2_DataFlags(data, usVertices, pkVertex, pkNormal, pkColor, pkTexture, eNBTMethod, usTriangles, usStrips, pusStripLengths, pusStripLists) : data);
    ((void**)self)[0] = NiTriStrips_vftable;
    return self;
}
}   // namespace ns_NiTriStrips_ctor_NiColorA_NiPoint2_DataFlags

// @f4 0x141bd7700  gamebryo/corelibs/nimain/NiTriStrips.cpp:43
namespace ns_NiTriStrips_ctor_ushort_NiColorA_NiPoint2 {
class NiTriStrips;
struct Ptr {
    void* p;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiTriStrips_vftable[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriStripsData_ctor_ushort_NiColorA_NiPoint2(void*, uint16_t, Ptr, Ptr, Ptr, uint16_t, uint16_t, void*, void*);
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void*, void*) throw();

void* NiTriStrips_ctor_NiColorA_NiPoint2(NiTriStrips* self, uint16_t usVertices, Ptr pkVertex, Ptr pkColor, Ptr pkTexture, uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* data = MemoryManager_Instance_cbuffer.Allocate(0xa0, 0, false);
    if (data)
    {
        data = NiTriStripsData_ctor_ushort_NiColorA_NiPoint2(data, usVertices, pkVertex, pkColor, pkTexture, usTriangles, usStrips, pusStripLengths, pusStripLists);
    }
    NiTriBasedGeom_ctor_NiTriBasedGeomData(self, data);
    ((void**)self)[0] = NiTriStrips_vftable;
    return self;
}
}   // namespace ns_NiTriStrips_ctor_ushort_NiColorA_NiPoint2

// @f4 0x141bd77e0  gamebryo/corelibs/nimain/NiTriStrips.cpp:54
namespace ns_NiTriStrips_ctor_NiPoint2_DataFlags {
struct ConstructedObject;

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char NiTriStrips_vftable;  // vtable of NiTriStrips (src: RTTI)

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct StripData;

struct Handle {
    uint64_t value;
};
StripData* NiTriStripsData_ctor_NiPoint2_DataFlags(StripData* data, uint16_t count, Handle arg2, Handle arg3,
                                   uint64_t arg4, uint32_t arg5, uint16_t arg6, uint16_t arg7,
                                   uint64_t arg8, uint64_t arg9);

struct NiTriStrips {
    const void* vtable;
};
void NiTriBasedGeom_ctor_NiTriBasedGeomData(ConstructedObject*);

NiTriStrips* NiTriStrips_ctor_NiPoint2_DataFlags(NiTriStrips* self, uint16_t usVertices, Handle pkVertex, Handle pkNormal,
                                      uint64_t pkTexture, uint32_t eNBTMethod, uint16_t usTriangles, uint16_t usStrips,
                                      uint64_t pusStripLengths, uint64_t pusStripLists)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    StripData* data = (StripData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (data)
        data = NiTriStripsData_ctor_NiPoint2_DataFlags(data, usVertices, pkVertex, pkNormal, pkTexture, eNBTMethod, usTriangles, usStrips, pusStripLengths, pusStripLists);
    ((void (*)(NiTriStrips*, StripData*))NiTriBasedGeom_ctor_NiTriBasedGeomData)(self, data);
    self->vtable = (decltype(self->vtable))&NiTriStrips_vftable;
    return self;
}
}   // namespace ns_NiTriStrips_ctor_NiPoint2_DataFlags

// @f4 0x141bd78c0  gamebryo/corelibs/nimain/NiTriStrips.cpp:63
namespace ns_NiTriStrips_ctor_ushort_NiPoint2 {
struct NiGeometryData_TptrAllocation_NiPoint3 { // src: reasoned
    void* ptr;
};

struct NiGeometryData_TptrAllocation_NiPoint2 { // src: reasoned
    void* ptr;
};

extern const unsigned char NiTriStrips_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void* MemoryManager_UpdateInitState(void* cbuffer, void* pInitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, unsigned __int64 alignment, int unknown); // MemoryManager::Allocate // src: PDB 1.10.155
void* NiTriStripsData_ctor_ushort_NiPoint2( // NiTriStripsData::NiTriStripsData // src: PDB 1.10.155
    void* pData,
    unsigned short usVertices,
    NiGeometryData_TptrAllocation_NiPoint3 pkVertex,
    NiGeometryData_TptrAllocation_NiPoint2 pkTexture,
    unsigned short usTriangles,
    unsigned short usStrips,
    unsigned short* pusStripLengths,
    unsigned short* pusStripLists);
void* NiTriBasedGeom_ctor_NiTriBasedGeomData(void* pThis, void* pData); // NiTriBasedGeom::NiTriBasedGeom // src: PDB 1.10.155

// NiTriBasedGeom // src: PDB 1.10.155
struct NiTriBasedGeom {
    void** __vftable; // 0x00
};

// NiTriStrips // src: PDB 1.10.155
struct NiTriStrips : NiTriBasedGeom {
    NiTriStrips* NiTriStrips_ctor_ushort_NiPoint2(
        unsigned short usVertices,
        NiGeometryData_TptrAllocation_NiPoint3 pkVertex,
        NiGeometryData_TptrAllocation_NiPoint2 pkTexture,
        unsigned short usTriangles,
        unsigned short usStrips,
        unsigned short* pusStripLengths,
        unsigned short* pusStripLists);
};

// NiTriStrips constructor // src: PDB 1.10.155
NiTriStrips* NiTriStrips::NiTriStrips_ctor_ushort_NiPoint2(
    unsigned short usVertices,
    NiGeometryData_TptrAllocation_NiPoint3 pkVertex,
    NiGeometryData_TptrAllocation_NiPoint2 pkTexture,
    unsigned short usTriangles,
    unsigned short usStrips,
    unsigned short* pusStripLengths,
    unsigned short* pusStripLists)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, (void*)&MemoryManager_Instance_uiinitFence);
    }
    void* pData = MemoryManager_Allocate((void*)&MemoryManager_Instance_cbuffer, 0xa0, 0, 0);
    if (pData != nullptr) {
        pData = NiTriStripsData_ctor_ushort_NiPoint2(
            pData,
            usVertices,
            pkVertex,
            pkTexture,
            usTriangles,
            usStrips,
            pusStripLengths,
            pusStripLists);
    }
    NiTriBasedGeom_ctor_NiTriBasedGeomData(this, pData);
    this->__vftable = (void**)&NiTriStrips_vftable;
    return this;
}
}   // namespace ns_NiTriStrips_ctor_ushort_NiPoint2

// @f4 0x141bd7980  gamebryo/corelibs/nimain/NiTriStrips.cpp:74
namespace ns_NiTriStrips_ctor_NiColorA_DataFlags {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Handle { void* p; };

class NiTriStripsData_ctor_NiColorA_DataFlags_
{
public:
    NiTriStripsData_ctor_NiColorA_DataFlags_(uint16_t verts, Handle a, Handle b, void* c, uint32_t e,
                                  uint16_t f, uint16_t g, void* h, void* i) throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void operator delete(void* memory);

    char pad[0xa0];
};

class NiTriBasedGeom_ctor_NiTriBasedGeomData_
{
public:
    NiTriBasedGeom_ctor_NiTriBasedGeomData_(NiTriStripsData_ctor_NiColorA_DataFlags_* data) throw();
    virtual ~NiTriBasedGeom_ctor_NiTriBasedGeomData_();
};

// src: RTTI (class name)
class NiTriStrips : public NiTriBasedGeom_ctor_NiTriBasedGeomData_
{
public:
    NiTriStrips(uint16_t verts, Handle a, Handle b, void* c, uint32_t e,
                uint16_t f, uint16_t g, void* h, void* i);
    virtual ~NiTriStrips();
};

NiTriStrips::NiTriStrips(uint16_t usVertices, Handle pkVertex, Handle pkNormal, void* pkColor, uint32_t eNBTMethod,
                         uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
    : NiTriBasedGeom_ctor_NiTriBasedGeomData_(new NiTriStripsData_ctor_NiColorA_DataFlags_(usVertices, pkVertex, pkNormal, pkColor, eNBTMethod, usTriangles, usStrips, pusStripLengths, pusStripLists))
{
}
}   // namespace ns_NiTriStrips_ctor_NiColorA_DataFlags

// @f4 0x141bd7b20  gamebryo/corelibs/nimain/NiTriStrips.cpp:91
namespace ns_NiTriStrips_ctor_ushort_DataFlags {
extern const unsigned char NiTriStrips_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(&buffer, &initFence)
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* initFence);
// MemoryManager::Allocate(&buffer, size, alignment, zeroFill)
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned alignment, unsigned zeroFill);

// src: PDB 1.10.155
struct NiPoint3;

// src: PDB 1.10.155
struct NiGeometryData
{
    template <class T>
    struct TPtrAllocation
    {
        T* Ptr;
    };
};

// NiTriStripsData::NiTriStripsData
void* NiTriStripsData_ctor_ushort_DataFlags(void* data, unsigned short usVertices,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, int eNBTMethod,
                    unsigned short usTriangles, unsigned short usStrips,
                    unsigned short* pusStripLengths, unsigned short* pusStripLists);
// NiTriBasedGeom::NiTriBasedGeom
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void* geom, void* data);

// src: PDB 1.10.155
class NiTriStrips
{
public:
    // src: PDB 1.10.155
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, int eNBTMethod,
                unsigned short usTriangles, unsigned short usStrips,
                unsigned short* pusStripLengths, unsigned short* pusStripLists);

    const void* vftable; // 0x00
};

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, int eNBTMethod,
                         unsigned short usTriangles, unsigned short usStrips,
                         unsigned short* pusStripLengths, unsigned short* pusStripLists)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* data = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xA0, 0, 0);
    if (data != nullptr)
        data = NiTriStripsData_ctor_ushort_DataFlags(data, usVertices, pkVertex, pkNormal, eNBTMethod, usTriangles, usStrips,
                             pusStripLengths, pusStripLists);

    NiTriBasedGeom_ctor_NiTriBasedGeomData(this, data);
    vftable = NiTriStrips_vftable;
}
}   // namespace ns_NiTriStrips_ctor_ushort_DataFlags

// @f4 0x141bd7bf0  gamebryo/corelibs/nimain/NiTriStrips.cpp:99
namespace ns_NiTriStrips_ctor_ushort_NiGeometryData {
class NiTriStrips;
struct Ptr {
    void* p;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiTriStrips_vftable[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriStripsData_ctor_ushort_NiGeometryData(void*, uint16_t, Ptr, uint16_t, uint16_t, void*, void*);
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void*, void*) throw();

void* NiTriStrips_ctor_ushort_NiGeometryData(NiTriStrips* self, uint16_t usVertices, Ptr pkVertex, uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* data = MemoryManager_Instance_cbuffer.Allocate(0xa0, 0, false);
    if (data)
    {
        data = NiTriStripsData_ctor_ushort_NiGeometryData(data, usVertices, pkVertex, usTriangles, usStrips, pusStripLengths, pusStripLists);
    }
    NiTriBasedGeom_ctor_NiTriBasedGeomData(self, data);
    ((void**)self)[0] = NiTriStrips_vftable;
    return self;
}
}   // namespace ns_NiTriStrips_ctor_ushort_NiGeometryData

// @f4 0x141bd7cb0  gamebryo/corelibs/nimain/NiTriStrips.cpp:104
namespace ns_NiTriStrips_ctor_NiTriStripsData {
// Base constructor of the object.
void NiTriBasedGeom_ctor_NiTriBasedGeomData(ConstructedObject* object);

extern const char NiTriStrips_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiTriStrips_ctor_NiTriStripsData(ConstructedObject* object)
{
    NiTriBasedGeom_ctor_NiTriBasedGeomData(object);
    object->vtable = &NiTriStrips_vftable;
    return object;
}
}   // namespace ns_NiTriStrips_ctor_NiTriStripsData

// @f4 0x141bd7ce0  gamebryo/corelibs/nimain/NiTriStrips.cpp:108
extern const char NiTriStrips_vftable[];
void NiTriBasedGeom_ctor(DispatchObject* self);

DispatchObject* NiTriStrips_ctor(DispatchObject* self)
{
    NiTriBasedGeom_ctor(self);
    self->dispatch = NiTriStrips_vftable;
    return self;
}

// @f4 0x141bd7d30
namespace ns_NiTriStrips_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiTriBasedGeom_dtor(void*, int);

void* NiTriStrips_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiTriBasedGeom_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_NiTriStrips_scalar_deleting_dtor

// @f4 0x141bd7d90  gamebryo/corelibs/nimain/NiTriStrips.h:28
namespace ns_NiTriStrips_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTriStrips_ms_RTTI;

class NiTriStrips {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriStrips::GetRTTI() const
{
    return &NiTriStrips_ms_RTTI;
}
}   // namespace ns_NiTriStrips_GetRTTI

// @f4 0x141bd7da0  gamebryo/corelibs/nimain/NiTriStrips.h:82
class NiTriStrips;

NiTriStrips* NiTriStrips_IsTriStrips(NiTriStrips* self)
{
    return self;
}

// @f4 0x142af01b0  gamebryo/corelibs/nimain/NiTriStrips.cpp:22
namespace ns_init_NiTriStrips_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriStrips_ms_RTTI;
extern TypeInfo NiTriBasedGeom_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriStrips type by name.  src: STRING "NiTriStrips"
void init_NiTriStrips_ms_RTTI()
{
    NiRTTI_ctor(&NiTriStrips_ms_RTTI, "NiTriStrips", &NiTriBasedGeom_ms_RTTI);
}
}   // namespace ns_init_NiTriStrips_ms_RTTI
