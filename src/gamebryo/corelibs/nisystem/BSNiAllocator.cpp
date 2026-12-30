// Functions of gamebryo/corelibs/nisystem/BSNiAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "shared/DispatchObject.h"
#include "enums/NiMemEventType.h"

// @f4 0x141b3f430  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:21
extern const char BSNiAllocator_vftable[];

DispatchObject* BSNiAllocator_ctor(DispatchObject* self)
{
    self->dispatch = BSNiAllocator_vftable;
    return self;
}

// @f4 0x141b3f450  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:26
namespace ns_BSNiAllocator_dtor {
// src: RTTI
class NiAllocator
{
public:
    NiAllocator() {}
    virtual ~NiAllocator();

    void BSNiAllocator_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiAllocator::BSNiAllocator_dtor()
{
    this->NiAllocator::NiAllocator();
}
}   // namespace ns_BSNiAllocator_dtor

// @f4 0x141b3f470  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:33
namespace ns_BSNiAllocator_Allocate {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// The CRT memset linked into the game.
void memset_2(void* destination, int value, size_t size);

inline void EnsureHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
}

// Stand-in for BSNiAllocator.
struct NiAllocator {
    void* BSNiAllocator_Allocate(size_t& size, uint32_t& alignment, uint32_t eventType);
};

// src: RTTI - BSNiAllocator, virtual function slot 1 (Allocate): zeroed memory from the game heap, aligned for
// aligned-allocation events (7).
void* NiAllocator::BSNiAllocator_Allocate(size_t& stSizeInBytes, uint32_t& stAlignment, uint32_t eEventType)
{
    void* memory;
    if (eEventType == NI_ALIGNEDMALLOC)
    {
        EnsureHeap();
        memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, stSizeInBytes, stAlignment, true);
    }
    else
    {
        EnsureHeap();
        memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, stSizeInBytes, 0, false);
    }
    memset_2(memory, 0, stSizeInBytes);
    return memory;
}
}   // namespace ns_BSNiAllocator_Allocate

// @f4 0x141b3f500  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:60
namespace ns_BSNiAllocator_Deallocate {
extern char MemoryManager_Instance_cbuffer[];      // cbuffer
extern uint32_t MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

enum NiMemEventType { NI_UNKNOWN = 0, NI_ALIGNED_DEALLOC = 10 };

class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned __int64 stSizeInBytes, NiMemEventType eEventType);
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes);
};

class BSNiAllocator : public NiAllocator
{
public:
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes);
};

// src: PC_PDB_2019 0x141b3f500
void BSNiAllocator::Deallocate(void* pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes)
{
    if (eEventType == NI_ALIGNEDFREE)
        MemoryManager::GetSingleton().Deallocate(pvMemory, true);
    else
        MemoryManager::GetSingleton().Deallocate(pvMemory, false);
}
}   // namespace ns_BSNiAllocator_Deallocate

// @f4 0x141b3f570  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:78
namespace ns_BSNiAllocator_Reallocate {
// src: PC_PDB_2019 0x141b3f570 (function name, parameter names)
// src: PDB 1.10.155 (class, method, parameter and enumerator names, slots)

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PDB 1.10.155 (Instance, Reallocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics. Reallocate is protected (its decorated name in the shared map
// says so), so the Gamebryo allocator that calls it is a friend.
class MemoryManager
{
    friend class BSNiAllocator;

public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    void* Reallocate(void* apOldMem, unsigned __int64 auiNewSize, unsigned int auiAlignment, bool abAlignmentRequired);
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the enumerators)
enum NiMemEventType
{
    NI_UNKNOWN = 0,
    NI_OPER_NEW = 1,
    NI_OPER_NEW_ARRAY = 2,
    NI_OPER_DELETE = 3,
    NI_OPER_DELETE_ARRAY = 4,
    NI_MALLOC = 5,
    NI_REALLOC = 6,
    NI_ALIGNEDMALLOC = 7,
    NI_ALIGNEDREALLOC = 8,
    NI_FREE = 9,
    NI_ALIGNEDFREE = 10,
    NI_EXTERNAL_MALLOC = 11,
    NI_EXTERNAL_REALLOC = 12,
    NI_EXTERNAL_ALIGNEDMALLOC = 13,
    NI_EXTERNAL_ALGINEDREALLOC = 14,
    NI_EXTERNAL_FREE = 15,
    NI_EXTERNAL_ALIGNEDFREE = 0x10
};

// src: PDB 1.10.155 (slots 0-3)
class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned __int64&, unsigned __int64&, NiMemEventType, bool, const char*, int,
                           const char*) = 0;
    virtual void Deallocate(void*, NiMemEventType, unsigned __int64) = 0;
    virtual void* Reallocate(void*, unsigned __int64&, unsigned __int64&, NiMemEventType, bool, unsigned __int64,
                             const char*, int, const char*) = 0;
};

class BSNiAllocator : public NiAllocator
{
public:
    virtual void* Reallocate(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment,
                             NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate,
                             unsigned __int64 stSizeCurrent, const char* pcFile, int iLine, const char* pcFunction);
};

// Reallocates through the game's memory manager: aligned when Gamebryo asks for an aligned reallocation, otherwise
// with the default alignment.
void* BSNiAllocator::Reallocate(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment,
                                NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate,
                                unsigned __int64 stSizeCurrent, const char* pcFile, int iLine, const char* pcFunction)
{
    if (eEventType == NI_ALIGNEDREALLOC)
        return MemoryManager::Instance().Reallocate(pvMemory, stSizeInBytes, static_cast<unsigned int>(stAlignment), true);
    return MemoryManager::Instance().Reallocate(pvMemory, stSizeInBytes, 0, false);
}
}   // namespace ns_BSNiAllocator_Reallocate

