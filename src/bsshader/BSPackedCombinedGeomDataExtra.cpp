// Functions of bsshader/BSPackedCombinedGeomDataExtra in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <type_traits>
#include "shared/HashMap.h"
#include "shared/Member18_Object.h"
#include "shared/Position.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/Visitor.h"
#include "shared/OwnedObject.h"
#include "fields/BSPackedCombinedSharedGeomDataExtra.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSPackedCombinedGeomDataExtra.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "enums/BSContainer.h"

// @f4 0x142843080  bsshader/BSPackedCombinedGeomDataExtra.cpp:1516
namespace ns_BSPackedCombinedGeomDataExtra_LinkObject {
class NiStream;

class BSPackedCombinedGeomDataExtra {
public:
    virtual void LinkObject(NiStream& stream);
};

// src: RTTI identifies the owner. The modding community documents this NiObject slot.
void BSPackedCombinedGeomDataExtra::LinkObject(NiStream& arStream)
{
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_LinkObject

// @f4 0x142843090  bsshader/BSPackedCombinedGeomDataExtra.cpp:1526
namespace ns_BSPackedCombinedGeomDataExtra_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSPackedCombinedGeomDataExtra_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_RegisterStreamables

// @f4 0x1428430a0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1366
namespace ns_BSPackedCombinedGeomDataExtra_SaveBinary {
// src: PC_PDB_2019 0x1428430a0
class NiBinaryStream {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual unsigned __int64 Write(const void* p, unsigned __int64 n);
    unsigned __int64 m_pos;
};
class NiStream {
public:
    char pad[0x3a0];
    NiBinaryStream* m_pkFile;
};
class NiExtraData {
public:
    virtual void e0();
    void SaveBinary(NiStream& arStream);
    char pad[0x10];
};
class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    virtual void SaveBinary(NiStream& arStream);
    char mapA[0x30];
    char mapB[0x30];
    char arr[0x10];
    unsigned int arrSize;
    unsigned int padA;
    unsigned __int64 uiVertexDesc;
    unsigned int f98, f9c, fa0, fa4;
};
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_989cd099(void* map, void* closure);

__forceinline static void StreamWrite(NiStream& s, const void* p, unsigned __int64 n)
{
    NiBinaryStream* f = s.m_pkFile;
    f->m_pos += f->Write(p, n);
}

struct SaveClosure {
    BSPackedCombinedGeomDataExtra* self;
    NiStream** ps;
};

void BSPackedCombinedGeomDataExtra::SaveBinary(NiStream& arStream)
{
    NiExtraData::SaveBinary(arStream);
    StreamWrite(arStream, &uiVertexDesc, 8);
    StreamWrite(arStream, &f98, 4);
    StreamWrite(arStream, &f9c, 4);
    StreamWrite(arStream, &fa0, 4);
    StreamWrite(arStream, &fa4, 4);
    union { unsigned int count; NiStream* ps; } slot;
    slot.count = arrSize;
    StreamWrite(arStream, &slot.count, 4);
    slot.ps = &arStream;
    SaveClosure c;
    c.self = this;
    c.ps = &slot.ps;
    BSTScatterTableBase_ForEachImpl_lambda_989cd099(&mapB[8], &c);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_SaveBinary

// @f4 0x1428431c0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1534
namespace ns_BSPackedCombinedGeomDataExtra_IsEqual {
class BSPackedCombinedGeomDataExtra;

bool BSPackedCombinedGeomDataExtra_IsEqual(const BSPackedCombinedGeomDataExtra*)
{
    return false;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_IsEqual

// @f4 0x1428431d0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1361
namespace ns_BSPackedCombinedGeomDataExtra_CreateObject {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern int MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, unsigned long b, unsigned long c, unsigned long d);
    void* BSPackedCombinedGeomDataExtra_ctor(void* a);
}

// Thread-local guard slot (TLS template offset 0x9c0).
// src: reasoned name - guards a resource-manager lookup with a thread-local value.
extern "C" __declspec(thread) int etMemContextS;

struct Guard {
    int value;
    __forceinline Guard(int v) : value(etMemContextS) { etMemContextS = v; }
    __forceinline ~Guard() { etMemContextS = value; }
};

void* BSPackedCombinedGeomDataExtra_CreateObject()
{
    Guard oldGuard(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, 0);
    if (block) {
        void* r = BSPackedCombinedGeomDataExtra_ctor(block);
        return r;
    }
    return 0;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_CreateObject

// @f4 0x142845520  bsshader/BSPackedCombinedGeomDataExtra.cpp:141
namespace ns_BSPackedCombinedGeomDataExtra_ShouldUseMergeInstancing {

class BSPackedCombinedGeomDataExtra {
public:
    struct ShapeData {
        struct InstanceArray : BSTArrayHeapAllocator, BSTArrayBase {};
        InstanceArray* instances;
        unsigned int triangleCounts[3];
        unsigned int indexOffsets[3];
        unsigned int vertexCount;
    };
    struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
        typedef BSTArrayConstIterator<ShapeData> Iterator;
        Iterator begin() const
        {
            if (!size)
                return Iterator(0);
            return Iterator(static_cast<const ShapeData*>(data));
        }
        Iterator end() const
        {
            if (!size)
                return Iterator(0);
            return Iterator(static_cast<const ShapeData*>(data) + size);
        }
    };

    bool ShouldUseMergeInstancing() const;
};

// src: PC_PDB_2019 0x142845520
bool BSPackedCombinedGeomDataExtra::ShouldUseMergeInstancing() const
{
    const char* extra = reinterpret_cast<const char*>(this);
    const unsigned int vertexCount = *reinterpret_cast<const unsigned int*>(extra + 0x98);
    const unsigned int triangleCount = *reinterpret_cast<const unsigned int*>(extra + 0x9c);
    if (vertexCount < 64 || triangleCount < 96)
        return false;

    const ShapeArray& shapes = *reinterpret_cast<const ShapeArray*>(extra + 0x78);
    for (const ShapeData& shape : shapes) {
        if (shape.instances->size > 1)
            return true;
    }
    return false;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ShouldUseMergeInstancing

// @f4 0x142845580  bsshader/BSPackedCombinedGeomDataExtra.cpp:1540
namespace ns_BSPackedCombinedGeomDataExtra_CountShapes {
struct ShapeSrc
{
    char pad00[0x10];
    uint32_t uiCount;
};

struct ShapeData
{
    ShapeSrc* pShape;
    uint32_t uiNum[3];
    char pad14[0x14];
};

struct ShapeArray
{
    ShapeData* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    struct iterator
    {
        ShapeData* p;
        iterator(ShapeData* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        const ShapeData& operator*() const { return *p; }
    };
    iterator begin() const { return iterator(!size ? 0 : data); }
    iterator end() const { return iterator(!size ? 0 : data + size); }
};

class BSPackedCombinedGeomDataExtra
{
public:
    unsigned int CountShapes() const;

    char pad00[0x78];
    ShapeArray ShapeDataA;
};

// src: PC_PDB_2019 0x142845580
unsigned int BSPackedCombinedGeomDataExtra::CountShapes() const
{
    unsigned int uiCount = 0;
    for (unsigned int i = 0; i < 3; ++i)
    {
        for (const ShapeData& d : ShapeDataA)
        {
            if (d.uiNum[i] > 0)
                uiCount += d.pShape->uiCount;
        }
    }
    return uiCount;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_CountShapes

// @f4 0x142845600  bsshader/BSPackedCombinedGeomDataExtra.cpp:102
namespace ns_BSPackedCombinedGeomDataExtra_CalculateBestIndexAlignment {
struct ShapeSource {
    char pad[16];
    unsigned int uiIndexCount;
};

class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    struct ShapeData {
        ShapeSource* pSource;
        unsigned int uiIndexCounts[3];
        char pad[20];
    };

    template <class T>
    struct Array {
        T* pData;
        unsigned int uiCapacity;
        unsigned int uiPad;
        unsigned int uiSize;
        struct const_iterator {
            const T* p;
            const_iterator(const T* ap) : p(ap) {}
            const T& operator*() const { return *p; }
            const_iterator& operator++() { ++p; return *this; }
            bool operator!=(const const_iterator& r) const { return p != r.p; }
        };
        const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
        const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }
    };

    unsigned int CalculateBestIndexAlignment() const;

    char DataMap[48];
    char SrcDataMap[48];
    Array<ShapeData> ShapeDataA;
    unsigned __int64 uiVertexDesc;
    unsigned int uiTotalVerts;
    unsigned int uiTotalPrims;
    float fExtraLeafAnimDatas[2];
    bool bOwnShapeData;
};

// src: PC_PDB_2019 0x142845600
unsigned int BSPackedCombinedGeomDataExtra::CalculateBestIndexAlignment() const
{
    unsigned int uiTotalWeight = 0;
    unsigned int uiWeightedAlign = 0;
    unsigned int uiMinAlign = 16;

    for (unsigned int uiLOD = 0; uiLOD < 3; ++uiLOD) {
        for (const ShapeData& kData : ShapeDataA) {
            unsigned int uiCount = kData.uiIndexCounts[uiLOD];
            if (uiCount) {
                unsigned int uiWeight = kData.pSource->uiIndexCount;
                uiTotalWeight += uiWeight;
                // Pick the largest alignment that pads no more than the minimum one does.
                unsigned int uiBaseWaste = ((uiCount - 1) / uiMinAlign + 1) * uiMinAlign - uiCount;
                unsigned int uiAlign = uiMinAlign;
                do {
                    uiAlign *= 2;
                } while (((uiCount - 1) / uiAlign + 1) * uiAlign - uiCount <= uiBaseWaste);
                uiWeightedAlign += (uiAlign / 2) * uiWeight;
            }
        }
    }

    unsigned int uiAverage = uiWeightedAlign / uiTotalWeight;
    unsigned int uiResult = uiMinAlign;
    if (uiAverage > uiResult) {
        do {
            uiResult *= 2;
        } while (uiResult < uiAverage);
    }
    if (uiResult < 32 && uiTotalPrims > 0x800)
        uiResult = 32;
    return uiResult;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_CalculateBestIndexAlignment

// @f4 0x142845720  bsshader/BSPackedCombinedGeomDataExtra.cpp:1563
namespace ns_BSPackedSharedGeometryBuilder_ctor_BSPackedCombinedGeomDataExtra {
class BSPackedSharedGeometryBuilder;
extern "C" void BSStaticTriShapeDB_Builder_ctor(void* self, void* a2, uint8_t a3);
extern "C" void BSSystemFile_ctor_BSSystemFile_Win32_3(void* self, void* a2);
extern "C" void* BSPackedSharedGeometryBuilder_vftable;

extern "C" void* BSPackedSharedGeometryBuilder_ctor_BSPackedCombinedGeomDataExtra(BSPackedSharedGeometryBuilder* self, void* amOutFile, void* aOutFileID, bool abLockRenderer)
{
    BSStaticTriShapeDB_Builder_ctor(self, aOutFileID, abLockRenderer);
    *(void**)self = &BSPackedSharedGeometryBuilder_vftable;
    BSSystemFile_ctor_BSSystemFile_Win32_3(reinterpret_cast<uint8_t*>(self) + 0x90, amOutFile);
    return self;
}
}   // namespace ns_BSPackedSharedGeometryBuilder_ctor_BSPackedCombinedGeomDataExtra

// @f4 0x142845770  bsshader/BSPackedCombinedGeomDataExtra.cpp:1571
namespace ns_BSPackedSharedGeometryBuilder_ctor_BSPackedCombinedGeomDataExtra_2 {
struct BSSystemFile
{
	char data[0x8];
};

struct BSPackedSharedGeometryBuilder
{
	void** pVtable;
	char pad08[0x88];
	BSSystemFile OutFile;
};
void BSStaticTriShapeDB_Builder_ctor_BSSystemFile(BSPackedSharedGeometryBuilder* apThis);
extern void* BSPackedSharedGeometryBuilder_vftable[];
void BSSystemFile_ctor_BSSystemFile_Win32(void* apThis);

BSPackedSharedGeometryBuilder* BSPackedSharedGeometryBuilder_ctor_BSPackedCombinedGeomDataExtra_2(BSPackedSharedGeometryBuilder* apThis)
{
	BSStaticTriShapeDB_Builder_ctor_BSSystemFile(apThis);
	apThis->pVtable = BSPackedSharedGeometryBuilder_vftable;
	BSSystemFile_ctor_BSSystemFile_Win32(&apThis->OutFile);
	return apThis;
}
}   // namespace ns_BSPackedSharedGeometryBuilder_ctor_BSPackedCombinedGeomDataExtra_2

// @f4 0x1428457b0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1575
namespace ns_BSPackedSharedGeometryBuilder_dtor {
typedef unsigned __int64 FilePosition;
struct BSSystemFile {
  unsigned state;
  void setStatus(unsigned code) { state = (state & 0x80000000u) | code; }
  void *file;
};
extern int BSSystemFile_DoWrite(BSSystemFile *, const void *, FilePosition, FilePosition &);
extern void BSSystemFile_dtor(BSSystemFile *);
extern const void *BSPackedSharedGeometryBuilder_vftable[];
struct PackedGeometry {
  void *source;
  unsigned header[5];
  unsigned allocationSize;
  unsigned dataSize;
  unsigned vertexFormat;
  unsigned char data[1];
};
struct GeometryPage {
  PackedGeometry *entries[1024];
  GeometryPage *next;
};
struct GeometryCursor {
  PackedGeometry **entry;
  GeometryPage *page;
  GeometryCursor(PackedGeometry **p, GeometryPage *owner) : entry(p), page(owner) {}
  void advance() {
    ++entry;
    if (entry >= page->entries + 1024) {
      page = page->next;
      if (page) entry = page->entries;
    }
  }
};
struct BSPackedSharedGeometryBuilder {
  const void **methods;
  GeometryPage *firstPage;
  void *pageAllocator;
  GeometryPage *lastPage;
  void *pageStorage;
  PackedGeometry **last;
  PackedGeometry **first;
  unsigned count;
  char builderState[0x4d];
  bool skipWrite;
  BSSystemFile output;
  PackedGeometry **endEntry() const {
    PackedGeometry **cursor = last;
    if (lastPage && cursor >= lastPage->entries + 1024 && lastPage->next)
      cursor = lastPage->next->entries;
    return cursor;
  }
  GeometryCursor begin() const {
    return first == last ? GeometryCursor(endEntry(), 0) : GeometryCursor(firstPage ? first : 0, firstPage);
  }
  void write(const void *data, FilePosition size, FilePosition &written) {
    int result = BSSystemFile_DoWrite(&output, data, size, written);
    output.setStatus(result);
  }
};
extern void BSStaticTriShapeDB_Builder_dtor(BSPackedSharedGeometryBuilder *);
void BSPackedSharedGeometryBuilder_dtor(BSPackedSharedGeometryBuilder *builder) {
  builder->methods = BSPackedSharedGeometryBuilder_vftable;
  if (!builder->skipWrite) {
    struct FileHeader { unsigned signature, count; };
    FileHeader hdr = {0x67737062, builder->count};
    FilePosition written = 0;
    builder->write(&hdr, sizeof(hdr), written);
    for (GeometryCursor it = builder->begin(), end(builder->endEntry(), 0);
         it.entry != end.entry; it.advance()) {
      builder->write((*it.entry)->header, sizeof((*it.entry)->header), written);
    }
    for (GeometryCursor it = builder->begin(), end(builder->endEntry(), 0);
         it.entry != end.entry; it.advance()) {
      PackedGeometry *geometry = *it.entry;
      builder->write(geometry->data, geometry->dataSize, written);
    }
  }
  BSSystemFile_dtor(&builder->output);
  BSStaticTriShapeDB_Builder_dtor(builder);
}
}   // namespace ns_BSPackedSharedGeometryBuilder_dtor

// @f4 0x1428459f0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1599
namespace ns_BSPackedSharedGeometryBuilder_Build {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct ShapeID
{
    void* value;

    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
};

struct BSPackedCombinedSharedGeomDataExtra
{
    char pad00[0x50];
    char sub50[0x38];
    uint32_t ShapeDataA_iSize;             // 0x88
    char pad8c[0xb0 - 0x8c];
    ShapeID* pGeomDataIDA;      // 0xb0
};

struct Capture
{
    BSPackedCombinedSharedGeomDataExtra* source;
    struct Capture* self;
    void* owner;
    uint8_t* failed;
    BSPackedCombinedSharedGeomDataExtra* source2;
    int* counter;
};

class BSPackedSharedGeometryBuilder
{
public:
    char pad00[0xa0];
    bool bAnyFailure;                    // 0xa0

    void BSPackedSharedGeometryBuilder_Build(BSPackedCombinedSharedGeomDataExtra& src);
};

void BSTScatterTableBase_ForEachImpl_lambda_992ea5f0(void* sub, Capture* capture);

void BSPackedSharedGeometryBuilder::BSPackedSharedGeometryBuilder_Build(BSPackedCombinedSharedGeomDataExtra& src)
{
    src.pGeomDataIDA = new ShapeID[src.ShapeDataA_iSize];
    int counter = 0;
    uint8_t bsuccess = 0;
    Capture capture;
    capture.failed = &bsuccess;
    capture.counter = &counter;
    capture.owner = this;
    capture.source2 = &src;
    capture.source = &src;
    capture.self = (Capture*)&capture.owner;
    BSTScatterTableBase_ForEachImpl_lambda_992ea5f0(src.sub50, &capture);
    bAnyFailure = bsuccess == 0;
}
}   // namespace ns_BSPackedSharedGeometryBuilder_Build

// @f4 0x142846200  bsshader/BSPackedCombinedGeomDataExtra.cpp:1813
namespace ns_BSPackedCombinedSharedGeomDataExtra_LinkObject {
class NiStream;

class BSPackedCombinedSharedGeomDataExtra {
public:
    virtual void LinkObject(NiStream& stream);
};

// src: RTTI identifies the owner. The modding community documents this NiObject slot.
void BSPackedCombinedSharedGeomDataExtra::LinkObject(NiStream& arStream)
{
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_LinkObject

// @f4 0x142846210  bsshader/BSPackedCombinedGeomDataExtra.cpp:1823
namespace ns_BSPackedCombinedSharedGeomDataExtra_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSPackedCombinedSharedGeomDataExtra_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_RegisterStreamables

// @f4 0x142846220  bsshader/BSPackedCombinedGeomDataExtra.cpp:1641
namespace ns_BSPackedCombinedSharedGeomDataExtra_SaveBinary {
typedef uint64_t (*vt_t)(int64_t, void*, uint64_t);

void NiExtraData_SaveBinary();
void BSTScatterTableBase_ForEachImpl_lambda_113c176a(void*, void*);

void BSPackedCombinedSharedGeomDataExtra_SaveBinary(int64_t self, int64_t arStream)
{
    struct Inner { void* a; void* b; };
    struct Outer { void* a; Inner* p; };
    int64_t* pl1;
    int64_t l2;
    int count;
    Inner inner;
    Outer outer;

    NiExtraData_SaveBinary();
    pl1 = *(int64_t**)(arStream + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*pl1 + 0x30))((int64_t)pl1, (void*)(self + 0x90), 8));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(0x3a0 + arStream);
    l2 = (int64_t)((*(vt_t*)(*pl1 + 0x30))((int64_t)pl1, (void*)(self + 0x98), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(arStream + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*pl1 + 0x30))((int64_t)pl1, (void*)(self + 0x9c), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(arStream + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*pl1 + 0x30))((int64_t)pl1, (void*)(self + 0xa0), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(arStream + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*pl1 + 0x30))((int64_t)pl1, (void*)(self + 0xa4), 4));
    pl1[1] = pl1[1] + l2;
    count = *(int32_t *)&((fields::BSPackedCombinedSharedGeomDataExtra *)self)->ShapeDataA_iSize;
    pl1 = *(int64_t**)(arStream + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*pl1 + 0x30))((int64_t)pl1, &count, 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(arStream + 0x3a0);
    uint32_t n = ((fields::BSPackedCombinedSharedGeomDataExtra *)self)->ShapeDataA_iSize;
    void* buf = *(void* *)&((fields::BSPackedCombinedSharedGeomDataExtra *)self)->pGeomDataIDA;
    l2 = (int64_t)((*(vt_t*)(*pl1 + 0x30))((int64_t)pl1, buf, n * 8));
    pl1[1] = pl1[1] + l2;
    inner.a = (void*)self;
    inner.b = (void*)arStream;
    outer.a = (void*)self;
    outer.p = &inner;
    BSTScatterTableBase_ForEachImpl_lambda_113c176a((void*)(self + 0x50), &outer);
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_SaveBinary

// @f4 0x142846370  bsshader/BSPackedCombinedGeomDataExtra.cpp:1831
namespace ns_BSPackedCombinedSharedGeomDataExtra_IsEqual {
class BSPackedCombinedSharedGeomDataExtra;

bool BSPackedCombinedSharedGeomDataExtra_IsEqual(const BSPackedCombinedSharedGeomDataExtra*)
{
    return false;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_IsEqual

// @f4 0x142846440  bsshader/BSPackedCombinedGeomDataExtra.cpp:1625
namespace ns_BSPackedCombinedSharedGeomDataExtra_ctor {
struct BSPackedCombinedSharedGeomDataExtra
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 pGeomDataIDA;
};
extern void* BSPackedCombinedSharedGeomDataExtra_vftable[];
void BSPackedCombinedGeomDataExtra_ctor(BSPackedCombinedSharedGeomDataExtra* apThis);

BSPackedCombinedSharedGeomDataExtra* BSPackedCombinedSharedGeomDataExtra_ctor(BSPackedCombinedSharedGeomDataExtra* apThis)
{
	BSPackedCombinedGeomDataExtra_ctor(apThis);
	apThis->pVtable = BSPackedCombinedSharedGeomDataExtra_vftable;
	apThis->pGeomDataIDA = 0;
	return apThis;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_ctor

// @f4 0x142846480  bsshader/BSPackedCombinedGeomDataExtra.cpp:1629
namespace ns_BSPackedCombinedSharedGeomDataExtra_dtor {
extern "C" void* BSPackedCombinedSharedGeomDataExtra_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSPackedCombinedGeomDataExtra_dtor(void* self);

struct BSPackedCombinedSharedGeomDataExtra {
    void* vtable;
    uint8_t unk08[0xa8];
    void* ptr0b0;
};

extern "C" void BSPackedCombinedSharedGeomDataExtra_dtor(BSPackedCombinedSharedGeomDataExtra* self)
{
    void* p = self->ptr0b0;
    self->vtable = &BSPackedCombinedSharedGeomDataExtra_vftable;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    BSPackedCombinedGeomDataExtra_dtor(self);
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_dtor

// @f4 0x142846500  bsshader/BSPackedCombinedGeomDataExtra.cpp:42
namespace ns_BSPackedCombinedGeomDataExtra_lambda_39f59bf9_operator_call {
extern "C" void BSStaticTriShapeDB_DecRef(void* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x78];
    void** unk78;
};

struct Entry {
    void* unk00;
    uint8_t unk08[8];
    uint32_t unk10;
};

extern "C" int BSPackedCombinedGeomDataExtra_lambda_39f59bf9_operator_call(Cls* self, void* apData, uint32_t aShapeIndex)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    if (*(reinterpret_cast<uint8_t*>(vtbl) + 0xa8) != 0) {
        BSStaticTriShapeDB_DecRef(apData);
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    uint64_t idx = static_cast<uint64_t>(aShapeIndex) * 5;
    void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(vtbl2) + 0x78);
    Entry* entry = reinterpret_cast<Entry*>(table[idx]);
    if (entry != nullptr) {
        if (entry->unk00 != nullptr) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(entry);
            entry->unk10 = 0;
        }
        BSTArrayBase_dtor(&entry->unk10);
        BSTAlignedHeapArrayAllocatorBase_dtor(entry);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_39f59bf9_operator_call

// @f4 0x1428465c0  bsshader/BSPackedCombinedGeomDataExtra.cpp:50
namespace ns_BSPackedCombinedGeomDataExtra_lambda_ac2aa2e0_operator_call {
class IRendererResourceManager {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void Notify();  // slot 7
};
extern IRendererResourceManager* IRendererResourceManager_pInstance;
struct Object {
    char pad00[0xa8];
    bool active;  // A8
};

// Calls slot 7 of the service at 0x145c08f08 when the object is active; answers 1.
uint32_t BSPackedCombinedGeomDataExtra_lambda_ac2aa2e0_operator_call(Object** holder)
{
    if ((*holder)->active) {
        IRendererResourceManager_pInstance->Notify();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_ac2aa2e0_operator_call

// @f4 0x142846660  bsshader/BSPackedCombinedGeomDataExtra.cpp:92
struct Data {
    char pad00[0x30];
    int32_t state;   // 30
    char pad34[0x84];
    float weight;    // B8
};
class BSShaderProperty {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture();
    virtual int Kind();  // slot 54
    char pad08[0x50];
    Data* pMaterial;  // 58
};
void BSShaderProperty_SetMaterial(BSShaderProperty* object, Data* data, bool flag);

// For kind 8: runs BSShaderProperty_SetMaterial when the data's state is 0, then sets its weight to 1.
void UpdatePropertyMaterialForColor(BSShaderProperty* object)
{
    if (object->Kind() == 8) {
        if (object->pMaterial->state == 0) {
            BSShaderProperty_SetMaterial(object, object->pMaterial, true);
        }
        object->pMaterial->weight = 1.0f;
    }
}

// @f4 0x142846710  bsshader/BSPackedCombinedGeomDataExtra.cpp:189
namespace ns_BSPackedCombinedGeomDataExtra_lambda_5b59a855_operator_call {
struct MeshStreams {
  const unsigned char *vertices;
  const unsigned short *indices;
};
struct MeshKey {
  const MeshStreams *source;
  unsigned short offset;
};
struct MeshIndexNode {
  MeshKey keys[4];
  MeshIndexNode *children[5];
  int used;
};
struct MeshInsertResult {
  MeshKey key;
  MeshIndexNode *right;
};
struct MeshInsertCount {
  unsigned short *base;
  int count;
};
struct MeshIndex;
extern MeshIndexNode *BSTObjectArenaScrapAlloc_Allocate(MeshIndex *, unsigned);
extern bool BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(MeshIndex *, MeshIndexNode *, int &,
                          MeshInsertResult &, const MeshStreams *const &,
                          const unsigned short *, MeshInsertCount &, bool);
struct MeshIndex {
  void *allocator;
  int size, capacity;
  MeshIndexNode *root;
  MeshIndexNode *freeList;
  MeshIndexNode *allocate() {
    MeshIndexNode *node = freeList;
    if (node)
      freeList = node->children[0];
    else {
      node = BSTObjectArenaScrapAlloc_Allocate(this, 128);
      capacity += 4;
    }
    return node;
  }
};
struct MeshInstances {
  char metadata[0x10];
  unsigned count;
};
struct MeshPart {
  MeshInstances *instances;
  unsigned triangleCount[3], startIndex[3], vertexCount;
};
struct MeshOutput {
  const unsigned *level;
  MeshIndex *index;
  unsigned short *vertexBase;
  unsigned *sourceStride, *destStride;
  bool *interleaved;
  unsigned char **vertexOutput;
  unsigned *attributeOffset;
  unsigned *indexCount;
  unsigned short **indexOutput;
};
unsigned BSPackedCombinedGeomDataExtra_lambda_5b59a855_operator_call(const MeshOutput &out, const MeshStreams *apRendererData,
                       const MeshPart &part) {
  if (part.triangleCount[*out.level] > 0) {
    unsigned short base = 0;
    const unsigned char *vertices = apRendererData->vertices;
    const unsigned short *indices = apRendererData->indices;
    bool added;
    {
      const MeshStreams *key = apRendererData;
      const unsigned short *value = out.vertexBase;
      MeshIndex &index = *out.index;
      if (!index.root) {
        MeshIndexNode *node = index.allocate();
        node->used = 0;
        index.root = node;
        node->children[0] = 0;
      }
      MeshIndexNode *old = index.root;
      int split;
      MeshInsertResult result;
      MeshInsertCount count;
      result.key.source = 0;
      result.key.offset = 0;
      result.right = 0;
      split = 0;
      count.base = &base;
      count.count = 1;
      added =
          BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(&index, old, split, result, key, value, count, true);
      if (split) {
        MeshIndexNode *node = index.allocate();
        node->used = 1;
        node->children[0] = old;
        node->keys[0].source = result.key.source;
        node->keys[0].offset = result.key.offset;
        node->children[1] = result.right;
        index.root = node;
      }
      index.size += count.count;
    }
    bool reused = !added;
    if (!reused)
      base = *out.vertexBase;
    for (unsigned remaining = part.instances->count; remaining; --remaining) {
      unsigned n = part.vertexCount;
      if (!reused) {
        unsigned srcBytes = n * *out.sourceStride,
                 dstBytes = n * *out.destStride;
        if (*out.interleaved) {
          for (unsigned i = 0; i < n; ++i) {
            memcpy_s(*out.vertexOutput + (i * *out.destStride) +
                         *out.attributeOffset,
                     *out.sourceStride, vertices + i * *out.sourceStride,
                     *out.sourceStride);
          }
        } else {
          memcpy_s(*out.vertexOutput, srcBytes, vertices, srcBytes);
        }
        *out.vertexOutput += dstBytes;
        *out.vertexBase += static_cast<unsigned short>(n);
      }
      unsigned count = part.triangleCount[*out.level] * 3;
      *out.indexCount += count;
      unsigned first = part.startIndex[*out.level];
      for (unsigned i = 0; i < count; ++i)
        (*out.indexOutput)[i] =
            static_cast<unsigned short>(indices[first + i] + base);
      *out.indexOutput += count;
      base += static_cast<unsigned short>(n);
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_5b59a855_operator_call

// @f4 0x142846a60  bsshader/BSPackedCombinedGeomDataExtra.cpp:323
namespace ns_BSPackedCombinedGeomDataExtra_lambda_53e3c4f4_operator_call {
struct NiMatrix3 {
  float entry[3][4];
  NiPoint3 Rotate(const NiPoint3 &v) const {
    NiPoint3 r;
    r.x = v.x * entry[0][0] + v.y * entry[1][0] + v.z * entry[2][0];
    r.y = v.x * entry[0][1] + v.y * entry[1][1] + v.z * entry[2][1];
    r.z = v.x * entry[0][2] + v.y * entry[1][2] + v.z * entry[2][2];
    return r;
  }
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiBound {
  NiPoint3 center;
  float radius;
  NiBound &operator=(const NiBound &b) {
    float r = b.radius;
    center = b.center;
    radius = r;
    return *this;
  }
};
struct CombinedElement {
  NiTransform transform;
  NiBound bound;
  float scale;
  char pad[12];
};
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
  CombinedElement *begin() const { return size == 0 ? 0 : (CombinedElement *)data; }
  CombinedElement *end() const {
    return size == 0 ? 0 : (CombinedElement *)data + size;
  }
};
struct Entry {
  ElementArray *elements;
  unsigned counts[6];
  unsigned vertexCount;
  unsigned pad;
};
struct Combined {
  char pad0[0x78];
  Entry *entries;
  char pad1[0x98 - 0x80];
  unsigned vertexTotal;
};
struct Container {
  char pad[0x180];
  char bounds[16];
};

extern void NiBound_Merge(NiBound *self, const NiBound *pBound);
extern unsigned int BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Add(void *self, const NiBound &aValue);
extern void NiPoint3_TransformPoint(const NiPoint3 *self, const NiTransform &aTran,
                          NiPoint3 &aTransformedPoint);

struct FlagArray {
  void *pad;
  char *data;
};
struct Vec4 {
  float x, y, z, w;
};

struct lambda_53e3c4f4cda987fbc02499e096156eee {
  Combined *self;
  unsigned &base;
  FlagArray &done;
  bool &haveBound;
  NiBound &bound;
  Container *&container;
  NiPoint3 *&positions;
  unsigned &offset;
  NiPoint3 *&normals;
  bool &scaleAttr;
  Vec4 *&attr;
  unsigned operator()(void *__formal, unsigned aIndex) const;
};
// src: PC_PDB_2019 0x142846a60
unsigned lambda_53e3c4f4cda987fbc02499e096156eee::operator()(
    void *__formal, unsigned aIndex) const {
  Entry &entry = self->entries[aIndex];
  if (entry.counts[base] > 0 && !done.data[aIndex]) {
    unsigned count = entry.vertexCount;
    for (CombinedElement &element : *entry.elements) {
      CombinedElement *e = &element;
      if (haveBound) {
        NiBound_Merge(&bound, &e->bound);
      } else {
        bound = e->bound;
        haveBound = true;
      }
      if (container)
        BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Add(container->bounds, e->bound);
      float scale = e->scale;
      for (unsigned i = 0; i < count; ++i) {
        NiPoint3 p;
        NiPoint3_TransformPoint(&positions[offset + i], e->transform, p);
        positions[offset + i] = p;
        normals[offset + i] = e->transform.rotate.Rotate(normals[offset + i]);
        normals[self->vertexTotal + offset + i] =
            e->transform.rotate.Rotate(normals[self->vertexTotal + offset + i]);
        normals[offset + 2 * self->vertexTotal + i] =
            e->transform.rotate.Rotate(normals[offset + 2 * self->vertexTotal + i]);
        if (scaleAttr) {
          attr[offset + i].x *= scale;
          attr[offset + i].y *= scale;
          attr[offset + i].z *= scale;
        }
      }
      offset += count;
    }
    done.data[aIndex] = 1;
  }
  return 1;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_53e3c4f4_operator_call

// @f4 0x142846f10  bsshader/BSPackedCombinedGeomDataExtra.cpp:580
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSPackedCombinedGeomDataExtra_lambda_68707ef3_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSStaticTriShapeDB {
public:
  struct CpuBuffer {
    const unsigned char *vertices;
    const unsigned short *indices;
  };
};

struct MeshOffsetsEntry {
  const void *source;
  unsigned short offset;
};
struct MeshIndexNode {
  MeshOffsetsEntry keys[4];
  MeshIndexNode *children[5];
  unsigned used;
};
struct MeshInsertResult {
  MeshOffsetsEntry key;
  MeshIndexNode *right;
};
struct MeshInsertCount {
  unsigned short *base;
  unsigned count;
};
struct MeshIndex;
class ScrapHeap;
// Insertion receives the mesh tree node, split accumulator and previous offset
// by reference or address.
extern bool BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(MeshIndex *, MeshIndexNode *, unsigned &,
                          MeshInsertResult &, const void *const &,
                          const unsigned short &, MeshInsertCount &, bool);
struct MeshIndex : BSTObjectArenaScrapAlloc {
  unsigned size, capacity;
  MeshIndexNode *root;
  MeshIndexNode *freeList;
  MeshIndexNode *allocate() {
    MeshIndexNode *node = freeList;
    if (node)
      freeList = node->children[0];
    else {
      node = static_cast<MeshIndexNode *>(Allocate(128));
      capacity += 4;
    }
    return node;
  }
};

class NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  // The bound keeps both float and integer views of the radius.
  NiBound(const NiBound &bound) : m_kCenter(bound.m_kCenter) {
    m_fRadius = bound.m_fRadius;
    m_iRadiusAsInt = bound.m_iRadiusAsInt;
  }
  NiBound &operator=(const NiBound &bound) {
    float radius = bound.m_fRadius;
    m_kCenter = bound.m_kCenter;
    m_fRadius = radius;
    return *this;
  }
  void Merge(const NiBound *pBound);
};
typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator
    AlignedAllocator;
typedef BSTArray<NiBound, AlignedAllocator> BoundsArray;
class BSFadeNode {
public:
  unsigned char pad000[0x180];
  BoundsArray MergedGeomBounds;
};
extern const void *BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct BoundAllocatorFunctor {
  const void **vtable;
  AlignedAllocator *allocator;
};
class BSPackedCombinedGeomDataExtra {
public:
  struct GeomData {
    NiTransform transform;
    NiBound bound;
    float color;
  };
  struct ShapeData {
    const BSTArray<GeomData, AlignedAllocator> *instances;
    unsigned uiLODTris[3], startIndex[3], uiNumVerts;
  };
};
class BSMergeInstancedTriShape {
public:
  struct ShapeData {
    NiTransform transform;
    float color;
  };
};
struct lambda_68707ef3a63e0fe12189b6cce3aa0a0d {
  unsigned &lodIndex;
  MeshIndex &meshOffsets;
  unsigned short &currentShapeIndex;
  unsigned &vertexSize;
  unsigned char *&pvertexBuffer_current;
  unsigned &bestIndexAlignment;
  unsigned short *&pindexBuffer_current;
  unsigned &totalIndexBeingCopied;
  unsigned short *&pCurrentShapeId;
  unsigned &indexOffset;
  bool &firstBoundToMerge;
  NiBound &mergedObjectBounds;
  BSFadeNode *&apFadeNode;
  BSMergeInstancedTriShape::ShapeData *&pshapeDatas;
  bool &doColor;
  unsigned operator()(const BSStaticTriShapeDB::CpuBuffer *,
                      const BSPackedCombinedGeomDataExtra::ShapeData &) const;
};

// src: PC_PDB_2019 0x142846f10
unsigned lambda_68707ef3a63e0fe12189b6cce3aa0a0d::operator()(
    const BSStaticTriShapeDB::CpuBuffer *apRendererData,
    const BSPackedCombinedGeomDataExtra::ShapeData &arShapeData) const {
  if (arShapeData.uiLODTris[lodIndex] > 0) {
    unsigned short currentIndexOffset = 0;
    const unsigned char *vertices = apRendererData->vertices;
    const unsigned short *indices = apRendererData->indices;
    bool added;
    {
      const void *key = apRendererData;
      const unsigned short &value = currentShapeIndex;
      MeshIndex &index = meshOffsets;
      if (!index.root) {
        MeshIndexNode *node = index.allocate();
        node->used = 0;
        index.root = node;
        node->children[0] = 0;
      }
      MeshIndexNode *old = index.root;
      unsigned split;
      MeshInsertResult result;
      MeshInsertCount count;
      result.key.source = 0;
      result.key.offset = 0;
      result.right = 0;
      split = 0;
      count.base = &currentIndexOffset;
      count.count = 1;
      added =
          BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(&index, old, split, result, key, value, count, true);
      if (split) {
        MeshIndexNode *node = index.allocate();
        node->used = 1;
        node->children[0] = old;
        node->keys[0].source = result.key.source;
        node->keys[0].offset = result.key.offset;
        node->children[1] = result.right;
        index.root = node;
      }
      index.size += count.count;
    }
    bool reused = !added;
    if (!reused)
      currentIndexOffset = currentShapeIndex;

    unsigned numVerts = arShapeData.uiNumVerts;
    if (!reused) {
      unsigned bytes = vertexSize * numVerts;
      memcpy_s(pvertexBuffer_current, bytes, vertices, bytes);
      pvertexBuffer_current += bytes;
      currentShapeIndex += static_cast<unsigned short>(numVerts);
    }
    const BSTArray<BSPackedCombinedGeomDataExtra::GeomData, AlignedAllocator>
        &instances = *arShapeData.instances;
    const unsigned alignment = bestIndexAlignment;
    const unsigned triangles = arShapeData.uiLODTris[lodIndex];
    const unsigned padded = ((triangles - 1) / alignment + 1) * alignment;
    const unsigned indexCount = triangles * 3;
    const unsigned paddedCount = padded * 3;
    for (unsigned i = 0, n = instances.size; i < n; ++i) {
      memset(pindexBuffer_current, 0, paddedCount * sizeof(unsigned short));
      const BSPackedCombinedGeomDataExtra::GeomData &instance =
          static_cast<const BSPackedCombinedGeomDataExtra::GeomData *>(
              instances.pBuffer)[i];
      totalIndexBeingCopied += indexCount;
      unsigned bytes = indexCount * 2;
      memcpy_s(pindexBuffer_current, bytes,
               indices + arShapeData.startIndex[lodIndex], bytes);
      for (unsigned j = 0; j < indexCount; ++j)
        pindexBuffer_current[j] += currentIndexOffset;
      pindexBuffer_current += paddedCount;
      for (unsigned j = 0; j < padded / bestIndexAlignment; ++j) {
        *pCurrentShapeId = static_cast<unsigned short>(indexOffset);
        ++pCurrentShapeId;
      }
      if (!firstBoundToMerge) {
        mergedObjectBounds.Merge(&instance.bound);
      } else {
        mergedObjectBounds = instance.bound;
        firstBoundToMerge = false;
      }
      if (apFadeNode) {
        BoundsArray &bounds = apFadeNode->MergedGeomBounds;
        unsigned slot;
        {
          BoundAllocatorFunctor functor = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, &bounds};
          slot = bounds.AddUninitialized(
              reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(
                  functor),
              bounds.iAllocSize, sizeof(NiBound));
          functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable; // Restore the base allocator functor
                                          // on destruction.
        }
        if (slot != ~0u)
          new (static_cast<NiBound *>(bounds.pBuffer) + slot)
              NiBound(instance.bound);
      }
      NiTransform &dest = pshapeDatas[indexOffset].transform;
      for (unsigned row = 0; row < 3; ++row) {
        const NiPoint4::NiPoint4Struct &entry =
            instance.transform.m_Rotate.m_pEntry[row].v;
        NiPoint4::NiPoint4Struct &target = dest.m_Rotate.m_pEntry[row].v;
        float w = entry.w;
        float z = entry.z;
        float y = entry.y;
        target.x = entry.x;
        target.y = y;
        target.z = z;
        target.w = w;
      }
      dest.m_Translate = instance.transform.m_Translate;
      dest.m_fScale = instance.transform.m_fScale;
      if (doColor)
        pshapeDatas[indexOffset].color = instance.color;
      else
        pshapeDatas[indexOffset].color = 1.0f;
      ++indexOffset;
    }
  }
  return 1;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_68707ef3_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1428473d0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1361
namespace ns_CreateNS_BSPackedCombinedGeomDataExtra_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPackedCombinedGeomDataExtra_CreateObject();

void CreateNS_BSPackedCombinedGeomDataExtra_Create(void)
{
    BSPackedCombinedGeomDataExtra_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSPackedCombinedGeomDataExtra_Create

// @f4 0x1428473f0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1385
namespace ns_BSPackedCombinedGeomDataExtra_lambda_af23bc16_operator_call {
struct NiBinaryStream {
  virtual ~NiBinaryStream();
  virtual bool good() const;
  virtual void seek(int);
  virtual size_t tell() const;
  virtual void info(void *);
  virtual size_t readBytes(void *, size_t);
  virtual size_t writeBytes(const void *, size_t);
  template <class T> void writeArray(const T *data, unsigned count) {
    write(data, static_cast<unsigned>(count * sizeof(T)));
  }
  size_t position;
  void write(const void *data, unsigned bytes) {
    position += writeBytes(data, bytes);
  }
};
struct NiStream {
  char streamState[0x3a0];
  NiBinaryStream *output;
};
struct GeometryWriter {
  NiStream *stream;
  template <class T> void write(const T &v) {
    stream->output->write(&v, sizeof(T));
  }
};
struct MeshTransform {
  float matrix[12], position[3], scale;
  void NiTransform_SaveBinary(NiStream *);
};
struct MeshBound {
  float center[3], radius;
  void NiBound_SaveBinary(NiStream *);
};
struct __declspec(align(16)) MeshPart {
  MeshTransform transform;
  MeshBound bound;
  unsigned id;
};
struct MeshParts : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  MeshPart *begin() const {
    return empty() ? 0 : static_cast<MeshPart *>(data);
  }
  MeshPart *end() const {
    return empty() ? 0 : static_cast<MeshPart *>(data) + size;
  }
};
struct MeshLevels {
  MeshParts *parts;
  unsigned triangles[3], offsets[3], vertexCount;
};
struct GeometryData {
  unsigned __int64 desc;
  unsigned stride() const { return unsigned((desc << 2) & 0x3c); }
};
struct MeshView {
  void *buffer;
  char resourceState[24];
  unsigned indexOffset;
  char *vertices;
  const unsigned short *indices;
  const unsigned short *indexData() const {
    return buffer ? reinterpret_cast<const unsigned short *>(vertices +
                                                             indexOffset)
                  : indices;
  }
};
struct GeometryBufferAccess {
  MeshView *BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(GeometryData *, bool);
  void BSGraphics_Renderer_ReleaseTriShapeDataAccess(MeshView *);
};
extern GeometryBufferAccess BSGraphics_gRenderer;
unsigned BSPackedCombinedGeomDataExtra_lambda_af23bc16_operator_call(GeometryWriter *writer, GeometryData *apData,
                       const MeshLevels *levels) {
  unsigned total = 0;
  writer->write(levels->vertexCount);
  unsigned levelCount = 3;
  writer->write(levelCount);
  for (unsigned i = 0; i < 3; ++i) {
    writer->write(levels->triangles[i]);
    total += levels->triangles[i];
    writer->write(levels->offsets[i]);
  }
  unsigned parts = levels->parts->size;
  writer->write(parts);
  for (MeshPart &part : *levels->parts) {
    writer->write(part.id);
    part.transform.NiTransform_SaveBinary(writer->stream);
    part.bound.NiBound_SaveBinary(writer->stream);
  }
  writer->write(apData->desc);
  unsigned vertexBytes = apData->stride() * levels->vertexCount;
  unsigned indexBytes = total * 3 * sizeof(unsigned short);
  MeshView *view = BSGraphics_gRenderer.BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(apData, true);
  writer->stream->output->write(view->vertices, vertexBytes);
  writer->stream->output->writeArray(
      view->indexData(),
      static_cast<unsigned>(indexBytes / sizeof(unsigned short)));
  BSGraphics_gRenderer.BSGraphics_Renderer_ReleaseTriShapeDataAccess(view);
  return BSContainer::Continue;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_af23bc16_operator_call

// @f4 0x142847650  bsshader/BSPackedCombinedGeomDataExtra.cpp:1604
namespace ns_BSPackedCombinedGeomDataExtra_lambda_ca936b57_operator_call {
struct Inner {
    uint8_t unknown000[0xb0];
    void** unknown0b0;
};

struct Object {
    void* unknown000;
    uint8_t* unknown008;
    Inner* unknown010;
    uint32_t* unknown018;
};

struct Request {
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint8_t unknown014[0xc];
    uint32_t unknown020;
};

bool BSStaticTriShapeDB_Builder_AddShape_BSGraphics(void* object, void* context, uint32_t value, uint32_t count, void** element);

bool BSPackedCombinedGeomDataExtra_lambda_ca936b57_operator_call(Object* object, void* apShape, const Request* arData)
{
    uint32_t total = arData->unknown010 + arData->unknown00c + arData->unknown008;
    *object->unknown008 = BSStaticTriShapeDB_Builder_AddShape_BSGraphics(object->unknown000, apShape, arData->unknown020,
        total * 3, &object->unknown010->unknown0b0[*object->unknown018]);
    ++*object->unknown018;
    return *object->unknown008 != 0;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_ca936b57_operator_call

// @f4 0x1428476c0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1637
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPackedCombinedSharedGeomDataExtra_CreateObject();

void CreateNS_BSPackedCombinedSharedGeomDataExtra_Create(void)
{
    BSPackedCombinedSharedGeomDataExtra_CreateObject();
    return;
}

// @f4 0x1428476f0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1687
namespace ns_BSPackedCombinedGeomDataExtra_lambda_77732676_operator_call {
struct NiBinaryStream {
    virtual void slot_00();
    virtual void slot_08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* source, uint64_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct SaveContext {
    uint64_t m_options;
    char field_08[0x398];
    NiBinaryStream* stream;

    void Write(const void* source, uint64_t size) {
        NiBinaryStream* output = stream;
        output->m_uiAbsoluteCurrentPos += output->Write(source, size);
    }
};

struct Owner {
    uint64_t field_00;
    SaveContext* context;
};

struct ElementTail {
    uint64_t field_00;
    uint64_t field_08;
};

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    ElementTail tail;
    uint32_t value;
    uint32_t field_54;
    uint64_t field_58;
};

struct ElementArray {
    Element* data;
    uint32_t capacity;
    uint32_t field_0c;
    uint32_t size;

    bool empty() { return size == 0; }
    Element* begin() { return empty() ? 0 : data; }
    Element* end() { return empty() ? 0 : data + size; }
};

struct Record {
    ElementArray* elements;
    float first[3];
    float second[3];
    uint32_t field_20;
};

void NiTransform_SaveBinary(Element* element, SaveContext* context);
void NiBound_SaveBinary(ElementTail* tail, SaveContext* context);

// src: reasoned name (the PDB's <lambda_77732676595522dbe41a97ff2e1c5df2>::operator() in BSShader/BSPackedCombinedGeomDataExtra.cpp, which saves one combined-geometry record: level count, bounds axes, elements) 0x1428476f0
int SaveCombinedGeomRecord(Owner* owner, uint64_t* apData, Record* arData) {
    Record* r = arData;
    owner->context->Write(&r->field_20, 4);
    uint32_t uilevels = 3;
    owner->context->Write(&uilevels, 4);
    for (int i = 0; i != 3; ++i) {
        owner->context->Write(&r->first[i], 4);
        owner->context->Write(&r->second[i], 4);
    }
    uint32_t count = r->elements->size;
    owner->context->Write(&count, 4);
    ElementArray* elements = r->elements;
    Element* end = 0;
    Element* begin = end;
    uint64_t size = elements->size;
    if ((uint32_t)size != 0) {
        begin = elements->data;
        end = begin + size;
    }
    for (Element* element = begin; element != end; ++element) {
        owner->context->Write(&element->value, 4);
        NiTransform_SaveBinary(element, owner->context);
        NiBound_SaveBinary(&element->tail, owner->context);
    }
    uint64_t* h = apData;
    owner->context->Write(h, 8);
    return BSContainer::Continue;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_77732676_operator_call

// @f4 0x1428478a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSPackedCombinedGeomDataExtra_lambda_b6ed31fc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BSPackedCombinedGeomDataExtra_lambda_b6ed31fc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_b6ed31fc_operator_call

// @f4 0x142847920  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSPackedCombinedGeomDataExtra_lambda_2954bf3f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSPackedCombinedGeomDataExtra_lambda_2954bf3f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_2954bf3f_operator_call

// @f4 0x1428479b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPackedCombinedGeomDataExtra_lambda_fe896b46_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSPackedCombinedGeomDataExtra_lambda_fe896b46_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_fe896b46_operator_call

// @f4 0x1428479d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPackedCombinedGeomDataExtra_lambda_fe896b46_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSPackedCombinedGeomDataExtra_lambda_fe896b46_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_fe896b46_helper_func_cdecl

// @f4 0x142847a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPackedCombinedGeomDataExtra_lambda_d3d942f2_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSPackedCombinedGeomDataExtra_lambda_d3d942f2_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_d3d942f2_operator_call

// @f4 0x142847a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPackedCombinedGeomDataExtra_lambda_d3d942f2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSPackedCombinedGeomDataExtra_lambda_d3d942f2_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_d3d942f2_helper_func_cdecl

// @f4 0x142847b80  bsshader/BSPackedCombinedGeomDataExtra.h:127
namespace ns_BSPackedCombinedGeomDataExtra_lambda_992ea5f0_operator_call {
typedef uint64_t code_t(...);

uint8_t BSStaticTriShapeDB_Builder_AddShape_BSGraphics(int64_t a1, int64_t* a2, int a3, int a4, uint64_t a5);

bool BSPackedCombinedGeomDataExtra_lambda_992ea5f0_operator_call(int64_t* self, uint64_t apShape, int64_t aShapeDataIndex)
{
    int64_t shapeData;
    uint8_t accepted;
    uint64_t* context;
    uint32_t shapeSum;
    uint64_t extra;

    shapeData = *(int64_t *)(*self + 0x78) + (0xffffffff & aShapeDataIndex) * 0x28;
    context = (uint64_t *)self[1];
    shapeSum = *(int *)(shapeData + 0x10) + *(int *)(shapeData + 0xcu) + *(int32_t *)(8 + shapeData);
    extra = *(uint64_t *)(*(uint64_t *)((uint8_t*)context + 0x10) + 0xb0) + (int64_t)*(unsigned int *)context[3u] * 8;
    accepted = BSStaticTriShapeDB_Builder_AddShape_BSGraphics(*context, (int64_t *)(apShape), *(uint32_t *)(shapeData + 0x20), shapeSum * 3, extra);
    *(uint8_t *)context[1] = accepted;
    *(int *)context[3] = *(int32_t *)context[3] + 1;
    return *(char *)context[1] != '\0';
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_lambda_992ea5f0_operator_call

// @f4 0x142847c40  bscore/BSScrapArray.inl:62
namespace ns_BSScrapArray_bool_ctor_BSPackedCombinedGeomDataExtra {
void BSTArray_bool_BSScrapArrayAllocator_ctor_BSPackedCombinedGeomDataExtra(void* apThis);

void* BSScrapArray_bool_ctor_BSPackedCombinedGeomDataExtra(void* apThis)
{
	BSTArray_bool_BSScrapArrayAllocator_ctor_BSPackedCombinedGeomDataExtra(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_bool_ctor_BSPackedCombinedGeomDataExtra

// @f4 0x142847c60  bscore/BSTArray.inl:89
namespace ns_BSTArray_bool_BSScrapArrayAllocator_ctor_BSPackedCombinedGeomDataExtra {
struct Object;
struct Localm18;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_ctor(void*);
unsigned char BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);
void BSTArray_bool_BSScrapArrayAllocator_AddN(Object*, void*, unsigned int);

Object* BSTArray_bool_BSScrapArrayAllocator_ctor_BSPackedCombinedGeomDataExtra(Object* apThis, unsigned int aiReserveSize, unsigned int aiInitialSize, unsigned char aP0)
{
	Localm18 kLocalm18;
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	BSTArrayBase_ctor(&apThis->k18);
	kLocalm18.p8 = apThis;
	kLocalm18.pVtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
	unsigned char initialReserve = BSTArrayBase_InitialReserve(&apThis->k18, &kLocalm18, (unsigned int)aiReserveSize, 1);
	if ((unsigned char)initialReserve)
	{
	BSTArray_bool_BSScrapArrayAllocator_AddN(apThis, &aP0, (unsigned int)aiInitialSize);
	}
	return apThis;
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_ctor_BSPackedCombinedGeomDataExtra

// @f4 0x142847cf0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSPackedCombinedGeomDataExtra: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSPackedCombinedGeomDataExtra(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x142847d10  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}

// @f4 0x142847d30  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSGraphics_TriShape_BSPackedCombinedGeomDataExtra: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSGraphics_TriShape_BSPackedCombinedGeomDataExtra(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x142847d50  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSGraphics_TriShape_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSGraphics_TriShape_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSGraphics_TriShape_BSIntToType

// @f4 0x142847e40  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_NiBound {
class NiBound {
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
public:
    NiBound(const NiBound& rhs) : m_kCenter(rhs.m_kCenter), m_fRadius(rhs.m_fRadius) {
        m_iRadiusAsInt = rhs.m_iRadiusAsInt;
    }
};

template<unsigned Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    protected:
        void* data;
        unsigned capacity;
    };
};
template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

typedef BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> BoundArray;

template<> template<>
// src: PC_PDB_2019 0x142847e40
void BoundArray::ConstructItems<const NiBound&>(unsigned aiStartIndex, unsigned aiCount, const NiBound& aP0) {
    NiBound* next = static_cast<NiBound*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiBound(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_NiBound

// @f4 0x142847fd0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_113c176a {
struct HashEntry {
    uint64_t key;
    uint32_t value;
    uint32_t pad0C;
    HashEntry* next;
};

struct HashIterator {
    typedef HashEntry Entry;

    HashIterator(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    HashIterator& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }

    Entry* current;
    Entry* end;
};

struct HashTable {
    typedef HashEntry Entry;
    typedef HashIterator Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct BSPackedCombinedGeomDataExtra {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t DataMap_pTerminator;
    uint64_t unk38;
    uint64_t DataMap_pTable;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t SrcDataMap_pTerminator;
    uint64_t unk68;
    uint64_t SrcDataMap_pTable;
    Record* ShapeDataA_pBuffer;
};

struct VisitContext {
    BSPackedCombinedGeomDataExtra* owner;
    void* target;
};

int BSPackedCombinedGeomDataExtra_lambda_77732676_operator_call(void* target, uint64_t key, Record* record);

// Hands every occupied entry's record to the target until it stops returning 1.
void BSTScatterTableBase_ForEachImpl_lambda_113c176a(HashTable* table, VisitContext* aFunctor)
{
    HashTable::Iterator it = table->begin();
    HashEntry* last = table->end();
    int result = 1;
    for (; it != last && result == 1; ++it) {
        uint64_t key = it.current->key;
        Record* records = aFunctor->owner->ShapeDataA_pBuffer;
        result = BSPackedCombinedGeomDataExtra_lambda_77732676_operator_call(aFunctor->target, key, &records[it.current->value]);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_113c176a

// @f4 0x142848080  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4b97420e {
struct Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Elem40 {
    uint8_t raw[0x28];
};

struct Holder {
    uint8_t pad00[0x78];
    Elem40* arr;
};

struct Visitor {
    Holder* holder;
    void* ctx;
};

extern "C" uint32_t __fastcall BSPackedCombinedGeomDataExtra_lambda_68707ef3_operator_call(void* ctx, uint64_t key, Elem40* elem);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: reasoned name
void Traverse(Table* table, Visitor* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        Elem40* arr = aFunctor->holder->arr;
        uint64_t k = it.cur->key;
        cont = BSPackedCombinedGeomDataExtra_lambda_68707ef3_operator_call(aFunctor->ctx, k, arr + it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4b97420e

// @f4 0x142848130  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_53e3c4f4 {
uint32_t BSPackedCombinedGeomDataExtra_lambda_53e3c4f4_operator_call(Visitor* visitor, void* key, uint32_t value);

// One slot of the map: the key, its value and the chain link, which is null while the slot is free.
struct MapEntry {
    void* key;
    uint32_t value;
    MapEntry* next;
};

// Walks the used slots of a map.
struct MapIterator {
    MapIterator() : entry(0), end(0) {}

    void SkipFree()
    {
        while (IsFree()) {
            ++entry;
        }
    }

    // Whether the iterator stands on a slot that holds nothing.
    bool IsFree() const { return entry < end && !entry->next; }

    MapIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
        return *this;
    }

    MapEntry* entry;
    MapEntry* end;
};

// Scatter table from pointers to numbers.  src: modding community (BSTScatterTable layout)
struct PointerMap {
    void BSTScatterTableBase_ForEachImpl_lambda_53e3c4f4(Visitor* visitor);

    MapIterator begin()
    {
        MapIterator it;
        if (entries) {
            it.entry = entries;
            it.end = entries + capacity;
            it.SkipFree();
        }
        return it;
    }

    MapEntry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    MapEntry* sentinel;
    uint64_t unk18;
    MapEntry* entries;
};

// Passes every key and value of the map to the visitor until it answers something other than 1 (go on).
void PointerMap::BSTScatterTableBase_ForEachImpl_lambda_53e3c4f4(Visitor* aFunctor)
{
    MapIterator it = begin();
    MapEntry* last = end();
    uint32_t result = 1;
    for (; it.entry != last && result == 1; ++it) {
        result = BSPackedCombinedGeomDataExtra_lambda_53e3c4f4_operator_call(aFunctor, it.entry->key, it.entry->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_53e3c4f4

// @f4 0x1428481d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_989cd099 {
// BSTScatterTableBase_ForEachImpl_lambda_989cd099 - name unknown (accepted placeholder, Q9).
// Iterates a sparse table of entries, invoking the callback for each occupied one.

extern "C" int BSPackedCombinedGeomDataExtra_lambda_af23bc16_operator_call(void* a, void* b, uint64_t c);

struct Entry {
    uint64_t object;
    uint32_t index;
    uint32_t unk0c;
    uint64_t handle;
};

struct Table {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

struct Context {
    void* provider;
    void* sink;
};

void BSTScatterTableBase_ForEachImpl_lambda_989cd099(Table* table, Context* aFunctor)
{
    Entry* begin = table->entries;
    Entry* it = nullptr;
    Entry* scanEnd = nullptr;
    if (begin)
    {
        it = begin;
        scanEnd = begin + table->count;
        while (it < scanEnd && (it->handle == 0 ? (++it, true) : false))
        {
        }
    }

    Entry* loopEnd = nullptr;
    if (begin)
        loopEnd = begin + table->count;

    int keepGoing = 1;
    if (it == loopEnd)
        goto finished;

process:
    if (keepGoing != 1)
        goto finished;
    {
        uint64_t object = it->object;
        uint64_t base = *(uint64_t*)((char*)aFunctor->provider + 0x78);
        keepGoing = BSPackedCombinedGeomDataExtra_lambda_af23bc16_operator_call(aFunctor->sink, (void*)object, base + (uint64_t)it->index * 40);
    }

    do
    {
        ++it;
    } while (it < scanEnd && it->handle == 0);

    if (it != loopEnd)
        goto process;

finished:
    ;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_989cd099

// @f4 0x142848280  bscore/BSTScatterTable.h:1505
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_992ea5f0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x142848280 (the BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,
 // unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,
 // BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *,unsigned int,
 // BSTScatterTableDefaultKVStorage> >,8> >::ForEachImpl<<lambda_992ea5f00aaa6c4eeb0101bc7f108112> >
 // instantiation, written under ForEachImpl; the aFunctor parameter name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, bases and layouts of
// the stand-in types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSGraphics
{
    class TriShape;
}


// src: PDB 1.10.155 (class template over the kit's allocator and base: the index operators with their parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
    T& operator[](unsigned int aiIndex) { return this->QBuffer()[aiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (class, nested struct ShapeData and struct GeomData, the members used, at their offsets,
// and the size, 0xb0; the other ranges are gaps named by their offset)
class BSPackedCombinedGeomDataExtra
{
public:
    struct GeomData;
    struct ShapeData
    {
        GeomData* pGeomDataA;      // 00
        unsigned int uiPrims[3];   // 08
        unsigned int uiOffsets[3]; // 14
        unsigned int uiVerts;      // 20
    };

    uint8_t unknown000[0x78];
    BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator> ShapeDataA; // 78
    unsigned __int64 uiVertexDesc;                                                        // 90
    unsigned int uiTotalVerts;                                                            // 98
    unsigned int uiTotalPrims;                                                            // 9c
    float fExtraLeafAnimDatas[2];                                                         // a0
    bool bOwnShapeData;                                                                   // a8
};

// src: PDB 1.10.155 (namespace-scope class, the nested struct ShapeID and the nested class Builder with
// AddShape and its parameters, the size, 0x90)
class BSStaticTriShapeDB
{
public:
    struct ShapeID
    {
        unsigned int FileID; // 00
        unsigned int Offset; // 04
    };

    class Builder
    {
    public:
        bool AddShape(BSGraphics::TriShape* apShape, unsigned int aTotalVertexes, unsigned int aTotalIndexes,
                      ShapeID& aOutID);

        uint8_t unknown000[0x90];
    };
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0xb8)
class BSPackedCombinedSharedGeomDataExtra : public BSPackedCombinedGeomDataExtra
{
public:
    BSStaticTriShapeDB::ShapeID* pGeomDataIDA; // b0
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0xa8)
class BSPackedSharedGeometryBuilder : public BSStaticTriShapeDB::Builder
{
public:
    uint8_t unknown090[0x10];
    bool bAnyFailure; // a0
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of BSPackedSharedGeometryBuilder::Build, at namespace scope; its call operator runs inside
// the ForEachImpl instance below.
// src: PDB 1.10.155 (the captured members and their kinds, the constructor with its parameters, the call
// operator with its parameters, the size, 0x20)
class lambda_ca936b5738360cb17933ef7de376444a
{
public:
    lambda_ca936b5738360cb17933ef7de376444a(BSPackedSharedGeometryBuilder* _This, bool& _Bsuccess,
                                             BSPackedCombinedSharedGeomDataExtra& _AExtra, unsigned int& _OffsetIndex)
        : __this(_This), bsuccess(_Bsuccess), aExtra(_AExtra), offsetIndex(_OffsetIndex)
    {
    }

    BSContainer::ForEachResult operator()(BSGraphics::TriShape* apShape,
                                          const BSPackedCombinedGeomDataExtra::ShapeData& arData) const
    {
        // Q14: the summed prims count, kept for the bytes (the PDB lists no such local)
        unsigned int aTotalPrims = arData.uiPrims[0] + arData.uiPrims[1] + arData.uiPrims[2];
        bsuccess = __this->AddShape(apShape, arData.uiVerts, aTotalPrims * 3,
                                     aExtra.pGeomDataIDA[offsetIndex]);
        ++offsetIndex;
        return bsuccess ? BSContainer::Continue : BSContainer::Stop;
    }

    BSPackedSharedGeometryBuilder* __this;                            // 00
    bool& bsuccess;                                                   // 08
    BSPackedCombinedSharedGeomDataExtra& aExtra;                      // 10
    unsigned int& offsetIndex;                                        // 18
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of BSPackedCombinedGeomDataExtra::ForEachSrcShape, at namespace scope; its call operator
// runs inside the ForEachImpl instance below.
// src: PDB 1.10.155 (the captured members and their kinds, the constructor with its parameters, the call
// operator with its parameters, the size, 0x10)
class lambda_992ea5f00aaa6c4eeb0101bc7f108112
{
public:
    lambda_992ea5f00aaa6c4eeb0101bc7f108112(const BSPackedCombinedGeomDataExtra* _This,
                                            const lambda_ca936b5738360cb17933ef7de376444a& _AFunctor)
        : __this(_This), aFunctor(_AFunctor)
    {
    }

    BSContainer::ForEachResult operator()(BSGraphics::TriShape* apShape, unsigned int aShapeDataIndex) const
    {
        return aFunctor(apShape, __this->ShapeDataA[aShapeDataIndex]);
    }

    const BSPackedCombinedGeomDataExtra* __this;                       // 00
    const lambda_ca936b5738360cb17933ef7de376444a& aFunctor;           // 08
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};


// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<BSGraphics::TriShape*, unsigned int, BSTScatterTableDefaultKVStorage> SrcShapeEntry;
typedef BSTScatterTableTraits<BSGraphics::TriShape*, unsigned int, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape*>,
                              BSTScatterTableHeapAllocator<SrcShapeEntry>, 8>
    SrcShapeTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    // BSTScatterTableBase<...>::ForEachImpl over BSPackedCombinedGeomDataExtra::ForEachSrcShape's lambda
    // (src: PDB 1.10.155): the one instance this unit defines; it is written under its FUN_ name.
    void ForEachImpl(const lambda_992ea5f00aaa6c4eeb0101bc7f108112& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::ForEachImpl(const lambda_992ea5f00aaa6c4eeb0101bc7f108112& aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}

template void BSTScatterTableBase<SrcShapeTraits>::ForEachImpl(const lambda_992ea5f00aaa6c4eeb0101bc7f108112& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_992ea5f0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1428483a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d13fd16f {
struct Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Elem40 {
    uint8_t raw[0x28];
};

struct Holder {
    uint8_t pad00[0x78];
    Elem40* arr;
};

struct Visitor {
    Holder* holder;
    void* ctx;
};

extern "C" uint32_t __fastcall BSPackedCombinedGeomDataExtra_lambda_5b59a855_operator_call(void* ctx, uint64_t key, Elem40* elem);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: reasoned name
void Traverse(Table* table, Visitor* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        Elem40* arr = aFunctor->holder->arr;
        uint64_t k = it.cur->key;
        cont = BSPackedCombinedGeomDataExtra_lambda_5b59a855_operator_call(aFunctor->ctx, k, arr + it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d13fd16f

// @f4 0x142848450  bsshader/BSPackedCombinedGeomDataExtra.h:116
namespace ns_BSPackedCombinedGeomDataExtra_ForEachShape_lambda_5b59a855 {
struct Pair {
    void* object;
    void* argument;
};
struct BSPackedCombinedGeomDataExtra {
    char pad00[0x20];
    char member[1];  // 20
};
void* BSTScatterTableBase_ForEachImpl_lambda_d13fd16f(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_d13fd16f on the member at +0x20 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachShape_lambda_5b59a855(BSPackedCombinedGeomDataExtra* object, void* aFunctor)
{
    Pair pair;
    pair.object = object;
    pair.argument = aFunctor;
    return BSTScatterTableBase_ForEachImpl_lambda_d13fd16f(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachShape_lambda_5b59a855

// @f4 0x142848480  bsshader/BSPackedCombinedGeomDataExtra.h:116
namespace ns_BSPackedCombinedGeomDataExtra_ForEachShape_lambda_68707ef3 {
struct Pair {
    void* object;
    void* argument;
};
struct BSPackedCombinedGeomDataExtra {
    char pad00[0x20];
    char member[1];  // 20
};
void* BSTScatterTableBase_ForEachImpl_lambda_4b97420e(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_4b97420e on the member at +0x20 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachShape_lambda_68707ef3(BSPackedCombinedGeomDataExtra* object, void* aFunctor)
{
    Pair pair;
    pair.object = object;
    pair.argument = aFunctor;
    return BSTScatterTableBase_ForEachImpl_lambda_4b97420e(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachShape_lambda_68707ef3

// @f4 0x1428484b0  bsshader/BSPackedCombinedGeomDataExtra.h:121
namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_77732676 {
struct Pair {
    void* object;
    void* argument;
};
struct BSPackedCombinedGeomDataExtra {
    char pad00[0x50];
    char member[1];  // 50
};
void* BSTScatterTableBase_ForEachImpl_lambda_113c176a(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_113c176a on the member at +0x50 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_77732676(BSPackedCombinedGeomDataExtra* object, void* aFunctor)
{
    Pair pair;
    pair.object = object;
    pair.argument = aFunctor;
    return BSTScatterTableBase_ForEachImpl_lambda_113c176a(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_77732676

// @f4 0x1428484e0  bsshader/BSPackedCombinedGeomDataExtra.h:121
namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_af23bc16 {
struct Pair {
    void* object;
    void* argument;
};
struct BSPackedCombinedGeomDataExtra {
    char pad00[0x50];
    char member[1];  // 50
};
void* BSTScatterTableBase_ForEachImpl_lambda_989cd099(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_989cd099 on the member at +0x50 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_af23bc16(BSPackedCombinedGeomDataExtra* object, void* aFunctor)
{
    Pair pair;
    pair.object = object;
    pair.argument = aFunctor;
    return BSTScatterTableBase_ForEachImpl_lambda_989cd099(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_af23bc16

// @f4 0x142848510  bsshader/BSPackedCombinedGeomDataExtra.h:121
namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_ca936b57 {
struct Pair {
    void* object;
    void* argument;
};
struct BSPackedCombinedGeomDataExtra {
    char pad00[0x50];
    char member[1];  // 50
};
void* BSTScatterTableBase_ForEachImpl_lambda_992ea5f0(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_992ea5f0 on the member at +0x50 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_ca936b57(BSPackedCombinedGeomDataExtra* object, void* aFunctor)
{
    Pair pair;
    pair.object = object;
    pair.argument = aFunctor;
    return BSTScatterTableBase_ForEachImpl_lambda_992ea5f0(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_ca936b57

// @f4 0x142848540  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGraphics_TriShape_BSPackedCombinedGeomDataExtra {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGraphics_TriShape_BSPackedCombinedGeomDataExtra(Table* table, TableEntry* apTable, uint32_t auiHashValue, void** aKey, uint32_t* aValue)
{
    TableEntry* found = 0;
    if (apTable) {
        TableEntry* node = &apTable[(table->size - 1) & auiHashValue];
        if (node && node->next) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *aValue = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGraphics_TriShape_BSPackedCombinedGeomDataExtra

// @f4 0x1428485b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_39f59bf9 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    void* key;                      // 0x00
    uint32_t value;                 // 0x08
    uint32_t Flags;
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner;

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSPackedCombinedGeomDataExtra_lambda_39f59bf9_operator_call(EntryOwner* owner, void* key, uint32_t value);
void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_lambda_39f59bf9(HashMap* map, EntryOwner* aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSPackedCombinedGeomDataExtra_lambda_39f59bf9_operator_call(aFunctor, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            entry = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_39f59bf9

// @f4 0x142848670  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_ac2aa2e0 {
// src: reasoned name unknown; kept as the placeholder (BSTScatterTableBase<...TriShape*, unsigned int...>::KillTable).
// Empties a TriShape -> id table, releasing each key through the renderer when the owner asks for it, and frees
// the storage when requested.

namespace BSGraphics
{
    class TriShape;
}

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend struct Table;
};

extern MemoryManager MemoryManager_Instance_cbuffer;   // the engine memory manager
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation state

class IRendererResourceManager
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void ReleaseTriShape(BSGraphics::TriShape* apShape);
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;


// The KillTable functor (a lambda capturing its owner).
struct Killer
{
    void operator()(BSGraphics::TriShape* apKey, unsigned int) const
    {
        if (pOwner->bOwnShapeData)
            IRendererResourceManager_pInstance->ReleaseTriShape(apKey);
    }

    BSPackedCombinedGeomDataExtra* pOwner;
};

struct Entry
{
    BSGraphics::TriShape* key;
    unsigned int value;
    Entry* pNext;
};

struct Table
{
    static void Free(void* apMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
    }

    void BSTScatterTableBase_KillTable_lambda_ac2aa2e0(Killer& aFunctor, bool abFreeMemory);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* unk10;
    Entry* pSentinel;
    Entry* pTable;
};

void Table::BSTScatterTableBase_KillTable_lambda_ac2aa2e0(Killer& aFunctor, bool abFreeMemory)
{
    Entry* entry = pTable;
    if (entry)
    {
        uint32_t remaining = uiSize;
        while (remaining)
        {
            --remaining;
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            Free(pTable);
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_ac2aa2e0

// @f4 0x142848740  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSStaticTriShapeDB(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSStaticTriShapeDB(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_NoOpPreviousValueFunctor

// @f4 0x1428488b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSGraphics_TriShape_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TriShape(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSGraphics_TriShape_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TriShape(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSGraphics_TriShape_NoOpPreviousValueFunctor

// @f4 0x142848a20  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSStaticTriShapeDB_CpuBuffer_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSStaticTriShapeDB(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSStaticTriShapeDB_CpuBuffer_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSStaticTriShapeDB(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSStaticTriShapeDB_CpuBuffer_uint_BSTScatterTableKernel

// @f4 0x142848ab0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSGraphics_TriShape_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TriShape(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSGraphics_TriShape_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSGraphics_TriShape_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSGraphics_TriShape_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TriShape(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSGraphics_TriShape_uint_BSTScatterTableKernel

// @f4 0x142848b50  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSPackedCombinedGeomDataExtra_GeomData_BSTAlignedHeapArrayAllocator_16_Allocator_uint {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayFor60ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, aiReserveSize, 0x60);
    return fields;
}
}   // namespace ns_BSTArray_ctor_BSPackedCombinedGeomDataExtra_GeomData_BSTAlignedHeapArrayAllocator_16_Allocator_uint

// @f4 0x142848bb0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSPackedCombinedGeomDataExtra {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_GeomData(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSPackedCombinedGeomDataExtra

// @f4 0x142848d40  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_GeomData {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_GeomData(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_GeomData

// @f4 0x142848f40
namespace ns_BSTArray_scalar_deleting_dtor_BSPackedCombinedGeomDataExtra {
// The block of a BSTArray whose allocator is not identified yet (its free and destructor are 0x141b11720 / 0x141b11790).
struct PooledArrayAllocator {
    void* data;
    uint32_t capacity;
};

// A heap-allocated BSTArray owned through the global pool (twin of 0x140831990 with another allocator type).
struct PooledArray {
    PooledArrayAllocator allocator;
    BSTArrayBase count;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(PooledArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTAlignedHeapArrayAllocatorBase_dtor(PooledArrayAllocator* allocator);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: reasoned name (scalar deleting destructor of a pooled array)
PooledArray* DestroyPooledArray(PooledArray* array, uint32_t flags)
{
    if (array->allocator.data) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(&array->allocator);
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTAlignedHeapArrayAllocatorBase_dtor(&array->allocator);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, array, 0);
    }
    return array;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_BSPackedCombinedGeomDataExtra

// @f4 0x142848fc0
namespace ns_BSPackedCombinedSharedGeomDataExtra_scalar_deleting_dtor {
extern const unsigned char BSPackedCombinedSharedGeomDataExtra_vftable[];  // BSPackedCombinedSharedGeomDataExtra vftable  // src: RTTI
extern unsigned char MemoryManager_Instance_cbuffer[];        // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;               // MemoryManager initFence

// BSPackedCombinedSharedGeomDataExtra  // src: PDB 1.10.155
struct BSPackedCombinedSharedGeomDataExtra
{
    const unsigned char* vftable;  // +0
    char pad[0xb0 - 8];
    void* pGeomDataIDA;            // +0xb0
};

extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void BSPackedCombinedGeomDataExtra_dtor(void* self);                           // ~BSPackedCombinedGeomDataExtra  // src: PDB 1.10.155

// BSPackedCombinedSharedGeomDataExtra::`scalar deleting destructor'  // src: PDB 1.10.155
BSPackedCombinedSharedGeomDataExtra* BSPackedCombinedSharedGeomDataExtra_scalar_deleting_dtor(BSPackedCombinedSharedGeomDataExtra* self, int flags)
{
    void* pGeomDataIDA = self->pGeomDataIDA;
    self->vftable = BSPackedCombinedSharedGeomDataExtra_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pGeomDataIDA, false);
    BSPackedCombinedGeomDataExtra_dtor(self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_scalar_deleting_dtor

// @f4 0x142849070
namespace ns_BSPackedSharedGeometryBuilder_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPackedSharedGeometryBuilder_dtor(void*, int);

void* BSPackedSharedGeometryBuilder_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPackedSharedGeometryBuilder_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPackedSharedGeometryBuilder_scalar_deleting_dtor

// @f4 0x1428491c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Add {
extern void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor {
    void* vftable;
    void* allocator;
};

struct NiBound {
    uint32_t m_kCenter_x;
    uint32_t m_kCenter_y;
    uint32_t m_kCenter_z;
    uint32_t m_fRadius;
};

struct Array {
    NiBound* m_o0;
    uint32_t m_o8;
    uint32_t m_pad;
    uint8_t m_o10;
};

uint32_t BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Add(Array* pThis, NiBound* aValue) {
    Functor functor;
    functor.vftable = &BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    functor.allocator = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o8, 16);
    if (idx != 0xFFFFFFFF) {
        NiBound* pElem = pThis->m_o0 + idx;
        if (pElem) {
            pElem->m_kCenter_x = aValue->m_kCenter_x;
            pElem->m_kCenter_y = aValue->m_kCenter_y;
            pElem->m_kCenter_z = aValue->m_kCenter_z;
            pElem->m_fRadius = aValue->m_fRadius;
            pElem->m_fRadius = aValue->m_fRadius;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Add

// @f4 0x142849300  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_GeomData {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize60(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x60);
}
}   // namespace ns_BSTArray_AddUninitialized_GeomData

// @f4 0x142849380  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiBound {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_NiBound

// @f4 0x1428493c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSStaticTriShapeDB {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSStaticTriShapeDB(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSStaticTriShapeDB

// @f4 0x142849410  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TriShape {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TriShape(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TriShape

// @f4 0x142849460  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_Builder {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin_Builder(Position* result) const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin_Builder(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_Builder

// @f4 0x142849550  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_GeomData {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_BSPackedCombinedGeomDataExtra(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_GeomData

// @f4 0x1428496a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGraphics_TriShape_BSPackedCombinedGeomDataExtra_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGraphics_TriShape_BSPackedCombinedGeomDataExtra_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGraphics_TriShape_BSPackedCombinedGeomDataExtra_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGraphics_TriShape_BSPackedCombinedGeomDataExtra_2

// @f4 0x142849700  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BSGraphics(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x1428497a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSStaticTriShapeDB {


HashEntry* BSTScatterTableKernel_GetNewEntry_BSStaticTriShapeDB(HashTable* table, HashEntry* apTable)
{
    HashEntry* freeEntry = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &apTable[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        --table->freeCount;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSStaticTriShapeDB

// @f4 0x142849800  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSGraphics::TriShape*, uint>: one slot of the hash table.
struct BSGraphics_TriShapeUintEntry {
    void* key;
    uint32_t value;
    BSGraphics_TriShapeUintEntry* next;
};

// BSTScatterTableKernel for keys BSGraphics::TriShape* and values uint: the counts of a hash table.
struct BSGraphics_TriShapeUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSGraphics_TriShapeUintEntry* GetNewEntry(BSGraphics_TriShapeUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSGraphics_TriShapeUintEntry* BSGraphics_TriShapeUintEntryKernel::GetNewEntry(BSGraphics_TriShapeUintEntry* entries)
{
    BSGraphics_TriShapeUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x1428498a0  bsshader/BSPackedCombinedGeomDataExtra.h:197
namespace ns_BSPackedCombinedSharedGeomDataExtra_GetRTTI {
class NiRTTI;
class BSPackedCombinedSharedGeomDataExtra;
extern const NiRTTI BSPackedCombinedSharedGeomDataExtra_ms_RTTI;

// src: RTTI identifies the receiver of BSPackedCombinedSharedGeomDataExtra_GetRTTI_BSPackedCombinedGeomDataExtra. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSPackedCombinedSharedGeomDataExtra_GetRTTI(const BSPackedCombinedSharedGeomDataExtra*)
{
    return &BSPackedCombinedSharedGeomDataExtra_ms_RTTI;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_GetRTTI

// @f4 0x1428498b0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSStaticTriShapeDB_CpuBuffer_Hash {
struct BSStaticTriShapeDB_CpuBuffer; // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSTScatterTableDefaultHashPolicy // empty policy type
{
	unsigned int Hash(BSStaticTriShapeDB_CpuBuffer* const* aKey) const;
};

unsigned int __fastcall BSCRC32_GenerateCRC_uint64(unsigned int* crcOut, unsigned __int64 data, unsigned int flag); // BSCRC32::GenerateCRC

unsigned int BSTScatterTableDefaultHashPolicy::Hash(BSStaticTriShapeDB_CpuBuffer* const* aKey) const
{
	unsigned int aiCRC;
	BSCRC32_GenerateCRC_uint64(&aiCRC, (unsigned __int64)*aKey, 0);
	return aiCRC;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSStaticTriShapeDB_CpuBuffer_Hash

// @f4 0x1428498d0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSGraphics_TriShape_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSGraphics_TriShape_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSGraphics_TriShape_Hash

// @f4 0x142849970  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSPackedCombinedGeomDataExtra {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedArrayFor60ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, aiReserveSize, 0x60);
}
}   // namespace ns_BSTArray_InitialReserve_BSPackedCombinedGeomDataExtra

// @f4 0x142849a10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSStaticTriShapeDB {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSStaticTriShapeDB(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSStaticTriShapeDB

// @f4 0x142849b20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TriShape {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSGraphics_TriShape_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_TriShape(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSGraphics_TriShape_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_TriShape

// @f4 0x142849c40  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_BSStaticTriShapeDB {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_BSStaticTriShapeDB(SlotTable* table, uint32_t auiSize)
{
    if (auiSize == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < auiSize) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BSStaticTriShapeDB

// @f4 0x142849d70  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_SetAllocSize {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

uint64_t BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_SetAllocSize(uint64_t self, uint64_t aiAllocSize)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable);
    const uint64_t callResult1 = BSTArrayBase_SetAllocSize((self + 16), reinterpret_cast<uintptr_t>(&localState1), value1, static_cast<uint32_t>(aiAllocSize), 16);
    return callResult1;
}
}   // namespace ns_BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_SetAllocSize

// @f4 0x142849e10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSStaticTriShapeDB(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSStaticTriShapeDB(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_BSTScatterTableHeapAllocator

// @f4 0x142849f60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSGraphics_TriShape_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TriShape(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSGraphics_TriShape_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TriShape(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSGraphics_TriShape_BSTScatterTableHeapAllocator

// @f4 0x14284a0b0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSStaticTriShapeDB(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSStaticTriShapeDB_CpuBuffer_uint_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSStaticTriShapeDB_CpuBuffer_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSStaticTriShapeDB(map);
}

// @f4 0x14284a140  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSGraphics_TriShape_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSGraphics_TriShape_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TriShape(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSGraphics_TriShape_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSGraphics_TriShape_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TriShape(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSGraphics_TriShape_uint_BSTScatterTableHeapAllocator

// @f4 0x14284a2e0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSStaticTriShapeDB {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin_BSStaticTriShapeDB(Position* result) const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin_BSStaticTriShapeDB(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BSStaticTriShapeDB

// @f4 0x142b4bf50  bsshader/BSPackedCombinedGeomDataExtra.cpp:37
namespace ns_init_BSPackedCombinedGeomDataExtra_TagS {
class BSFixedString;

extern BSFixedString BSPackedCombinedGeomDataExtra_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSPackedCombinedGeomDataExtra_TagS();

// src: The initializer's string literal supplies the name.
void InitializePCDFixedString()
{
    BSFixedString_ctor_char(&BSPackedCombinedGeomDataExtra_TagS, "PCD");
    atexit_atonexit(atexit_BSPackedCombinedGeomDataExtra_TagS);
}
}   // namespace ns_init_BSPackedCombinedGeomDataExtra_TagS

// @f4 0x142b4bf80  bsshader/BSPackedCombinedGeomDataExtra.cpp:34
namespace ns_init_BSPackedCombinedGeomDataExtra_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPackedCombinedGeomDataExtra_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPackedCombinedGeomDataExtra type by name.  src: STRING "BSPackedCombinedGeomDataExtra"
void init_BSPackedCombinedGeomDataExtra_ms_RTTI()
{
    NiRTTI_ctor(&BSPackedCombinedGeomDataExtra_ms_RTTI, "BSPackedCombinedGeomDataExtra", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSPackedCombinedGeomDataExtra_ms_RTTI

// @f4 0x142b4bfa0  bsshader/BSPackedCombinedGeomDataExtra.cpp:1635
namespace ns_init_BSPackedCombinedSharedGeomDataExtra_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPackedCombinedSharedGeomDataExtra_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPackedCombinedSharedGeomDataExtra type by name.  src: STRING "BSPackedCombinedSharedGeomDataExtra"
void init_BSPackedCombinedSharedGeomDataExtra_ms_RTTI()
{
    NiRTTI_ctor(&BSPackedCombinedSharedGeomDataExtra_ms_RTTI, "BSPackedCombinedSharedGeomDataExtra", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSPackedCombinedSharedGeomDataExtra_ms_RTTI

// @f4 0x142c09560
namespace ns_atexit_BSPackedCombinedGeomDataExtra_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPackedCombinedGeomDataExtra_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSPackedCombinedGeomDataExtra_TagS() { BSFixedString_dtor(&BSPackedCombinedGeomDataExtra_TagS); }
}   // namespace ns_atexit_BSPackedCombinedGeomDataExtra_TagS
