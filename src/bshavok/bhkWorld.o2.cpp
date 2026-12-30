// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "havok_base.h"
#include <new>
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "types/hkClass.h"

// @f4 0x141d7dda0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hclFullClothJob_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_reserve

// @f4 0x141d7de00  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:442
namespace ns_hkMultiMap_resizeTable_uint {
// src: PC_PDB_2019 0x141d7de00 hkMultiMap<u32,u32,...>::resizeTable
struct hkResult { int res; };
struct hkAllocObj;
struct hkAllocVT { void* v0; void* (*bufAlloc)(hkAllocObj*, int); void (*bufFree)(hkAllocObj*, void*, int); };
struct hkAllocObj { hkAllocVT* vt; };
extern hkAllocObj hkContainerHeapAllocator_s_alloc;
struct hkPair { uint32_t key; uint32_t value; };
struct hkMultiMapU32 { hkPair* m_elem; int m_numElems; int m_hashMod; };
void hkMultiMap_insert_uint(hkMultiMapU32* self, uint32_t key, uint32_t value);
hkResult* hkMultiMap_resizeTable_uint(hkMultiMapU32* self, hkResult* ret, int newcap)
{
  int numElems = self->m_numElems & 0x80000000;
  int oldcap = self->m_hashMod + 1;
  hkPair* oldElem = self->m_elem;
  hkPair* e = (hkPair*)hkContainerHeapAllocator_s_alloc.vt->bufAlloc(&hkContainerHeapAllocator_s_alloc, newcap * 8);
  if (!e) { ret->res = 1; return ret; }
  self->m_elem = e;
  for (int64_t i = 0; i < newcap; i++) self->m_elem[i].key = 0xffffffff;
  self->m_numElems = 0;
  self->m_hashMod = newcap - 1;
  for (int64_t i = 0; i < oldcap; i++) {
    if (oldElem[i].key != 0xffffffff) hkMultiMap_insert_uint(self, oldElem[i].key, oldElem[i].value);
  }
  if (!numElems) hkContainerHeapAllocator_s_alloc.vt->bufFree(&hkContainerHeapAllocator_s_alloc, oldElem, oldcap * 8);
  ret->res = 0;
  return ret;
}
}   // namespace ns_hkMultiMap_resizeTable_uint

// @f4 0x141d7df20  Havok/common/base/types/hkrefptr.inl:139

// src: Havok 2014.1.0 SDK
namespace hkAtomic {
template <typename T>
inline bool compareAndSwap(T* address, const T& oldValue, const T& newValue) {
    return _InterlockedCompareExchange(address, static_cast<long>(newValue),
                                       static_cast<long>(oldValue)) == static_cast<long>(oldValue);
}
}



// src: Havok 2014.1.0 SDK
template <class TYPE>
class hkRefPtr {
public:
    void setAndDontIncrementRefCount(TYPE* e);

    TYPE* m_pntr;
};

// Releases the object currently held, unless it is the one being set, and takes over the new pointer without
// adding a reference.
// src: Havok 2014.1.0 SDK
template <class TYPE>
void hkRefPtr<TYPE>::setAndDontIncrementRefCount(TYPE* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}

template void hkRefPtr<hkReferencedObject>::setAndDontIncrementRefCount(hkReferencedObject* e);

