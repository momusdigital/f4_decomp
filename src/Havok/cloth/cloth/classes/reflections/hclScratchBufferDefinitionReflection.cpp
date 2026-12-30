// Functions of Havok/cloth/cloth/classes/reflections/hclScratchBufferDefinitionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dffb30  Havok/cloth/cloth/classes/reflections/hclScratchBufferDefinitionReflection.cpp:82
namespace ns_hclScratchBufferDefinition_staticClass {
extern char hclScratchBufferDefinitionClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclScratchBufferDefinition_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclScratchBufferDefinition_staticClass() const
{
    return &hclScratchBufferDefinitionClass;
}
}   // namespace ns_hclScratchBufferDefinition_staticClass

// @f4 0x141dffb40  Havok/cloth/cloth/classes/reflections/hclScratchBufferDefinitionReflection.cpp:89
extern "C" void* hclBufferDefinition_vftable;
extern "C" void* hclScratchBufferDefinition_vftable;
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self);

extern "C" void finishLoadedObjecthclScratchBufferDefinition(void* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &hclBufferDefinition_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(p + 0x10);
    *reinterpret_cast<void**>(p) = &hclScratchBufferDefinition_vftable;
}

// @f4 0x141dffb80  Havok/cloth/cloth/classes/reflections/hclScratchBufferDefinitionReflection.cpp:95
namespace ns_cleanupLoadedObjecthclScratchBufferDefinition {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclScratchBufferDefinition;

struct hclScratchBufferDefinition
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclScratchBufferDefinition(hclScratchBufferDefinition* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclScratchBufferDefinition

// @f4 0x141dffb90  Havok/cloth/cloth/classes/reflections/hclScratchBufferDefinitionReflection.cpp:99
namespace ns_getVtablehclScratchBufferDefinition {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclBufferDefinition_vftable[];
extern const void* const hclScratchBufferDefinition_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x50];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclScratchBufferDefinition()
{
    ConstraintSet u;
    u.vftable = hclBufferDefinition_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclScratchBufferDefinition_vftable;
}
}   // namespace ns_getVtablehclScratchBufferDefinition

// @f4 0x141dffbc0  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBufferDefinition.h:61
namespace ns_hclScratchBufferDefinition_ctor_hkFinishLoadedObjectFlag {
struct hkStringPtr
{
	char data[0x8];
};

struct hclScratchBufferDefinition
{
	void** pVtable;
	char pad08[0x8];
	hkStringPtr m_name;
};
extern void* hclBufferDefinition_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);
extern void* hclScratchBufferDefinition_vftable[];

hclScratchBufferDefinition* hclScratchBufferDefinition_ctor_hkFinishLoadedObjectFlag(hclScratchBufferDefinition* apThis)
{
	apThis->pVtable = hclBufferDefinition_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apThis->m_name);
	apThis->pVtable = hclScratchBufferDefinition_vftable;
	return apThis;
}
}   // namespace ns_hclScratchBufferDefinition_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dffbf0
namespace ns_hclScratchBufferDefinition_dtor {
// vftable of hkBaseObject.  src: RTTI
extern const void* const hkBaseObject_vftable[];

// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A Havok object with a member at +0x10 and an hkArray<hkUint16> at +0x48.
struct hclScratchBufferDefinition {
    const void* const* vftable;  // 00
    char pad08[8];
    char member[0x38];           // 10
    uint16_t* m_triangleIndices_m_data;           // 48
    int32_t m_triangleIndices_m_size;          // 50
    int32_t m_triangleIndices_m_capacityAndFlags;       // 54

    void hclScratchBufferDefinition_dtor();
};
// Destructor of the member at +0x10.
void hkStringPtr_dtor(void* member);

// Destructor: free the index array, destroy the member, then become an hkBaseObject.
void hclScratchBufferDefinition::hclScratchBufferDefinition_dtor()
{
    m_triangleIndices_m_size = 0;
    if (m_triangleIndices_m_capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(m_triangleIndices_m_data, (m_triangleIndices_m_capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(uint16_t)));
    }
    m_triangleIndices_m_data = NULL;
    m_triangleIndices_m_capacityAndFlags = static_cast<int32_t>(0x80000000);
    hkStringPtr_dtor(member);
    vftable = hkBaseObject_vftable;
}
}   // namespace ns_hclScratchBufferDefinition_dtor

