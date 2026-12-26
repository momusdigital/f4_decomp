// src/f4staging/f4blk_1400c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x1400c4000
namespace f4m_1400c4000 {
struct ExtraGroupConstraint;

struct ExtraGroupConstraint
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned char m12; // +0x12
    uint8_t pad13[0x5];
    int iConstraintType; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    float m3c; // +0x3c
    float m40; // +0x40
    float m44; // +0x44
    unsigned int uiOriginalCollisionGroupB; // +0x48
    float fDynamicMassScaleB; // +0x4c
    ExtraGroupConstraint();
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int DAT_1438cce04;
extern unsigned char DAT_142c53a70[];
void FUN_141b41ca0(void*);

ExtraGroupConstraint::ExtraGroupConstraint()
{
    this->m12 = 0xae;
    (&this->m0)[0] = DAT_142c53a70;
    this->m8 = 0;
    this->m10 = 0;
    this->iConstraintType = 0;
    this->m1c = DAT_1438cce04;
    FUN_141b41ca0(&this->m20);
    FUN_141b41ca0(&this->m28);
    this->m30 = DAT_145c08da0;
    this->m34 = DAT_145c08da4;
    this->m38 = DAT_145c08da8;
    this->m3c = DAT_145c08da0;
    this->m40 = DAT_145c08da4;
    (&this->m44)[0] = DAT_145c08da8;
    this->uiOriginalCollisionGroupB = 0;
    this->fDynamicMassScaleB = 1.0f;
}
}   // namespace f4m_1400c4000

// @f4 0x1400c40b0
namespace f4m_1400c40b0 {
extern uint8_t DAT_142c53a70;

void FUN_141b41d70(void* destination, const void* source);

struct FixedString_1400c40b0
{
    void* unk00;                          
};

struct Point3_1400c40b0
{
    uint32_t x;                           
    uint32_t y;                           
    uint32_t z;                           
};

struct ConstraintState_1400c40b0
{
    void* vtable;                         
    uint64_t unk08;                       
    uint16_t unk10;                       
    uint8_t kind;                         
    uint8_t unk13;                        
    uint16_t unk14;                       
    uint16_t unk16;                       
    uint32_t value;                       
    uint32_t mappedValue;                 
    FixedString_1400c40b0 nameA;          
    FixedString_1400c40b0 nameB;          
    Point3_1400c40b0 positionA;           
    Point3_1400c40b0 positionB;           
    uint32_t extra;                       
    float factor;                         
};

ConstraintState_1400c40b0* FUN_1400c40b0(ConstraintState_1400c40b0* object, uint32_t value,
                                         const uint32_t* sourceValue, const void* nameASource,
                                         const void* nameBSource,
                                         const Point3_1400c40b0* positionA,
                                         const Point3_1400c40b0* positionB,
                                         uint32_t extra, float factor)
{
    object->value = value;
    object->kind = 0xae;
    object->unk08 = 0;
    object->unk10 = 0;
    object->vtable = &DAT_142c53a70;
    object->mappedValue = *sourceValue;

    FUN_141b41d70(&object->nameA, nameASource);
    FUN_141b41d70(&object->nameB, nameBSource);

    __m128 factorReg = _mm_load_ss(&factor);

    object->positionA.x = positionA->x;
    object->positionA.y = positionA->y;
    object->positionA.z = positionA->z;
    object->positionB.x = positionB->x;
    object->positionB.y = positionB->y;
    object->positionB.z = positionB->z;
    object->extra = extra;
    ConstraintState_1400c40b0* result = object;
    _mm_store_ss(&object->factor, factorReg);
    return result;
}
}   // namespace f4m_1400c40b0

// @f4 0x1400c4150
namespace f4m_1400c4150 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_140009f10(uint64_t, uint64_t);
uint64_t FUN_140d06d40(uint64_t, uint64_t);

