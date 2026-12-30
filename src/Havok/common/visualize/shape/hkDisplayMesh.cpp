// Functions of Havok/common/visualize/shape/hkDisplayMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>
#include <new>
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkGeometry.h"

// @f4 0x141aaabd0  Havok/common/visualize/shape/hkDisplayMesh.cpp:20
namespace ns_hkDisplayMesh_ctor {
extern "C" {
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;
}

typedef volatile long hkInterlockedLong;

struct hkVector4f {
    __m128 m;
};



struct hkRotationf {
    hkVector4f m_col[3];
    void set(const hkQuaternionf& q);
};

template <class T>
struct hkMatrixDecompositionImpl {
    struct Decomposition {
        hkVector4f m_translation;
        hkQuaternionf m_rotation;
        hkVector4f m_scale;
    };
    static void decomposeMatrix(const hkMatrix4f& matrix, Decomposition& decomp);
};

struct hkTransformf {
    hkVector4f m_col[4];
};

struct hkReferencedObject {
    virtual void dummy();
    unsigned short m_count;
    unsigned short m_flags;
};

class hkMeshBody : public hkReferencedObject {
public:
    virtual void func0() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void getMeshShape() = 0;
    virtual void getTransform(hkMatrix4f& matrix) = 0;
};

template <class T>
struct hkRefPtr {
    hkRefPtr() : m_p(0) {}
    hkRefPtr(T* p) { assign(p); }
    void assign(T* p) {
        if (p && p->m_flags) {
            hkInterlockedLong* ref = reinterpret_cast<hkInterlockedLong*>(&p->m_count);
            for (;;) {
                long oldValue = *ref;
                long delta = (oldValue + 1L) ^ oldValue;
                long newValue = oldValue ^ (delta & 0xffffL);
                if (_InterlockedCompareExchange(ref, newValue, oldValue) == oldValue)
                    break;
            }
        }
        m_p = p;
    }
    T* m_p;
};

struct hkArrayChar {
    void* m_data;
    unsigned int m_size;
    unsigned int m_capacityAndFlags;
    hkArrayChar() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000u) {}
};

class hkDisplayGeometry {
public:
    hkDisplayGeometry() {
        m_field8 = 0xffff0001u;
        m_field60 = 0xb;
        m_field10 = 0;
        m_transform.m_col[0].m = g_vectorfConstants_29_m128_f32_0;
        m_transform.m_col[1].m = g_vectorfConstants_30_m128_f32_0;
        m_transform.m_col[2].m = g_vectorfConstants_31_m128_f32_0;
        m_transform.m_col[3].m = _mm_setzero_ps();
    }
    virtual void dummyGeo();

    unsigned int m_field8;
    char m_pad0c[4];
    hkGeometry* m_field10;
    char m_pad18[8];
    hkTransformf m_transform;
    unsigned int m_field60;
    char m_pad64[12];
};

class hkDisplayMesh : public hkDisplayGeometry {
public:
    hkDisplayMesh(hkMeshBody* mesh);

    hkRefPtr<hkMeshBody> m_mesh;
    hkArrayChar m_meshAsTagfile;
};

struct LocalFrame {
    hkRotationf rotation;
    char pad1[0x10];
    hkMatrix4f matrix;
    hkMatrixDecompositionImpl<float>::Decomposition decomp;
    char padTail[0xc0];
};

// src: PC_PDB_2019 0x141aaabd0
hkDisplayMesh::hkDisplayMesh(hkMeshBody* mesh)
    : m_mesh(mesh)
{
    LocalFrame transform;
    mesh->getTransform(transform.matrix);

    hkMatrixDecompositionImpl<float>::decomposeMatrix(transform.matrix, transform.decomp);

    transform.rotation.set(transform.decomp.m_rotation);

    __m128 r0 = transform.rotation.m_col[0].m;
    __m128 r1 = transform.rotation.m_col[1].m;
    m_transform.m_col[0].m = r0;
    m_transform.m_col[1].m = r1;
    __m128 r2 = transform.rotation.m_col[2].m;
    __m128 t = transform.decomp.m_translation.m;
    m_transform.m_col[2].m = r2;
    m_transform.m_col[3].m = t;
}
}   // namespace ns_hkDisplayMesh_ctor

// @f4 0x141aaacf0  Havok/common/visualize/shape/hkDisplayMesh.cpp:37
// Empty stub: returns immediately without touching any state.
void hkDisplayMesh_buildGeometry() {
}

// @f4 0x141aaad00  Havok/common/visualize/shape/hkDisplayMesh.cpp:41
// Empty stub: returns immediately without touching any state.
void hkDisplayMesh_getWireframeGeometry() {
}