// @f4 0x141dffc60  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBufferDefinition.h:22
namespace ns_hclScratchBufferDefinition_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclScratchBufferDefinition_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclScratchBufferDefinition_operator_delete

// @f4 0x141dffcb0
namespace ns_hclScratchBufferDefinition_scalar_deleting_dtor {
// Reference: saved FNV hkxmaterialeffectclass.cpp ClearAndNotify; local task-0851 allocator/TLS helpers. Target final vtable is RTTI hkBaseObject.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void ReturnMemory(void*,unsigned);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Array {unsigned short* data;int count;unsigned capacity;void Clear(hkMemoryAllocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->ReturnMemory(data,(cap&0x3fffffff)*2);data=0;capacity=0x80000000;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void slot0();virtual void blockAlloc();virtual void Notify(void*,unsigned);};
struct ThreadData{
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
Callback* callback;};
struct Member {void* field0;void hkStringPtr_dtor();};
extern const unsigned char hkBaseObject_vftable[];
struct hclScratchBufferDefinition {const void* vtable;unsigned short field8,size;unsigned fieldc;Member member;
void* field18;
void* field20;
void* field28;
void* field30;
void* m_bufferLayout_m_slots;
void* field40;
Array array;hclScratchBufferDefinition* hclScratchBufferDefinition_scalar_deleting_dtor(unsigned);};
hclScratchBufferDefinition* hclScratchBufferDefinition::hclScratchBufferDefinition_scalar_deleting_dtor(unsigned flags){array.Clear(&hkContainerHeapAllocator_s_alloc);member.hkStringPtr_dtor();vtable=hkBaseObject_vftable;if(flags&1){unsigned bytes=size==0xffff?0x60:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_hclScratchBufferDefinition_scalar_deleting_dtor

// @f4 0x142b0d9d0  Havok/cloth/cloth/classes/reflections/hclScratchBufferDefinitionReflection.cpp:79
extern unsigned char hclScratchBufferDefinitionClass_Members[];
extern unsigned char hclScratchBufferDefinition_Default[];
extern unsigned char hclBufferDefinitionClass[];
extern unsigned char hclScratchBufferDefinitionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hclScratchBufferDefinitionClass()
{
    hkClass_ctor(hclScratchBufferDefinitionClass, "hclScratchBufferDefinition", hclBufferDefinitionClass, 96, 0, 0, 0, 0, hclScratchBufferDefinitionClass_Members, 3, hclScratchBufferDefinition_Default, 0, 0, 0);
}

// @f4 0x142b0da40  Havok/cloth/cloth/classes/reflections/hclScratchBufferDefinitionReflection.cpp:121
extern const char* hclScratchBufferDefinitionTypeInfo;
extern const char* hclScratchBufferDefinitionTypeInfo_m_scopedName;
extern void* hclScratchBufferDefinitionTypeInfo_m_finishLoadedObjectFunction;
extern void* hclScratchBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclScratchBufferDefinitionTypeInfo_m_vtable;
extern unsigned __int64 hclScratchBufferDefinitionTypeInfo_m_size;
void* getVtablehclScratchBufferDefinition();
void finishLoadedObjecthclScratchBufferDefinition(void* apObject);
void cleanupLoadedObjecthclScratchBufferDefinition(void* apObject);

void init_hclScratchBufferDefinitionTypeInfo()
{
	void* pType = getVtablehclScratchBufferDefinition();
	hclScratchBufferDefinitionTypeInfo = "hclScratchBufferDefinition";
	hclScratchBufferDefinitionTypeInfo_m_scopedName = "!hclScratchBufferDefinition";
	hclScratchBufferDefinitionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclScratchBufferDefinition;
	hclScratchBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclScratchBufferDefinition;
	hclScratchBufferDefinitionTypeInfo_m_vtable = pType;
	hclScratchBufferDefinitionTypeInfo_m_size = 0x60;
}
