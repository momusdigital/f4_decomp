// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedMatrixReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "havok_base.h"

// @f4 0x141ab98a0  Havok/common/scenedata/classes/reflections/hkxAnimatedMatrixReflection.cpp:71
namespace ns_finishLoadedObjecthkxAnimatedMatrix {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxAnimatedMatrix_vftable;

void finishLoadedObjecthkxAnimatedMatrix(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxAnimatedMatrix_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxAnimatedMatrix

// @f4 0x141ab98c0  Havok/common/scenedata/classes/reflections/hkxAnimatedMatrixReflection.cpp:77
namespace ns_cleanupLoadedObjecthkxAnimatedMatrix {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkxAnimatedMatrix;

struct hkxAnimatedMatrix
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedMatrix(hkxAnimatedMatrix* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxAnimatedMatrix

// @f4 0x141ab98d0  Havok/common/scenedata/classes/reflections/hkxAnimatedMatrixReflection.cpp:81
namespace ns_getVtablehkxAnimatedMatrix {
extern unsigned char hkxAnimatedMatrix_vftable[];

void* getVtablehkxAnimatedMatrix()
{
    return hkxAnimatedMatrix_vftable;
}
}   // namespace ns_getVtablehkxAnimatedMatrix

// @f4 0x141ab98e0  Havok/common/scenedata/attributes/hkxAnimatedMatrix.h:27
namespace ns_hkxAnimatedMatrix_ctor {
struct hkxAnimatedMatrix;

struct hkxAnimatedMatrix
{
    void* m0; // +0x0
};

extern unsigned char hkxAnimatedMatrix_vftable[];

hkxAnimatedMatrix* hkxAnimatedMatrix_ctor(hkxAnimatedMatrix* apArg1)
{
    apArg1->m0 = hkxAnimatedMatrix_vftable;
    return apArg1;
}
}   // namespace ns_hkxAnimatedMatrix_ctor

// @f4 0x141ab98f0
namespace ns_hkxAnimatedMatrix_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hkxAnimatedMatrix {
    const void* const* vtable;
    uint64_t unk08;
    void* m_matrices_m_data;
    uint32_t m_matrices_m_size;
    int32_t m_matrices_m_capacityAndFlags;
};

void hkxAnimatedMatrix_dtor(hkxAnimatedMatrix* buffer)
{
    int32_t count = buffer->m_matrices_m_capacityAndFlags;
    buffer->m_matrices_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_matrices_m_data, bytes);
    }
    buffer->m_matrices_m_data = 0;
    buffer->m_matrices_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkxAnimatedMatrix_dtor

// @f4 0x141ab9960  Havok/common/scenedata/attributes/hkxAnimatedMatrix.h:23
namespace ns_hkxAnimatedMatrix_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxAnimatedMatrix_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkxAnimatedMatrix_operator_delete

// @f4 0x141ab99b0
namespace ns_hkxAnimatedMatrix_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};



class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() throw() {}
    uint16_t m_memSizeAndFlags_pad;     // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


enum Hint_hkxAttribute { HINT_NONE = 0 };

class hkxAnimatedMatrix : public hkReferencedObject
{
public:

    void operator delete(void* p, size_t nbytes)
    {
        hkxAnimatedMatrix* object = static_cast<hkxAnimatedMatrix*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkxAnimatedMatrix_scalar_deleting_dtor(uint32_t flags);

    hkArray<float> m_matrices;      // 0x10
    uint8_t m_hint;                 // 0x20
};

// src: PC_PDB_2019 0x141ab99b0
void* hkxAnimatedMatrix::hkxAnimatedMatrix_scalar_deleting_dtor(uint32_t flags)
{
    this->hkxAnimatedMatrix::~hkxAnimatedMatrix();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkxAnimatedMatrix_scalar_deleting_dtor

// @f4 0x142aead80  Havok/common/scenedata/classes/reflections/hkxAnimatedMatrixReflection.cpp:61
extern unsigned char hkxAnimatedMatrixClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAnimatedMatrixClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedMatrixClass()
{
    hkClass_ctor(hkxAnimatedMatrixClass, "hkxAnimatedMatrix", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkxAnimatedMatrixClass_Members, 2, 0, 0, 0, 2);
}

// @f4 0x142aeadf0  Havok/common/scenedata/classes/reflections/hkxAnimatedMatrixReflection.cpp:44
extern uint64_t hkxAttributeHintEnum;
extern uint64_t hkxAnimatedMatrixClass_Members_1_m_enum;

void init_hkxAnimatedMatrixClass_Members()
{
    hkxAnimatedMatrixClass_Members_1_m_enum = hkxAttributeHintEnum;
}

// @f4 0x142aeae00  Havok/common/scenedata/classes/reflections/hkxAnimatedMatrixReflection.cpp:103
namespace ns_init_hkxAnimatedMatrixTypeInfo {

extern uint64_t hkxAnimatedMatrixTypeInfo_m_size;
extern const char* hkxAnimatedMatrixTypeInfo;
extern void* hkxAnimatedMatrixTypeInfo_m_vtable;
extern const char* hkxAnimatedMatrixTypeInfo_m_scopedName;
extern void (*hkxAnimatedMatrixTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxAnimatedMatrixTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkxAnimatedMatrix();
void finishLoadedObjecthkxAnimatedMatrix();
void cleanupLoadedObjecthkxAnimatedMatrix();

// Fills a global class descriptor record.
void init_hkxAnimatedMatrixTypeInfo()
{
    void* parent = getVtablehkxAnimatedMatrix();
    hkxAnimatedMatrixTypeInfo_m_size = 0x28;
    hkxAnimatedMatrixTypeInfo = "hkxAnimatedMatrix";
    hkxAnimatedMatrixTypeInfo_m_scopedName = "!hkxAnimatedMatrix";
    hkxAnimatedMatrixTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxAnimatedMatrix;
    hkxAnimatedMatrixTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAnimatedMatrix;
    hkxAnimatedMatrixTypeInfo_m_vtable = parent;
}

}   // namespace ns_init_hkxAnimatedMatrixTypeInfo
