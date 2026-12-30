// Functions of Scaleform/gfx/GFx_LoadProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"

// @f4 0x1421ffd80  Scaleform/kernel/SF_RefCount.h:438
namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_ImageResource {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_Resource_AddRef(void*, Object*);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_ImageResource(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_GFx_Resource_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_ImageResource

// @f4 0x1421ffdc0  Scaleform/gfx/GFx_MovieDef.h:705
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AllocMovieDefClass_FontDataUseNode {
namespace Scaleform
{
template <class T>
class AtomicValueBase
{
public:
    volatile T Value;

    inline AtomicValueBase() {}
    explicit inline AtomicValueBase(T val) { Value = val; }
};

template <class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }
    explicit inline AtomicPtr(T* val) : AtomicValueBase<T*>(val) {}
};

template <class T>
class Ptr
{
public:
    T* pObject;

    inline Ptr() : pObject(0) {}
};

namespace Render
{
class Font;
}

namespace GFx
{
class DataAllocator
{
    void* OverflowAlloc(size_t bytes);

public:
    unsigned char* pCurrent;
    size_t BytesLeft;

    inline void* Alloc(size_t bytes)
    {
        if (bytes <= BytesLeft)
        {
            void* p = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return p;
        }
        return OverflowAlloc(bytes);
    }
};

class ResourceId
{
public:
    unsigned int Id;

    inline ResourceId() : Id(0x40000) {}
};

struct FontDataUseNode
{
    ResourceId Id;
    Ptr<Render::Font> pFontData;
    unsigned int BindIndex;
    AtomicPtr<FontDataUseNode> pNext;

    inline FontDataUseNode() : Id(), pFontData(), BindIndex(0), pNext() {}
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        void* unk00;
        void* unk08;
        DataAllocator DefMemAllocator;

        template <class T>
        T* AllocMovieDefClass();
    };
};

// src: PC_PDB_2019 0x1421ffdc0
template <>
FontDataUseNode* MovieDataDef::LoadTaskData::AllocMovieDefClass<FontDataUseNode>()
{
    void* p = DefMemAllocator.Alloc(sizeof(FontDataUseNode));
    if (p)
    {
        return new (p) FontDataUseNode();
    }
    return 0;
}

}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AllocMovieDefClass_FontDataUseNode

// @f4 0x1421ffe20  Scaleform/gfx/GFx_MovieDef.h:705
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AllocMovieDefClass_FrameBindData {
// src: PC_PDB_2019 0x1421ffe20

namespace Scaleform {
    namespace GFx {
        struct FrameBindData;

        class DataAllocator {
        public:
            void* pCurrent;
            size_t BytesLeft;

            inline void* Alloc(size_t size) {
                if (BytesLeft >= size) {
                    void* p = pCurrent;
                    pCurrent = (char*)pCurrent + size;
                    BytesLeft -= size;
                    return p;
                }
                return OverflowAlloc(size);
            }
        private:
            void* OverflowAlloc(size_t size);
            friend class MovieDataDef;
        };

        struct ImportData;
        struct FontDataUseNode;
        struct ResourceDataNode;

        template <class T>
        class AtomicPtr {
        public:
            T* volatile Value;
            inline AtomicPtr() {
                (void)Value;
                Value = 0;
            }
        };

        struct FrameBindData {
            unsigned int Frame;
            unsigned int BytesLoaded;
            unsigned int FontCount;
            unsigned int ImportCount;
            unsigned int ResourceCount;
            ImportData* pImportData;
            FontDataUseNode* pFontData;
            ResourceDataNode* pResourceData;
            AtomicPtr<FrameBindData> pNextFrame;

            inline FrameBindData()
                : Frame(0), BytesLoaded(0), FontCount(0), ImportCount(0), ResourceCount(0),
                  pImportData(0), pFontData(0), pResourceData(0)
            {
            }
        };

        class MovieDataDef {
        public:
            class LoadTaskData {
            public:
                char pad00[0x10];
                DataAllocator Allocator;

                template <class T>
                T* AllocMovieDefClass();
            };
        };

        template <>
        FrameBindData* MovieDataDef::LoadTaskData::AllocMovieDefClass<FrameBindData>() {
            void* p = Allocator.Alloc(sizeof(FrameBindData));
            return p ? ::new (p) FrameBindData() : 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AllocMovieDefClass_FrameBindData

// @f4 0x1421ffe90  Scaleform/gfx/GFx_MovieDef.h:705
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AllocMovieDefClass_ResourceDataNode {
namespace Scaleform {
namespace GFx {

struct ResourceData
{
    void* pInterface;
    void* hData;
};

struct ResourceDataNode;

struct AtomicValueBaseNode
{
    ResourceDataNode* volatile Value;
    AtomicValueBaseNode()
    {
        ResourceDataNode* oldValue = Value;
        Value = 0;
        (void)oldValue;
    }
};

struct ResourceDataNode
{
    ResourceData Data;
    unsigned int BindIndex;
    AtomicValueBaseNode pNext;
    ResourceDataNode() : Data(), pNext() {}
};

class DataAllocator
{
    struct Block { Block* pNext; };

    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
    Block* pAllocations;
    void* pHeap;

    void* OverflowAlloc(unsigned __int64 bytes);

public:
    inline void* Alloc(unsigned __int64 bytes)
    {
        bytes = (bytes + 7) & ~7ULL;
        if (bytes <= BytesLeft)
        {
            void* pmem = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return pmem;
        }
        return OverflowAlloc(bytes);
    }
};

template<class T>
T* Construct(void* p)
{
    if (!p)
        return 0;
    new (p) T();
    return static_cast<T*>(p);
}

namespace MovieDataDef {

class LoadTaskData
{
    unsigned char pad0[0x10];
    DataAllocator TagMemAllocator;

public:
    inline void* AllocTagMemory(unsigned __int64 bytes)
    {
        return TagMemAllocator.Alloc(bytes);
    }

    template<class T>
    T* AllocMovieDefClass();  // src: PC_PDB_2019 0x1421ffe90
};

// src: PC_PDB_2019 0x1421ffe90
template<class T>
T* LoadTaskData::AllocMovieDefClass()
{
    return Construct<T>(AllocTagMemory(sizeof(T)));
}

template ResourceDataNode* LoadTaskData::AllocMovieDefClass<ResourceDataNode>();

} // namespace MovieDataDef
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AllocMovieDefClass_ResourceDataNode

// @f4 0x142200250  Scaleform/gfx/GFx_ImageResource.h:52
namespace ns_Scaleform_GFx_ImageFileInfo_ctor_GFx_LoadProcess {
struct ImageFileInfo;
struct Object2;

struct ImageFileInfo
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned short TargetWidth; // +0x28
    unsigned short TargetHeight; // +0x2a
    int Use; // +0x2c
    unsigned char m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x28];
    unsigned short m28; // +0x28
    unsigned short m2a; // +0x2a
    int m2c; // +0x2c
};

extern unsigned char Scaleform_GFx_ImageFileInfo_vftable[];
void Scaleform_String_ctor_SF_String_2(void*);
void Scaleform_GFx_ResourceFileInfo_ctor(void*, void*);

void* Scaleform_GFx_ImageFileInfo_ctor_GFx_LoadProcess(ImageFileInfo* apArg1, Object2* other)
{
    Scaleform_GFx_ResourceFileInfo_ctor(apArg1, other);
    apArg1->m0 = Scaleform_GFx_ImageFileInfo_vftable;
    Scaleform_String_ctor_SF_String_2(&apArg1->m30);
    apArg1->TargetWidth = other->m28;
    apArg1->TargetHeight = other->m2a;
    apArg1->Use = other->m2c;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ImageFileInfo_ctor_GFx_LoadProcess

// @f4 0x142200900  Scaleform/gfx/GFx_MovieDef.h:1011
namespace ns_Scaleform_GFx_MovieDefBindStates_ctor_GFx_LoadProcess {
struct MovieDefBindStates;
struct Object2;

struct MovieDefBindStates
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    void* pImageCreator;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
    void* m20;
    uint8_t pad28[0x8];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_MovieDefBindStates_vftable[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_MovieDefBindStates_ctor(MovieDefBindStates* apArg1, Object2* pother)
{
    Object2* src = pother;
    MovieDefBindStates* pThis = apArg1;
    pThis->m0 = Scaleform_RefCountImplCore_vftable;
    (&pThis->m8)[0] = 1;
    pThis->m0 = Scaleform_GFx_MovieDefBindStates_vftable;
    pThis->m10 = 0;
    pThis->m18 = 0;
    pThis->pImageCreator = 0;
    pThis->m28 = 0;
    pThis->m30 = 0;
    pThis->m38 = 0;
    pThis->m40 = 0;
    pThis->m48 = 0;
    if (src->m10 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m10);
    }
    if (pThis->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(pThis->m10);
    }
    pThis->m10 = src->m10;
    if (src->m18 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m18);
    }
    if (pThis->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(pThis->m18);
    }
    pThis->m18 = src->m18;
    if (src->m20 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m20);
    }
    if (pThis->pImageCreator != 0)
    {
        Scaleform_RefCountImpl_Release(pThis->pImageCreator);
    }
    pThis->pImageCreator = src->m20;
    if (src->m30 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m30);
    }
    if (pThis->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(pThis->m30);
    }
    pThis->m30 = src->m30;
    if (src->m38 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m38);
    }
    if (pThis->m38 != 0)
    {
        Scaleform_RefCountImpl_Release(pThis->m38);
    }
    pThis->m38 = src->m38;
    if (src->m40 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m40);
    }
    if (pThis->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(pThis->m40);
    }
    pThis->m40 = src->m40;
    if (src->m48 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m48);
    }
    if (pThis->m48 != 0)
    {
        Scaleform_RefCountImpl_Release(pThis->m48);
    }
    pThis->m48 = src->m48;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefBindStates_ctor_GFx_LoadProcess

// @f4 0x142200ba0  Scaleform/gfx/GFx_ResourceHandle.h:408
namespace ns_Scaleform_GFx_ResourceData_ctor {
struct DataInterface;
struct ResourceData;

struct DataInterface
{
    virtual void vf0();
    virtual void AddRef(void*, void*);
};

struct ResourceData
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* Scaleform_GFx_ResourceData_ctor(ResourceData* apArg1, DataInterface* pki, void* hk)
{
    if (pki != 0)
    {
        pki->AddRef(hk, hk);
    }
    apArg1->m8 = hk;
    apArg1->m0 = pki;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceData_ctor

// @f4 0x142200c20  Scaleform/gfx/GFx_ImageResource.h:227
namespace ns_Scaleform_GFx_SubImageResource_ctor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct MemoryHeap;
struct Object2;
struct RefCountVImpl;
struct SubImageResource;
struct Object5;
struct Object6;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(void*, int, void*);
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
    virtual void* Release();
};

struct SubImageResource
{
    SubImageResource(Object2* pbase, Object6* baseid, Object5* rect);
    void* m0; // +0x0
    uint8_t pad8[0x60];
    int Rect_x1; // +0x68
    int Rect_y1; // +0x6c
    int Rect_x2; // +0x70
    int Rect_y2; // +0x74
    int BaseImageId_Id; // +0x78
};

struct Object5
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct Object6
{
    int m0; // +0x0
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_SubImageResource_vftable[];
void* Scaleform_GFx_ImageResource_ctor_Image(void*, RefCountVImpl*, int);
RefCountVImpl* Scaleform_Render_SubImage_ctor(void*, void*, void*);

// src: PC_PDB_2019 0x142200c20
SubImageResource::SubImageResource(Object2* pbase, Object6* baseid, Object5* rect)
{
    int tmp;
    tmp = 3;
    void* result = Scaleform_Memory_pGlobalHeap->vf14(pbase->m18, 0x40, &tmp);
    RefCountVImpl* value4;
    if (result != 0)
    {
        RefCountVImpl* result2 = (RefCountVImpl*)(Scaleform_Render_SubImage_ctor(result, pbase->m18, rect));
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_ImageResource_ctor_Image(this, value4, 1);
    if (value4 != 0)
    {
        value4->Release();
    }
    this->m0 = Scaleform_GFx_SubImageResource_vftable;
    int value7 = rect->mc;
    int value8 = rect->m8;
    int value9 = rect->m4;
    this->Rect_x1 = rect->m0;
    this->Rect_y1 = value9;
    this->Rect_x2 = value8;
    this->Rect_y2 = value7;
    this->BaseImageId_Id = baseid->m0;
}
}   // namespace ns_Scaleform_GFx_SubImageResource_ctor

// @f4 0x142200d80
namespace ns_Scaleform_Array_dtor_Ptr_MovieDefImpl {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor_Ptr_MovieDefImpl(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->Free(array->elements);
}
}   // namespace ns_Scaleform_Array_dtor_Ptr_MovieDefImpl

// @f4 0x142200e10
namespace ns_Scaleform_ArrayBase_dtor_MovieDefImpl_AllocatorGH {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_MovieDefImpl_AllocatorGH(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_MovieDefImpl_AllocatorGH

// @f4 0x142200ea0
namespace ns_Scaleform_ArrayData_dtor_MovieDefImpl_AllocatorGH {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_Ptr_MovieDefImpl(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayData_dtor_MovieDefImpl_AllocatorGH

// @f4 0x142200f30  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_MovieDefImpl_AllocatorGH {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_MovieDefImpl_AllocatorGH(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_MovieDefImpl_AllocatorGH

// @f4 0x142201070
namespace ns_Scaleform_GFx_ImageCreator_dtor {
struct ImageCreator;

struct ImageCreator
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* pTextureManager; // +0x18
};

extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_ImageCreator_dtor(ImageCreator* apArg1)
{
    if (apArg1->pTextureManager != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pTextureManager);
    }
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_ImageCreator_dtor

// @f4 0x1422010d0  Scaleform/gfx/GFx_LoadProcess.cpp:253
namespace ns_Scaleform_GFx_LoadProcess_dtor {
extern const unsigned char Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_vftable[];
extern const unsigned char Scaleform_GFx_LoadProcess_vftable_LoaderTask[];
extern const unsigned char Scaleform_GFx_LoadProcess_vftable_LogBase[];
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_RefCountImpl_Release(void* p);
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_GFx_Stream_ShutDown(void* p);
extern "C" void Scaleform_Mutex_DoLock(void* p);
extern "C" void Scaleform_WaitCondition_NotifyAll(void* p);
extern "C" void Scaleform_Mutex_Unlock(void* p);
extern "C" void Scaleform_GFx_SWFProcessInfo_dtor(void* p);
extern "C" void Scaleform_GFx_LoaderTask_dtor(void* p);

struct HeapVtable {
    char reserved00[0x60];
    void (*freeMemory)(void* heap, void* block);
};

struct HeapObject {
    HeapVtable* vftable;
};

static void freeBlock(void* block)
{
    HeapObject* heap = *(HeapObject**)&Scaleform_Memory_pGlobalHeap;
    (heap->vftable)->freeMemory(heap, block);
}

struct GFxArray {
    void* data;
    char reserved08[0x10];
    ~GFxArray() {
        if (data)
            freeBlock(data);
    }
};

struct LoadUpdateSync {
    char reserved00[0x10];
    char mMutex[0x28];
    char waitCondition[8];
    bool loadFinished;
    char reserved41[7];
};

struct Ptr {
    void* pObject;
    Ptr(void* p) : pObject(p) {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
    }
    void Release() {
        void* p = pObject;
        if (p)
            Scaleform_RefCountImpl_Release(p);
        pObject = nullptr;
    }
    ~Ptr() {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }
};

struct LoadTaskData {
    char reserved00[0xf8];
    Ptr pFrameUpdate;
};

struct LoadProcess {
    void* loaderTaskVftable;
    char reserved08[0x18];
    void* logBaseVftable;
    char reserved28[8];
    Ptr pBindProcess;
    Ptr pLoadData;
    char reserved40[0x10];
    char processInfo[0x310];
    Ptr pJpegTables;
    char reserved368[0x60];
    GFxArray frameTags[2];
    GFxArray initActionTags;
};

void Scaleform_GFx_LoadProcess_dtor(LoadProcess* self)
{
    self->loaderTaskVftable = (void*)Scaleform_GFx_LoadProcess_vftable_LoaderTask;
    self->logBaseVftable = (void*)Scaleform_GFx_LoadProcess_vftable_LogBase;

    {
        self->pJpegTables.Release();

        Ptr frameUpdate(((LoadTaskData*)self->pLoadData.pObject)->pFrameUpdate.pObject);

        Scaleform_GFx_Stream_ShutDown(&self->processInfo);
        self->pLoadData.Release();
        self->pBindProcess.Release();

        if (frameUpdate.pObject) {
            LoadUpdateSync* sync = (LoadUpdateSync*)frameUpdate.pObject;
            Scaleform_Mutex_DoLock(sync->mMutex);
            sync->loadFinished = true;
            Scaleform_WaitCondition_NotifyAll(sync->waitCondition);
            Scaleform_Mutex_Unlock(sync->mMutex);
        }
    }

    {
        struct OI { char pad[0x18]; void* data; }* ov = (struct OI*)((char*)self + 0x3e0);
        if (ov->data) freeBlock(ov->data);
    }
    {
        GFxArray* array = &self->frameTags[2];
        for (int i = 1; i >= 0; --i) {
            void* data = (--array)->data;
            if (data)
                freeBlock(data);
        }
    }

    self->pJpegTables.~Ptr();
    Scaleform_GFx_SWFProcessInfo_dtor(&self->processInfo);
    self->pLoadData.~Ptr();
    self->pBindProcess.~Ptr();

    self->logBaseVftable = (void*)Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_vftable;

    Scaleform_GFx_LoaderTask_dtor(self);
}
}   // namespace ns_Scaleform_GFx_LoadProcess_dtor

// @f4 0x142201230  Scaleform/gfx/GFx_LoadProcess.cpp:80
namespace ns_Scaleform_GFx_LoadStates_dtor {
struct Object2
{
    void* m0;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

struct Object4
{
    void* m0;
    int m8;
};

struct LoadStates
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    unsigned __int64 m80;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_LoadStates_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_Resource_Release(void*);

void Scaleform_GFx_LoadStates_dtor(LoadStates* apArg1)
{
    apArg1->m0 = Scaleform_GFx_LoadStates_vftable;
    unsigned __int64 value2 = (&apArg1->m80)[0];
    void* value3 = (uint8_t*)apArg1->m78 + (value2 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value2;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    if (apArg1->m78 != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1->m78);
    }
    Object4* sub = (Object4*)(((unsigned __int64)apArg1->m68) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    if (apArg1->m60 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m58);
    }
    if (apArg1->m50 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m50);
    }
    if (apArg1->m48 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m48);
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    if (apArg1->m38 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_LoadStates_dtor

// @f4 0x142201360
namespace ns_Scaleform_GFx_MovieDefBindStates_dtor {
struct MovieDefBindStates;

struct MovieDefBindStates
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_MovieDefBindStates_dtor(MovieDefBindStates* apArg1)
{
    if (apArg1->m48 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m48);
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    if (apArg1->m38 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_MovieDefBindStates_dtor

// @f4 0x142201410
namespace ns_Scaleform_Render_WrapperImageSource_dtor {
struct WrapperImageSource;
struct RefCountVImpl;

struct WrapperImageSource
{
    uint8_t pad0[0x10];
    RefCountVImpl* pDelegate; // +0x10
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
};

void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_WrapperImageSource_dtor(WrapperImageSource* apArg1)
{
    if (apArg1->pDelegate != 0)
    {
        apArg1->pDelegate->Release();
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_WrapperImageSource_dtor

// @f4 0x142201440  Scaleform/kernel/SF_RefCount.h:223
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountVImpl_3_operator_new {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_Scaleform_RefCountVImpl_3_operator_new(void* sz, void* adr)
{
    int tmp;
    tmp = 3;
    Scaleform_Memory_pGlobalHeap->vf14(adr, sz, &tmp);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountVImpl_3_operator_new

// @f4 0x1422014a0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASSupport_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ASSupport_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASSupport_operator_assign

// @f4 0x1422014e0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_LoadProcess {
// src: PC_PDB_2019 0x1422014e0
namespace Scaleform
{
	namespace GFx
	{
		class FileOpener;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::FileOpener>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_LoadProcess

// @f4 0x142201520  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_LoadProcess_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_LoadProcess(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_LoadProcess_2

// @f4 0x142201560  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontCompactorParams_operator_assign_GFx_LoadProcess {
// src: PC_PDB_2019 0x142201560

namespace Scaleform
{
namespace GFx
{
class FontCompactorParams
{
public:
    void Scaleform_RefCountImpl_Release() const;
};
}

template <typename T>
class Ptr
{
public:
    const Ptr& operator=(T& src)
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
        pObject = &src;
        return *this;
    }

    T* pObject;
};

template class Ptr<GFx::FontCompactorParams>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontCompactorParams_operator_assign_GFx_LoadProcess

// @f4 0x1422015a0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontCompactorParams_operator_assign_GFx_LoadProcess_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FontCompactorParams_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontCompactorParams_operator_assign_GFx_LoadProcess_2

// @f4 0x1422015e0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontPackParams_operator_assign_GFx_LoadProcess {
// src: PC_PDB_2019 0x1422015e0
namespace Scaleform
{
	namespace GFx
	{
		class FontPackParams;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::FontPackParams>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontPackParams_operator_assign_GFx_LoadProcess

// @f4 0x142201620  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontPackParams_operator_assign_GFx_LoadProcess_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FontPackParams_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontPackParams_operator_assign_GFx_LoadProcess_2

// @f4 0x142201660  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_LoadProcess {
// src: PC_PDB_2019 0x142201660
namespace Scaleform
{
	namespace GFx
	{
		class ImageCreator;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ImageCreator>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_LoadProcess

// @f4 0x1422016a0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_LoadProcess_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_LoadProcess(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_LoadProcess_2

// @f4 0x1422016e0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageFileHandlerRegistry_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ImageFileHandlerRegistry_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageFileHandlerRegistry_operator_assign

// @f4 0x142201720  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePackParamsBase_operator_assign_GFx_LoadProcess {
// src: PC_PDB_2019 0x142201720
namespace Scaleform
{
	namespace GFx
	{
		class ImagePackParamsBase;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ImagePackParamsBase>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePackParamsBase_operator_assign_GFx_LoadProcess

// @f4 0x142201760  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePackParamsBase_operator_assign_GFx_LoadProcess_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ImagePackParamsBase_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePackParamsBase_operator_assign_GFx_LoadProcess_2

// @f4 0x1422017a0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImportVisitor_operator_assign_GFx_LoadProcess {
// src: PC_PDB_2019 0x1422017a0
namespace Scaleform
{
	namespace GFx
	{
		class ImportVisitor;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ImportVisitor>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImportVisitor_operator_assign_GFx_LoadProcess

// @f4 0x1422017e0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImportVisitor_operator_assign_GFx_LoadProcess_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ImportVisitor_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImportVisitor_operator_assign_GFx_LoadProcess_2

// @f4 0x142201820  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_operator_assign_GFx_LoadProcess {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_operator_assign_GFx_LoadProcess

// @f4 0x142201860  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoaderImpl_operator_assign_GFx_LoadProcess {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_LoaderImpl_operator_assign_GFx_LoadProcess(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoaderImpl_operator_assign_GFx_LoadProcess

// @f4 0x1422018a0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_LoadProcess {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_LoadProcess(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_LoadProcess

// @f4 0x1422018e0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign_GFx_LoadProcess {
namespace Scaleform {
namespace GFx { class MovieDefBindStates; }
void Scaleform_RefCountImpl_Release(void* obj) throw();

template<class T> class Ptr
{
public:
    const Ptr<T>& operator=(T& src);
    T* pObject;
};
}

// src: PC_PDB_2019 0x1422018e0
template<>
const Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>& Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::operator=(Scaleform::GFx::MovieDefBindStates& src)
{
    if (pObject)
        Scaleform_RefCountImpl_Release(pObject);
    pObject = &src;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign_GFx_LoadProcess

// @f4 0x142201920  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign_GFx_LoadProcess_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign_GFx_LoadProcess(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign_GFx_LoadProcess_2

// @f4 0x142201960  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ParseControl_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ParseControl_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ParseControl_operator_assign

// @f4 0x1422019a0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ProgressHandler_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ProgressHandler_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ProgressHandler_operator_assign

// @f4 0x1422019e0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_operator_assign_GFx_LoadProcess {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_operator_assign_GFx_LoadProcess(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_operator_assign_GFx_LoadProcess

// @f4 0x142201a20  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_TaskManager_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_TaskManager_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_TaskManager_operator_assign

// @f4 0x142201a60  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_URLBuilder_operator_assign_GFx_LoadProcess {
// src: PC_PDB_2019 0x142201a60
namespace Scaleform
{
	namespace GFx
	{
		class URLBuilder;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::URLBuilder>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_URLBuilder_operator_assign_GFx_LoadProcess

// @f4 0x142201aa0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_URLBuilder_operator_assign_GFx_LoadProcess_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_URLBuilder_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_URLBuilder_operator_assign_GFx_LoadProcess_2

// @f4 0x142201ae0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ZlibSupportBase_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ZlibSupportBase_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ZlibSupportBase_operator_assign

// @f4 0x142201b20  Scaleform/gfx/GFx_ResourceHandle.h:431
namespace ns_Scaleform_GFx_ResourceData_operator_assign {
struct Object;
struct DataInterface;
struct Object3;
struct Object4;

struct Object
{
    DataInterface* m0; // +0x0
    void* m8; // +0x8
};

struct DataInterface
{
    virtual void vf0();
    virtual void AddRef(void*);
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(void*);
};


void* Scaleform_GFx_ResourceData_operator_assign(Object3* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        src->m0->AddRef(src->m8);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->Release(apArg1->m8);
    }
    apArg1->m0 = (Object4*)src->m0;
    apArg1->m8 = src->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceData_operator_assign

// @f4 0x142201c30
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_scalar_deleting_dtor

// @f4 0x142201c60
namespace ns_Scaleform_RefCountBase_Scaleform_GFx_LoadStates_2_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_GFx_LoadStates_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_GFx_LoadStates_2_scalar_deleting_dtor

// @f4 0x142201ca0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MovieDefBindStates {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_MovieDefBindStates(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MovieDefBindStates

// @f4 0x142201ce0
namespace ns_Scaleform_GFx_ResourceData_DataInterface_scalar_deleting_dtor {
struct DataInterface;

struct DataInterface
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceData_DataInterface_vftable[];
void operator_delete_BGSAIWorldLocation(DataInterface*, unsigned char);

void* Scaleform_GFx_ResourceData_DataInterface_scalar_deleting_dtor(DataInterface* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceData_DataInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceData_DataInterface_scalar_deleting_dtor

// @f4 0x142201d10
namespace ns_Scaleform_GFx_FontResourceCreator_scalar_deleting_dtor {
struct FontResourceCreator;

struct FontResourceCreator
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceData_DataInterface_vftable[];
void operator_delete_BGSAIWorldLocation(FontResourceCreator*, unsigned char);

void* Scaleform_GFx_FontResourceCreator_scalar_deleting_dtor(FontResourceCreator* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceData_DataInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontResourceCreator_scalar_deleting_dtor

// @f4 0x142201d40
namespace ns_Scaleform_GFx_ImageFileResourceCreator_scalar_deleting_dtor {
struct ImageFileResourceCreator;

struct ImageFileResourceCreator
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceData_DataInterface_vftable[];
void operator_delete_BGSAIWorldLocation(ImageFileResourceCreator*, unsigned char);

void* Scaleform_GFx_ImageFileResourceCreator_scalar_deleting_dtor(ImageFileResourceCreator* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceData_DataInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ImageFileResourceCreator_scalar_deleting_dtor

// @f4 0x142201d70
namespace ns_Scaleform_GFx_ImageResourceCreator_scalar_deleting_dtor {
struct ImageResourceCreator;

struct ImageResourceCreator
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceData_DataInterface_vftable[];
void operator_delete_BGSAIWorldLocation(ImageResourceCreator*, unsigned char);

void* Scaleform_GFx_ImageResourceCreator_scalar_deleting_dtor(ImageResourceCreator* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceData_DataInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ImageResourceCreator_scalar_deleting_dtor

// @f4 0x142201da0
namespace ns_Scaleform_Render_ImageSource_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_Render_ImageSource_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ImageSource_scalar_deleting_dtor

// @f4 0x142201de0
namespace ns_Scaleform_GFx_LoadProcess_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_LoadProcess_dtor(void*, int);

void* Scaleform_GFx_LoadProcess_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_LoadProcess_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoadProcess_scalar_deleting_dtor

// @f4 0x142201e20
namespace ns_Scaleform_GFx_LoadStates_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_LoadStates_dtor(void*, int);

void* Scaleform_GFx_LoadStates_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_LoadStates_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoadStates_scalar_deleting_dtor

// @f4 0x142201e60
namespace ns_Scaleform_GFx_MovieDefBindStates_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_MovieDefBindStates_dtor(void*, int);

void* Scaleform_GFx_MovieDefBindStates_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieDefBindStates_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefBindStates_scalar_deleting_dtor

// @f4 0x142201ea0
namespace ns_Scaleform_GFx_SubImageResource_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ImageResource_dtor(void*, int);

void* Scaleform_GFx_SubImageResource_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_ImageResource_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_SubImageResource_scalar_deleting_dtor

// @f4 0x142201ee0
namespace ns_Scaleform_GFx_SubImageResourceCreator_scalar_deleting_dtor {
struct SubImageResourceCreator;

struct SubImageResourceCreator
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceData_DataInterface_vftable[];
void operator_delete_BGSAIWorldLocation(SubImageResourceCreator*, unsigned char);

void* Scaleform_GFx_SubImageResourceCreator_scalar_deleting_dtor(SubImageResourceCreator* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceData_DataInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_SubImageResourceCreator_scalar_deleting_dtor

// @f4 0x142201f10
namespace ns_Scaleform_Render_WrapperImageSource_scalar_deleting_dtor {
struct WrapperImageSource;
struct RefCountVImpl;
struct MemoryHeap;

struct WrapperImageSource
{
    uint8_t pad0[0x10];
    RefCountVImpl* pDelegate; // +0x10
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_WrapperImageSource_scalar_deleting_dtor(WrapperImageSource* apArg1, int apArg2)
{
    if (apArg1->pDelegate != 0)
    {
        apArg1->pDelegate->Release(apArg2);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_WrapperImageSource_scalar_deleting_dtor

// @f4 0x142202450  Scaleform/gfx/GFx_LoadProcess.cpp:434
namespace ns_Scaleform_GFx_LoadProcess_AddImportData {
// src: PC_PDB_2019 0x142202450 void Scaleform::GFx::LoadProcess::AddImportData(Scaleform::GFx::ImportData* pnode)
// (Scaleform/GFx/GFx_LoadProcess.cpp). Layouts from the PDB; only the members this function touches are spelled out.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 Scaleform::GFx::ImportData (48 bytes)
class ImportData
{
public:
    uint8_t Imports[0x18];          // ArrayLH<ImportData::Symbol>
    uint8_t* SourceUrl;             // StringLH
    unsigned int Frame;
    unsigned int ImportIndex;
    ImportData* volatile pNext;     // AtomicPtr<ImportData>
};

// The import list of MovieDataDef::LoadTaskData: the head is an AtomicPtr (read once into a register), the tail plain.
struct LoadTaskDataImports
{
    uint8_t pad0[0x110];
    ImportData* volatile pImportData;   // AtomicPtr<ImportData>
    ImportData* pImportDataLast;
};

// src: PC_PDB_2019 Scaleform::GFx::LoadProcess (1056 bytes)
class LoadProcess
{
public:
    void AddImportData(ImportData* pnode);

    uint8_t pad0[0x38];
    LoadTaskDataImports* pLoadData;    // Ptr<MovieDataDef::LoadTaskData>
    uint8_t pad40[0x36c - 0x40];
    unsigned int ImportIndex;
    uint8_t pad370[0x378 - 0x370];
    unsigned int ImportDataCount;
    uint8_t pad37c[0x390 - 0x37c];
    ImportData* pImportData;
};

void LoadProcess::AddImportData(ImportData* pnode)
{
    pnode->ImportIndex = ImportIndex++;
    if (!pImportData)
        pImportData = pnode;
    LoadTaskDataImports* pdata = pLoadData;
    if (!pdata->pImportData) {
        pdata->pImportData = pnode;
        pdata->pImportDataLast = pnode;
    } else {
        pdata->pImportDataLast->pNext = pnode;
        pdata->pImportDataLast = pnode;
    }
    ImportDataCount++;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoadProcess_AddImportData

// @f4 0x1422024b0  Scaleform/gfx/GFx_ResourceHandle.h:380
void Scaleform_RefCountImpl_AddRef(void*, void*);

void Scaleform_GFx_ResourceData_DataInterface_AddRef(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
}

// @f4 0x1422024c0  Scaleform/gfx/GFx_LoadProcess.cpp:295
namespace ns_Scaleform_GFx_LoadProcess_BeginSWFLoading {
struct LoadStates
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* data18;
    void* data20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* data40;
    uint64_t unk48;
};

struct SWFProcessInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50[0x280];
};

struct LoadTaskData
{
    uint64_t unk00;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint32_t configValue;
};

struct LoadProcess
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LoadStates* context;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    LoadTaskData* component;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50[0x280];
    uint8_t unk2d0[0x80];
    uint16_t sourceValue;
    bool BeginSWFLoading(void* passthrough);
};

bool Scaleform_GFx_SWFProcessInfo_Initialize(SWFProcessInfo* condition, void* passthrough, void* data18, void* data40, void* data20, bool flag);
void Scaleform_GFx_MovieDataDef_LoadTaskData_BeginSWFLoading(LoadTaskData* component, void* dataBuffer);

bool LoadProcess::BeginSWFLoading(void* pfile)
{
    LoadStates* context = this->context;

    void* data18 = context->data18;
    void* data20 = context->data20;
    void* data40 = context->data40;

    if (!Scaleform_GFx_SWFProcessInfo_Initialize((SWFProcessInfo*)((char*)this + 0x50), pfile, data18, data40, data20, true))
        return false;

    component->configValue = sourceValue;
    Scaleform_GFx_MovieDataDef_LoadTaskData_BeginSWFLoading(component, unk2d0);
    return true;
}
}   // namespace ns_Scaleform_GFx_LoadProcess_BeginSWFLoading

// @f4 0x142202520  Scaleform/gfx/GFx_LoadProcess.cpp:136
struct Inner {
    virtual void unk00();
    virtual void unk08(void* a, void* b);
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    struct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        Inner* inner;
    }* unk10;
};

void Scaleform_GFx_URLBuilder_DefaultBuildURL(void* a, void* b);

void Scaleform_GFx_LoadStates_BuildURL(Holder* holder, void* a, void* b)
{
    Inner* inner = holder->unk10->inner;
    if (inner == 0) {
        Scaleform_GFx_URLBuilder_DefaultBuildURL(a, b);
    } else {
        inner->unk08(a, b);
    }
}

// @f4 0x142202550  Scaleform/gfx/GFx_LoadProcess.cpp:355
namespace ns_Scaleform_GFx_LoadProcess_CleanupFrameTags {
// src: PC_PDB_2019 0x142202550 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, base classes, template arguments, enum values, helper names)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Realloc, Free)
    template <int Id>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void* heapAddr, unsigned __int64 size, const char* file, unsigned int line)
        {
            AllocInfo info(Id, file, line);
            return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
        }
        static void* Realloc(void* p, unsigned __int64 newSize, const char* file, unsigned int line)
        {
            return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize);
        }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class T, int Id>
    class AllocatorGH : public AllocatorBaseGH<Id>
    {
    };

    // src: PDB 1.10.155 (member, accessors)
    template <int Minimum, int Grain, bool Fixed>
    struct ArrayConstPolicy
    {
        unsigned __int64 GetMinCapacity() const { return Minimum; }
        unsigned __int64 GetGranularity() const { return Grain; }
        bool NeverShrinking() const { return Fixed; }
        unsigned __int64 GetCapacity() const { return Capacity; }
        void SetCapacity(unsigned __int64 capacity) { Capacity = capacity; }

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, GetCapacity, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        unsigned __int64 GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* heapAddr, unsigned __int64 newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            {
                return;
            }
            if (newCapacity < Policy.GetMinCapacity())
            {
                newCapacity = Policy.GetMinCapacity();
            }

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocation::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                unsigned __int64 granularity = Policy.GetGranularity();
                newCapacity = (newCapacity + granularity - 1) / granularity * granularity;
                if (Data)
                {
                    Data = static_cast<T*>(Allocation::Realloc(Data, sizeof(T) * newCapacity, 0, 0));
                }
                else
                {
                    Data = static_cast<T*>(Allocation::Alloc(heapAddr, sizeof(T) * newCapacity, 0, 0));
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize)
        {
            if (newSize < Size)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(heapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize) { this->ResizeNoConstruct(this, newSize); }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], Clear)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (destructor)
        class ExecuteTag
        {
        public:
            virtual ~ExecuteTag();
        };

        // src: PDB 1.10.155 (members, LoadStateType)
        class LoadProcess
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot = 0,
                LS_LoadingSprite = 1,
                LS_LoadState_Count = 2
            };

            void CleanupFrameTags();

            uint8_t unknown000[0x3c8];
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, false> > FrameTags[LS_LoadState_Count];
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, false> > InitActionTags;
        };

        void LoadProcess::CleanupFrameTags()
        {
            unsigned __int64 i;
            for (i = 0; i < FrameTags[LS_LoadingSprite].GetSize(); ++i)
            {
                FrameTags[LS_LoadingSprite][i]->~ExecuteTag();
            }
            for (i = 0; i < FrameTags[LS_LoadingRoot].GetSize(); ++i)
            {
                FrameTags[LS_LoadingRoot][i]->~ExecuteTag();
            }
            for (i = 0; i < InitActionTags.GetSize(); ++i)
            {
                InitActionTags[i]->~ExecuteTag();
            }

            FrameTags[LS_LoadingSprite].Clear();
            FrameTags[LS_LoadingRoot].Clear();
            InitActionTags.Clear();
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoadProcess_CleanupFrameTags

// @f4 0x142202740  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_ExecuteTag {
// Scaleform array (SF_Array.h): clearing an array (resize to zero; the buffer shrinks to the policy minimum).

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx { class ExecuteTag; }

// src: PC_PDB_2019 0x142202740
template void ArrayBase<ArrayData<GFx::ExecuteTag*, AllocatorGH<GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, 0> > >::Clear();

}
}   // namespace ns_Scaleform_ArrayBase_Clear_ExecuteTag

// @f4 0x1422027c0  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_Clear {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_Clear

// @f4 0x1422027f0  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_Clear {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_Clear

// @f4 0x142202820  Scaleform/gfx/GFx_LoadProcess.cpp:149
namespace ns_Scaleform_GFx_LoadStates_CloneForImport {
struct LoadStates
{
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
    LoadStates* CloneForImport();
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t kind, uint32_t param);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_MovieDefBindStates_ctor(void* finder, void* value);
void* Scaleform_GFx_LoadStates_ctor(void* factory);
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

static inline void AssignRefField(void*& destField, void* const& incoming)
{
    if (incoming)
        Scaleform_RefCountImpl_AddRef(incoming);
    if (destField)
        Scaleform_RefCountImpl_Release(destField);
    destField = incoming;
}

LoadStates* LoadStates::CloneForImport()
{
    void* finder = Scaleform_Memory_pGlobalHeap->unk50(0x50, 0);
    LoadStates* dest = 0;
    void* converted;
    if (finder)
        converted = Scaleform_GFx_MovieDefBindStates_ctor(finder, unk10);
    else
        converted = 0;

    void* maker = Scaleform_Memory_pGlobalHeap->unk50(0x90, 0);
    if (maker)
    {
        dest = (LoadStates*)Scaleform_GFx_LoadStates_ctor(maker);
        if (dest)
        {
            AssignRefField(dest->unk10, converted);
            AssignRefField(dest->unk60, unk60);
            AssignRefField(dest->unk18, unk18);
            AssignRefField(dest->unk28, unk28);
            AssignRefField(dest->unk30, unk30);
            AssignRefField(dest->unk20, unk20);
            AssignRefField(dest->unk58, unk58);
            AssignRefField(dest->unk38, unk38);
            AssignRefField(dest->unk40, unk40);
            AssignRefField(dest->unk48, unk48);
            AssignRefField(dest->unk50, unk50);
        }
    }

    if (converted)
        Scaleform_RefCountImpl_Release(converted);

    return dest;
}
}   // namespace ns_Scaleform_GFx_LoadStates_CloneForImport

// @f4 0x142202a40  Scaleform/gfx/GFx_LoadProcess.cpp:339
namespace ns_Scaleform_GFx_LoadProcess_CommitFrameTags {
extern void *Scaleform_GFx_DataAllocator_OverflowAlloc(void *, size_t);
extern void Scaleform_ArrayBase_Clear_ExecuteTag(void *);
namespace Scaleform { namespace GFx {
class ExecuteTag;
class LogState;
struct LoadStates { char stateBase[24]; LogState *pLog; };
struct Frame {
    ExecuteTag **pTagPtrList;
    unsigned TagCount;
    Frame() : pTagPtrList(0), TagCount(0) {}
};
struct DataAllocator {
    unsigned char *pCurrent;
    size_t BytesLeft;
    void *Alloc(size_t bytes) {
        bytes = (bytes + 7) & ~size_t(7);
        if (bytes <= BytesLeft) {
        unsigned char *start = pCurrent;
        pCurrent += bytes;
        BytesLeft -= bytes;
        return start; } return Scaleform_GFx_DataAllocator_OverflowAlloc(this, bytes);
    }
};
struct LoadTaskData {
    virtual ~LoadTaskData();
    virtual void AddRef();
    virtual void SetLoadingPlaylistFrame(const Frame &, LogState *);
    virtual void SetLoadingInitActionFrame(const Frame &, LogState *);
    void *refState;
    DataAllocator TagMemAllocator;
};
struct TimelineIODef {
    void **vtable;
    void SetLoadingPlaylistFrame(const Frame &frame, LogState *log) {
        typedef void (*SetFrame)(TimelineIODef *, const Frame &, LogState *);
        reinterpret_cast<SetFrame>(vtable[16])(this,frame,log);
    }
};
struct TagArray {
    ExecuteTag **Data;
    size_t Size, Capacity;
};
class LoadProcess {
    char task[24];
    LoadStates *pLoadStates;
    char loadSettings[24];
    LoadTaskData *pLoadData;
    char processState[888];
    int LoadState;
    TimelineIODef *pTimelineDef;
    TagArray FrameTags[2], InitActionTags;
    Frame makeFrame(TagArray &tags, LoadTaskData *data) {
        Frame frame;
        if (tags.Size) {
            size_t bytes = tags.Size * sizeof(ExecuteTag *);
            frame.pTagPtrList = static_cast<ExecuteTag **>(data->TagMemAllocator.Alloc(bytes));
            if (frame.pTagPtrList) {
                memcpy(frame.pTagPtrList, tags.Data, bytes);
                frame.TagCount = static_cast<unsigned>(tags.Size);
            }
            Scaleform_ArrayBase_Clear_ExecuteTag(&tags);
        }
        return frame;
    }
public:
    void CommitFrameTags();
};
// src: PC_PDB_2019 0x142202a40
void LoadProcess::CommitFrameTags() {
    if (LoadState == 1) {
        LogState *log = pLoadStates->pLog;
        Frame frame = makeFrame(FrameTags[LoadState], pLoadData);
        pTimelineDef->SetLoadingPlaylistFrame(frame, log);
    } else {
        {
            LoadTaskData *data = pLoadData;
            LogState *log = pLoadStates->pLog;
            Frame frame = makeFrame(FrameTags[LoadState], data);
            data->SetLoadingPlaylistFrame(frame, log);
        }
        LoadTaskData *data = pLoadData;
        LogState *log = pLoadStates->pLog;
        { Frame frame = makeFrame(InitActionTags, data);
        data->SetLoadingInitActionFrame(frame, log); }
    }
}
}}
}   // namespace ns_Scaleform_GFx_LoadProcess_CommitFrameTags

// @f4 0x142202c90  Scaleform/render/Render_Image.h:1624
struct ChildObject
{
    virtual void unk00();
    virtual void unk08();
};

struct MainObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool unk58();
    void* unk08Data;
    ChildObject* child;
};

ChildObject* Scaleform_Render_ImageSource_CreateCompatibleImage(MainObject* object, void* arg);

ChildObject* Scaleform_Render_WrapperImageSource_CreateCompatibleImage(MainObject* object, void* arg)
{
    if (object->unk58())
    {
        object->child->unk08();
        return object->child;
    }
    return Scaleform_Render_ImageSource_CreateCompatibleImage(object, arg);
}

// @f4 0x142202ce0  Scaleform/gfx/GFx_LoadProcess.cpp:489
extern uint64_t Scaleform_GFx_MovieDataDef_LoadTaskData_AllocMovieDefClass(uint64_t);

int64_t Scaleform_GFx_LoadProcess_CreateFrameBindData(int64_t self)
{
  int64_t allocMovieDefClass;

  allocMovieDefClass = Scaleform_GFx_MovieDataDef_LoadTaskData_AllocMovieDefClass((uint64_t)(*(uint64_t *)(self + 0x38)));
  if (allocMovieDefClass != 0) {
    *(uint32_t *)(allocMovieDefClass + 0xc) = *(uint32_t *)(self + 0x378);
    *(uint64_t *)(allocMovieDefClass + 0x18) = *(uint64_t *)(self + 0x390);
    *(uint32_t *)(allocMovieDefClass + 8) = *(uint32_t *)(self + 0x380);
    *(uint64_t *)(allocMovieDefClass + 0x20) = *(uint64_t *)(self + 0x3a8);
    *(uint32_t *)(allocMovieDefClass + 0x10) = *(uint32_t *)(self + 0x37c);
    *(uint64_t *)(allocMovieDefClass + 0x28) = *(uint64_t *)(self + 0x398);
    *(uint64_t *)(self + 0x378) = 0;
    *(uint32_t *)(self + 0x380) = 0;
    *(uint64_t *)(self + 0x390) = 0;
    *(uint64_t *)(self + 0x398) = 0;
    *(uint64_t *)(self + 0x3a8) = 0;
  }
  return allocMovieDefClass;
}

// @f4 0x142202d70  Scaleform/gfx/GFx_LoadProcess.cpp:633
namespace ns_Scaleform_GFx_ImageFileResourceCreator_CreateImageFileResourceData {
struct Result
{
    void* unk00;
    void* unk08;
};

struct Vtbl
{
    void* unk00;
    void (*unk08)(void* self, void* arg);
};

extern uint32_t S4_GFx_LoadProcess;
extern Vtbl* inst_GFx_LoadProcess;
extern uint8_t atexit_Scaleform_GFx_ImageFileResourceCreator_CreateImageFileResourceData_inst;
extern uint8_t Scaleform_GFx_ImageFileResourceCreator_vftable;

void atexit_atonexit(void* arg);

Result* Scaleform_GFx_ImageFileResourceCreator_CreateImageFileResourceData(Result* result, void* prfi)
{
    if ((S4_GFx_LoadProcess & 1) == 0)
    {
        S4_GFx_LoadProcess |= 1;
        inst_GFx_LoadProcess = (Vtbl*)&Scaleform_GFx_ImageFileResourceCreator_vftable;
        atexit_atonexit(&atexit_Scaleform_GFx_ImageFileResourceCreator_CreateImageFileResourceData_inst);
    }

    Vtbl* vtbl = inst_GFx_LoadProcess;
    vtbl->unk08(&inst_GFx_LoadProcess, prfi);

    result->unk00 = &inst_GFx_LoadProcess;
    result->unk08 = prfi;
    return result;
}
}   // namespace ns_Scaleform_GFx_ImageFileResourceCreator_CreateImageFileResourceData

// @f4 0x142202df0  Scaleform/gfx/GFx_LoadProcess.cpp:676
namespace ns_Scaleform_GFx_ImageResourceCreator_CreateImageResourceData {
// src: PC_PDB_2019 0x142202df0
extern "C" int atexit(void (*func)());

namespace Scaleform {
namespace Render { class ImageBase {}; class ImageSource : public ImageBase {}; }
namespace GFx {

class ResourceData
{
public:
    typedef void* DataHandle;
    class DataInterface;
    DataInterface* pInterface;
    DataHandle hData;
};

// ImageResourceCreator object (vtable pointer only)
struct Creator
{
    struct VTable
    {
        void* dtor;
        void (*AddRef)(Creator* self, ResourceData::DataHandle hdata);
    };
    VTable* vtbl;
};

class ImageResourceCreator
{
public:
    static ResourceData CreateImageResourceData(Render::ImageSource* pimage);
};

}
}

extern Scaleform::GFx::Creator inst_GFx_LoadProcess_2; // static inst
extern unsigned int S5_GFx_LoadProcess; // inst guard ($S5)
extern void* Scaleform_GFx_ImageResourceCreator_vftable; // ImageResourceCreator vtable
void atexit_Scaleform_GFx_ImageResourceCreator_CreateImageResourceData_inst(); // inst atexit destructor

namespace Scaleform {
namespace GFx {

ResourceData ImageResourceCreator::CreateImageResourceData(Render::ImageSource* pimage)
{
    if (!(S5_GFx_LoadProcess & 1))
    {
        S5_GFx_LoadProcess |= 1;
        inst_GFx_LoadProcess_2.vtbl = (Creator::VTable*)&Scaleform_GFx_ImageResourceCreator_vftable;
        atexit(atexit_Scaleform_GFx_ImageResourceCreator_CreateImageResourceData_inst);
    }
    ResourceData rd;
    if (pimage)
    {
        inst_GFx_LoadProcess_2.vtbl->AddRef(&inst_GFx_LoadProcess_2, pimage);
        rd.pInterface = (ResourceData::DataInterface*)&inst_GFx_LoadProcess_2;
        rd.hData = pimage;
    }
    else
    {
        rd.pInterface = 0;
        rd.hData = 0;
    }
    return rd;
}

}
}
}   // namespace ns_Scaleform_GFx_ImageResourceCreator_CreateImageResourceData

// @f4 0x142203810  Scaleform/gfx/GFx_LoadProcess.cpp:722
namespace ns_Scaleform_GFx_SubImageResourceCreator_CreateSubImageResourceData {
struct Result_142203810
{
    void* unk00;
    void* unk08;
};

struct Vtbl_142203810
{
    void* unk00;
    void (*unk08)(void* self, void* arg);
};

extern uint32_t S6_GFx_LoadProcess;
extern Vtbl_142203810* inst_GFx_LoadProcess_3;
extern uint8_t atexit_Scaleform_GFx_SubImageResourceCreator_CreateSubImageResourceData_inst;
extern uint8_t Scaleform_GFx_SubImageResourceCreator_vftable;

void atexit_atonexit(void* arg);

Result_142203810* Scaleform_GFx_SubImageResourceCreator_CreateSubImageResourceData(Result_142203810* result, void* pinfo)
{
    if ((S6_GFx_LoadProcess & 1) == 0)
    {
        S6_GFx_LoadProcess |= 1;
        inst_GFx_LoadProcess_3 = (Vtbl_142203810*)&Scaleform_GFx_SubImageResourceCreator_vftable;
        atexit_atonexit(&atexit_Scaleform_GFx_SubImageResourceCreator_CreateSubImageResourceData_inst);
    }

    Vtbl_142203810* vtbl = inst_GFx_LoadProcess_3;
    vtbl->unk08(&inst_GFx_LoadProcess_3, pinfo);

    result->unk00 = &inst_GFx_LoadProcess_3;
    result->unk08 = pinfo;
    return result;
}
}   // namespace ns_Scaleform_GFx_SubImageResourceCreator_CreateSubImageResourceData

// @f4 0x142203890  Scaleform/render/Render_Image.h:1621
namespace ns_Scaleform_Render_WrapperImageSource_Decode {
struct WrapperImageSource;
struct Image;

struct WrapperImageSource
{
    uint8_t pad0[0x10];
    Image* pDelegate; // +0x10
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual void GetRect();
    virtual void GetMipmapCount();
    virtual void Decode();
};


void Scaleform_Render_WrapperImageSource_Decode(WrapperImageSource* apArg1)
{
    apArg1->pDelegate->Decode();
}
}   // namespace ns_Scaleform_Render_WrapperImageSource_Decode

// @f4 0x1422038a0  Scaleform/gfx/GFx_LoadProcess.h:518
namespace ns_Scaleform_GFx_LoadProcess_Execute {
struct LoadProcess;

struct LoadProcess
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_Read(void*, LoadProcess*, void*);

void Scaleform_GFx_LoadProcess_Execute(LoadProcess* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_Read(apArg1->m38, apArg1, apArg1->m30);
}
}   // namespace ns_Scaleform_GFx_LoadProcess_Execute

// @f4 0x1422038b0  Scaleform/render/Render_Image.h:1633
uint64_t Scaleform_Render_WrapperImageSource_GetAsImage(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422038c0  Scaleform/gfx/GFx_ImageResource.h:231
namespace ns_Scaleform_GFx_SubImageResource_GetBaseImageId {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x78];
    int m78; // +0x78
};

struct Object2
{
    int m0; // +0x0
};


Object2* Scaleform_GFx_SubImageResource_GetBaseImageId(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m78;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_SubImageResource_GetBaseImageId

// @f4 0x1422038d0  Scaleform/render/Render_Image.h:1614
namespace ns_Scaleform_Render_WrapperImageSource_GetFormat {
struct WrapperImageSource;
struct Image;

struct WrapperImageSource
{
    uint8_t pad0[0x10];
    Image* pDelegate; // +0x10
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
};


void Scaleform_Render_WrapperImageSource_GetFormat(WrapperImageSource* apArg1)
{
    apArg1->pDelegate->GetFormat();
}
}   // namespace ns_Scaleform_Render_WrapperImageSource_GetFormat

// @f4 0x1422038e0  Scaleform/gfx/GFx_MovieDef.h:664
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameUpdateSync {
struct LoadTaskData;

struct LoadTaskData
{
    uint8_t pad0[0xf8];
    void* pFrameUpdate; // +0xf8
    void* GetFrameUpdateSync();
};


void* LoadTaskData::GetFrameUpdateSync()
{
    return pFrameUpdate;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameUpdateSync

// @f4 0x1422038f0  Scaleform/gfx/GFx_LoadProcess.cpp:103
namespace ns_Scaleform_GFx_LoadStates_GetImageCreator {
struct LoadStates;
struct MovieDefBindStates;

struct LoadStates
{
    uint8_t pad0[0x10];
    MovieDefBindStates* m10; // +0x10
    void* GetImageCreator();
};

struct MovieDefBindStates
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* LoadStates::GetImageCreator()
{
    return m10->m20;
}
}   // namespace ns_Scaleform_GFx_LoadStates_GetImageCreator

// @f4 0x142203900  Scaleform/render/Render_Image.h:1613
namespace ns_Scaleform_Render_WrapperImageSource_GetImageType {
struct WrapperImageSource;
struct Image;

struct WrapperImageSource
{
    uint8_t pad0[0x10];
    Image* pDelegate; // +0x10
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
};


void Scaleform_Render_WrapperImageSource_GetImageType(WrapperImageSource* apArg1)
{
    apArg1->pDelegate->GetImageType();
}
}   // namespace ns_Scaleform_Render_WrapperImageSource_GetImageType

// @f4 0x142203910  Scaleform/gfx/GFx_LoadProcess.cpp:87
namespace ns_Scaleform_GFx_LoadStates_GetLoadTimeImageCreator {
namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class ImageCreator;

        class MovieDefBindStates
        {
        public:
            void* unk00[4];
            Ptr<ImageCreator> pImageCreator;
        };

        class LoadStates
        {
        public:
            enum
            {
                LoadImageData = 0x80
            };

            ImageCreator* GetLoadTimeImageCreator(unsigned int loadConstants) const;

            void* unk00[2];
            Ptr<MovieDefBindStates> pBindStates;
        };

        // src: PC_PDB_2019 0x142203910
        ImageCreator* LoadStates::GetLoadTimeImageCreator(unsigned int loadConstants) const
        {
            ImageCreator* creator = 0;
            if (!(loadConstants & LoadImageData))
            {
                ImageCreator* bound = pBindStates.GetPtr()->pImageCreator.GetPtr();
                if (bound)
                    creator = bound;
            }
            return creator;
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoadStates_GetLoadTimeImageCreator

// @f4 0x142203930  Scaleform/render/Render_Image.h:1616
namespace ns_Scaleform_Render_WrapperImageSource_GetMipmapCount {
struct WrapperImageSource;
struct ImageBase;

struct WrapperImageSource
{
    uint8_t pad0[0x10];
    ImageBase* pDelegate; // +0x10
};

struct ImageBase
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual void GetRect();
    virtual void GetMipmapCount();
};


void Scaleform_Render_WrapperImageSource_GetMipmapCount(WrapperImageSource* apArg1)
{
    apArg1->pDelegate->GetMipmapCount();
}
}   // namespace ns_Scaleform_Render_WrapperImageSource_GetMipmapCount

// @f4 0x142203940  Scaleform/gfx/GFx_Loader.h:1370
namespace ns_Scaleform_GFx_StateBag_GetParseControl {
struct StateBag;
struct Object2;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState();
    virtual void* GetStateAddRef(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetParseControl(StateBag* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->GetStateAddRef(0x10);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetParseControl

// @f4 0x142203970  Scaleform/gfx/GFx_Loader.h:1373
namespace ns_Scaleform_GFx_StateBag_GetProgressHandler {
struct StateBag;
struct Object2;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState();
    virtual void* GetStateAddRef(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetProgressHandler(StateBag* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->GetStateAddRef(0x11);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetProgressHandler

// @f4 0x1422039b0  Scaleform/render/Render_Image.h:1615
namespace ns_Scaleform_Render_WrapperImageSource_GetSize {
struct Object;
struct Image;

struct Object
{
    uint8_t pad0[0x10];
    Image* m10; // +0x10
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize(void*);
};


void* Scaleform_Render_WrapperImageSource_GetSize(Object* apArg1, void* apArg2)
{
    apArg1->m10->GetSize(apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_Render_WrapperImageSource_GetSize

// @f4 0x1422039e0  Scaleform/gfx/GFx_Loader.h:1419
namespace ns_Scaleform_GFx_StateBag_GetZlibSupport {
struct StateBag;
struct Object2;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState();
    virtual void* GetStateAddRef(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetZlibSupport(StateBag* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->GetStateAddRef(0x1d);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetZlibSupport

// @f4 0x142203a00  Scaleform/gfx/GFx_Log.h:183
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_IsVerboseActionErrors()
{
    return true;
}

// @f4 0x142203a10  Scaleform/gfx/GFx_LoadProcess.h:530
extern void Scaleform_GFx_MovieDataDef_LoadTaskData_OnMovieDataDefRelease(uint64_t);
extern void Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(uint64_t, uint64_t);

void Scaleform_GFx_LoadProcess_OnAbandon(int64_t self,char started)
{
  int64_t value1;

  if (started != '\0') {
    Scaleform_GFx_MovieDataDef_LoadTaskData_OnMovieDataDefRelease((uint64_t)(*(uint64_t *)(self + 0x38)));
  }
  if (((*(int64_t *)(self + 0x30) != 0) && (started == '\0')) &&
     (value1 = *(int64_t *)(*(int64_t *)(self + 0x30) + 0x38), value1 != 0)) {
    Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState((uint64_t)(value1), (uint64_t)(3));
  }
  return;
}

// @f4 0x142203a60  Scaleform/gfx/GFx_LoadProcess.cpp:120
namespace ns_Scaleform_GFx_LoadStates_OpenFile {
namespace Scaleform {

template <class C>
class Ptr {
public:
	C* pObject;
	C* operator->() const { return pObject; }
	operator C*() const { return pObject; }
	C* GetPtr() const { return pObject; }
};

class RefCountImplCore {
public:
	virtual ~RefCountImplCore();
	volatile int RefCount;
};

class File;
class Log;

class FileOpenerBase : public RefCountImplCore {
public:
	virtual File* OpenFile(const char* purl, int flags, int modes);
	virtual long long GetFileModifyTime(const char* purl);
	virtual File* OpenFileEx(const char* purl, Log* plog, int flags, int modes);
};

namespace GFx {

class Loader {
public:
	enum LoadConstants { LoadQuietOpen = 0x00200000 };
};

class State : public RefCountImplCore {
public:
	int SType;
};

template <class Derived>
class LogBase {
public:
	virtual ~LogBase();
	void LogError(const char* pfmt, ...) const;
};

class LogState : public State, public LogBase<LogState> {
public:
	Log* GetLog() const { return pLog ? pLog.GetPtr() : Scaleform_Log_GetGlobalLog(); }
	static Log* Scaleform_Log_GetGlobalLog();
	Ptr<Log> pLog;
};

class MovieDefBindStates : public RefCountImplCore {
public:
	Ptr<FileOpenerBase> pFileOpener;
};

class LoadStates : public RefCountImplCore {
public:
	File* OpenFile(const char* pfilename, unsigned loadConstants);
	Log* GetLog() const { return pLog->GetLog(); }

	Ptr<MovieDefBindStates> pBindStates;
	Ptr<LogState> pLog;
};

// src: PC_PDB_2019 0x142203a60
File* LoadStates::OpenFile(const char* pfilename, unsigned loadConstants)
{
	FileOpenerBase* pfileOpener = pBindStates->pFileOpener;
	if (!pfileOpener) {
		if (pLog && !(loadConstants & Loader::LoadQuietOpen))
			pLog->LogError("Loader failed to open '%s', FileOpener not installe", pfilename);
		return 0;
	}
	return pBindStates->pFileOpener->OpenFileEx(pfilename, (loadConstants & Loader::LoadQuietOpen) ? 0 : GetLog(), 0x21, 0666);
}

}
}
}   // namespace ns_Scaleform_GFx_LoadStates_OpenFile

// @f4 0x142203b00  Scaleform/gfx/GFx_LoadProcess.cpp:310
namespace ns_Scaleform_GFx_LoadProcess_ReadRgbaTag {
// src: PC_PDB_2019 0x142203b00

namespace Scaleform { namespace Render {

// A packed 32-bit color: either raw or as byte channels.
class Color
{
public:
    unsigned long Raw;      // 0x00
};

}} // Scaleform::Render

namespace Scaleform { namespace GFx {

// SWF tag codes; the color readers only care where the alpha tags begin.
enum TagType
{
    Tag_DefineShape2 = 0x16
};

class Stream
{
public:
    void ReadRgb(Render::Color* pc);
    void ReadRgba(Render::Color* pc);
};

// State of the movie being read. The input stream is the first member.
struct SWFProcessInfo
{
    Stream          Stream;                                     // 0x000
    unsigned char   m_unk[0x310 - sizeof(Scaleform::GFx::Stream)]; // 0x001
};

// Tracks the loading of one movie: its stream, the tags read so far and the
// alternate stream a nested load can switch to.
class LoadProcess
{
public:
    // The stream the next tag field is read from.
    Stream* GetStream()
    {
        return !pAltStream ? &ProcessInfo.Stream : pAltStream;
    }

    void ReadRgbaTag(Render::Color* pc, TagType tagType);

private:
    unsigned char   m_unk00[0x50];      // 0x000, loader task state and cached parse settings
    SWFProcessInfo  ProcessInfo;        // 0x050, header and input stream of the movie
    unsigned char   m_unk360[0xB8];     // 0x360, JPEG tables, frame tag arrays and counters
    Stream*         pAltStream;         // 0x418, stream used while loading a nested movie
};

void LoadProcess::ReadRgbaTag(Render::Color* pc, TagType tagType)
{
    if (tagType <= Tag_DefineShape2)
        GetStream()->ReadRgb(pc);
    else
        GetStream()->ReadRgba(pc);
}

}} // Scaleform::GFx
}   // namespace ns_Scaleform_GFx_LoadProcess_ReadRgbaTag

// @f4 0x142203b30  Scaleform/gfx/GFx_ResourceHandle.h:382
void Scaleform_RefCountImpl_Release(void*, void*);

void Scaleform_GFx_ResourceData_DataInterface_Release(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_Release(apArg2, apArg2);
}

// @f4 0x142203b40  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ExecuteTag {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize);
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
class ExecuteTag;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142203b40
template <>
void ArrayData<Scaleform::GFx::ExecuteTag*, AllocatorGH<Scaleform::GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, false>>::Resize(UPInt newSize)
{
    UPInt oldSize = this->Size;
    BaseType::ResizeNoConstruct(this, newSize);
    if (newSize > oldSize)
        AllocatorType::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
}
}   // namespace ns_Scaleform_ArrayData_Resize_ExecuteTag

// @f4 0x142203bc0  Scaleform/gfx/GFx_LoadProcess.cpp:109
extern uint64_t Scaleform_GFx_URLBuilder_ExtractFilePath(uint64_t);
extern void Scaleform_String_operator_assign_char(uint64_t, uint64_t);
extern void Scaleform_String_Clear(uint64_t);

void Scaleform_GFx_LoadStates_SetRelativePathForDataDef(int64_t self,int64_t pdef)
{
  char extractFilePath;

  self = self + 0x68;
  Scaleform_String_operator_assign_char((uint64_t)(self), (uint64_t)((*(uint64_t *)(*(int64_t *)(pdef + 0x40) + 0x48) & 0xfffffffffffffffc)
                        + 0xc));
  extractFilePath = (char)Scaleform_GFx_URLBuilder_ExtractFilePath((uint64_t)(self));
  if (extractFilePath == '\0') {
    Scaleform_String_Clear((uint64_t)(self));
    return;
  }
  return;
}

// @f4 0x142203c80  Scaleform/gfx/GFx_LoadProcess.cpp:177
namespace ns_Scaleform_GFx_LoadStates_SubmitBackgroundTask {
struct LoadStates;
struct TaskManager;

struct LoadStates
{
    uint8_t pad0[0x30];
    TaskManager* pTaskManager; // +0x30
    bool SubmitBackgroundTask();
};

struct TaskManager
{
    virtual void vf0();
    virtual unsigned char AddTask();
};


bool LoadStates::SubmitBackgroundTask()
{
    if (pTaskManager == 0)
    {
        return 0;
    }
    return (pTaskManager->AddTask() != 0);
}
}   // namespace ns_Scaleform_GFx_LoadStates_SubmitBackgroundTask

// @f4 0x142203cb0  Scaleform/gfx/GFx_LoadProcess.cpp:319
namespace ns_Scaleform_GFx_LoadProcess_TagArrayToFrame {
// src: PC_PDB_2019 0x142203cb0
namespace Scaleform {

template <int A, int B, int C> struct ArrayConstPolicy {};
template <class T, int SID> struct AllocatorGH {};
template <class T, class Allocator, class SizePolicy> struct ArrayData
{
    T* Data;
    unsigned __int64 Size;
};
template <class ArrayData> class ArrayBase
{
public:
    ArrayData Data;
    unsigned __int64 GetSize() const { return Data.Size; }
    void Clear();
};
template <class T, int SID, class SizePolicy> class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > {};

namespace GFx {

class ExecuteTag;

class DataAllocator
{
public:
    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
    void* Alloc(unsigned __int64 bytes)
    {
        bytes = (bytes + 7) & ~(unsigned __int64)7;
        if (bytes <= BytesLeft)
        {
            void* p = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return p;
        }
        return OverflowAlloc(bytes);
    }
private:
    void* OverflowAlloc(unsigned __int64 bytes);
};

struct LoadData_142203cb0
{
    char pad[0x10];
    DataAllocator TagMemAllocator; // +0x10
};

class TimelineDef
{
public:
    struct Frame
    {
        ExecuteTag** pTagPtrList;
        unsigned int TagCount;
        Frame() : pTagPtrList(0), TagCount(0) {}
    };
};

class LoadProcess
{
public:
    char pad[0x38];
    LoadData_142203cb0* pLoadData; // +0x38

    void* AllocTagMemory(unsigned __int64 bytes) { return pLoadData->TagMemAllocator.Alloc(bytes); }
    TimelineDef::Frame TagArrayToFrame(Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> >& tagArray);
};

TimelineDef::Frame LoadProcess::TagArrayToFrame(Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> >& tagArray)
{
    TimelineDef::Frame frame;
    if (tagArray.GetSize())
    {
        unsigned __int64 memSize = sizeof(ExecuteTag*) * tagArray.GetSize();
        frame.pTagPtrList = (ExecuteTag**)AllocTagMemory(memSize);
        if (frame.pTagPtrList)
        {
            memcpy(frame.pTagPtrList, tagArray.Data.Data, memSize);
            frame.TagCount = (unsigned int)tagArray.GetSize();
        }
        tagArray.Clear();
    }
    return frame;
}

}
}
}   // namespace ns_Scaleform_GFx_LoadProcess_TagArrayToFrame

// @f4 0x142b1aff0  Scaleform/kernel/sf_hash.h:518
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_LoadProcess()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

// @f4 0x142b1b030  Scaleform/gfx/GFx_LoadProcess.cpp:400
void atexit_Scaleform_GFx_static_inst();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_GFx_static_inst()
{
    atexit_atonexit(atexit_Scaleform_GFx_static_inst);
}

// @f4 0x142c01720
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceData_DataInterface_vftable;
extern void* inst_GFx_LoadProcess;

void atexit_Scaleform_GFx_ImageFileResourceCreator_CreateImageFileResourceData_inst()
{
    inst_GFx_LoadProcess = &Scaleform_GFx_ResourceData_DataInterface_vftable;
}

// @f4 0x142c01730
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceData_DataInterface_vftable;
extern void* inst_GFx_LoadProcess_2;

void atexit_Scaleform_GFx_ImageResourceCreator_CreateImageResourceData_inst()
{
    inst_GFx_LoadProcess_2 = &Scaleform_GFx_ResourceData_DataInterface_vftable;
}

// @f4 0x142c01740
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceData_DataInterface_vftable;
extern void* inst_GFx_LoadProcess_3;

void atexit_Scaleform_GFx_SubImageResourceCreator_CreateSubImageResourceData_inst()
{
    inst_GFx_LoadProcess_3 = &Scaleform_GFx_ResourceData_DataInterface_vftable;
}

// @f4 0x142c01750
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceData_DataInterface_vftable;
extern void* static_inst;

void atexit_Scaleform_GFx_static_inst()
{
    static_inst = &Scaleform_GFx_ResourceData_DataInterface_vftable;
}