// @f4 0x141aaae70  Havok/common/visualize/shape/hkDisplayMesh.cpp:63
namespace ns_hkDisplayMesh_freeSerializedMeshData {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkDisplayMesh {
    uint8_t unk00[0x78];
    void* m_meshAsTagfile_m_data;
    uint32_t m_meshAsTagfile_m_size;
    int32_t m_meshAsTagfile_m_capacityAndFlags;
    void freeSerializedMeshData();
};

void hkDisplayMesh::freeSerializedMeshData()
{
    int32_t count = m_meshAsTagfile_m_capacityAndFlags;
    m_meshAsTagfile_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_meshAsTagfile_m_data, bytes);
    }
    m_meshAsTagfile_m_data = 0;
    m_meshAsTagfile_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkDisplayMesh_freeSerializedMeshData

// @f4 0x141aaaef0  Havok/common/visualize/shape/hkDisplayMesh.cpp:68
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    int value;
};
int hkDisplayMesh_getSeriaizedMeshDataSize(const Record* record)
{
    return record->value;
}

// @f4 0x141aaaf00  Havok/common/visualize/shape/hkDisplayMesh.cpp:73
// Stand-in for the class that owns hkDisplayMesh_getSeriaizedMeshData; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* hkDisplayMesh_getSeriaizedMeshData();
};

// Returns the pointer stored at offset 0x78.
void* Unk::hkDisplayMesh_getSeriaizedMeshData()
{
    return unk78;
}

// @f4 0x141aaaf10  Havok/common/visualize/shape/hkDisplayMesh.cpp:78
namespace ns_hkForwardingDisplayGeometryBuilder_buildDisplayGeometries {
class hkForwardingDisplayGeometryBuilder;
class hkReferencedObject;
class Object;

struct PtrArray {
    void** items;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct hkVtableClassRegistry {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void registerVtable();
    virtual void getClassFromVtable();
    virtual void* getClassFromVirtualInstance(void* key);
};

struct hkBuiltinTypeRegistry {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getTypeInfoRegistry();
    virtual void getClassNameRegistry();
    virtual hkVtableClassRegistry* getVtableClassRegistry(void* key);
};

struct FlagResult {
    uint8_t flag;
};

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void* blockAlloc(int type);
};

struct ThreadContext {
    uint64_t m_data;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* factoryOwner;
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;
extern uint8_t hkMeshBodyClass;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern Object hkContainerHeapAllocator_s_alloc;

FlagResult* hkClass_isSuperClass(void* config, void* out, void* result);
void* hkDisplayMesh_ctor(void* factory, void* key);
void hkArrayUtil_reserveMore(void*,void*,int);

void hkForwardingDisplayGeometryBuilder_buildDisplayGeometries(hkForwardingDisplayGeometryBuilder* unused, void* source, PtrArray* displayGeometries)
{
    FlagResult local;
    void* created;

    hkBuiltinTypeRegistry* dispatcher = hkSingleton_hkBuiltinTypeRegistry_s_instance;
    hkVtableClassRegistry* intermediate = dispatcher->getVtableClassRegistry(source);
    void* result = intermediate->getClassFromVirtualInstance(source);
    FlagResult* flagResult = hkClass_isSuperClass(&hkMeshBodyClass, &local, result);

    if (flagResult->flag)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* factory = context->factoryOwner->blockAlloc(0x90);
        if (factory != 0)
            created = hkDisplayMesh_ctor(factory, source);
        else
            created = 0;

        if (displayGeometries->size == (int32_t)(displayGeometries->sizeAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, displayGeometries, 8);

        displayGeometries->items[displayGeometries->size] = created;
        ++displayGeometries->size;
    }
}
}   // namespace ns_hkForwardingDisplayGeometryBuilder_buildDisplayGeometries

// @f4 0x141aab010  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkMeshBody_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkMeshBody_dtor

// @f4 0x141aab110  Havok/common/visualize/shape/hkDisplayMesh.h:21
namespace ns_hkDisplayMesh_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;


class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
};

class hkDisplayMesh : public hkReferencedObject {
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x141aab110
void hkDisplayMesh::operator delete(void* p, unsigned __int64 nbytes) {
    hkDisplayMesh* obj = static_cast<hkDisplayMesh*>(p);
    uint16_t memSize = obj->m_memSizeAndFlags;
    unsigned __int64 size = nbytes;
    if (memSize != 0xffff) {
        size = memSize;
    }
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_heap->blockFree(obj, static_cast<int>(size));
}
}   // namespace ns_hkDisplayMesh_operator_delete

// @f4 0x141aab170
namespace ns_hkDisplayMesh_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayMesh_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkDisplayMesh_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayMesh_scalar_deleting_dtor