// @f4 0x141d7df90  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hclBSWorld
{
public:
    virtual ~hclBSWorld();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hclBSWorld_setAndDontIncrementRefCount(hclBSWorld** slot, hclBSWorld* object)
{
    hclBSWorld* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x141d7e000  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkTaskQueue
{
public:
    virtual ~hkTaskQueue();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkTaskQueue_setAndDontIncrementRefCount(hkTaskQueue** slot, hkTaskQueue* object)
{
    hkTaskQueue* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x141d7e070  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbnpPhysicsInterface
{
public:
    virtual ~hkbnpPhysicsInterface();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbnpPhysicsInterface_setAndDontIncrementRefCount(hkbnpPhysicsInterface** slot, hkbnpPhysicsInterface* object)
{
    hkbnpPhysicsInterface* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x141d7e0e0  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hknpBSWorld
{
public:
    virtual ~hknpBSWorld();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpBSWorld_setAndDontIncrementRefCount(hknpBSWorld** slot, hknpBSWorld* object)
{
    hknpBSWorld* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x141d7e150  Havok/common/base/types/hkrefptr.inl:139
struct hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

struct hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Pointer {
    hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Object* object;
};

// Assigns a new object to the pointer: atomically drops the low 16-bit count of the previous one, destroying it at zero.
void hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount(hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Pointer* pointer, hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Object* object)
{
    hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Object* previous = pointer->object;
    if (previous && previous != object && *((uint16_t*)&previous->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = previous->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&previous->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            previous->Destroy();
        }
    }
    pointer->object = object;
}

// @f4 0x141d7e280  Havok/physics/physics/dynamics/body/hknpBodyQualityLibrary.inl:19
namespace ns_hknpBodyQualityLibrary_updateEntry {
struct hknpBodyQualityId {
    unsigned char m_value;
};

class hknpBodyQuality {
public:
    int m_priority;
    hkUint32 m_supportedFlags;
    hkUint32 m_requestedFlags;
    float m_motionWeldTolerance;
};

class hkString {
public:
    static int memCmp(const void* left, const void* right, int numBytes);
};

template <class Arg>
class hkSignal1 {
    struct Slot {
        virtual ~Slot();
        virtual void* getObject() const = 0;
        virtual void call(Arg arg) = 0;
        hkUlong m_next;

        bool isDisconnected() const
        {
            return (reinterpret_cast<const unsigned char&>(m_next) & 3) != 0;
        }
    };

    hkUlong m_slots;

public:
    __forceinline void _fire(Arg arg)
    {
        const unsigned mask = 3;
        m_slots &= ~hkUlong(2);
        m_slots |= 1;
        hkUlong* link = &m_slots;
        for (Slot* slot = reinterpret_cast<Slot*>(m_slots & ~hkUlong(mask)); slot;) {
            Slot* next = reinterpret_cast<Slot*>(slot->m_next & ~hkUlong(mask));
            if (slot->isDisconnected()) {
                delete slot;
                *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
            } else {
                slot->call(arg);
                if (slot->isDisconnected()) {
                    delete slot;
                    *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
                } else {
                    link = &slot->m_next;
                }
            }
            slot = next;
        }
        m_slots &= ~hkUlong(mask);
    }
};

class hknpBodyQualityLibrary : public hkReferencedObject {
public:
    void updateEntry(hknpBodyQualityId id, const hknpBodyQuality& quality);

private:
    hkSignal1<hknpBodyQualityId> m_entryModifiedSignal;
    unsigned char m_entryAlignment[8];
    hknpBodyQuality m_entries[32];
};

// src: PC_PDB_2019 0x141d7e280
void hknpBodyQualityLibrary::updateEntry(hknpBodyQualityId id, const hknpBodyQuality& quality)
{
    if (hkString::memCmp(&m_entries[id.m_value], &quality, sizeof quality) != 0) {
        const unsigned char index = id.m_value;
        m_entries[index] = quality;
        const hknpBodyQualityId modifiedId = {index};
        m_entryModifiedSignal._fire(modifiedId);
    }
}
}   // namespace ns_hknpBodyQualityLibrary_updateEntry

// @f4 0x142af73f0  bshavok/bhkWorld.cpp:457
namespace ns_init_bhkTaskSchedule_TaskArrayLock {
extern unsigned char bhkTaskSchedule_TaskArrayLock[];
extern unsigned char atexit_bhkTaskSchedule_TaskArrayLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_bhkTaskSchedule_TaskArrayLock()
{
    InitializeCriticalSection(&bhkTaskSchedule_TaskArrayLock);
    atexit_atonexit((void (*)())&atexit_bhkTaskSchedule_TaskArrayLock);
}
}   // namespace ns_init_bhkTaskSchedule_TaskArrayLock

// @f4 0x142af7420  bshavok/bhkWorld.cpp:462
namespace ns_init_bhkTaskSchedule_TasksAvailSema {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


int atexit_atonexit(void* destructor);

extern unsigned char atexit_bhkTaskSchedule_TasksAvailSema[];
extern HANDLE bhkTaskSchedule_TasksAvailSema;

void init_bhkTaskSchedule_TasksAvailSema()
{
    bhkTaskSchedule_TasksAvailSema = CreateSemaphoreA(NULL, 0, 0x40000000, NULL);
    atexit_atonexit(atexit_bhkTaskSchedule_TasksAvailSema);
}
}   // namespace ns_init_bhkTaskSchedule_TasksAvailSema

// @f4 0x142af7450  bshavok/bhkWorld.cpp:744
namespace ns_init_bhkWorld_WindActionPoolA {
extern unsigned char bhkWorld_WindActionPoolA[];
extern unsigned char bhkWorld_WindActionPoolA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_bhkWorld_WindActionPoolA();

void init_bhkWorld_WindActionPoolA()
{
    BSTArrayHeapAllocator_ctor(bhkWorld_WindActionPoolA);
    BSTArrayBase_ctor(bhkWorld_WindActionPoolA_iSize);
    atexit_atonexit(atexit_bhkWorld_WindActionPoolA);
}
}   // namespace ns_init_bhkWorld_WindActionPoolA

// @f4 0x142af7480  bshavok/bhkWorld.cpp:748
namespace ns_init_bhkWorld_bFindContactPointsOnAddS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bhkWorld_bFindContactPointsOnAddS;   // INISetting "bFindContactPointsOnAdd:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bhkWorld_bFindContactPointsOnAddS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFindContactPointsOnAdd:HAVOK": registers it with the INISettingCollection.
// src: STRING "bFindContactPointsOnAdd:HAVOK" (the key of the setting at bhkWorld_bFindContactPointsOnAddS)
void InitINISetting_bFindContactPointsOnAdd_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bhkWorld_bFindContactPointsOnAddS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bhkWorld_bFindContactPointsOnAddS);
}
}   // namespace ns_init_bhkWorld_bFindContactPointsOnAddS

// @f4 0x142af74e0  bshavok/bhkWorld.cpp:123
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkWorld_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkWorld type by name.  src: STRING "bhkWorld"
void init_bhkWorld_ms_RTTI()
{
    NiRTTI_ctor(&bhkWorld_ms_RTTI, "bhkWorld", &NiObject_ms_RTTI);
}

// @f4 0x142af7500  bshavok/bhkWorld.cpp:528
namespace ns_init_BSClothJobs_ClothJobA {
void atexit_BSClothJobs_ClothJobA();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSClothJobs_ClothJobA()
{
    atexit_atonexit(atexit_BSClothJobs_ClothJobA);
}
}   // namespace ns_init_BSClothJobs_ClothJobA

// @f4 0x142af7510  bshavok/bhkWorld.cpp:3018
namespace ns_init_DeferredPhysicsWorld_CommandA {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
int atexit_atonexit(void (*function)());
void atexit_DeferredPhysicsWorld_CommandA();

extern BSTArrayHeapAllocator DeferredPhysicsWorld_CommandA;
extern BSTArrayBase DeferredPhysicsWorld_CommandA_iSize;

// Constructs the global array at startup and registers its destructor.
void init_DeferredPhysicsWorld_CommandA()
{
    BSTArrayHeapAllocator_ctor(&DeferredPhysicsWorld_CommandA);
    BSTArrayBase_ctor(&DeferredPhysicsWorld_CommandA_iSize);
    atexit_atonexit(atexit_DeferredPhysicsWorld_CommandA);
}
}   // namespace ns_init_DeferredPhysicsWorld_CommandA

// @f4 0x142af7540  bshavok/bhkWorld.cpp:216
extern unsigned char TheadLocalColObjDeferredReleaseA[];
extern unsigned char TheadLocalColObjDeferredReleaseA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TheadLocalColObjDeferredReleaseA();

void init_TheadLocalColObjDeferredReleaseA()
{
    BSTArrayHeapAllocator_ctor(TheadLocalColObjDeferredReleaseA);
    BSTArrayBase_ctor(TheadLocalColObjDeferredReleaseA_iSize);
    atexit_atonexit(atexit_TheadLocalColObjDeferredReleaseA);
}

// @f4 0x142af7570  bshavok/bhkWorld.cpp:3061
extern uint32_t DeferredPhysicsWorld_ThreadRegisterationLock_uiLockCount;

void init_DeferredPhysicsWorld_ThreadRegisterationLock()
{
    DeferredPhysicsWorld_ThreadRegisterationLock_uiLockCount = 0;
}

// @f4 0x142af7580  bshavok/bhkWorld.cpp:141
namespace ns_init_bDebugMultithreaded {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDebugMultithreaded;   // INISetting "bDebugMultithreaded:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDebugMultithreaded();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugMultithreaded:HAVOK": registers it with the INISettingCollection.
// src: STRING "bDebugMultithreaded:HAVOK" (the key of the setting at bDebugMultithreaded)
void InitINISetting_bDebugMultithreaded_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDebugMultithreaded);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDebugMultithreaded);
}
}   // namespace ns_init_bDebugMultithreaded

// @f4 0x142af75e0  bshavok/bhkWorld.cpp:148
namespace ns_init_bEnableContactCaching {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bEnableContactCaching;   // INISetting "bEnableContactCaching:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bEnableContactCaching();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableContactCaching:HAVOK": registers it with the INISettingCollection.
// src: STRING "bEnableContactCaching:HAVOK" (the key of the setting at bEnableContactCaching)
void InitINISetting_bEnableContactCaching_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bEnableContactCaching);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bEnableContactCaching);
}
}   // namespace ns_init_bEnableContactCaching