// @f4 0x141b3f610  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:102
// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// Brings the memory manager up the first time it is used.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Allocates a block from the memory manager.  src: reasoned name
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name — allocates a zeroed block for the caller, aligned for the
// aligned-allocation request type.
void* BSNiAllocator_AllocateExternal(void* unused, size_t* pSize, uint32_t* pAlignment, uint32_t type)
{
    void* memory;

    if (type == 0xd)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, *pSize, *pAlignment, true);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, *pSize, 0, false);
    }

    memset(memory, 0, *pSize);
    return memory;
}

// @f4 0x141b3f6a0  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:129
namespace ns_BSNiAllocator_DeallocateExternal {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}
enum NiMemEventType { NI_UNKNOWN, NI_OPER_NEW, NI_OPER_NEW_ARRAY, NI_OPER_DELETE, NI_OPER_DELETE_ARRAY, NI_MALLOC, NI_REALLOC, NI_FREE, NI_CALLOC, NI_ALIGNEDMALLOC, NI_ALIGNEDREALLOC, NI_ALIGNEDFREE, NI_EXTERNALALLOC, NI_EXTERNALFREE, NI_EXT14, NI_EXT15, NI_ALIGNEDEXTERNALFREE };
class BSNiAllocator {
public:
    virtual void DeallocateExternal(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes);
};

// src: PC_PDB_2019 0x141b3f6a0
void BSNiAllocator::DeallocateExternal(void* pvMemory, NiMemEventType eEventType, size_t) {
    if (eEventType == NI_ALIGNEDEXTERNALFREE)
        GetMemoryManager().Deallocate(pvMemory, true);
    else
        GetMemoryManager().Deallocate(pvMemory, false);
}
}   // namespace ns_BSNiAllocator_DeallocateExternal

// @f4 0x141b3f710  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:147
namespace ns_BSNiAllocator_ReallocateExternal {
enum NiMemEventType
{
    NI_UNKNOWN = 0,
    NI_EXTERNAL_ALIGNEDREALLOC = 14
};

struct MemoryManager
{
    static void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);
    void* MemoryManager_Reallocate_uint(void* memory, uint64_t size, uint32_t alignment, bool alignmentRequired);
};

extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSNiAllocator
{
public:
    virtual void* ReallocateExternal(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, char const* pcFile, int iLine, char const* pcFunction);
};

// src: PC_PDB_2019 0x141b3f710
void* BSNiAllocator::ReallocateExternal(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, char const* pcFile, int iLine, char const* pcFunction)
{
    if (eEventType == NI_EXTERNAL_ALIGNEDREALLOC)
        return GetMemoryManager().MemoryManager_Reallocate_uint(pvMemory, stSizeInBytes, (uint32_t)stAlignment, true);
    return GetMemoryManager().MemoryManager_Reallocate_uint(pvMemory, stSizeInBytes, 0, false);
}
}   // namespace ns_BSNiAllocator_ReallocateExternal

// @f4 0x141b3f7b0  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:170
class BSNiAllocator;

void BSNiAllocator_Initialize(BSNiAllocator*)
{
}

// @f4 0x141b3f7c0  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:176
class BSNiAllocator;

void BSNiAllocator_Shutdown(BSNiAllocator*)
{
}

// @f4 0x141b3f7d0  gamebryo/corelibs/nisystem/BSNiAllocator.cpp:182
class BSNiAllocator;

bool BSNiAllocator_VerifyAddress(const BSNiAllocator*)
{
    return true;
}

// @f4 0x141b3f7e0
extern const char NiAllocator_vftable[];

DispatchObject* NiAllocator_ctor(DispatchObject* self)
{
    self->dispatch = NiAllocator_vftable;
    return self;
}

// @f4 0x141b3f7f0  gamebryo/corelibs/nisystem/NiAllocator.h:29
namespace ns_NiAllocator_dtor {
// src: RTTI
class NiAllocator
{
public:
    NiAllocator() {}
    virtual ~NiAllocator();

    void NiAllocator_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiAllocator::NiAllocator_dtor()
{
    this->NiAllocator::NiAllocator();
}
}   // namespace ns_NiAllocator_dtor

// @f4 0x141b3f800
namespace ns_BSNiAllocator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiAllocator@@)
class NiAllocator {
public:
    virtual ~NiAllocator() {}
};

// src: RTTI (.?AVBSNiAllocator@@)
class BSNiAllocator : public NiAllocator {
public:
    virtual ~BSNiAllocator() {}
};

// src: RTTI (slot 0 of BSNiAllocator's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNiAllocator* object, unsigned int flags)
{
    object->BSNiAllocator::~BSNiAllocator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSNiAllocator_scalar_deleting_dtor

// @f4 0x141b3f850
namespace ns_NiAllocator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiAllocator@@)
class NiAllocator {
public:
    virtual ~NiAllocator() {}
};

// src: RTTI (slot 0 of NiAllocator's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiAllocator* object, unsigned int flags)
{
    object->NiAllocator::~NiAllocator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiAllocator_scalar_deleting_dtor

// @f4 0x141b3f8a0  bscore/MemoryManager.h:172
void MemoryManager_Reallocate_uint(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void MemoryManager_ReallocateAligned(void* first, void* second, void* third, void* fourth)
{
    MemoryManager_Reallocate_uint(first, second, third, fourth, 1);
}