uint64_t FUN_1400c4150(uint64_t arg1, uint64_t arg2)
{
    FUN_140d06e20(arg2, arg1 + 0x18, 4, 4);
    FUN_140009f10(arg2, arg1 + 0x1c);
    FUN_140d06d40(arg2, arg1 + 0x20);
    FUN_140d06d40(arg2, arg1 + 0x28);
    FUN_140d06e20(arg2, arg1 + 0x30, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    FUN_140d06e20(arg2, arg1 + 0x3c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    FUN_140d06e20(arg2, arg1 + 0x48, 4, 4);
    return FUN_140d06e20(arg2, arg1 + 0x4c, 4, 4);
}
}   // namespace f4m_1400c4150

// @f4 0x1400c4200
namespace f4m_1400c4200 {
// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: RTTI (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;     // 08
    uint8_t ucType;         // 10
    uint8_t pad11[0x18 - 0x11];
};

// src: PC_PDB_2019 (ExtraGroupConstraint)
class ExtraGroupConstraint : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    int32_t iConstraintType;                // 18
    ObjectRefHandle hEntityB;               // 1c
    BSFixedString AttachNodeNameA;          // 20
    BSFixedString AttachNodeNameB;          // 28
    NiPoint3 ConstraintOffsetA;             // 30
    NiPoint3 ConstraintOffsetB;             // 3c
    uint32_t uiOriginalCollisionGroupB;     // 48
    float fDynamicMassScaleB;               // 4c
};

// src: PC_PDB_2019 0x1400c4200
void ExtraGroupConstraint::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(iConstraintType);
    RefPointer entity = LookupRef(hEntityB);
    apSaveGameBuffer->SaveFormID(entity.m_pointer, 0);
    if (entity.m_pointer)
        entity.m_pointer->DecRefCount();
    apSaveGameBuffer->SaveString(AttachNodeNameA.QString(), 0);
    apSaveGameBuffer->SaveString(AttachNodeNameB.QString(), 0);
    apSaveGameBuffer->Write(ConstraintOffsetA);
    apSaveGameBuffer->Write(ConstraintOffsetB);
    apSaveGameBuffer->Write(uiOriginalCollisionGroupB);
    apSaveGameBuffer->Write(fDynamicMassScaleB);
}
}   // namespace f4m_1400c4200

// @f4 0x1400c43c0
namespace f4m_1400c43c0 {
// Does nothing (an empty override or callback).
void FUN_1400c43c0()
{
}
}   // namespace f4m_1400c43c0

// @f4 0x1400c43d0
namespace f4m_1400c43d0 {
// Does nothing (an empty override or callback).
void FUN_1400c43d0()
{
}
}   // namespace f4m_1400c43d0

// @f4 0x1400c43e0
namespace f4m_1400c43e0 {
// Does nothing (an empty override or callback).
void FUN_1400c43e0()
{
}
}   // namespace f4m_1400c43e0

// @f4 0x1400c43f0
namespace f4m_1400c43f0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;

    ArrayStorage();
};

struct ArrayLength
{
    uint32_t count;

    ArrayLength();
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArrayLength* FUN_141b10d00(ArrayLength* length);

inline ArrayStorage::ArrayStorage()
{
    FUN_141b10fd0(this);
}

inline ArrayLength::ArrayLength()
{
    FUN_141b10d00(this);
}

struct __declspec(novtable) ExtraRecord
{
    virtual void Release();
    ExtraRecord* next;
    uint16_t flags;
    uint8_t type;

    explicit ExtraRecord(uint8_t recordType)
    {
        type = recordType;
        next = 0;
        flags = 0;
    }
};

struct DependencyArray
{
    ArrayStorage storage;
    ArrayLength length;
};

struct ExtraScriptedAnimDependence : ExtraRecord
{
    virtual void Release();
    DependencyArray dependencies;

    ExtraScriptedAnimDependence() : ExtraRecord(0xaf) {}
    ExtraScriptedAnimDependence* FUN_1400c43f0();
};

ExtraScriptedAnimDependence* ExtraScriptedAnimDependence::FUN_1400c43f0()
{
    this->ExtraScriptedAnimDependence::ExtraScriptedAnimDependence();
    return this;
}
}   // namespace f4m_1400c43f0