// @f4 0x142af7640  bshavok/bhkWorld.cpp:108
namespace ns_init_bEnableThreadSafetyChecks {
extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_INISettingCollection_pCollection;                // game-settings collection pointer
extern unsigned char bEnableThreadSafetyChecks[];                 // bEnableThreadSafetyChecks setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_INISettingCollection_InitCollection();                    // initialize the game-settings collection
__int64 atexit_atonexit(__int64);          // register an atexit callback
void atexit_bEnableThreadSafetyChecks();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

// Registers the thread-safety-checks setting with the game-settings collection. // src: PDB 1.10.155
__int64 init_bEnableThreadSafetyChecks()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_INISettingCollection_InitCollection();

    void* collection = (void*)SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, bEnableThreadSafetyChecks);

    etMemContextS = savedGuard;

    return atexit_atonexit((__int64)atexit_bEnableThreadSafetyChecks);
}
}   // namespace ns_init_bEnableThreadSafetyChecks

// @f4 0x142af76a0  bshavok/bhkWorld.cpp:144
namespace ns_init_bUseWorldLockS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseWorldLockS;   // INISetting "bUseWorldLock:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseWorldLockS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWorldLock:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseWorldLock:HAVOK" (the key of the setting at bUseWorldLockS)
void InitINISetting_bUseWorldLock_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseWorldLockS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseWorldLockS);
}
}   // namespace ns_init_bUseWorldLockS

