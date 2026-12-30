// Functions of Scaleform/gfx/GFx_Shape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421e3390  Scaleform/gfx/GFx_Shape.cpp:29
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned short m12; // +0x12
};


Object* Scaleform_GFx_PathAllocator_ctor(Object* apArg1, unsigned short apArg2)
{
    apArg1->m12 = apArg2;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}

// @f4 0x1421e33b0  Scaleform/gfx/GFx_Shape.cpp:33
namespace ns_Scaleform_GFx_PathAllocator_dtor {
class MemoryHeap;

struct PathAllocator
{
    void* head;
    void* unk08;
    uint16_t unk10;
};

class MemoryHeap
{
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* item);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_PathAllocator_dtor(PathAllocator* list)
{
    void* item = list->head;
    if (item != 0)
    {
        do
        {
            void* next = *(void**)item;
            Scaleform_Memory_pGlobalHeap->Free(item);
            item = next;
        } while (item != 0);
    }
    list->head = 0;
    list->unk08 = 0;
    list->unk10 = 0;
}
}   // namespace ns_Scaleform_GFx_PathAllocator_dtor

// @f4 0x1421e3400  Scaleform/gfx/GFx_Shape.cpp:99
namespace ns_Scaleform_GFx_PathAllocator_AllocMemoryBlock {
// src: PC_PDB_2019 0x1421e3400

class MemoryHeap
{
public:
    virtual void V00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void V09();
    virtual void V10();
    virtual void Realloc();
    virtual void Free();
    virtual void V13();
    virtual void* Alloc(const void* p, unsigned __int64 size, const int* pAlignment);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
namespace GFx
{

class PathAllocator
{
public:
    struct Page
    {
        Page* pNext;
        unsigned long UsedBytes;
        unsigned char Data[1];
    };

    PathAllocator(unsigned long defaultPageSize);
    ~PathAllocator();

