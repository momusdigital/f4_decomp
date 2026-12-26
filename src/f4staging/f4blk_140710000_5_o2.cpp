// src/f4staging/f4blk_140710000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x140715090
namespace f4m_140715090 {
// src: PC_PDB_2019 0x140715090 (class layouts from the same build)
class IAIWorldLocation;
class PathingRequest;
struct BSTSmartPointerIntrusiveRefCount {};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

struct AITimeStamp
{
    float fTime;
    AITimeStamp() : fTime(-3.402823466e+38f) {}
};

template <class T, class RefCount>
struct BSTSmartPointer
{
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
};

class BGSProcedureWanderExecState : public BGSTypedItem<BGSProcedureWanderExecState, IProcedureTreeExecState>
{
public:
    BGSProcedureWanderExecState();

    const IAIWorldLocation* pLocation;   // 08
    AITimeStamp fDelayTimer;             // 10
    float fMinDist;                      // 14
    int FramesWaitedForSuccess;          // 18
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;   // 20
    bool bPreferredOnly;                 // 28
};

BGSProcedureWanderExecState::BGSProcedureWanderExecState()
    : pLocation(0), fMinDist(0.0f), FramesWaitedForSuccess(0), bPreferredOnly(false)
{
}
}   // namespace f4m_140715090

// @f4 0x1407150c0
namespace f4m_1407150c0 {
extern float DAT_145ac7a08;

struct Gauge {
    uint8_t pad0[0x10];
    float value;

    void FUN_1407150c0(float delta);
};

void Gauge::FUN_1407150c0(float delta)
{
    if (value - DAT_145ac7a08 > 0.0f) {
        value = DAT_145ac7a08 + delta;
    }
}
}   // namespace f4m_1407150c0

// @f4 0x1407150f0
namespace f4m_1407150f0 {
uint64_t FUN_140715650(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140715f20(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_1407150f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x300);
    if (!(value3 == 0)) {
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x2c);
        if (!(value4 == 0)) {
            if (!((value4 - 1) > 2)) {
                return FUN_140715f20(arg1, arg2, arg3, value1);
            }
            return static_cast<uint64_t>((value4 - 1));
        }
        return FUN_140715650(arg1, arg2, arg3, value1);
    }
    return value2;
}
}   // namespace f4m_1407150f0

// @f4 0x140715130
namespace f4m_140715130 {
struct RefObj_140715130 {
    virtual void* Destroy(uint32_t flags) throw();
    volatile long refCount;
    int pad;
};

struct IProcedureTreeExecState {
    virtual ~IProcedureTreeExecState() throw() {}
};

struct BGSProcedureWanderExecState : IProcedureTreeExecState {
    char pad[0x18];
    RefObj_140715130* ref;

    void FUN_140715180() throw();
    virtual ~BGSProcedureWanderExecState() throw();
};

BGSProcedureWanderExecState::~BGSProcedureWanderExecState() throw() {
    FUN_140715180();
    RefObj_140715130* r = ref;
    if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
        r->Destroy(1);
}
}   // namespace f4m_140715130

// @f4 0x140715180
namespace f4m_140715180 {
extern "C" void* FUN_140005480();
extern "C" void* FUN_140004370(void* a, void* b);
extern "C" long _InterlockedDecrement(volatile long* p);

// A reference-counted engine object: vtable at +0, ref count at +8.  src: RTTI
struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    long refCount;
};

// The wander procedure held by the exec state.  src: RTTI
struct BGSProcedure {
    virtual void unk00() = 0;
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void unk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0a() = 0;
    virtual void unk0b() = 0;
    virtual void unk0c() = 0;
    virtual void unk0d() = 0;
    virtual void unk0e() = 0;
    virtual void unk0f() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void unk14() = 0;
    virtual void unk15() = 0;
    virtual void unk16() = 0;
    virtual void* getTarget() = 0;   // +0xb8
};