// @f4 0x142af7700  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkWorld {
extern float fHk2BSScaleSC_bhkWorld;
extern float fBS2HkScaleSC_bhkWorld;

void init_bhkConvert_fBS2HkScaleSC_bhkWorld()
{
    fBS2HkScaleSC_bhkWorld = 1.0f / fHk2BSScaleSC_bhkWorld;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkWorld

// @f4 0x142af7870  bshavok/bhkWorld.cpp:177
namespace ns_init_spBodyQualityLibrary {
void atexit_spBodyQualityLibrary();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spBodyQualityLibrary()
{
    atexit_atonexit(atexit_spBodyQualityLibrary);
}
}   // namespace ns_init_spBodyQualityLibrary

// @f4 0x142af7880  bshavok/bhkWorld.cpp:543
namespace ns_init_BSClothJobs_uNumSimSettleSteps {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSClothJobs_uNumSimSettleSteps;   // INISetting "uNumSimSettleSteps:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothJobs_uNumSimSettleSteps();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNumSimSettleSteps:Cloth": registers it with the INISettingCollection.
// src: STRING "uNumSimSettleSteps:Cloth" (the key of the setting at BSClothJobs_uNumSimSettleSteps)
void InitINISetting_uNumSimSettleSteps_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothJobs_uNumSimSettleSteps);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSClothJobs_uNumSimSettleSteps);
}
}   // namespace ns_init_BSClothJobs_uNumSimSettleSteps