// @f4 0x1400c4440
namespace f4m_1400c4440 {
extern void FUN_141b10fc0(BSTArrayBase* base) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

struct ScriptedAnimDependenceArray {
    ~ScriptedAnimDependenceArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BSExtraData {
public: // members
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint64_t type;
};

// src: RTTI
class ExtraScriptedAnimDependence : public BSExtraData {
public: // members
    virtual ~ExtraScriptedAnimDependence() throw();

    ScriptedAnimDependenceArray dependences;
};

// src: RTTI (ExtraScriptedAnimDependence destructor)
ExtraScriptedAnimDependence::~ExtraScriptedAnimDependence() throw()
{
}
}   // namespace f4m_1400c4440

// @f4 0x1400c44a0
namespace f4m_1400c44a0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400c44a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1400c44a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// The buffer a saved game is read from.  src: f4decomp_symbols.json (BGSLoadGameBuffer)
class BGSLoadGameBuffer {
public:
    // src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
    // src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadFormID)
    bool LoadFormID(uint32_t& auiFormID);
};

// The base of every form.  src: RTTI (TESForm), modding community (layout)
class TESForm {
public:
    virtual ~TESForm();

    // src: f4decomp_symbols.json (TESForm::GetFormByNumericID)
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low ten bits of its count are references.  src: RTTI (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t QRefCount() const { return refCount & 0x3ff; }

    uint32_t refCount;
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.  src: PC_PDB_2019 0x1400c44a0 (BSPointerHandle<TESObjectREFR>)
struct Unknown1400c44a0Handle {
    Unknown1400c44a0Handle() {}

    uint32_t handle;
};

// The handle that points at nothing.
extern Unknown1400c44a0Handle DAT_1438cce04;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle.  src: f4decomp_symbols.json
Unknown1400c44a0Handle FUN_14000a8a0(TESObjectREFR* apObject);

// The handle of an object; the null handle when the object is being destroyed.
inline Unknown1400c44a0Handle Unknown1400c44a0GetHandle(TESObjectREFR* apObject)
{
    if (apObject && apObject->QRefCount() == 0) {
        return DAT_1438cce04;
    }
    return FUN_14000a8a0(apObject);
}

// A reference and the value saved with it.  src: PC_PDB_2019 ExtraScriptedAnimDependence (BSTTuple)
struct Unknown1400c44a0Tuple {
    Unknown1400c44a0Tuple(const Unknown1400c44a0Handle& first, uint32_t second) : first(first), second(second) {}
    Unknown1400c44a0Tuple(const Unknown1400c44a0Tuple& other) : first(other.first), second(other.second) {}

    Unknown1400c44a0Handle first;
    uint32_t second;
};

// A BSTArray of tuples on the heap allocator.
struct Unknown1400c44a0Array {
public:
    void SetAllocSize(uint32_t count)
    {
        Unknown1400c44a0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, allocator.capacity, count, sizeof(Unknown1400c44a0Tuple));
    }

    void Add(const Unknown1400c44a0Tuple& item)
    {
        Unknown1400c44a0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1400c44a0Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1400c44a0Tuple*>(allocator.data) + index) Unknown1400c44a0Tuple(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The value read with each reference.
extern uint32_t DAT_1458d06c4;

// The base of the extra data of a reference.  src: PC_PDB_2019 ExtraScriptedAnimDependence (base BSExtraData)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint32_t type;
};

// src: PC_PDB_2019 0x1400c44a0
class ExtraScriptedAnimDependence : public BSExtraData {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown1400c44a0Array DependentManagerA;
};

// Reads the references this one depends on from a saved game.
// src: PC_PDB_2019 0x1400c44a0
void ExtraScriptedAnimDependence::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t count = 0;
    apLoadGameBuffer->LoadDataEndian(&count, 4, 4);
    DependentManagerA.SetAllocSize(count);
    DAT_1458d06c4 = 0;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t formID = 0;
        apLoadGameBuffer->LoadFormID(formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(formID));
        Unknown1400c44a0Handle refHandle = Unknown1400c44a0GetHandle(ref);
        Unknown1400c44a0Handle handle = refHandle;
        apLoadGameBuffer->LoadDataEndian(&DAT_1458d06c4, 4, 4);
        DependentManagerA.Add(Unknown1400c44a0Tuple(handle, DAT_1458d06c4));
    }
}
}   // namespace f4m_1400c44a0

