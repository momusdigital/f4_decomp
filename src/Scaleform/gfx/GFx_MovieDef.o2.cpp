// Functions of Scaleform/gfx/GFx_MovieDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <windows.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "shared/AllocInfo.h"
#include "shared/ArrData.h"

// @f4 0x1421fc040  Scaleform/kernel/SF_Atomic.h:722
namespace ns_Scaleform_AtomicOps_Scaleform_GFx_FrameBindData_Load_Acquire {
struct Obj
{
    void* f;
};

void* Scaleform_AtomicOps_Scaleform_GFx_FrameBindData_Load_Acquire(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_AtomicOps_Scaleform_GFx_FrameBindData_Load_Acquire

// @f4 0x1421fc050  Scaleform/kernel/SF_Atomic.h:722
namespace ns_Scaleform_AtomicOps_Scaleform_GFx_ResourceDataNode_Load_Acquire {
struct ResourceDataNode
{
    void* f;
    void* Scaleform_AtomicOps_Scaleform_GFx_ResourceDataNode_Load_Acquire();
};

void* ResourceDataNode::Scaleform_AtomicOps_Scaleform_GFx_ResourceDataNode_Load_Acquire()
{
    return f;
}
}   // namespace ns_Scaleform_AtomicOps_Scaleform_GFx_ResourceDataNode_Load_Acquire

// @f4 0x1421fc060  Scaleform/kernel/SF_Atomic.h:722
namespace ns_Scaleform_AtomicOps_Scaleform_GFx_ImportData_Load_Acquire {
struct Obj
{
    void* f;
};

void* Scaleform_AtomicOps_Scaleform_GFx_ImportData_Load_Acquire(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_AtomicOps_Scaleform_GFx_ImportData_Load_Acquire

// @f4 0x1421fc070  Scaleform/kernel/SF_Atomic.h:668
namespace ns_Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire {
// Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire(int* p)
{
    return *p;
}
}   // namespace ns_Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire

// @f4 0x1421fc080  Scaleform/kernel/SF_Atomic.h:755
namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_FontDataUseNode_Load_Acquire {
struct Obj
{
    void* f;
    void* Scaleform_AtomicValueBase_Scaleform_GFx_FontDataUseNode_Load_Acquire();
};

void* Obj::Scaleform_AtomicValueBase_Scaleform_GFx_FontDataUseNode_Load_Acquire()
{
    return f;
}
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_FontDataUseNode_Load_Acquire

// @f4 0x1421fc090  Scaleform/kernel/SF_Atomic.h:755
namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_FrameBindData_Load_Acquire {
namespace Scaleform {
namespace GFx {
struct FrameBindData;
}

// Atomic value holder; the stored pointer is read with acquire semantics.
// src: PC_PDB_2019 0x1421fc090
template <class T>
class AtomicValueBase {
public:
    T Load_Acquire() const { return Value; }

    T Value;
};

} // namespace Scaleform

template class Scaleform::AtomicValueBase<Scaleform::GFx::FrameBindData*>;
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_FrameBindData_Load_Acquire

// @f4 0x1421fc0a0  Scaleform/kernel/SF_Atomic.h:755
namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_ResourceDataNode_Load_Acquire {
struct Obj
{
    void* f;
    void* Scaleform_AtomicValueBase_Scaleform_GFx_ResourceDataNode_Load_Acquire();
};

void* Obj::Scaleform_AtomicValueBase_Scaleform_GFx_ResourceDataNode_Load_Acquire()
{
    return f;
}
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_ResourceDataNode_Load_Acquire

// @f4 0x1421fc0b0  Scaleform/kernel/SF_Atomic.h:755
namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_ImportData_Load_Acquire {
struct Obj
{
    void* f;
    void* Scaleform_AtomicValueBase_Scaleform_GFx_ImportData_Load_Acquire();
};

void* Obj::Scaleform_AtomicValueBase_Scaleform_GFx_ImportData_Load_Acquire()
{
    return f;
}
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_ImportData_Load_Acquire

// @f4 0x1421fc0c0  Scaleform/gfx/GFx_Log.h:245
class StreamLog
{
public:
    virtual void unknown000();
    virtual void unknown008(void* context, const char* format, va_list args);
};

struct LogContext
{
    uint32_t unknown000;
};

StreamLog* Scaleform_GFx_Stream_GetLog(StreamLog* object);

void Scaleform_GFx_LogBase_Scaleform_GFx_Stream_LogWarning(StreamLog* object, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    StreamLog* logger = Scaleform_GFx_Stream_GetLog(object);
    if (logger != NULL)
    {
        LogContext context;
        context.unknown000 = 0x21000;
        logger->unknown008(&context, format, args);
        va_end(args);
    }
}

// @f4 0x1421fc110  Scaleform/gfx/GFx_MovieDef.cpp:1281
namespace ns_Scaleform_GFx_MatchFileNames {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };
    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~3ull);
    }

    char operator[](unsigned __int64 index) const {
        return GetData()->Data[index];
    }
};

static inline int ToLowerAscii(char c) {
    int ch = c;
    if (ch >= 'A' && ch <= 'Z') {
        ch += 0x20;
    }
    return ch;
}

bool ComparePaths(const String& path1, const String& path2) {
    int i2 = static_cast<int>(path2.GetData()->Size) - 1;
    int i1 = static_cast<int>(path1.GetData()->Size) - 1;
    if ((i1 < 0 || i2 < 0) && i1 != i2) {
        return false;
    }
    while (i1 >= 0 && i2 >= 0) {
        char c1 = path1[i1];
        if (c1 == '\\' || c1 == '/') {
            char c2 = path2[i2];
            if (c2 == '\\' || c2 == '/') {
                return true;
            }
        }
        if (ToLowerAscii(c1) != ToLowerAscii(path2[i2])) {
            return false;
        }
        --i1;
        --i2;
    }
    if (i2 == i1) {
        return true;
    }
    char c = (i2 < i1) ? path1[i1] : path2[i2];
    return c == '\\' || c == '/';
}

}
}   // namespace ns_Scaleform_GFx_MatchFileNames

// @f4 0x1421fc200  Scaleform/render/Render_Font.h:204
namespace ns_Scaleform_Render_Font_MatchSubstituteFont {
namespace Scaleform {
class String { public: static int CompareNoCase(const char* a, const char* b); };
template <class C, int Stat>
class RefCountBase {
public:
    virtual ~RefCountBase();
    volatile int RefCount;
};
namespace Render {
class Font : public RefCountBase<Font, 75> {
public:
    enum { FF_Bold = 1, FF_Italic = 2, FF_BoldItalic = 3, FF_DeviceFont = 0x10, FF_CodePage_Mask = 0x300 };
    virtual const char* GetName() const;
    unsigned GetFontFlags() const { return FontFlags; }
    bool MatchFontFlags(unsigned matchFlags) const {
        unsigned matchMask = ((matchFlags & FF_CodePage_Mask) ? FF_CodePage_Mask : 0) | (matchFlags & FF_DeviceFont) | FF_BoldItalic;
        return ((FontFlags & matchMask) == (matchFlags & (FF_CodePage_Mask | FF_DeviceFont | FF_BoldItalic)));
    }
    bool MatchFont(const char* name, unsigned matchFlags) const {
        return MatchFontFlags(matchFlags) && !String::CompareNoCase(GetName(), name);
    }
    bool MatchSubstituteFont(Font* fd) const;
    float Ascent, Descent, Leading;   // 10
    unsigned FontFlags;               // 1c
};
}
}

// src: PC_PDB_2019 0x1421fc200
bool Scaleform::Render::Font::MatchSubstituteFont(Font* fd) const {
    unsigned matchFlags = fd->GetFontFlags() & (FF_CodePage_Mask | FF_BoldItalic);
    return MatchFont(fd->GetName(), matchFlags);
}
}   // namespace ns_Scaleform_Render_Font_MatchSubstituteFont

// @f4 0x1421fc2a0  Scaleform/gfx/GFx_MovieDef.cpp:747
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_NotifyFrameUpdated {
struct LoadTaskData;
struct LoadUpdateSync;

struct LoadTaskData
{
    uint8_t pad0[0xf8];
    LoadUpdateSync* mf8; // +0xf8
    void NotifyFrameUpdated();
};

struct LoadUpdateSync
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

void Scaleform_Mutex_DoLock(void*);
void Scaleform_WaitCondition_NotifyAll(void*);
void Scaleform_Mutex_Unlock(void*);

void LoadTaskData::NotifyFrameUpdated()
{
    void* value2 = mf8;
    if (mf8 != 0)
    {
        LoadUpdateSync* value = mf8;
        Scaleform_Mutex_DoLock(&mf8->m10);
        Scaleform_WaitCondition_NotifyAll(&mf8->m38);
        Scaleform_Mutex_Unlock(&value->m10);
        value2 = value;
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_NotifyFrameUpdated

// @f4 0x1421fc330  Scaleform/gfx/GFx_MovieDef.h:1658
struct MovieBindProcess {
    uint8_t pad0[0x38];
    uint8_t* pBindData;
};

void Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(void* target, int mode);

void Scaleform_GFx_MovieBindProcess_OnAbandon(MovieBindProcess* self, bool flag) {
    uint8_t* target = self->pBindData;
    if (target == 0)
        return;
    if (flag) {
        target[0xf8] = 1;
        return;
    }
    Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(target, 3);
}

// @f4 0x1421fc360  Scaleform/gfx/GFx_MovieDef.cpp:365
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_OnMovieDataDefRelease {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        uint8_t unknown000[0xe4];
        int32_t unknown0e4;
        uint8_t unknown0e8[4];
        uint8_t unknown0ec;
    };
};

}
}

void Scaleform_GFx_MovieDataDef_LoadTaskData_OnMovieDataDefRelease(Scaleform::GFx::MovieDataDef::LoadTaskData* object)
{
    if (object->unknown0e4 <= 1)
        object->unknown0ec = 1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_OnMovieDataDefRelease

// @f4 0x1421fc380  Scaleform/gfx/GFx_MovieDef.cpp:1899
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_OnMovieDefRelease {
extern void (*imp_EnterCriticalSection)(void*);
extern void (*imp_LeaveCriticalSection)(void*);

void Scaleform_Mutex_DoLock(void* p);
void Scaleform_WaitCondition_NotifyAll(void* p);
void Scaleform_Mutex_Unlock(void* p);

struct MovieDataDef {
    uint8_t unk00[0x40];
    void* unk40;
};

struct BindTaskData {
    uint8_t unk00[0x18];
    MovieDataDef* unk18;
    uint64_t unk20;
    uint8_t unk28[0x20];
    CRITICAL_SECTION cs48;
    uint8_t unk70[0x8];
    uint64_t unk78;
    uint8_t unk80[0x18];
    CRITICAL_SECTION cs98;
    uint8_t unkC0[0x20];
    int32_t flagsE0;
    uint8_t unkE4[0x14];
    uint8_t flagF8;
    void OnMovieDefRelease();
};

void BindTaskData::OnMovieDefRelease()
{
    imp_EnterCriticalSection(&cs48);
    unk78 = 0;
    imp_LeaveCriticalSection(&cs48);

    imp_EnterCriticalSection(&cs98);
    unk20 = 0;
    imp_LeaveCriticalSection(&cs98);

    if ((flagsE0 & 0xf) <= 1)
        flagF8 = 1;

    MovieDataDef* inner = unk18;
    void* target = inner->unk40;
    void* block = *(void**)((uint8_t*)target + 0xf8);
    if (block) {
        Scaleform_Mutex_DoLock((uint8_t*)block + 0x10);
        Scaleform_WaitCondition_NotifyAll((uint8_t*)*(void**)((uint8_t*)target + 0xf8) + 0x38);
        Scaleform_Mutex_Unlock((uint8_t*)block + 0x10);
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_OnMovieDefRelease

// @f4 0x1421fc420  Scaleform/gfx/GFx_MovieDef.cpp:75
namespace ns_Scaleform_GFx_DataAllocator_OverflowAlloc {
// src: PC_PDB_2019 0x1421fc420
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp line 74 (DataAllocator::OverflowAlloc)
// Layout: GFx_MovieDef.h (DataAllocator, Block); Kernel/SF_Memory.h (MemoryHeap, SF_HEAP_ALLOC expands to a heap Alloc call)

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class MemoryHeap
{
public:
    virtual void Reserved0() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void Reserved3() { }
    virtual void Reserved4() { }
    virtual void Reserved5() { }
    virtual void Reserved6() { }
    virtual void Reserved7() { }
    virtual void Reserved8() { }
    virtual void Reserved9() { }
    virtual void* Alloc(UPInt size, unsigned tags);
};

namespace GFx {

class DataAllocator
{
    struct Block
    {
        Block*      pNext;
    };

    enum AllocConstants
    {
        BlockSize = 8192 - sizeof(Block*) - 8
    };

    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;

    inline void* AllocIndividual(UPInt bytes);

public:
    void* OverflowAlloc(UPInt bytes);
};

inline void* DataAllocator::AllocIndividual(UPInt bytes)
{
    Block* pblock = (Block*) pHeap->Alloc(bytes + sizeof(Block), 0);
    if (!pblock)
        return 0;
    pblock->pNext = pAllocations;
    pAllocations = pblock;
    return pblock + 1;
}

void* DataAllocator::OverflowAlloc(UPInt bytes)
{
    if (bytes > BlockSize / 2)
        return AllocIndividual(bytes);

    if (bytes > BytesLeft)
    {
        Block* pblock = (Block*) pHeap->Alloc(BlockSize + sizeof(Block), 0);
        if (!pblock)
            return 0;
        pblock->pNext = pAllocations;
        pAllocations = pblock;
        pCurrent = (UByte*) (pblock + 1);
        BytesLeft = BlockSize;
    }

    void* pmem = pCurrent;
    pCurrent += bytes;
    BytesLeft -= bytes;

    return pmem;
}

} // namespace GFx

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DataAllocator_OverflowAlloc

// @f4 0x1421fc4f0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Ptr_MovieDefImpl {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_Ptr_MovieDefImpl(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_GFx_Resource_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Ptr_MovieDefImpl

// @f4 0x1421fc550  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Ptr_MovieDefImpl_AllocatorGH_264 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl_AllocatorGH_264(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_Ptr_MovieDefImpl_AllocatorGH_264(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl_AllocatorGH_264(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_GFx_Resource_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Ptr_MovieDefImpl_AllocatorGH_264

// @f4 0x1421fc5b0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Ptr_MovieDefImpl_AllocatorLH_264 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_MovieDefImpl_264(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_Ptr_MovieDefImpl_AllocatorLH_264(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_MovieDefImpl_264(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_GFx_Resource_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Ptr_MovieDefImpl_AllocatorLH_264

// @f4 0x1421fc610  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_String {
extern void Scaleform_String_ctor_SF_String(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_String(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_String(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_String((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + (self[1] + -1) * 8;
  if (value1 != 0) {
    Scaleform_String_ctor_SF_String((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_String

// @f4 0x1421fc660  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_FontResource {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { class FontResource; }

    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = p;
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421fc660
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::FontResource*, AllocatorGH<GFx::FontResource*, 2>, ArrayDefaultPolicy>::PushBack(GFx::FontResource* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_FontResource

// @f4 0x1421fc6e0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_SceneInfo {
// Scaleform types (not in shared headers; Q5 flagged, accepted)

namespace Scaleform {

template <class T, uint32_t N>
struct AllocatorLH {
    T stackData[N];
    T* pHeap;
};

struct ArrayDefaultPolicy {
    uint64_t Capacity;
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    uint64_t Size;
    Allocator Allocator_;
    Policy Policy_;
};

template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    void PushBack(const T& val);
};

struct AllocatorDHBase {
    void* pHeap;
};

template <class T, uint32_t N>
struct AllocatorDH : AllocatorDHBase {
    T stackData[N];
};

// ArrayDataDH - the inner data of ArrayDH (32 bytes total)
template <class T, class Pol>
struct ArrayDataDH {
    T* Data;
    uint64_t Size;
    Pol Policy;
    void* pHeap;
};

template <class T, uint32_t N, class Pol>
struct ArrayDH {
    ArrayDataDH<T, Pol> Data;
};

struct StringDH {
    uint16_t* Data;
    void* pHeap;
};

namespace GFx {

namespace MovieDataDef {

struct FrameLabelInfo {
    uint16_t* Name;
    unsigned int Frame;
};

struct SceneInfo {
    StringDH Name;
    unsigned int Offset;
    unsigned int NumFrames;
    ArrayDH<FrameLabelInfo, 2, ArrayDefaultPolicy> Labels;
};

} // namespace MovieDataDef

} // namespace GFx

} // namespace Scaleform

// External declarations (callees by FUN_ address)
void __fastcall Scaleform_ArrayDataBase_ResizeNoConstruct_SceneInfo(
    Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,
        Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* pArr,
    uint64_t newSize);

void __fastcall Scaleform_StringDH_CopyConstructHelper(
    Scaleform::StringDH* dst,
    const Scaleform::StringDH* src,
    void* heap);

void __fastcall Scaleform_ArrayDataDH_Append_MovieDataDef(
    Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* srcData,
    uint64_t srcSize);

// PushBack implementation
template <>
void Scaleform::ArrayData<
    Scaleform::GFx::MovieDataDef::SceneInfo,
    Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
    Scaleform::ArrayDefaultPolicy>::PushBack(
    const Scaleform::GFx::MovieDataDef::SceneInfo& val) // src: PC_PDB_2019 0x1421fc6e0
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_SceneInfo(this, this, this->Size + 1);

    Scaleform::GFx::MovieDataDef::SceneInfo* pNew =
        &this->Data[this->Size - 1];

    if (pNew != nullptr) {
        Scaleform_StringDH_CopyConstructHelper(&pNew->Name, &val.Name, val.Name.pHeap);
        pNew->Offset = val.Offset;
        pNew->NumFrames = val.NumFrames;
        Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
            Scaleform::ArrayDefaultPolicy>* pLabels = &pNew->Labels.Data;
        pLabels->Data = nullptr;
        pLabels->Size = 0;
        pLabels->Policy.Capacity = 0;
        pLabels->pHeap = val.Labels.Data.pHeap;
        Scaleform_ArrayDataDH_Append_MovieDataDef(pLabels, val.Labels.Data.Data, val.Labels.Data.Size);
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_SceneInfo

// @f4 0x1421fc760  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Ptr_MovieDefImpl {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_Ptr_MovieDefImpl(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_GFx_Resource_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Ptr_MovieDefImpl

// @f4 0x1421fc7c0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Ptr_MovieDefImpl_AllocatorGH_264 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl_AllocatorGH_264(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_Ptr_MovieDefImpl_AllocatorGH_264(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl_AllocatorGH_264(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_GFx_Resource_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Ptr_MovieDefImpl_AllocatorGH_264

// @f4 0x1421fc820  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Ptr_MovieDefImpl_AllocatorLH_264 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_MovieDefImpl_264(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_Ptr_GFx_MovieDefImpl_264(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_MovieDefImpl_264(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_GFx_Resource_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Ptr_MovieDefImpl_AllocatorLH_264

// @f4 0x1421fc880  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_String {
extern void Scaleform_String_ctor_SF_String(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_String(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_String(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_String((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + (self[1] + -1) * 8;
  if (value1 != 0) {
    Scaleform_String_ctor_SF_String((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_String

// @f4 0x1421fcca0  Scaleform/gfx/GFx_MovieDef.cpp:1111
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Release {
void Scaleform_RefCountImpl_Release(void*, void*);

void Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Release(void* apArg1, void* hdata)
{
    Scaleform_RefCountImpl_Release(hdata, hdata);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Release

// @f4 0x1421fccb0  Scaleform/gfx/GFx_MovieDef.cpp:2299
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_Release {
void Scaleform_RefCountImpl_Release(void*, void*);

void Scaleform_GFx_GFxMovieDefImplKeyInterface_Release(void* apArg1, void* hdata)
{
    Scaleform_RefCountImpl_Release(hdata, hdata);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_Release

// @f4 0x1421fccc0  Scaleform/gfx/GFx_LoadProcess.h:509
namespace ns_Scaleform_GFx_LoadProcess_ReportProgress {
struct String
{
    void* m0;
    int m8;
    int mc;
    int m10;
    int m14;
};

struct TagInfo
{
    int m0;
    int m4;
    int m8;
    int mc;
};

struct Object5
{
    uint8_t pad0[0x8];
    volatile long m8;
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
    virtual void vf12(Object5*);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" String* Scaleform_String_ctor_SF_String(String*, const String*, const TagInfo*, bool);

struct ProgressHandler
{
    virtual void vf0();
    virtual void ProgressUpdate();
    virtual void* LoadTagUpdate(String*, bool);
};

struct LoadStates
{
    uint8_t pad0[0x28];
    ProgressHandler* pProgressHandler;
};

struct LoadProcess
{
    uint8_t pad0[0x18];
    LoadStates* pLoadStates_pObject;

    void ReportProgress(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite);
};

void LoadProcess::ReportProgress(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite)
{
    ProgressHandler* pBindProcess = this->pLoadStates_pObject->pProgressHandler;
    if (pBindProcess == 0)
        return;

    String str;
    int tag8 = tagInfo.m8;
    int tag12 = tagInfo.mc;
    int tag4 = tagInfo.m4;
    int tag0 = tagInfo.m0;

    Scaleform_String_ctor_SF_String(&str, &fileURL, &tagInfo, calledFromDefSprite);
    str.m8 = tag0;
    str.mc = tag4;
    str.m10 = tag8;
    str.m14 = tag12;

    pBindProcess->LoadTagUpdate(&str, calledFromDefSprite);

    Object5* ref = (Object5*)(((uintptr_t)str.m0) & ~(uintptr_t)3);
    if (_InterlockedDecrement(&ref->m8) == 0)
        Scaleform_Memory_pGlobalHeap->vf12(ref);
}
}   // namespace ns_Scaleform_GFx_LoadProcess_ReportProgress

// @f4 0x1421fcda0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_FontResource {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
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
};
}

namespace Scaleform {
namespace GFx {
class FontResource;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fcda0
template <>
void ArrayDataBase<Scaleform::GFx::FontResource*, AllocatorGH<Scaleform::GFx::FontResource*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::FontResource*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::FontResource**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::FontResource*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::FontResource**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::FontResource*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_FontResource

// @f4 0x1421fce40  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TimelineDef_Frame_AllocatorLH {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class ExecuteTag;

class TimelineDef
{
public:
    struct Frame
    {
        Scaleform::GFx::ExecuteTag** pTagPtrList;
        unsigned int TagCount;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fce40
template <>
void ArrayDataBase<Scaleform::GFx::TimelineDef::Frame, AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::TimelineDef::Frame*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::TimelineDef::Frame) * newCapacity);
        } else {
            Data = (Scaleform::GFx::TimelineDef::Frame*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::TimelineDef::Frame) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TimelineDef_Frame_AllocatorLH

// @f4 0x1421fcee0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_SceneInfo {
namespace Scaleform {

typedef unsigned __int64 UPInt;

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

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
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
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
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
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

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

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace MovieDataDef { struct SceneInfo { char pad[56]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x1421fcee0
template void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_SceneInfo

// @f4 0x1421fcf80  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_MovieDefImpl {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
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
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fcf80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_MovieDefImpl

// @f4 0x1421fd020  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_MovieDefImpl_AllocatorGH_264 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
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
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd020
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_MovieDefImpl_AllocatorGH_264

// @f4 0x1421fd0c0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_MovieDefImpl_AllocatorLH_264 {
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
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd0c0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_MovieDefImpl_AllocatorLH_264

// @f4 0x1421fd160  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_String {
namespace Scaleform {

typedef unsigned __int64 UPInt;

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

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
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
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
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
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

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

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { class String { char pad[8]; }; }
namespace Scaleform {

// src: PC_PDB_2019 0x1421fd160
template void ArrayDataBase<String, AllocatorGH<String, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_String

// @f4 0x1421fd200  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Reset_MovieDataDef {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ConstructorMov_DestructArray_SceneInfo(uint64_t, uint64_t);

void Scaleform_AutoPtr_Reset_MovieDataDef(int64_t *self,uint64_t *p,char owner)
{
  uint64_t *value1;

  value1 = (uint64_t *)*self;
  if (value1 != p) {
    if ((value1 != (uint64_t *)0x0) && ((char)self[1] != '\0')) {
      *(uint8_t *)(self + 1) = 0;
      Scaleform_ConstructorMov_DestructArray_SceneInfo((uint64_t)(*value1), (uint64_t)(value1[1]));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *self = (int64_t)p;
  }
  if ((p == (uint64_t *)0x0) || (owner == '\0')) {
    *(uint8_t *)(self + 1) = 0;
  }
  else {
    *(uint8_t *)(self + 1) = 1;
  }
  return;
}
}   // namespace ns_Scaleform_AutoPtr_Reset_MovieDataDef

// @f4 0x1421fd2a0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_TimelineDef_Frame {
namespace Scaleform
{
namespace GFx
{
namespace TimelineDef
{
struct Frame
{
    void* pTagPtrList;
    unsigned int TagCount;
};
}
}

template <class T, int N>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

template <class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    void Resize(unsigned __int64 newSize);
};
}

// src: PC_PDB_2019 0x1421fd2a0
void Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = this->Size;
    if (newSize < oldSize)
    {
        if (newSize < (this->Capacity >> 1))
        {
            this->Reserve(this, newSize);
        }
    }
    else if (newSize > this->Capacity)
    {
        this->Reserve(this, newSize + (newSize >> 2));
    }
    this->Size = newSize;
    if (newSize > oldSize)
    {
        Scaleform::GFx::TimelineDef::Frame* frame = this->Data + oldSize;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (frame)
                {
                    frame->pTagPtrList = 0;
                    frame->TagCount = 0;
                }
                ++frame;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_TimelineDef_Frame

// @f4 0x1421fd330  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FontResource {
extern "C" void Scaleform_ArrayDataBase_Reserve_FontResource(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_FontResource(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_FontResource(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FontResource

// @f4 0x1421fd390  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TimelineDef_Frame_AllocatorLH {
extern "C" void Scaleform_ArrayDataBase_Reserve_TimelineDef_Frame(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_TimelineDef_Frame(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_TimelineDef_Frame(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TimelineDef_Frame_AllocatorLH

// @f4 0x1421fd3f0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_SceneInfo {
namespace Scaleform {

typedef size_t UPInt;

template <class T> class ConstructorMov {
public:
    static void DestructArray(T* p, UPInt count);
};

template <class T, int SID> struct AllocatorLH : ConstructorMov<T> {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity; // +0x00
};

namespace GFx {
class MovieDataDef {
public:
    struct SceneInfo {
        void* Name;        // +0x00
        uint32_t Offset;   // +0x08
        uint32_t NumFrames; // +0x0C
        void* Labels;      // +0x10
        UPInt LabelCount;  // +0x18
        UPInt LabelPolicy; // +0x20
        void* unk28;       // +0x28
        void* unk30;       // +0x30
    };
};
} // namespace GFx

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;           // +0x00
    UPInt Size;        // +0x08
    SizePolicy Policy; // +0x10
};

// Changes the element count without constructing new elements: destroys the cut-off tail (shrinking the buffer when it
// drops below half its capacity) or grows the capacity by a quarter beyond the new size.
template <>
void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, UPInt newSize) // src: PC_PDB_2019 0x1421fd3f0
{
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1)) {
            Reserve(pheapAddr, newSize);
        }
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_SceneInfo

// @f4 0x1421fd490  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorGH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd490
template <>
void ArrayDataBase<MovieDefPtr, AllocatorGH<MovieDefPtr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorGH<MovieDefPtr, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl

// @f4 0x1421fd540  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl_AllocatorGH_264 {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;

	struct ArrayDefaultPolicy
	{
		UPInt GetCapacity() const { return Capacity; }

		UPInt Capacity;
	};

	template <class T, int SID>
	struct AllocatorGH
	{
		static void DestructArray(T* prange, UPInt count)
		{
			prange += count - 1;
			for (UPInt i = 0; i < count; ++i, --prange)
			{
				prange->~T();
			}
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		typedef T ValueType;

		void Reserve(const void* pheapAddr, UPInt newCapacity);

		void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

		ValueType* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	namespace GFx
	{
		class Resource
		{
		public:
			void Release();
		};

		class MovieDefImpl : public Resource
		{
		};
	}

	template <class C>
	class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
			{
				pObject->Release();
			}
		}

		C* pObject;
	};
}

// src: PC_PDB_2019 0x1421fd540
template <class T, class Allocator, class SizePolicy>
void Scaleform::ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
	UPInt oldSize = Size;
	if (newSize < oldSize)
	{
		Allocator::DestructArray(Data + newSize, oldSize - newSize);
		if (newSize < (Policy.GetCapacity() >> 1))
		{
			Reserve(pheapAddr, newSize);
		}
	}
	else if (newSize > Policy.GetCapacity())
	{
		Reserve(pheapAddr, newSize + (newSize >> 2));
	}
	Size = newSize;
}

template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl_AllocatorGH_264

// @f4 0x1421fd5f0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl_AllocatorLH_264 {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd5f0
template <>
void ArrayDataBase<MovieDefPtr, AllocatorLH<MovieDefPtr, 264>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<MovieDefPtr, 264>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDefImpl_AllocatorLH_264

// @f4 0x1421fd6a0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_String {
// src: PC_PDB_2019 0x1421fd6a0 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const String& src) : HeapTypeBits(src.HeapTypeBits) { AtomicOps<long>::ExchangeAdd_NoSync(&GetData()->RefCount, 1); }
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t c) { Capacity = c; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct, the allocation info passed to the heap: the statistics id)
    struct AllocInfo
    {
        AllocInfo() : StatId(0) {}
        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
        AllocInfo(const AllocInfo& src) : StatId(src.StatId) {}

        unsigned StatId;
    };

    // The library's Memory class wraps the global heap; its pointer has no name in the shared map.
    class Memory
    {
    public:
        static void* Alloc(size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
        static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (allocator class template, the global-heap array allocator)
    template <int id>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void*, size_t size, const char*, unsigned) { return Memory::Alloc(size, AllocInfo(id, 0, 0)); }
        static void* Realloc(void* p, size_t newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
        static void Free(void* p)
        {
            if (p)
                Memory::Free(p);
        }
    };

    template <class Elem, int id>
    struct AllocatorGH : public AllocatorBaseGH<id>
    {
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }

        static bool IsMovable() { return true; }
        static void Construct(void* p, const Elem& source) { ::new (p) Elem(source); }
        static void Destruct(Elem* p) { p->~Elem(); }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; GetCapacity, Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        size_t GetCapacity() const { return Policy.GetCapacity(); }
        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;
            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Alloc::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Alloc::IsMovable())
                    {
                        Data = (Elem*)Alloc::Realloc(Data, sizeof(Elem) * newCapacity, 0, 0);
                    }
                    else
                    {
                        Elem* newData = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Alloc::Construct(&newData[i], Data[i]);
                            Alloc::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Alloc::Destruct(&Data[i]);
                        Alloc::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                }
                Policy.SetCapacity(newCapacity);
            }
        }
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<String, AllocatorGH<String, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorGH<String, 2>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_String

// @f4 0x1421fdda0  Scaleform/kernel/sf_hash.h:1295
namespace ns_Scaleform_Hash_Set_ShapeMeshProvider {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_ShapeMeshProvider(void*, void*, void*);

void Scaleform_Hash_Set_ShapeMeshProvider(void* apArg1, void* key, void* value)
{
    StackObj20 e;
    e.m8 = value;
    e.m0 = key;
    Scaleform_HashSetBase_Set_ShapeMeshProvider(apArg1, apArg1, &e);
}
}   // namespace ns_Scaleform_Hash_Set_ShapeMeshProvider

// @f4 0x1421fddc0  Scaleform/kernel/sf_hash.h:1295
namespace ns_Scaleform_Hash_Set_StringLH {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_ResourceId_StringLH(void*, void*, void*);

void Scaleform_Hash_Set_StringLH(void* apArg1, void* key, void* value)
{
    StackObj20 e;
    e.m8 = value;
    e.m0 = key;
    Scaleform_HashSetBase_Set_ResourceId_StringLH(apArg1, apArg1, &e);
}
}   // namespace ns_Scaleform_Hash_Set_StringLH

// @f4 0x1421fddf0  Scaleform/gfx/GFx_MovieDef.cpp:1928
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
class Mutex
{
public:
    uint8_t unknown000[0x10];
    void DoLock();
    void Unlock();
};

class WaitCondition
{
public:
    void NotifyAll();
};
}

struct TaskSystem
{
    uint8_t unknown000[0x10];
    Scaleform::Mutex mutex;
    uint8_t unknown020[0x18];
    Scaleform::WaitCondition condition;
};

struct BindTaskData
{
    uint8_t unknown000[0xe0];
    uint32_t bindState;
    TaskSystem* taskSystem;
    void SetBindState(unsigned int state);
};

void BindTaskData::SetBindState(unsigned int newState)
{
    TaskSystem* taskSystem = this->taskSystem;
    if (taskSystem)
    {
        taskSystem->mutex.DoLock();
        bindState = newState;
        this->taskSystem->condition.NotifyAll();
        taskSystem->mutex.Unlock();
    }
    else
        bindState = newState;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState

// @f4 0x1421fdee0  Scaleform/kernel/sf_stringhash.h:77
namespace ns_Scaleform_StringHash_SetCaseInsensitive {
struct StringData {
    uint64_t header;
    uint32_t unk08;
    char data[1];
};

struct String {
    uintptr_t tagged;
};

struct KeyValue {
    const String* key;
    const uint8_t* value;
};

struct Table {
    uint64_t unk00;
    int64_t indexMask;
    uint8_t unk10[0x18];
    uint8_t entries[1];
};

struct Container {
    Table* table;
};

extern "C" uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* text, uint64_t length, uint32_t seed);
extern "C" int64_t Scaleform_HashSetBase_findIndexCore_bool_NoCaseKey(Container* container, const String* const* key, uint64_t maskedHash);
extern "C" void Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef_2(Container* container, Container* context, const KeyValue* pair, uint64_t hash);

static inline uint64_t Hash(const String* ref)
{
    StringData* data = (StringData*)(ref->tagged & ~3);
    const char* text = data->data;
    uint64_t length = data->header & 0x7fffffffffffffff;
    return Scaleform_String_BernsteinHashFunctionCIS(text, length, 0x1505);
}

void Scaleform_StringHash_SetCaseInsensitive(Container* container, const String* key, const uint8_t* value)
{
    const String* keySlot = key;
    if (container->table != 0) {
        uint64_t hash = Hash(key);
        int64_t index = Scaleform_HashSetBase_findIndexCore_bool_NoCaseKey(container, &keySlot, container->table->indexMask & hash);
        if (index >= 0 && container->table != 0 && index <= container->table->indexMask) {
            container->table->entries[index * 0x20] = *value;
            return;
        }
    }
    KeyValue pair;
    pair.key = key;
    pair.value = value;
    StringData* __restrict data = (StringData*)(key->tagged & ~3);
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(data->data, data->header & 0x7fffffffffffffff, 5381);
    Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef_2(container, container, &pair, hash);
}
}   // namespace ns_Scaleform_StringHash_SetCaseInsensitive

// @f4 0x1421fdfc0  Scaleform/kernel/sf_stringhash.h:338
namespace ns_Scaleform_StringHashLH_SetCaseInsensitive_uint {
namespace Scaleform {

class String { // src: PC_PDB_2019 0x1421fdfc0
public:
    struct NoCaseHashFunctor {};
    struct NoCaseKey {
        const String& Key;

        explicit NoCaseKey(const String& key) : Key(key) {}
    };

    static size_t BernsteinHashFunctionCIS(const void* data, size_t size, size_t seed);

    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->Size & INT64_MAX; }

    // src: reasoned from the string size, character data, and heap tag.
    struct DataDesc {
        size_t Size;
        int32_t RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

private:
    union {
        DataDesc* pData;
        uintptr_t HeapTypeBits;
    };
};

// src: PC_PDB_2019 0x1421fdfc0
template <class T, class HashF>
struct StringLH_HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    struct NodeRef {
        const String& Key;
        const T& Value;

        NodeRef(const String& key, const T& value) : Key(key), Value(value) {}
    };

    String Key;
    T Value;
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain; // src: reasoned from the cached hash entry layout.
    size_t HashValue;
    T Value;
};

template <class T, int SID>
struct AllocatorLH;

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    bool SetAlt(const String::NoCaseKey& key, const unsigned int& value)
    {
        if (pTable) {
            size_t hash = String::BernsteinHashFunctionCIS(key.Key.ToCStr(), key.Key.GetSize(), 5381);
            ptrdiff_t index = findIndexCore(key, hash & pTable->SizeMask);
            if (index >= 0 && pTable && index <= static_cast<ptrdiff_t>(pTable->SizeMask)) {
                pTable->Entries[index].Value.Value = value;
                return true;
            }
        }
        return false;
    }

    void Add(void* heap, const typename T::NodeRef& node, size_t hash)
    {
        add(heap, node, hash);
    }

private:
    // src: reasoned from the hash mask and entry layout.
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    template <class K>
    ptrdiff_t findIndexCore(const K& key, size_t bucket) const;

    template <class Ref>
    void add(void* heap, const Ref& node, size_t hash);
};

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<T, HashF, AltHashF, Allocator, Entry> {};

template <class T, int SID, class HashF, class Node, class Entry>
class StringHashLH {
public:
    void SetCaseInsensitive(const String& key, const T& value);

private:
    HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<T, SID>, Entry> mHash;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> UIntHashNode;

// src: PC_PDB_2019 0x1421fdfc0
template <>
void StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, UIntHashNode,
    HashsetCachedNodeEntry<UIntHashNode, UIntHashNode::NodeHashF> >::
    SetCaseInsensitive(const String& key, const unsigned int& value)
{
    String::NoCaseKey lookupKey(key);
    if (!mHash.SetAlt(lookupKey, value)) {
        const String::DataDesc* data = key.GetData();
        mHash.Add(this, UIntHashNode::NodeRef(key, value),
            String::BernsteinHashFunctionCIS(data->Data, data->Size & INT64_MAX, 5381));
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_StringHashLH_SetCaseInsensitive_uint

// @f4 0x1421fe0a0  Scaleform/kernel/sf_stringhash.h:338
namespace ns_Scaleform_StringHashLH_SetCaseInsensitive_GFx {
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        unsigned int       Reserved;
        char               Text[1];
    };

    struct NoCaseHashFunctor
    {
    };

    DataDesc* pData;

    static unsigned __int64 BernsteinHashFunctionCIS(const void* text, unsigned __int64 length, unsigned __int64 seed);
};

namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

struct ResourceHandle
{
    enum HandleType
    {
        RH_Pointer = 0
    };

    HandleType    HType;
    unsigned int  pad4;
    Resource*     pResource;
};

} // namespace GFx

} // namespace Scaleform

struct StringLHHashNodeRef
{
    const Scaleform::String*              pFirst;
    const Scaleform::GFx::ResourceHandle* pSecond;

    StringLHHashNodeRef(const Scaleform::String* first, const Scaleform::GFx::ResourceHandle* second)
        : pFirst(first), pSecond(second)
    {
    }
};

struct StringLHHashTable
{
    void*           p0;
    __int64         SizeMask;
    unsigned char   pad10[0x18];

    struct Node
    {
        unsigned int              HType;
        unsigned int              pad4;
        Scaleform::GFx::Resource* pResource;
        unsigned char             rest[0x18];
    } Nodes[1];
};

struct StringLHHashSet
{
    StringLHHashTable* pTable;
};

__int64 Scaleform_HashSetBase_findIndexCore_ResourceHandle_NoCaseKey(void*, const void*, unsigned __int64);
void    Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef_2(void*, void*, const StringLHHashNodeRef&, unsigned __int64);

// src: PC_PDB_2019 0x1421fe0a0
void Scaleform_StringHashLH_SetCaseInsensitive_GFx(StringLHHashSet* hashSet, const Scaleform::String& key, const Scaleform::GFx::ResourceHandle& value)
{
    const Scaleform::String* hashKey = &key;

    if (hashSet->pTable != nullptr)
    {
        const Scaleform::String::DataDesc* desc =
            (const Scaleform::String::DataDesc*)((unsigned __int64)key.pData & ~(unsigned __int64)3);
        unsigned __int64 hash =
            Scaleform::String::BernsteinHashFunctionCIS(desc->Text, desc->Size & 0x7fffffffffffffff, 0x1505);
        __int64 index = Scaleform_HashSetBase_findIndexCore_ResourceHandle_NoCaseKey(hashSet, &hashKey, hash & hashSet->pTable->SizeMask);

        if (index >= 0 && hashSet->pTable != nullptr && index <= hashSet->pTable->SizeMask)
        {
            StringLHHashTable* table = hashSet->pTable;
            StringLHHashTable::Node* node = &table->Nodes[index];

            if (value.HType == Scaleform::GFx::ResourceHandle::RH_Pointer)
            {
                Scaleform::GFx::Resource* resource = value.pResource;
                if (resource != nullptr)
                    resource->AddRef();
            }
            if (node->HType == Scaleform::GFx::ResourceHandle::RH_Pointer)
            {
                Scaleform::GFx::Resource* oldResource = node->pResource;
                if (oldResource != nullptr)
                    oldResource->Release();
            }
            node->HType = value.HType;
            node->pResource = value.pResource;
            return;
        }
    }

    const Scaleform::String::DataDesc* desc =
        (const Scaleform::String::DataDesc*)((unsigned __int64)key.pData & ~(unsigned __int64)3);
    Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef_2(hashSet, hashSet, StringLHHashNodeRef(&key, &value),
                  Scaleform::String::BernsteinHashFunctionCIS(desc->Text, desc->Size & 0x7fffffffffffffff, 0x1505));
}
}   // namespace ns_Scaleform_StringHashLH_SetCaseInsensitive_GFx

// @f4 0x1421fe360  Scaleform/gfx/GFx_MovieDef.cpp:799
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_SetMetadata {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_MovieDataDef_LoadTaskData_SetMetadata(int64_t self,uint64_t pdata,uint32_t size)
{
  int64_t value1;

  value1 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(self + 0x38) + 0x50)))((uint64_t)(*(int64_t **)(self + 0x38)), (uint64_t)(size), (uint64_t)(0));
  *(int64_t *)(self + 0xd8) = value1;
  if (value1 != 0) {
    *(uint32_t *)(self + 0xe0) = size;
    memcpy((void *)(value1), (const void *)(pdata), (size_t)(size));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_SetMetadata

// @f4 0x1421fe3e0  Scaleform/gfx/GFx_ResourceHandle.h:261
namespace ns_Scaleform_GFx_ResourceBinding_SetOwnerDefImpl {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void Scaleform_GFx_ResourceBinding_SetOwnerDefImpl(int64_t self,uint64_t powner)
{
  EnterCriticalSection((void *)(self + 0x18));
  *(uint64_t *)(self + 0x48) = powner;
                     LeaveCriticalSection((void *)(self + 0x18));
  return;
}
}   // namespace ns_Scaleform_GFx_ResourceBinding_SetOwnerDefImpl

// @f4 0x1421fe420  Scaleform/gfx/GFx_MovieDef.cpp:2205
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetResourceBindData_ResourceDataNode {
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

struct ResourceDataNode
{
    char pad0[16];
    unsigned int BindIndex;
    char pad1[8];
};

struct ResourceBinding;

struct ResourceBindData
{
    Resource* pResource;
    ResourceBinding* pBinding;
};

struct ResourceBinding
{
    void SetBindData(unsigned int index, const ResourceBindData& bd);
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
        char pad0[48];
        ResourceBinding mBinding;

    public:
        bool SetResourceBindData(ResourceDataNode* presnode, Resource* pres);
    };
};

// src: PC_PDB_2019 0x1421fe420
bool MovieDefImpl::BindTaskData::SetResourceBindData(ResourceDataNode* presnode, Resource* pres)
{
    ResourceBindData bd;
    bd.pResource = 0;
    bd.pBinding = &mBinding;
    if (pres)
        pres->AddRef();
    Resource* old = bd.pResource;
    if (old)
        old->Release();
    bd.pResource = pres;
    mBinding.SetBindData(presnode->BindIndex, bd);
    if (bd.pResource)
        bd.pResource->Release();
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetResourceBindData_ResourceDataNode

// @f4 0x1421fe670  Scaleform/gfx/GFx_MovieDef.cpp:256
namespace ns_Scaleform_GFx_MovieDataDef_TranslateNumberToFrameString {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fe670
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
class Lock
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
    ConstIterator   Begin() const   { return const_cast<SelfType*>(this)->Begin();     }
    ConstIterator   End() const     { return const_cast<SelfType*>(this)->End();   }
private:
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    StringLH   First;
    U          Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   Begin() const        { return mHash.Begin(); }
    inline ConstIterator   End() const          { return mHash.End();   }
};
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    static const String* TranslateNumberToFrameString(const  StringHashLH<unsigned> &namedFrames,
        unsigned frameNumber, unsigned* exactFrameNumberForLabel = 0);
};
}}
namespace Scaleform { namespace GFx {
const String* MovieDataDef::TranslateNumberToFrameString(
    const  StringHashLH<unsigned> &namedFrames,
    unsigned frameNumber, unsigned* exactFrameNumberForLabel)
{
    StringHashLH<unsigned>::ConstIterator it = namedFrames.Begin();
    unsigned exctFrame = 0;
    const String* frameName = 0;
    for (; it != namedFrames.End(); ++it)
    {
        if (frameNumber >= it->Second && it->Second >= exctFrame)
        {
            exctFrame = it->Second;
            frameName = &it->First;
        }
    }
    if (exactFrameNumberForLabel)
        *exactFrameNumberForLabel = exctFrame;
    return frameName;
}
}}
}   // namespace ns_Scaleform_GFx_MovieDataDef_TranslateNumberToFrameString

// @f4 0x1421fe760  Scaleform/gfx/GFx_MovieDef.h:1796
struct UnpackedData;
struct GFxPlaceObjectUnpacked;

struct UnpackedData
{
    uint8_t pad0[0x70];
    void* pEventHandlers; // +0x70
    void* Name; // +0x78
    int PlaceType; // +0x80
};

struct GFxPlaceObjectUnpacked
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Scaleform_GFx_CharPosInfo_operator_assign(void*, void*);

void Scaleform_GFx_GFxPlaceObjectUnpacked_Unpack(GFxPlaceObjectUnpacked* apArg1, UnpackedData* apArg2)
{
    apArg2->Name = 0;
    apArg2->pEventHandlers = 0;
    apArg2->PlaceType = 0;
    Scaleform_GFx_CharPosInfo_operator_assign(apArg2, &apArg1->m10);
}

// @f4 0x1421fe780  Scaleform/gfx/GFx_MovieDef.cpp:1966
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_UpdateBindingFrame {
struct BindTaskData;

struct BindTaskData
{
    uint8_t pad0[0xf0];
    int BindingFrame; // +0xf0
    int BytesLoaded; // +0xf4
    void UpdateBindingFrame(unsigned int apArg2, unsigned long apArg3);
};


void BindTaskData::UpdateBindingFrame(unsigned int frame, unsigned long bytesLoaded)
{
    BytesLoaded = bytesLoaded;
    BindingFrame = frame;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_UpdateBindingFrame

// @f4 0x1421fe790  Scaleform/gfx/GFx_MovieDef.cpp:726
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState {
// src: PC_PDB_2019 0x1421fe790 (declaration types; members are read and written at byte offsets)

void Scaleform_Mutex_DoLock(uint8_t*);
void Scaleform_WaitCondition_NotifyAll(uint8_t*);
void Scaleform_Mutex_Unlock(uint8_t*);

void Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState(uint8_t* self, uint32_t loadingFrame, int32_t loadState)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    t0 = *(uint64_t*)(self + 0xf8);
    if ((t0 != (uint64_t)0)) {
        Scaleform_Mutex_DoLock((uint8_t*)(t0 + (uint64_t)0x10));
        t1 = *(uint64_t*)(self + 0xf8);
        *(uint32_t*)(self + 0xe8) = loadingFrame;
        *(uint32_t*)(self + 0xe4) = (uint32_t)loadState;
        Scaleform_WaitCondition_NotifyAll((uint8_t*)(t1 + (uint64_t)0x38));
        Scaleform_Mutex_Unlock((uint8_t*)(t0 + (uint64_t)0x10));
        v0 = t0;
    } else {
        *(uint32_t*)(self + 0xe8) = loadingFrame;
        *(uint32_t*)(self + 0xe4) = (uint32_t)loadState;
        v0 = (uint64_t)0;
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState

// @f4 0x1421fe820  Scaleform/gfx/GFx_MovieDef.cpp:1744
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual __int64 Unk_04(__int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};

extern unsigned char str_forcepack[];
extern unsigned char str_forcepack_2[];
__int64 Scaleform_HashSetBase_findIndex_uint(__int64, __int64);
__int64 strstr_2(__int64, __int64);

void Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_Visit(__int64 obj, __int64 unused, __int64 value, __int64 unused2, __int64 value2)
{
    __int64 value3;
    __int64 ptr;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    unsigned char flag;
    unsigned char flag2;
    value3 = ((VObject*)*(__int64*)(obj + 8))->Unk_04(value);
    ptr = *(__int64*)(obj + 0x10);
    value4 = Scaleform_HashSetBase_findIndex_uint(ptr, value3 + 16);
    if (value4 >= 0) {
        value5 = value4 + (value4 << 1);
        value4 = *(__int64*)ptr;
        value6 = value4 + ((value5 + 4) << 3);
    } else {
        value6 = 0;
    }
    flag = value6 == 0;
    if (value2 != 0) {
        value4 = strstr_2(value2, (__int64)str_forcepack);
        if (value4 == 0) {
            value4 = strstr_2(value2, (__int64)str_forcepack_2);
            if (value4 == 0) goto done;
        }
        flag2 = 1;
        goto done2;
    }
    done:
    flag2 = 0;
    done2:
    if (flag == 0) {
        if (flag2 == 0) return;
    }
    ((VObject2*)*(__int64*)(obj + 8))->Unk_02(value, value2);
    return;
}

// @f4 0x1421ff110  Scaleform/gfx/GFx_MovieDef.h:1477
namespace ns_Scaleform_GFx_MovieDefImpl_WaitForFrame {
struct MovieDefImpl;
struct BindTaskData;
struct MovieDataDef;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    BindTaskData* pBindData; // +0x38
};

struct BindTaskData
{
    uint8_t pad0[0x18];
    MovieDataDef* pDataDef; // +0x18
};

struct MovieDataDef
{
    uint8_t pad0[0x40];
    void* pData; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForFrame(void*);

void Scaleform_GFx_MovieDefImpl_WaitForFrame(MovieDefImpl* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForFrame(apArg1->pBindData->pDataDef->pData);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_WaitForFrame

// @f4 0x1421ff2d0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ShapeMeshProvider {
// src: PC_PDB_2019 0x1421ff2d0

namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int SID>
struct AllocatorLH {};

struct PrimBase {
    virtual void prim0();
    void* primPad;
};
struct RefBase {
    virtual void unk0();
    virtual void unk8();
    virtual void Release();
};

namespace Render {
class ShapeMeshProvider : public PrimBase, public RefBase {};
}

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

template <class C>
class FixedSizeHash {
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
    UPInt operator()(const C& data) const
    {
        const unsigned char* p = (const unsigned char*)&data;
        return SDBM_Hash(p, sizeof(C));
    }
};

template <class C, class U, class H>
struct HashNode {
    C First;
    U Second;

    inline UPInt GetHash() const { return H()(First); }

    struct NodeHashF
    {
        UPInt operator()(const C& data) const { return H()(data); }
    };
    struct NodeAltHashF
    {
        UPInt operator()(const C& data) const { return H()(data); }
    };
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    __int64 NextInChain;
    UPInt HashValue;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~C(); NextInChain = -2; }
};

namespace Alg {
    unsigned char UpperBit(UPInt);
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
        // Entry array follows this structure in memory.
    };

    TableType* pTable;

    HashSetBase() {}

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void Clear();

private:
    template <class K>
    void add(void* pheap, const K& value, UPInt hash);

    void setRawCapacity(void* pheapAddr, UPInt newSize);
};

extern "C" void* const Scaleform_Memory_pGlobalHeap;

} // namespace Scaleform

typedef Scaleform::Render::ShapeMeshProvider ShapeMeshProvider;
typedef Scaleform::Ptr<ShapeMeshProvider> PtrSMP;
typedef Scaleform::HashNode<ShapeMeshProvider*, PtrSMP, Scaleform::FixedSizeHash<ShapeMeshProvider*> > Node;
typedef Node::NodeHashF NodeHashF;
typedef Node::NodeAltHashF NodeAltHashF;
typedef Scaleform::HashsetCachedNodeEntry<Node, NodeHashF> Entry;
typedef Scaleform::HashSetBase<Node, NodeHashF, NodeAltHashF,
                               Scaleform::AllocatorLH<ShapeMeshProvider*, 2>, Entry> HashSet;
typedef HashSet::TableType TableType;
typedef Scaleform::UPInt UPInt;

struct AllocInfo { int Id; };

extern "C" void Scaleform_HashSetBase_add_HashNode_Render_ShapeMeshProvider_GFx_MovieDef(void* pThis, void* pheap, void const* value, UPInt hash);

void HashSet::setRawCapacity(void* pheapAddr, UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = (UPInt)1 << bits;
    }

    HashSet newHash;
    AllocInfo info;
    info.Id = 2;
    newHash.pTable = 0;
    void** vtbl = *(void***)Scaleform::Scaleform_Memory_pGlobalHeap;
    newHash.pTable = (TableType*)
        ((void* (__fastcall*)(void*, void*, UPInt, AllocInfo*))vtbl[0x70 / 8])
            (Scaleform::Scaleform_Memory_pGlobalHeap, pheapAddr,
             sizeof(TableType) + sizeof(Entry) * newSize, &info);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    UPInt i, n;
    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;
    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (e->IsEmpty() == false)
            {
                Scaleform_HashSetBase_add_HashNode_Render_ShapeMeshProvider_GFx_MovieDef(&newHash, pheapAddr, &e->Value, NodeHashF()(e->Value.First));
                e->Clear();
            }
        }
        void** vt2 = *(void***)Scaleform::Scaleform_Memory_pGlobalHeap;
        ((void (__fastcall*)(void*, void*))vt2[0x60 / 8])(Scaleform::Scaleform_Memory_pGlobalHeap, pTable);
    }
    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ShapeMeshProvider

// @f4 0x1421ff450  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ResourceHandle_HashOp {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }
};
class ResourceId {
public:
    uint32_t Id;
    class HashOp {
    public:
        __forceinline uint64_t operator()(const ResourceId& id) const {
            return (id.Id >> 8) ^ id.Id;
        }
    };
};
}

typedef HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp> ValT;
typedef HashsetNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ff450
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ResourceHandle_HashOp

// @f4 0x1421ff5b0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_StringLH {
// src: PC_PDB_2019 0x1421ff5b0
// Scaleform/GFx/GFx_MovieDef.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement((long*)&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile int RefCount;
            char Data[1];
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned int Id;
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_StringLH

// @f4 0x1421ff730  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_String_bool {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual void ContainsBlockImpl() = 0;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl() = 0;
    virtual void TryAllocateImpl() = 0;
    virtual void GetName() = 0;
    virtual void Allocate() = 0;
    virtual void Deallocate() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void TotalSize() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void ShouldTrySmallBlockPools() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<bool, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ff730
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_String_bool

// @f4 0x1421ff8c0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_uint {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual void ContainsBlockImpl() = 0;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl() = 0;
    virtual void TryAllocateImpl() = 0;
    virtual void GetName() = 0;
    virtual void Allocate() = 0;
    virtual void Deallocate() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void TotalSize() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void ShouldTrySmallBlockPools() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef StringLH_HashNode<uint32_t, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<uint32_t, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ff8c0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_uint

// @f4 0x1421ffbf0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual void ContainsBlockImpl() = 0;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl() = 0;
    virtual void TryAllocateImpl() = 0;
    virtual void GetName() = 0;
    virtual void Allocate() = 0;
    virtual void Deallocate() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void TotalSize() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void ShouldTrySmallBlockPools() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef String ValT;
typedef String::NoCaseHashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ffbf0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry

// @f4 0x142b1af90  Scaleform/kernel/sf_allocator.h:352
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_MovieDef {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_MovieDef()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_MovieDef

// @f4 0x142b1afd0  Scaleform/gfx/GFx_MovieDef.cpp:1145
namespace ns_init_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance {
void atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance()
{
    atexit_atonexit(atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance);
}
}   // namespace ns_init_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance

// @f4 0x142b1afe0  Scaleform/gfx/GFx_MovieDef.cpp:2321
namespace ns_init_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance {
void atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance()
{
    atexit_atonexit(atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance);
}
}   // namespace ns_init_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance

// @f4 0x142c01700
namespace ns_atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceKey_KeyInterface_vftable;
extern void* GFxMovieDataDefFileKeyInterface_Instance;

void atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance()
{
    GFxMovieDataDefFileKeyInterface_Instance = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Instance

// @f4 0x142c01710
namespace ns_atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceKey_KeyInterface_vftable;
extern void* GFxMovieDefImplKeyInterface_Instance;

void atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance()
{
    GFxMovieDefImplKeyInterface_Instance = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_GFx_GFxMovieDefImplKeyInterface_Instance