// @f4 0x142af78e0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_bhkWorld;
extern float vBS2HkScaleSC_bhkWorld;
extern float vBS2HkScaleSC_m128_f32_1_bhkWorld;
extern float vBS2HkScaleSC_m128_f32_2_bhkWorld;

void init_bhkConvert_vBS2HkScaleSC_bhkWorld()
{
	vBS2HkScaleSC_bhkWorld = fBS2HkScaleSC_bhkWorld;
	vBS2HkScaleSC_m128_f32_1_bhkWorld = fBS2HkScaleSC_bhkWorld;
	vBS2HkScaleSC_m128_f32_2_bhkWorld = fBS2HkScaleSC_bhkWorld;
}

// @f4 0x142bff9e0
namespace ns_atexit_bhkTaskSchedule_TaskArrayLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION bhkTaskSchedule_TaskArrayLock;

void atexit_bhkTaskSchedule_TaskArrayLock()
{
    DeleteCriticalSection(&bhkTaskSchedule_TaskArrayLock);
}
}   // namespace ns_atexit_bhkTaskSchedule_TaskArrayLock

// @f4 0x142bff9f0
namespace ns_atexit_bhkTaskSchedule_TasksAvailSema {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* bhkTaskSchedule_TasksAvailSema; // bhkTaskSchedule::TasksAvailSema

void atexit_bhkTaskSchedule_TasksAvailSema()
{
    CloseHandle(bhkTaskSchedule_TasksAvailSema);
}
}   // namespace ns_atexit_bhkTaskSchedule_TasksAvailSema

// @f4 0x142bffa00
namespace ns_atexit_bhkWorld_WindActionPoolA {
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

extern uint32_t bhkWorld_WindActionPoolA_iSize[];
extern uint64_t bhkWorld_WindActionPoolA[];

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    uint32_t m_memSizeAndRefCount;
};

static inline void release_ref(void* p)
{
    hkReferencedObject* obj = (hkReferencedObject*)p;
    if (((obj->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* addr = (long*)&obj->m_memSizeAndRefCount;
        long oldValue;
        long newValue;
        do
        {
            oldValue = *addr;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(addr, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            obj->deleteThisReferencedObject();
        }
    }
}

void atexit_bhkWorld_WindActionPoolA(void)
{
    uint64_t* data = (uint64_t*)bhkWorld_WindActionPoolA[0];
    if (data != 0)
    {
        uint32_t count = (&bhkWorld_WindActionPoolA_iSize[0])[0];
        uint64_t* cur = data;
        uint64_t zero = 0;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                void* item = (void*)cur[0];
                if (item != 0)
                {
                    release_ref(item);
                }
                (&cur[0])[0] = zero;
                cur = (uint64_t*)((uint8_t*)cur + 8);
                remaining--;
            } while (remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate(bhkWorld_WindActionPoolA);
        (&bhkWorld_WindActionPoolA_iSize[0])[0] = (uint32_t)zero;
    }
    BSTArrayBase_dtor(bhkWorld_WindActionPoolA_iSize);
    BSTArrayHeapAllocator_dtor(bhkWorld_WindActionPoolA);
}
}   // namespace ns_atexit_bhkWorld_WindActionPoolA

// @f4 0x142bffac0
namespace ns_atexit_bhkWorld_bFindContactPointsOnAddS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bhkWorld_bFindContactPointsOnAddS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFindContactPointsOnAdd:HAVOK" (the key of the setting at bhkWorld_bFindContactPointsOnAddS)
void DestroyINISetting_bFindContactPointsOnAdd_HAVOK()
{
	bhkWorld_bFindContactPointsOnAddS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkWorld_bFindContactPointsOnAddS));
	Setting_dtor(&bhkWorld_bFindContactPointsOnAddS);
}
}   // namespace ns_atexit_bhkWorld_bFindContactPointsOnAddS