// @f4 0x1400c4750
namespace f4m_1400c4750 {
// src: PC_PDB_2019 0x1400c4750

struct BSTSmartPointerIntrusiveRefCount {};
class HandleManager {};

template <int N, int M>
class BSUntypedPointerHandle {};

template <class T, class U>
class BSPointerHandle {
public:
    unsigned int m_bits;
};

struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw() {}
};

template <class T, class P>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

class TESObjectREFR;
class BSAnimationGraphManager;

class IAnimationGraphManagerHolder {
public:
    virtual void v0() throw();
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual bool GetAnimationGraphManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& out) throw();
};

class TESObjectREFR {
public:
    unsigned char pad0[0x20];
    RefCountedBase m_refObject;
    unsigned char pad1[0x48 - 0x30];
    IAnimationGraphManagerHolder m_graphManagerHolder;
};

static inline void releaseRefr(TESObjectREFR* p) throw()
{
    RefCountedBase* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(RefCountedBase*))rc->vtbl[1])(rc);
}

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aOut) throw();
};

class BSAnimationGraphManager {
public:
    bool RemoveDependentManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> const& manager) throw();
};

struct DependentManagerEntry {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    unsigned int value;
};

struct RefrRef {
    TESObjectREFR* p;
};

class ExtraScriptedAnimDependence {
public:
    unsigned char pad0[0x18];
    DependentManagerEntry* DependentManagerA;
    unsigned char pad1[0x28 - 0x20];
    unsigned int DependentManagerACount;
    void Revert(TESObjectREFR& arRef) throw();
};

void ExtraScriptedAnimDependence::Revert(TESObjectREFR& arRef) throw()
{
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spselfManager;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spdependentManager;

    if (arRef.m_graphManagerHolder.GetAnimationGraphManager(spselfManager)) {
        unsigned int i = 0;
        if (DependentManagerACount > 0) {
            do {
                NiPointer<TESObjectREFR> spdependentRefr;
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle =
                    DependentManagerA[i].handle;
                spdependentRefr.m_pObject = 0;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spdependentRefr);
                RefrRef refr = { spdependentRefr.m_pObject };
                if (refr.p) {
                    if (refr.p->m_graphManagerHolder.GetAnimationGraphManager(spdependentManager))
                        spselfManager.ptr->RemoveDependentManager(spdependentManager);
                    releaseRefr(refr.p);
                }
                ++i;
            } while (i < DependentManagerACount);
        }
    }
}
}   // namespace f4m_1400c4750

// @f4 0x1400c4860
namespace f4m_1400c4860 {
struct GraphManager_1400c4860
{
    virtual void unk00(int flags);
    long refCount;
};

struct ManagerProvider_1400c4860
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual bool unk20(GraphManager_1400c4860*& manager);
};

