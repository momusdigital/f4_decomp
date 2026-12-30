// Functions of Scaleform/gfx/GFx_PlayerTasks in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x142272120  Scaleform/gfx/GFx_PlayerTasks.cpp:194
namespace ns_Scaleform_GFx_LoadBinaryTask_ctor {
extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_Task_vftable[];
extern unsigned char Scaleform_GFx_LoadBinaryTask_vftable[];
void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_String_ctor_SF_String(void*, void*);

struct Scaleform_GFx_LoadBinaryTask_ctor
{
    void* volatile vptr;
    volatile int RefCount;
    int Reserved;
    int Flags;
    int Time;
    void* pLoadStates;
    uint64_t Level0Path;
    uint64_t Url;
    uint64_t Data0;
    uint64_t Data1;
    uint64_t Data2;
    int FileLen;
    volatile unsigned int Done;
    bool Succeeded;

    Scaleform_GFx_LoadBinaryTask_ctor(void* pls, void* level0Path, void* url);
};

Scaleform_GFx_LoadBinaryTask_ctor::Scaleform_GFx_LoadBinaryTask_ctor(void* pls, void* level0Path, void* url)
{
    vptr = Scaleform_RefCountImplCore_vftable;
    RefCount = 1;
    vptr = Scaleform_GFx_Task_vftable;
    Flags = 0x20001;
    vptr = Scaleform_GFx_LoadBinaryTask_vftable;
    Time = 0;
    if (pls != 0)
    {
        Scaleform_RefCountImpl_AddRef(pls, pls);
    }
    pLoadStates = pls;
    Scaleform_String_ctor_SF_String(&Level0Path, level0Path);
    Scaleform_String_ctor_SF_String(&Url, url);
    Data0 = 0;
    Data1 = 0;
    Data2 = 0;
    FileLen = 0;
    (&Done)[0] = 0;
    (&Succeeded)[0] = false;
}
}   // namespace ns_Scaleform_GFx_LoadBinaryTask_ctor

// @f4 0x1422721e0  Scaleform/gfx/GFx_PlayerTasks.cpp:84
namespace ns_Scaleform_GFx_LoadQueueEntryMT_ctor {
struct LoadQueueEntryMT;

struct LoadQueueEntryMT
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* pQueueEntry; // +0x20
};

extern unsigned char Scaleform_GFx_LoadQueueEntryMT_vftable[];