// @f4 0x142bffb00
namespace ns_atexit_BSClothJobs_ClothJobA {
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);  // slot 4
};
struct Element {
    char data[0x40];
};
union Capacity {
    int32_t raw;
    struct {
        uint32_t count : 30;
        uint32_t flags : 2;
    } bits;
};
extern char hkContainerHeapAllocator_s_alloc[];
extern void* BSClothJobs_ClothJobA;
extern uint32_t BSClothJobs_ClothJobA_m_size;
extern Capacity BSClothJobs_ClothJobA_m_capacityAndFlags;

// Frees the block at 0x143851fa0 (when owned, through the heap at 0x14382a4d0) and resets the buffer.
void atexit_BSClothJobs_ClothJobA()
{
    Capacity capacity = BSClothJobs_ClothJobA_m_capacityAndFlags;
    BSClothJobs_ClothJobA_m_size = 0;
    if (capacity.raw >= 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(BSClothJobs_ClothJobA, capacity.bits.count * sizeof(Element));
    }
    BSClothJobs_ClothJobA = 0;
    BSClothJobs_ClothJobA_m_capacityAndFlags.raw = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_atexit_BSClothJobs_ClothJobA

// @f4 0x142bffb60
namespace ns_atexit_DeferredPhysicsWorld_CommandA {
struct RegistryEntry;

struct EntryAllocation
{
    uint8_t* data;
    size_t capacity;
};

extern EntryAllocation DeferredPhysicsWorld_CommandA;
extern uint32_t DeferredPhysicsWorld_CommandA_iSize;

void DeferredPhysicsWorld_ThreadLocalCommands_dtor(RegistryEntry* entry);
void BSTArrayHeapAllocator_Deallocate(EntryAllocation* allocation);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(EntryAllocation* allocation);

void atexit_DeferredPhysicsWorld_CommandA()
{
    uint8_t* entry = DeferredPhysicsWorld_CommandA.data;
    if (entry)
    {
        uint32_t count = DeferredPhysicsWorld_CommandA_iSize;
        if (count)
        {
            size_t remaining = count;
            const size_t entrySize = 0xa8;
            do
            {
                DeferredPhysicsWorld_ThreadLocalCommands_dtor(reinterpret_cast<RegistryEntry*>(entry));
                entry += entrySize;
            }
            while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&DeferredPhysicsWorld_CommandA);
        DeferredPhysicsWorld_CommandA_iSize = 0;
    }
    BSTArrayBase_dtor(&DeferredPhysicsWorld_CommandA_iSize);
    return BSTArrayHeapAllocator_dtor(&DeferredPhysicsWorld_CommandA);
}
}   // namespace ns_atexit_DeferredPhysicsWorld_CommandA

// @f4 0x142bffbd0
namespace ns_atexit_TheadLocalColObjDeferredReleaseA {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int TheadLocalColObjDeferredReleaseA_iSize;
extern void* TheadLocalColObjDeferredReleaseA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_TheadLocalColObjDeferredReleaseA()
{
    Object* value13 = (Object*)TheadLocalColObjDeferredReleaseA;
    if (TheadLocalColObjDeferredReleaseA != 0)
    {
        Object* value12 = (Object*)TheadLocalColObjDeferredReleaseA;
        if (TheadLocalColObjDeferredReleaseA_iSize != 0)
        {
            void* value = TheadLocalColObjDeferredReleaseA;
            int value2 = TheadLocalColObjDeferredReleaseA_iSize;
            unsigned __int64 cur = (unsigned int)value2;
            Object* cur2 = (Object*)value;
            Object2* value11;
            do
            {
                value11 = (Object2*)cur2->m0;
                if (cur2->m0 != 0)
                {
                    Object2* value10 = (Object2*)cur2->m0;
                    if (cur2->m10 != 0)
                    {
                        void* value5 = cur2->m0;
                        int value6 = cur2->m10;
                        Object2* cur3 = (Object2*)value5;
                        unsigned __int64 cur4 = (unsigned int)value6;
                        do
                        {
                            if (cur3->m0 != 0)
                            {
                                NiRefObject* value9 = cur3->m0;
                                long count0 = _InterlockedDecrement((long*)&cur3->m0->m_uiRefCount);
                                if (count0 == 0)
                                {
                                    value9->DeleteThis();
                                }
                            }
                            cur3 = (Object2*)((uint8_t*)cur3 + 0x8);
                            cur4 = cur4 - 1;
                        } while ((cur4) != 0);
                        value10 = cur3;
                    }
                    BSTArrayHeapAllocator_Deallocate(cur2);
                    cur2->m10 = 0;
                    value11 = value10;
                }
                BSTArrayBase_dtor((uint8_t*)cur2 + 0x10);
                BSTArrayHeapAllocator_dtor(cur2);
                cur = cur - 1;
                cur2 = (Object*)((uint8_t*)cur2 + 0x18);
            } while ((cur) != 0);
            value12 = cur2;
        }
        BSTArrayHeapAllocator_Deallocate(&TheadLocalColObjDeferredReleaseA);
        TheadLocalColObjDeferredReleaseA_iSize = 0;
        value13 = value12;
    }
    BSTArrayBase_dtor(&TheadLocalColObjDeferredReleaseA_iSize);
    BSTArrayHeapAllocator_dtor(&TheadLocalColObjDeferredReleaseA);
}
}   // namespace ns_atexit_TheadLocalColObjDeferredReleaseA

// @f4 0x142bffcb0
namespace ns_atexit_bDebugMultithreaded {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDebugMultithreaded;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDebugMultithreaded:HAVOK" (the key of the setting at bDebugMultithreaded)
void DestroyINISetting_bDebugMultithreaded_HAVOK()
{
	bDebugMultithreaded = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDebugMultithreaded));
	Setting_dtor(&bDebugMultithreaded);
}
}   // namespace ns_atexit_bDebugMultithreaded