struct HandleRef_1400c4860
{
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct ReferenceObject_1400c4860
{
    char unk00[0x20];
    HandleRef_1400c4860 handleRef;
    char unk30[0x18];
    ManagerProvider_1400c4860 provider;
};

struct ManagerHolder_1400c4860
{
    char unk00[0x48];
    ManagerProvider_1400c4860 provider;
};

struct Dependence_1400c4860
{
    char unk00[0x18];
    uint64_t* handles;
    char unk20[0x08];
    uint32_t count;
};

struct ReferenceSlot_1400c4860
{
    ReferenceObject_1400c4860* pointer;
};

__declspec(noalias) bool FUN_14000ab60(uint64_t* handle, ReferenceObject_1400c4860*& reference);
bool FUN_141608a80(GraphManager_1400c4860* self, GraphManager_1400c4860** dependent, bool add);

static inline void ReleaseManager_1400c4860(GraphManager_1400c4860* manager)
{
    if (manager != 0 && _InterlockedDecrement(&manager->refCount) == 0)
        manager->unk00(1);
}

// src: PC_PDB_2019 0x1400c4860
void FUN_1400c4860(Dependence_1400c4860* dependence, ManagerHolder_1400c4860* holder)
{
    ReferenceSlot_1400c4860 referenceSlot;
    GraphManager_1400c4860* selfManager = 0;
    GraphManager_1400c4860* dependentManager = 0;

    if (holder->provider.unk20(selfManager))
    {
        uint32_t index = 0;
        if (index < dependence->count)
        {
            do
            {
                referenceSlot.pointer = 0;
                FUN_14000ab60(&dependence->handles[index], referenceSlot.pointer);
                ReferenceObject_1400c4860* refr = referenceSlot.pointer;
                if (refr != 0)
                {
                    if (refr->provider.unk20(dependentManager))
                        FUN_141608a80(selfManager, &dependentManager, true);

                    HandleRef_1400c4860* handleRef = &refr->handleRef;
                    long remaining = _InterlockedExchangeAdd(&handleRef->refCount, -1);
                    if ((remaining - 1) & 0x3ff)
                    {
                    }
                    else
                    {
                        handleRef->unk08();
                    }
                }
                ++index;
            } while (index < dependence->count);
        }
    }

    ReleaseManager_1400c4860(dependentManager);
    ReleaseManager_1400c4860(selfManager);
}
}   // namespace f4m_1400c4860

// @f4 0x1400c4970
namespace f4m_1400c4970 {
struct Object_1400c4970 {
    uint32_t key;    
    uint32_t count;  
};

struct EntryArray_1400c4970 {
    Object_1400c4970* entries;  
    uint64_t unk08;            
    uint32_t count;            
};

struct Table_1400c4970 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    EntryArray_1400c4970 array;  
};

void FUN_1400cb6b0(EntryArray_1400c4970* array, uint32_t* key, int flags);

void FUN_1400c4970(Table_1400c4970* table, uint32_t* key)
{
    EntryArray_1400c4970* array = &table->array;
    uint32_t count = array->count;
    uint32_t found = 0xffffffff;
    uint32_t i = 0;
    while (i < count) {
        if (found != 0xffffffff)
            break;
        if (*key == array->entries[i].key)
            found = i;
        ++i;
    }
    if (found != 0xffffffff) {
        ++array->entries[found].count;
    } else {
        uint32_t localKey = *key;
        FUN_1400cb6b0(array, &localKey, 1);
    }
}
}   // namespace f4m_1400c4970

// @f4 0x1400c49f0
namespace f4m_1400c49f0 {
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }

    Handle kHandle;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    bool IsEmpty() const { return size == 0; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if (arItem == (*this)[i])
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: modding community (BSExtraData header)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned char cType;
};

// src: PC_PDB_2019 (ExtraScriptedAnimDependence layout)
class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    typedef BSTTuple<BSPointerHandle<TESObjectREFR>, unsigned int> DependentManager;   // the manager and its use count

    bool RemoveScriptedDependentManager(BSPointerHandle<TESObjectREFR>& arHandle);

    BSTArray<DependentManager> DependentManagerA;   // 0x18
};

// A manager handle matches the tuple that holds it.
inline bool operator==(const BSPointerHandle<TESObjectREFR>& arHandle, const ExtraScriptedAnimDependence::DependentManager& arEntry)
{
    return arHandle == arEntry.first;
}

// Drops one use of a dependent manager, removing it when unused; true when none remain.
// src: PC_PDB_2019 0x1400c49f0
bool ExtraScriptedAnimDependence::RemoveScriptedDependentManager(BSPointerHandle<TESObjectREFR>& arHandle)
{
    const uint32_t uiIndex = DependentManagerA.GetItemIndex(arHandle);
    if (uiIndex != (uint32_t)-1)
    {
        --DependentManagerA[uiIndex].second;
        if (DependentManagerA[uiIndex].second == 0)
            DependentManagerA.RemoveFast(uiIndex);
    }
    return DependentManagerA.IsEmpty();
}
}   // namespace f4m_1400c49f0