    unsigned char* AllocMemoryBlock(unsigned long sizeForCurrentPage, unsigned long sizeInNewPage);

private:
    Page* pFirstPage;
    Page* pLastPage;
    unsigned short FreeBytes;
    unsigned short DefaultPageSize;
};

unsigned char* PathAllocator::AllocMemoryBlock(unsigned long sizeForCurrentPage, unsigned long sizeInNewPage)
{
    unsigned long freeBytes = FreeBytes;
    unsigned long usedBytes = sizeInNewPage;

    if (pLastPage && freeBytes >= sizeForCurrentPage)
    {
        usedBytes = sizeForCurrentPage;
    }
    else
    {
        unsigned long pageSize = DefaultPageSize;
        Page* pPage;

        if (sizeInNewPage > pageSize)
            pageSize = sizeInNewPage;

        pPage = (Page*)Scaleform_Memory_pGlobalHeap->Alloc(this, (unsigned __int64)pageSize + sizeof(Page), 0);

        if (!pPage)
            return 0;

        pPage->pNext = 0;
        pPage->UsedBytes = pageSize;

        if (pLastPage)
        {
            pLastPage->pNext = pPage;
            pLastPage->UsedBytes -= FreeBytes;
        }

        pLastPage = pPage;

        if (!pFirstPage)
            pFirstPage = pPage;
        freeBytes = pageSize;
    }

    unsigned char* pResult = pLastPage->Data + ((unsigned __int64)pLastPage->UsedBytes - freeBytes);
    FreeBytes = (unsigned short)(freeBytes - usedBytes);

    return pResult;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_PathAllocator_AllocMemoryBlock

// @f4 0x1421e34c0  Scaleform/gfx/GFx_Shape.cpp:56
namespace ns_Scaleform_GFx_PathAllocator_AllocPath {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Shape.cpp, PathAllocator::AllocPath
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Shape.h (PathAllocator, Page)
// src: PC_PDB_2019 0x1421e34c0

namespace Scaleform {
namespace GFx {

typedef uint8_t UByte;
typedef unsigned long UInt32;
typedef uint16_t UInt16;
typedef uint64_t UPInt;

class PathAllocator
{
private:
    struct Page
    {
        Page*       pNext;
        UInt32      PageSize;

        UByte*          GetBufferPtr()                      { return ((UByte*)(&PageSize + 1)); }
        UByte*          GetBufferPtr(unsigned freeBytes)    { return ((UByte*)(&PageSize + 1)) + PageSize - freeBytes; }
        const UByte*    GetBufferPtr() const                { return ((UByte*)(&PageSize + 1)); }
        const UByte*    GetBufferPtr(unsigned freeBytes) const  { return ((UByte*)(&PageSize + 1)) + PageSize - freeBytes; }
    };
    Page        *pFirstPage, *pLastPage;
    UInt16      FreeBytes;
    UInt16      DefaultPageSize;

public:
    UByte* AllocPath(unsigned edgesDataSize, unsigned pathSize, unsigned edgeSize);
    UByte* AllocMemoryBlock(UInt32 sizeForCurrentPage, UInt32 sizeInNewPage);
};

UByte* PathAllocator::AllocPath(unsigned edgesDataSize, unsigned pathSize, unsigned edgeSize)
{
    unsigned freeBytes = FreeBytes;
    unsigned size = 1 + pathSize*3 + edgesDataSize;
    unsigned sizeForCurrentPage = size;

    if (edgesDataSize > 0)
    {
        unsigned delta = 0;
        if (pLastPage)
        {
            UByte* ptr = pLastPage->GetBufferPtr(freeBytes) + 1;

            delta = (unsigned)(((UPInt)ptr) & (pathSize - 1));
            delta = ((delta + pathSize - 1) & (~(pathSize - 1))) - delta;

            unsigned delta2 = (unsigned)((UPInt)ptr + delta + pathSize*3) & (edgeSize - 1);
            delta2 = ((delta2 + edgeSize - 1) & (~(edgeSize - 1))) - delta2;

            delta += delta2;
        }
        sizeForCurrentPage += delta;
        if (!pLastPage || FreeBytes < sizeForCurrentPage)
        {
            delta = (1 + (pathSize - 1)) & (~(pathSize - 1));
            delta = ((delta + pathSize*3 + (edgeSize - 1)) & (~(edgeSize - 1))) + edgesDataSize - size;
        }
        size += delta;
    }
    UByte* ptr = AllocMemoryBlock(sizeForCurrentPage, size);
    return ptr;
}

} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_PathAllocator_AllocPath

// @f4 0x1421e35a0  Scaleform/gfx/GFx_Shape.cpp:94
void Scaleform_GFx_PathAllocator_AllocMemoryBlock(void*, int, int);

void Scaleform_GFx_PathAllocator_AllocRawPath(void* apArg1, int apArg2)
{
    Scaleform_GFx_PathAllocator_AllocMemoryBlock(apArg1, apArg2, apArg2);
}

// @f4 0x1421e35b0  Scaleform/gfx/GFx_Shape.cpp:38
namespace ns_Scaleform_GFx_PathAllocator_Clear {
namespace Scaleform {
namespace GFx {

struct PathAllocator {
    void* pFirstPage;
    void* pLastPage;
    unsigned short FreeBytes;
    unsigned short DefaultPageSize;
    void Clear();
};

} // namespace GFx
} // namespace Scaleform

extern void* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x1421e35b0
void Scaleform::GFx::PathAllocator::Clear()
{
    void* page = pFirstPage;
    if (page) {
        do {
            void** manager = (void**)Scaleform_Memory_pGlobalHeap;
            void* next = *(void**)page;
            void** vtable = *(void***)manager;
            ((void (*)(void*, void*))vtable[0x60 / sizeof(void*)])(manager, page);
            page = next;
        } while (page);
    }
    pFirstPage = 0;
    pLastPage = 0;
    FreeBytes = 0;
}
}   // namespace ns_Scaleform_GFx_PathAllocator_Clear

// @f4 0x1421e3600  Scaleform/gfx/GFx_Shape.cpp:172
namespace ns_Scaleform_GFx_ShapeBaseCharacterDef_CreateTreeShape {
namespace Scaleform {
namespace GFx {
namespace MovieDefImpl {
class BindTaskData;
}
}
namespace Render {
class ShapeMeshProvider;
class TreeShape;
}
}
uint8_t * Scaleform_GFx_ShapeBaseCharacterDef_CreateTreeShape(uint8_t *self,uint8_t *a1, uint8_t *a2,uint8_t *a3);
namespace Scaleform {
namespace GFx {
namespace MovieDefImpl {
class BindTaskData {
public:
    void AddShapeMeshProvider(Scaleform::Render::ShapeMeshProvider *, Scaleform::Render::ShapeMeshProvider *);
};
}
}
namespace Render {
class TreeShape {
public:
    void SetShape(Scaleform::Render::ShapeMeshProvider *);
};
}
}

extern uint8_t Scaleform_Render_TreeShape_NodeData_vftable;
uint8_t Scaleform_Render_TreeNode_NodeData_ctor_EntryData(uint8_t *, uint32_t);

uint8_t * Scaleform_Render_ContextImpl_Context_createEntryHelper(uint8_t *, uint8_t *);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(uint8_t *);

uint8_t * Scaleform_GFx_MovieDefImpl_BindTaskData_GetShapeMeshProvider(uint8_t *, uint8_t *, uint8_t *);

uint8_t * Scaleform_GFx_ShapeBaseCharacterDef_CreateTreeShape(uint8_t *self,uint8_t *a1, uint8_t *context,uint8_t *defImpl)
{
    uint8_t *v1;
    int64_t v2;
    char v3;
    uint8_t *this_00;
    struct { uint8_t *v; } w_this_01;
    int64_t *v4;
    struct { uint8_t *v; } w_home_8;
    struct { int64_t v; } w_home_10;

    this_00 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(**(int64_t **)context + 0x50))(*(int64_t **)context,0xa0,0);
    if (this_00 != (uint8_t *)0x0) {
        Scaleform_Render_TreeNode_NodeData_ctor_EntryData(this_00,3);
        *(uint8_t ***)this_00 = (uint8_t **)(&Scaleform_Render_TreeShape_NodeData_vftable);
        *(uint64_t *)(this_00 + 0x90) = 0;
        *(uint32_t *)(this_00 + 0x98) = 0;
    }
    w_this_01.v = Scaleform_Render_ContextImpl_Context_createEntryHelper(context,this_00);
    v3 = (*(char (**)(uint8_t *))(*(int64_t *)self + 0x70))(self);
    if (v3 != '\0') {
        Scaleform_GFx_MovieDefImpl_BindTaskData_GetShapeMeshProvider (*(uint8_t **)(defImpl + 0x38), (uint8_t *)&w_home_8.v, *(uint8_t **)(self + 0x20));
        if (w_home_8.v == (uint8_t *)0x0) {
            v4 = (int64_t *)(*(uint64_t (**)(uint8_t *, int64_t *, int64_t))(*(int64_t *)self + 0x68))(self,&w_home_10.v,*(int64_t *)(defImpl + 0x38) + 0x30);
            v2 = *v4;
            if (v2 != 0) {
                (*(void (**)(int64_t))(*(int64_t *)(v2 + 0x10) + 8))(v2 + 0x10);
            }
            if (w_home_8.v != (uint8_t *)0x0) {
                (*(void (**)(uint8_t *))(*(int64_t *)(w_home_8.v + 0x10) + 0x10))(w_home_8.v + 0x10);
            }
            w_home_8.v = (uint8_t *)*v4;
            if (w_home_10.v != 0) {
                (*(void (**)(int64_t))(*(int64_t *)(w_home_10.v + 0x10) + 0x10))(w_home_10.v + 0x10);
            }
            ((Scaleform::GFx::MovieDefImpl::BindTaskData *)(*(uint8_t **)(defImpl + 0x38)))->AddShapeMeshProvider((Scaleform::Render::ShapeMeshProvider *)(*(uint8_t **)(self + 0x20)), (Scaleform::Render::ShapeMeshProvider *)(w_home_8.v)) ;
        }
        ((Scaleform::Render::TreeShape *)(w_this_01.v))->SetShape((Scaleform::Render::ShapeMeshProvider *)(w_home_8.v));
        if (w_home_8.v != (uint8_t *)0x0) {
            (*(void (**)(uint8_t *))(*(int64_t *)(w_home_8.v + 0x10) + 0x10))(w_home_8.v + 0x10);
        }
    }
    else {
        ((Scaleform::Render::TreeShape *)(w_this_01.v))->SetShape((Scaleform::Render::ShapeMeshProvider *)(*(uint8_t **)(self + 0x20)));
    }
    if (w_this_01.v != (uint8_t *)0x0) {
        *(int64_t *)(w_this_01.v + 8) = *(int64_t *)(w_this_01.v + 8) + 1;
    }
    *(uint8_t **)a1 = w_this_01.v;
    if (w_this_01.v != (uint8_t *)0x0) {
        v1 = w_this_01.v + 8;
        *(int64_t *)v1 = *(int64_t *)v1 + -1;
        if (*(int64_t *)v1 == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(w_this_01.v);
        }
    }
    return a1;
}
}   // namespace ns_Scaleform_GFx_ShapeBaseCharacterDef_CreateTreeShape

// @f4 0x1421e37d0  Scaleform/gfx/GFx_Shape.cpp:145
namespace ns_Scaleform_GFx_PathAllocator_ReallocLastBlock {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Shape.cpp, PathAllocator::ReallocLastBlock
// src: PC_PDB_2019 0x1421e37d0

namespace Scaleform { namespace GFx {

typedef unsigned char UByte;
typedef unsigned int  UInt32;
typedef unsigned short UInt16;
typedef size_t UPInt;

class PathAllocator
{
public:
    struct Page
    {
        Page*   pNext;
        UInt32  PageSize;

        UByte*       GetBufferPtr()                     { return ((UByte*)(&PageSize + 1)); }
        const UByte* GetBufferPtr() const               { return ((const UByte*)(&PageSize + 1)); }
    };

    Page*   pFirstPage;
    Page*   pLastPage;
    UInt16  FreeBytes;
    UInt16  DefaultPageSize;

    static bool IsInPage(const void* ppage, const UByte* ptr)
    {
        const Page* p = (const Page*)ppage;
        return (ptr - (const UByte*)(&p->PageSize + 1)) < (int)p->PageSize;
    }

    bool ReallocLastBlock(UByte* ptr, unsigned long oldSize, unsigned long newSize);
};

bool PathAllocator::ReallocLastBlock(UByte* ptr, unsigned long oldSize, unsigned long newSize)
{
    if (newSize < oldSize && pLastPage && IsInPage(pLastPage, ptr))
    {
        UPInt off = ptr - pLastPage->GetBufferPtr();
        if (pLastPage->PageSize - (off + oldSize) == FreeBytes)
        {
            UPInt newFreeBytes = pLastPage->PageSize - (off + newSize);
            if (newFreeBytes < 65536)
                FreeBytes = UInt16(newFreeBytes);
        }
    }
    return false;
}

} }
}   // namespace ns_Scaleform_GFx_PathAllocator_ReallocLastBlock

// @f4 0x142b1af10  Scaleform/kernel/sf_hash.h:518
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_Shape()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