LoadQueueEntryMT* Scaleform_GFx_LoadQueueEntryMT_ctor(LoadQueueEntryMT* apArg1, void* pqueueEntry, void* pmovieRoot)
{
    apArg1->m18 = pmovieRoot;
    apArg1->pQueueEntry = pqueueEntry;
    apArg1->m0 = Scaleform_GFx_LoadQueueEntryMT_vftable;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_ctor

// @f4 0x142272810  Scaleform/gfx/GFx_PlayerTasks.cpp:88
namespace ns_Scaleform_GFx_LoadQueueEntryMT_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_GFx_LoadQueueEntryMT_vftable[];

void Scaleform_GFx_LoadQueueEntryMT_dtor(uint64_t *self)
{
  uint64_t *value1;

  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_LoadQueueEntryMT_vftable);
  value1 = (uint64_t *)self[4];
  if (value1 == (uint64_t *)0x0) {
    return;
  }
                     ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  return;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_dtor

// @f4 0x142272830  Scaleform/gfx/GFx_PlayerTasks.cpp:257
namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadBinary_dtor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void Scaleform_RefCountImpl_Release(void* object);

struct LoadQueueEntry
{
    virtual void* unknown000(uint32_t flags);
};

struct LoadQueueEntryMT_LoadBinary
{
    void* unknown000;
    uint8_t unknown008[0x18];
    LoadQueueEntry* pQueueEntry;
    void* pTask;
    void* pLoadStates;
};

extern unsigned char Scaleform_GFx_LoadQueueEntryMT_LoadBinary_vftable[];
extern unsigned char Scaleform_GFx_LoadQueueEntryMT_vftable[];

void Scaleform_GFx_LoadQueueEntryMT_LoadBinary_dtor(LoadQueueEntryMT_LoadBinary* object)
{
    object->unknown000 = Scaleform_GFx_LoadQueueEntryMT_LoadBinary_vftable;
    void* loadStates = object->pLoadStates;
    if (loadStates != NULL)
    {
        Scaleform_RefCountImpl_Release(loadStates);
    }
    void* task = object->pTask;
    if (task != NULL)
    {
        Scaleform_RefCountImpl_Release(task);
    }
    LoadQueueEntry* secondary = object->pQueueEntry;
    object->unknown000 = Scaleform_GFx_LoadQueueEntryMT_vftable;
    if (secondary != NULL)
    {
        secondary->unknown000(1);
    }
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadBinary_dtor

// @f4 0x142272890  Scaleform/gfx/GFx_PlayerTasks.cpp:165
namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadVars_dtor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void Scaleform_RefCountImpl_Release(void* object);

struct LoadQueueEntry
{
    virtual void* unknown000(uint32_t flags);
};

struct LoadQueueEntryMT_LoadVars
{
    void* unknown000;
    uint8_t unknown008[0x18];
    LoadQueueEntry* pQueueEntry;
    void* pTask;
    void* pLoadStates;
};

extern unsigned char Scaleform_GFx_LoadQueueEntryMT_LoadVars_vftable[];
extern unsigned char Scaleform_GFx_LoadQueueEntryMT_vftable[];

void Scaleform_GFx_LoadQueueEntryMT_LoadVars_dtor(LoadQueueEntryMT_LoadVars* object)
{
    object->unknown000 = Scaleform_GFx_LoadQueueEntryMT_LoadVars_vftable;
    void* loadStates = object->pLoadStates;
    if (loadStates != NULL)
    {
        Scaleform_RefCountImpl_Release(loadStates);
    }
    void* task = object->pTask;
    if (task != NULL)
    {
        Scaleform_RefCountImpl_Release(task);
    }
    LoadQueueEntry* secondary = object->pQueueEntry;
    object->unknown000 = Scaleform_GFx_LoadQueueEntryMT_vftable;
    if (secondary != NULL)
    {
        secondary->unknown000(1);
    }
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadVars_dtor

// @f4 0x142272980
namespace ns_Scaleform_GFx_MoviePreloadTask_dtor {
// Scaleform::GFx::MoviePreloadTask::~MoviePreloadTask
// src: PC_PDB_2019 0x142272980

namespace Scaleform {

// The allocator interface; only the slot this function calls is known by name.
class MemoryHeap
{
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
    virtual void Free(void* ptr);
};

// The global Scaleform heap (Scaleform::Memory::pGlobalHeap in the SDK).
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The virtual table of Scaleform::GFx::Task: its first slot is Task's deleting destructor.
extern const void* const Scaleform_GFx_Task_vftable[];

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile T* PT;

    union C2T_union
    {
        C c;
        T t;
    };

public:
    static C ExchangeAdd_NoSync(volatile C* p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;                // 0x00
        volatile unsigned long RefCount;   // 0x08

        // Drops one reference; true when it was the last one.
        bool Release()
        {
            return AtomicOps<unsigned long>::ExchangeAdd_NoSync(&RefCount, (unsigned long)-1) - 1 == 0;
        }
    };

    // The two low bits of the pointer carry the heap type.
    DataDesc* GetData() const
    {
        return (DataDesc*)(HeapTypeBits & ~(size_t)3);
    }

    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~String() throw()
    {
        DataDesc* pdesc = GetData();
        if (pdesc->Release())
            Scaleform_Memory_pGlobalHeap->Free(pdesc);
    }

    size_t HeapTypeBits;   // 0x00
};

class RefCountImplCore
{
    int RefCount;
public:
    virtual ~RefCountImplCore();
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void Release();
};

template<class T> class Ptr
{
    T* pObject;
public:
    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~Ptr() throw() { if (pObject) pObject->Release(); }
};

namespace GFx {

class Task : public RefCountImplCore
{
public:
    // Q14: the SDK's destructor is empty and the compiler stores Task's virtual table here by itself.
    // That table has no name in the shared symbol map, so the store is written out against its address.
    virtual ~Task() { *(void**)this = (void*)Scaleform_GFx_Task_vftable; }

    unsigned int ThisTaskId;         // 0x10
    unsigned int CurrentState;       // 0x14 (volatile in the SDK; this destructor does not touch it)
};

class LoadStates : public RefCountVImpl {};
class Resource
{
public:
    void Release();
};
class MovieDefImpl : public Resource {};

// The game's destructor is the compiler-generated one, which stores no virtual table of its own. It is declared
// here so that this file can define it, and the class is novtable so that the declaration adds no store.
class __declspec(novtable) MoviePreloadTask : public Task
{
public:
    virtual ~MoviePreloadTask();

    Ptr<LoadStates> pLoadStates;    // 0x18
    unsigned int LoadFlags;         // 0x20
    String Level0Path;              // 0x28
    String Url;                     // 0x30
    String UrlStrGfx;               // 0x38
    Ptr<MovieDefImpl> pDefImpl;     // 0x40
    unsigned int Done;              // 0x48 (volatile in the SDK; this destructor does not touch it)
};

// Releases pDefImpl, UrlStrGfx, Url, Level0Path and pLoadStates in that order, then runs Task's destructor.
MoviePreloadTask::~MoviePreloadTask()
{
}

}}  // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_MoviePreloadTask_dtor

// @f4 0x142272a20  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadBinaryTask_operator_assign {
// src: PC_PDB_2019 0x142272a20
namespace Scaleform
{
	class Unnamed;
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

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadBinaryTask_operator_assign

// @f4 0x142272a60  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadVarsTask_operator_assign {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Scaleform_RefCountImpl_Release();   // RefCountVImpl::Release (unnamed)
    void Release() { Scaleform_RefCountImpl_Release(); } uint64_t unk00; uint64_t unk08; };
template <class Base, int StatType> class RefCountBaseV : public Base {};
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(C& robj);
    C* pObject;
};
namespace GFx { class LoadVarsTask : public RefCountBaseV<RefCountVImpl, 2> {}; }
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142272a60
template <>
const Ptr<GFx::LoadVarsTask>& Ptr<GFx::LoadVarsTask>::operator=(GFx::LoadVarsTask& robj) {
    if (pObject)
        pObject->Release();
    pObject = &robj;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadVarsTask_operator_assign

// @f4 0x142272ae0
namespace ns_Scaleform_GFx_LoadBinaryTask_scalar_deleting_dtor {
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
void Scaleform_GFx_LoadBinaryTask_dtor(void*, int);

void* Scaleform_GFx_LoadBinaryTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_LoadBinaryTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoadBinaryTask_scalar_deleting_dtor

// @f4 0x142272b20
namespace ns_Scaleform_GFx_LoadQueueEntryMT_scalar_deleting_dtor {
struct LoadQueueEntryMT;
struct LoadQueueEntry;
struct MemoryHeap;

struct LoadQueueEntryMT
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    LoadQueueEntry* pQueueEntry; // +0x20
};

struct LoadQueueEntry
{
    virtual void vf0(int);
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_LoadQueueEntryMT_vftable[];

void* Scaleform_GFx_LoadQueueEntryMT_scalar_deleting_dtor(LoadQueueEntryMT* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_LoadQueueEntryMT_vftable;
    if (apArg1->pQueueEntry != 0)
    {
        apArg1->pQueueEntry->vf0(1);
    }
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_scalar_deleting_dtor

// @f4 0x142272b70
namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadBinary_scalar_deleting_dtor {

extern void* Scaleform_GFx_LoadQueueEntryMT_LoadBinary_vftable;
extern void* Scaleform_GFx_LoadQueueEntryMT_vftable;
extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* object);

struct LoadQueueEntry
{
    virtual void unk00(int flags) = 0;
};

struct LoadQueueEntryMT_LoadBinary
{
    void* vtable;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t pMovieImpl;
    LoadQueueEntry* pQueueEntry;
    void* pTask;
    void* pLoadStates;
};

LoadQueueEntryMT_LoadBinary* Scaleform_GFx_LoadQueueEntryMT_LoadBinary_scalar_deleting_dtor(LoadQueueEntryMT_LoadBinary* self, int flags)
{
    self->vtable = &Scaleform_GFx_LoadQueueEntryMT_LoadBinary_vftable;

    if (self->pLoadStates != 0)
        Scaleform_RefCountImpl_Release(self->pLoadStates);

    if (self->pTask != 0)
        Scaleform_RefCountImpl_Release(self->pTask);

    LoadQueueEntry* ref = self->pQueueEntry;
    self->vtable = &Scaleform_GFx_LoadQueueEntryMT_vftable;

    if (ref != 0)
        ref->unk00(1);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *static_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, LoadQueueEntryMT_LoadBinary*)>(vtbl[12])(manager, self);
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadBinary_scalar_deleting_dtor

// @f4 0x142272bf0
namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadVars_scalar_deleting_dtor {

extern void* Scaleform_GFx_LoadQueueEntryMT_LoadVars_vftable;
extern void* Scaleform_GFx_LoadQueueEntryMT_vftable;
extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* object);

struct LoadQueueEntry
{
    virtual void Release(int flags) = 0;
};

struct LoadQueueEntryMT_LoadVars
{
    void* vtable;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t pMovieImpl;
    LoadQueueEntry* pQueueEntry;
    void* pTask;
    void* pLoadStates;
};

LoadQueueEntryMT_LoadVars* Scaleform_GFx_LoadQueueEntryMT_LoadVars_scalar_deleting_dtor(LoadQueueEntryMT_LoadVars* self, int flags)
{
    self->vtable = &Scaleform_GFx_LoadQueueEntryMT_LoadVars_vftable;

    if (self->pLoadStates != 0)
        Scaleform_RefCountImpl_Release(self->pLoadStates);

    if (self->pTask != 0)
        Scaleform_RefCountImpl_Release(self->pTask);

    LoadQueueEntry* ref = self->pQueueEntry;
    self->vtable = &Scaleform_GFx_LoadQueueEntryMT_vftable;

    if (ref != 0)
        ref->Release(1);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *static_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, LoadQueueEntryMT_LoadVars*)>(vtbl[12])(manager, self);
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadVars_scalar_deleting_dtor

// @f4 0x142272c70
namespace ns_Scaleform_GFx_LoadVarsTask_scalar_deleting_dtor {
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
void Scaleform_GFx_LoadVarsTask_dtor(void*, int);

void* Scaleform_GFx_LoadVarsTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_LoadVarsTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoadVarsTask_scalar_deleting_dtor

// @f4 0x142272cb0
namespace ns_Scaleform_GFx_MoviePreloadTask_scalar_deleting_dtor {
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
void Scaleform_GFx_MoviePreloadTask_dtor(void*, int);

void* Scaleform_GFx_MoviePreloadTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MoviePreloadTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MoviePreloadTask_scalar_deleting_dtor

// @f4 0x142272cf0  Scaleform/gfx/GFx_PlayerTasks.cpp:93
namespace ns_Scaleform_GFx_LoadQueueEntryMT_Cancel {
struct LoadQueueEntryMT;
struct LoadQueueEntry;

struct LoadQueueEntryMT
{
    uint8_t pad0[0x20];
    LoadQueueEntry* m20; // +0x20
    void* Cancel();
};

struct LoadQueueEntry
{
    uint8_t pad0[0x25];
    unsigned char Canceled; // +0x25
};


void* LoadQueueEntryMT::Cancel()
{
    void* value = m20;
    m20->Canceled = 1;
    return value;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_Cancel

// @f4 0x1422730b0  Scaleform/gfx/GFx_PlayerTasks.cpp:231
namespace ns_Scaleform_GFx_LoadBinaryTask_GetData {
namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorGH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    void Resize(unsigned __int64 newSize);
};

template <class ArrayDataType>
class ArrayBase {
public:
    ArrayDataType Data;

    unsigned __int64 GetSize() const { return Data.Size; }
    typename ArrayDataType::ValueType* GetDataPtr() { return Data.Data; }
    const typename ArrayDataType::ValueType* GetDataPtr() const { return Data.Data; }
    void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> > {
};

namespace GFx {

class Task {
public:
    virtual ~Task();
    char pad_task[16];
};

class LoadBinaryTask : public Task {
public:
    // src: PC_PDB_2019 0x1422730b0
    bool GetData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data, int* fileLen, bool* succeeded) const;

    void* pLoadStates;
    void* Level0Path;
    void* Url;
    Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Data;
    int FileLen;
    volatile unsigned int Done;
    bool Succeeded;
};

bool LoadBinaryTask::GetData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data, int* fileLen, bool* succeeded) const
{
    if (Done != 1)
        return false;

    data->Resize(Data.GetSize());
    memcpy(data->GetDataPtr(), Data.GetDataPtr(), Data.GetSize());
    *fileLen = FileLen;
    *succeeded = Succeeded;
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoadBinaryTask_GetData

// @f4 0x142273120  Scaleform/gfx/GFx_PlayerTasks.cpp:140
namespace ns_Scaleform_GFx_LoadVarsTask_GetData {
namespace Scaleform {

class String
{
public:
    void operator=(const String& src) throw();
    void* pData;
};

namespace GFx {

class Task
{
public:
    virtual ~Task();
    virtual void v1();
    char pad08[0x10];
};

class LoadVarsTask : public Task
{
public:
    bool GetData(String* data, int* fileLen, bool* succeeded) const;

    void* pLoadStates;              // 0x18
    String Level0Path;              // 0x20
    String Url;                     // 0x28
    String Data;                    // 0x30
    int FileLen;                    // 0x38
    volatile unsigned int Done;     // 0x3c
    bool Succeeded;                 // 0x40
};

// src: PC_PDB_2019 0x142273120
bool LoadVarsTask::GetData(String* data, int* fileLen, bool* succeeded) const
{
    if (Done != 1)
        return false;
    *data = Data;
    *fileLen = FileLen;
    *succeeded = Succeeded;
    return true;
}

}
}
}   // namespace ns_Scaleform_GFx_LoadVarsTask_GetData

// @f4 0x142273180  Scaleform/gfx/GFx_PlayerTasks.cpp:76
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
    unsigned __int64 value;
};
unsigned __int64 Scaleform_GFx_MoviePreloadTask_GetMoiveDefImpl(const Record* record)
{
    return record->value;
}

// @f4 0x142273190  Scaleform/gfx/GFx_PlayerTasks.cpp:25
namespace ns_Scaleform_GFx_GetUrlStrGfx {
extern char str_swf[];
extern char str_gfx[];

struct String
{
    uint64_t length;
    uint32_t unk08;
    char data[1];
};

struct Holder
{
    String* string;
};

static inline uint64_t StringLength(const String* str)
{
    return str->length & 0x7fffffffffffffffULL;
}

void Scaleform_String_ctor_SF_String_2(void* context);
int Scaleform_String_CompareNoCase_SF_String(const char* text, const char* suffix);
void Scaleform_String_Clear(void* context);
void Scaleform_String_AppendString_char(void* context, const char* data, uint64_t length);

void* Scaleform_GFx_GetUrlStrGfx(void* context, Holder* url)
{
    Scaleform_String_ctor_SF_String_2(context);
    String* first = (String*)((uintptr_t)url->string & ~3ULL);
    if (StringLength(first) > 4)
    {
        if (Scaleform_String_CompareNoCase_SF_String((const char*)first + 8 + StringLength(first), str_swf) == 0)
        {
            Scaleform_String_Clear(context);
            String* second = (String*)((uintptr_t)url->string & ~3ULL);
            Scaleform_String_AppendString_char(context, second->data, StringLength(second) - 4);
            Scaleform_String_AppendString_char(context, str_gfx, -1);
        }
    }
    return context;
}
}   // namespace ns_Scaleform_GFx_GetUrlStrGfx

// @f4 0x142273230  Scaleform/gfx/GFx_PlayerTasks.cpp:70
namespace ns_Scaleform_GFx_MoviePreloadTask_IsDone {
// src: PC_PDB_2019 0x142273230
namespace Scaleform { namespace GFx {

class MoviePreloadTask {
public:
    unsigned char m_task[24];      // 0x00 base class Scaleform::GFx::Task
    void* pLoadStates;             // 0x18
    unsigned int LoadFlags;        // 0x20
    void* m_level0Path;            // 0x28
    void* m_url;                   // 0x30
    void* m_urlStrGfx;             // 0x38
    void* pDefImpl;                // 0x40
    volatile unsigned int Done;    // 0x48
    bool IsDone() const;
};

bool MoviePreloadTask::IsDone() const
{
    auto const& done = Done;
    return done == 1;
}

}}
}   // namespace ns_Scaleform_GFx_MoviePreloadTask_IsDone

// @f4 0x142273240  Scaleform/gfx/GFx_PlayerTasks.h:139
namespace ns_Scaleform_GFx_LoadQueueEntryMT_IsPreloadingFinished {
namespace Scaleform
{
namespace GFx
{

// Load queue entry used by the multi-threaded loader.
class LoadQueueEntryMT
{
public:
    virtual bool IsPreloadingFinished();
};

bool LoadQueueEntryMT::IsPreloadingFinished() // src: PC_PDB_2019 0x142273240
{
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_IsPreloadingFinished

// @f4 0x142b212d0  Scaleform/kernel/sf_array.h:100
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer setting a global 3x4 matrix to identity)
void InitIdentityMatrix()
{
    memset(Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