// @f4 0x1400c4ab0
namespace f4m_1400c4ab0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraRaceData : BSExtraData { W<void*> m18; ExtraRaceData(); virtual ~ExtraRaceData(); };
ExtraRaceData::ExtraRaceData() : BSExtraData(0xb1), m18(0) {}
}   // namespace f4m_1400c4ab0

// @f4 0x1400c4ae0
namespace f4m_1400c4ae0 {
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface1400c4ae0_4f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1400c4ae0_36 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142c53ab0[];
extern unsigned char DAT_142c4bdf0[];

void FUN_1400c4ae0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53ab0);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface1400c4ae0_36*>(value231)->Invoke(1);
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value561 == 0)) {
        const uint32_t atomicValue651 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value561)->value));
        if (!(atomicValue651 != 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value561);
            reinterpret_cast<DispatchInterface1400c4ae0_4f*>(value561)->Invoke(1);
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
}
}   // namespace f4m_1400c4ae0

// @f4 0x1400c4b50
namespace f4m_1400c4b50 {
uint64_t FUN_140c62d90(uint64_t);

extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53ad0[];
extern unsigned char DAT_142c53af8[];

uint64_t FUN_1400c4b50(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = 0x31;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>((arg1 + 0x18) - 0x8) = static_cast<uint16_t>(0);
    FUN_140c62d90((arg1 + 0x18));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53ad0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142c53af8);
    return arg1;
}
}   // namespace f4m_1400c4b50

// @f4 0x1400c4bb0
namespace f4m_1400c4bb0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
};
extern void* DAT_142c53ad0[];
extern void* DAT_142c53af8[];
void FUN_140c62e60(void* apThis);
extern void* DAT_142c4bdf0[];

void FUN_1400c4bb0(Object* apThis)
{
	apThis->pVtable = DAT_142c53ad0;
	apThis->pVtable18 = DAT_142c53af8;
	FUN_140c62e60(&apThis->pVtable18);
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400c4bb0

// @f4 0x1400c4bf0
namespace f4m_1400c4bf0 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 DAT_145c08da0;

class BSExtraData
{
public:
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}

    virtual void* DeleteThis(uint32_t flags);

    BSExtraData* next;  // 08
    uint16_t flags;     // 10
    uint8_t type;       // 12
};

class ExtraBendableSplineParams : public BSExtraData
{
public:
    ExtraBendableSplineParams();

    virtual void* DeleteThis(uint32_t flags);

    struct Params
    {
        Params() : unk18(0), thickness(10.0f) {}

        uint32_t unk18;   // 18
        float thickness;  // 1C
    } params;

    NiPoint3 offset;  // 20
    bool unk2C;       // 2C
};

ExtraBendableSplineParams::ExtraBendableSplineParams()  // src: RTTI
    : BSExtraData(0xb4), offset(DAT_145c08da0), unk2C(false)
{
}
}   // namespace f4m_1400c4bf0

// @f4 0x1400c4ca0
namespace f4m_1400c4ca0 {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	float f8;
	float fc;
	float f10;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* FUN_1400c4ca0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0x41200000;
	apThis->f8 = DAT_145c08da0;
	apThis->fc = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apThis->f10 = v0;
	return apThis;
}
}   // namespace f4m_1400c4ca0

// @f4 0x1400c4ce0
namespace f4m_1400c4ce0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A point or a direction in 3D.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The point (0, 0, 0).  src: reasoned (.data)
extern NiPoint3 DAT_145c08da0;

namespace ExtraBendableSplineParams {
// The spline settings saved before version 24.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ParamData_Untilv24 {
public:
    ParamData_Untilv24();

    uint32_t thickness;
    float slack;
    NiPoint3 halfExtents;
    uint32_t unknown14;
    uint32_t unknown18;
    bool detached;
};