// @f4 0x142bffcf0
namespace ns_atexit_bEnableContactCaching {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bEnableContactCaching;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnableContactCaching:HAVOK" (the key of the setting at bEnableContactCaching)
void DestroyINISetting_bEnableContactCaching_HAVOK()
{
	bEnableContactCaching = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bEnableContactCaching));
	Setting_dtor(&bEnableContactCaching);
}
}   // namespace ns_atexit_bEnableContactCaching

// @f4 0x142bffd30
namespace ns_atexit_bEnableThreadSafetyChecks {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bEnableThreadSafetyChecks;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnableThreadSafetyChecks:HAVOK" (the key of the setting at bEnableThreadSafetyChecks)
void DestroyINISetting_bEnableThreadSafetyChecks_HAVOK()
{
	bEnableThreadSafetyChecks = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bEnableThreadSafetyChecks));
	Setting_dtor(&bEnableThreadSafetyChecks);
}
}   // namespace ns_atexit_bEnableThreadSafetyChecks

// @f4 0x142bffd70
namespace ns_atexit_bUseWorldLockS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseWorldLockS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseWorldLock:HAVOK" (the key of the setting at bUseWorldLockS)
void DestroyINISetting_bUseWorldLock_HAVOK()
{
	bUseWorldLockS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseWorldLockS));
	Setting_dtor(&bUseWorldLockS);
}
}   // namespace ns_atexit_bUseWorldLockS

// @f4 0x142bffe70
namespace ns_atexit_spBodyQualityLibrary {
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern hkReferencedObject* spBodyQualityLibrary;

// Releases the reference held at 0x146542c68 and clears it.
void atexit_spBodyQualityLibrary()
{
    if (spBodyQualityLibrary) {
        spBodyQualityLibrary->RemoveReference();
    }
    spBodyQualityLibrary = 0;
}
}   // namespace ns_atexit_spBodyQualityLibrary

// @f4 0x142bffed0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothJobs_uNumSimSettleSteps;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "uNumSimSettleSteps:Cloth" (the key of the setting at BSClothJobs_uNumSimSettleSteps)
void DestroyINISetting_uNumSimSettleSteps_Cloth()
{
	BSClothJobs_uNumSimSettleSteps = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothJobs_uNumSimSettleSteps));
	Setting_dtor(&BSClothJobs_uNumSimSettleSteps);
}