// The target resolved for the procedure.  src: RTTI
struct BGSTargetHandle {
    virtual void unk00() = 0;
    virtual void unk01() = 0;
    virtual void setTarget(void* p) = 0;   // +0x10
};

// BGSProcedureWanderExecState, virtual function slot 2.  src: RTTI
struct BGSProcedureWanderExecState {
    virtual void unkSlot0() = 0;
    virtual void unkSlot1() = 0;
    void clear();

    BGSProcedure* volatile m_pProcedure;   // +0x08
    uint64_t m_unk10;              // +0x10
    uint64_t m_unk18;              // +0x18
    BSIntrusiveRefCounted* volatile m_pRef; // +0x20
};

// clear: reasoned name from the body (drops the procedure and releases the held reference).  src: RTTI
void BGSProcedureWanderExecState::clear() {
    BGSProcedure* p = m_pProcedure;
    if (p) {
        void* a = p->getTarget();
        void* b = FUN_140005480();
        void* c = FUN_140004370(b, a);
        if (c) {
            ((BGSTargetHandle*)c)->setTarget(p);
        }
    }
    m_pProcedure = 0;
    BSIntrusiveRefCounted* r = m_pRef;
    if (r) {
        m_pRef = 0;
        if (_InterlockedDecrement(&r->refCount) == 0) {
            delete r;
        }
    }
}
}   // namespace f4m_140715180

// @f4 0x140715210
namespace f4m_140715210 {
struct Source
{
    virtual ~Source();
    virtual void* GetTarget();
};

extern float DAT_145ac7a08;

struct Entry
{
    void* unk00;
    void* target;
    float unk10;
    float unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    bool unk28;

    void FUN_140715210(Source* source, bool flag, float value);
};

void Entry::FUN_140715210(Source* source, bool flag, float value)
{
    target = source->GetTarget();
    unk10 = DAT_145ac7a08;
    unk14 = value;
    unk28 = flag;
    unk18 = 0;
}
}   // namespace f4m_140715210

// @f4 0x140715310
namespace f4m_140715310 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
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
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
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
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: PC_PDB_2019 (BGSProcedureWanderExecState)
class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                          // 08
    AITimeStamp fDelayTimer;                                    // 10
    float fMinDist;                                             // 14
    int32_t FramesWaitedForSuccess;                             // 18
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 20
    bool bPreferredOnly;                                        // 28
};

// src: PC_PDB_2019 0x140715310
void BGSProcedureWanderExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    fDelayTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bPreferredOnly);
    apSaveGameBuffer->Write(fMinDist);
    PathingStreamSaveGame stream;
    stream.FUN_140f3fe10(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fe30();
}
}   // namespace f4m_140715310

// @f4 0x140715460
namespace f4m_140715460 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureWanderExecState)
class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                          // 08
    AITimeStamp fDelayTimer;                                    // 10
    float fMinDist;                                             // 14
    int32_t FramesWaitedForSuccess;                             // 18
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 20
    bool bPreferredOnly;                                        // 28
};

// src: PC_PDB_2019 0x140715460
void BGSProcedureWanderExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.FUN_141b41e60();
    }
    fDelayTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&bPreferredOnly, sizeof(bPreferredOnly), sizeof(bPreferredOnly));
    apLoadGameBuffer->LoadDataEndian(&fMinDist, sizeof(fMinDist), sizeof(fMinDist));
    PathingStreamLoadGame stream;
    stream.FUN_140f3fa20(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spPathRequest = sprequest;
    FramesWaitedForSuccess = 0;
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fa40();
}
}   // namespace f4m_140715460

// @f4 0x140715630
namespace f4m_140715630 {
class DispatchInterface140715630_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_140715630(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface140715630_c*>(value1)->Invoke();
    }
}
}   // namespace f4m_140715630