// src: modding community (Buffout 4 PDB)
ParamData_Untilv24::ParamData_Untilv24() : thickness(0), slack(10.0f), halfExtents(DAT_145c08da0), unknown14(0), unknown18(0), detached(false)
{
}
}
}   // namespace f4m_1400c4ce0

// @f4 0x1400c4d30
namespace f4m_1400c4d30 {
extern "C" {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

// src: reasoned name from the default field values.
void* InitializeDefaultParameters(void* parameters)
{
    unsigned char* fields = static_cast<unsigned char*>(parameters);
    *reinterpret_cast<uint32_t*>(fields) = 0;
    *reinterpret_cast<float*>(fields + 4) = 10.0f;
    *reinterpret_cast<float*>(fields + 8) = DAT_145c08da0;
    *reinterpret_cast<float*>(fields + 0xc) = DAT_145c08da4;
    *reinterpret_cast<float*>(fields + 0x10) = DAT_145c08da8;
    fields[0x14] = 0;
    return parameters;
}
}   // namespace f4m_1400c4d30

// @f4 0x1400c4d80
namespace f4m_1400c4d80 {
extern NiPoint3 DAT_145c08da0;    // the default spline half extents (a global NiPoint3)

// src: PC_PDB_2019 (class key); only what this function needs
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion() const;                                             // slot 1

    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);       // 0x140d06e20
};

class BGSLoadFormData {
public:
    void* pUnknown;
};

// src: PC_PDB_2019 (class key and bases)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

// src: RTTI; only what this function needs
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;           // 0x08
    unsigned short usFlags;       // 0x10
    unsigned char ucType;         // 0x12
};

// src: RTTI
class ExtraBendableSplineParams : public BSExtraData {
public:
    // src: PC_PDB_2019 (class key; field names reasoned from the layout)
    struct ParamData {
        float fThickness;         // 0x00
        float fDPI;               // 0x04
        NiPoint3 kHalfExtents;    // 0x08
        bool bDetached;           // 0x14
    };

    // The layout saved before version 25.  src: PC_PDB_2019 (class key; inline here, kept copy 0x1400c4ce0)
    struct ParamData_Untilv24 {
        ParamData_Untilv24() : fThickness(0.0f), fDPI(10.0f), kHalfExtents(DAT_145c08da0), fUnused14(0.0f), fUnused18(0.0f), bDetached(false) {}

        float fThickness;         // 0x00
        float fDPI;               // 0x04
        NiPoint3 kHalfExtents;    // 0x08
        float fUnused14;          // 0x14
        float fUnused18;          // 0x18
        bool bDetached;           // 0x1c
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ParamData Data;               // 0x18
};

// src: PC_PDB_2019 0x1400c4d80
void ExtraBendableSplineParams::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 25) {
        apLoadGameBuffer->LoadDataEndian(&Data, sizeof(ParamData), 1);
    } else if (apLoadGameBuffer->GetVersion() < 13) {
        apLoadGameBuffer->LoadDataEndian(&Data, offsetof(ParamData, bDetached), 1);
        Data.bDetached = false;
    } else {
        ParamData_Untilv24 oldData;
        apLoadGameBuffer->LoadDataEndian(&oldData, sizeof(ParamData_Untilv24), 1);
        memcpy_s(&Data, offsetof(ParamData, bDetached), &oldData, offsetof(ParamData, bDetached));
        Data.bDetached = oldData.bDetached;
    }
}
}   // namespace f4m_1400c4d80

// @f4 0x1400c4e80
namespace f4m_1400c4e80 {
extern "C" void FUN_140d09eb0(void* stream, void* data, uint32_t size,
                             uint32_t count, uint32_t flags);

// src: reasoned name from the 24-byte field passed to the stream helper.
void SerializePayload(void* object, void* stream)
{
    FUN_140d09eb0(stream, static_cast<uint8_t*>(object) + 0x18, 24, 1, 0);
}
}   // namespace f4m_1400c4e80