// @f4 0x140715f20
namespace f4m_140715f20 {
class TESObjectCELL;
class TESWorldSpace;
class Actor;

class BGSProcessContext
{
public:
    struct Data { Actor* pActor; } *pData;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryContext
{
    unsigned previous;
    __forceinline ScopedMemoryContext() throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
    __forceinline ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = previous; }
};

struct BSPathingGoal
{
    float fTargetAngle;
    char facingPoint[8];
    float fTargetAngleTolerance;
    char goalData[0x3b - 0x10];
    unsigned char flags;
};

struct BSIntrusiveRefCounted { long refCount; };
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned flags) throw();
    char startLocation[0x48 - 0xc];
    BSPathingGoal Goal;
    char requestData[0x140 - 0x84];
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest* FUN_14077b570() throw();
};

void* FUN_1400030d0(unsigned __int64 n) throw();

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
    __forceinline BSTSmartPointer(T* p = 0) throw() : pPtr(p) { if (p) _InterlockedIncrement(&p->refCount); }
    template <class U>
    __forceinline BSTSmartPointer(const BSTSmartPointer<U>& p) throw() : pPtr(p.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    __forceinline ~BSTSmartPointer() throw() { T* old = pPtr; if (old && !_InterlockedDecrement(&old->refCount)) old->DeleteThis(1); }
    __forceinline T* operator->() const throw() { return pPtr; }
    void FUN_1406d13a0(T* p) throw();
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation() throw();
    virtual void v1() throw();
    virtual void v2() throw();
    virtual bool IsInLocation(const Actor* apActor) const throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual const NiPoint3& GetCenter() const throw();
    virtual TESObjectCELL* GetCell() const throw();
    virtual TESWorldSpace* GetWorldSpace() const throw();
    virtual void v10() throw();
    virtual float GetRadius() const throw();
};

bool FUN_140daf800(const Actor*) throw();
bool FUN_1406c0d00(BGSProcessContext&, bool) throw();
void FUN_140daf050(Actor*, const BSTSmartPointer<BSPathingRequest>&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, void*, bool) throw();
bool FUN_140dae310(Actor*, const BSTSmartPointer<BSPathingRequest>&) throw();
int FUN_140d7a580(const Actor*) throw();
float FUN_14065d510(int) throw();
extern float DAT_145ac7a08;
struct AITimeStamp
{
    float fTime;
    __forceinline void SetFromNow(float afSeconds) throw() { fTime = DAT_145ac7a08 + afSeconds; }
};

class BGSProcedureWanderExecState
{
public:
    void* vtbl;
    const IAIWorldLocation* pWanderLocation;
    AITimeStamp RepathTimer;
    char pad14[0xc];
    BSTSmartPointer<PathingRequest> spRequest;

    void FUN_140715f20(BGSProcessContext& arContext, bool abRideHorse) throw();
};

void BGSProcedureWanderExecState::FUN_140715f20(BGSProcessContext& arContext, bool abRideHorse) throw()
{
    Actor* pActor = arContext.pData->pActor;
    if (pWanderLocation)
    {
        if (!FUN_140daf800(pActor) && !pWanderLocation->IsInLocation(pActor))
        {
            if (!FUN_1406c0d00(arContext, abRideHorse))
            {
                ScopedMemoryContext memoryContext;
                PathingRequest* pNew = (PathingRequest*)FUN_1400030d0(0x140);
                pNew = pNew ? pNew->FUN_14077b570() : 0;
                spRequest.FUN_1406d13a0(pNew);
                FUN_140daf050(pActor, spRequest, pWanderLocation->GetCenter(), pWanderLocation->GetCell(),
                              pWanderLocation->GetWorldSpace(), pWanderLocation->GetRadius(), 0, false);
                BSPathingGoal& goal = spRequest->Goal;
                goal.flags &= ~1;
                goal.flags |= 2;
                if (FUN_140dae310(pActor, spRequest))
                    RepathTimer.SetFromNow(FUN_14065d510(FUN_140d7a580(pActor)));
            }
        }
    }
}
}   // namespace f4m_140715f20
