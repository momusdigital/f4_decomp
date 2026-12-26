// src/f4staging/f4blk_140050000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"

// @f4 0x140059010
namespace f4m_140059010 {
// BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit>::RegisterFactory  // src: PDB 1.10.155

struct BSTFactoryManagerInitAction // src: PDB 1.10.155
{
    char header[8];
    char factories; // scatter table begins at offset 8  // src: PDB 1.10.155
};

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
extern void FUN_140059480(void* aTable, const unsigned int* aKey, const void** aCreator);

char FUN_140059010(BSTFactoryManagerInitAction* aThis, const unsigned int* arName, const void* apFactory)
{
    FUN_140059480(&aThis->factories, arName, &apFactory);
    return 1;
}
}   // namespace f4m_140059010

// @f4 0x140059030
namespace f4m_140059030 {
void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);

struct ScatterEntry {
    uint32_t key;
    uint32_t unk04;
    void* value;
    ScatterEntry* next;
};

// Scatter table with a fixed inline buffer of 16 entries.
struct FixedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    ScatterEntry storage[16];
    ScatterEntry* entries;

    bool FUN_140059330(ScatterEntry* table, uint32_t hash, const ScatterEntry& entry);
    void FUN_140059030();
};

// Rebuilds the table in its buffer at the next capacity and re-inserts the old entries.
void FixedScatterTable::FUN_140059030()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 16;
    ScatterEntry* newEntries = storage;
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;
    if (newEntries) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        while (remaining) {
            --remaining;
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                FUN_141b107a0(hash, entry->key, 0);
                FUN_140059330(entries, hash, *entry);
            }
            ++entry;
        }
    }
}
}   // namespace f4m_140059030

// @f4 0x1400591c0
namespace f4m_1400591c0 {
class TESForm;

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

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    template <int I>
    float getComponent() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I))); }
    float operator()(int i) const { return m_quad.m128_f32[i]; }

    __m128 m_quad;
};

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;    // slot 3

    uint8_t pad08[0x10 - 0x08];
};

namespace BGSConveyorBelt
{
    // src: PC_PDB_2019 (BGSConveyorBelt::ConveyorBelt)
    class ConveyorBelt : public InitActionI
    {
    public:
        virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        void* spSurfVel;        // 10
        BSFixedString Target;   // 18
        hkVector4f LinVelLS;    // 20
        bool On;                // 30
        bool Reverse;           // 31
    };
}

// src: PC_PDB_2019 0x1400591c0
void BGSConveyorBelt::ConveyorBelt::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    InitActionI::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveString(Target.QString(), 0);
    float x = LinVelLS.getComponent<0>();
    float y = LinVelLS.getComponent<1>();
    float z = LinVelLS.getComponent<2>();
    float w = LinVelLS.getComponent<3>();
    apSaveGameBuffer->Write(x);
    apSaveGameBuffer->Write(y);
    apSaveGameBuffer->Write(z);
    apSaveGameBuffer->Write(w);
    apSaveGameBuffer->Write(On);
    apSaveGameBuffer->Write(Reverse);
}
}   // namespace f4m_1400591c0

// @f4 0x140059330
namespace f4m_140059330 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140058c40(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140059330(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140058c40(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140059330

// @f4 0x140059480
namespace f4m_140059480 {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem_140df2ed0;
struct BSTScatterTableEntry_140df2ed0;
struct NoOpPreviousValueFunctor_140df2ed0 {};

class BSTScatterTableBase_140df2ed0;

// BSCRC32::GenerateCRC
extern void FUN_141b107a0(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash_140df2ed0(const uint32_t& aKey)
{
    uint32_t result;
    FUN_141b107a0(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool FUN_140057c60(BSTScatterTableBase_140df2ed0* self, BSTScatterTableEntry_140df2ed0* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem_140df2ed0* const& value, NoOpPreviousValueFunctor_140df2ed0& functor);
extern void FUN_140059030(BSTScatterTableBase_140df2ed0* self);

class BSTScatterTableBase_140df2ed0 {
public:
    void FUN_140059480(const uint32_t& aKey, RawMessageHandlerElem_140df2ed0* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry_140df2ed0* entries;
};

void BSTScatterTableBase_140df2ed0::FUN_140059480(const uint32_t& aKey, RawMessageHandlerElem_140df2ed0* const& aValue)
{
    const uint32_t hash = CalculateHash_140df2ed0(aKey);
    NoOpPreviousValueFunctor_140df2ed0 functor;
    while (!FUN_140057c60(this, entries, hash, aKey, aValue, functor)) {
        FUN_140059030(this);
    }
}
}   // namespace f4m_140059480

// @f4 0x140059550
namespace f4m_140059550 {
struct RefCountedHandle_140059550
{
    virtual void unk00();
    virtual void unk08();

    long refCount;      
};

struct SmartPointer_140059550
{
    RefCountedHandle_140059550* ptr;   
    int unk08;                         
};

struct SourceObject_140059550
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
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void* unk460();
};

struct TargetObject_140059550
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t flag30;     
};

bool FUN_141ba1420(void* object, void* out, SmartPointer_140059550* result);
void FUN_140057f50(RefCountedHandle_140059550* handle, TargetObject_140059550** arg);

void FUN_140059550(TargetObject_140059550* target, SourceObject_140059550* source, uint8_t value)
{
    if (target->flag30 == value)
        return;

    target->flag30 = value;

    if (target->unk10 == 0)
        return;

    void* found = source->unk460();
    if (found == 0)
        return;

    SmartPointer_140059550 sp;
    sp.ptr = 0;
    sp.unk08 = -1;

    if (FUN_141ba1420(found, &target->unk18, &sp))
    {
        TargetObject_140059550* arg = target;
        FUN_140057f50(sp.ptr, &arg);
    }

    RefCountedHandle_140059550* handle = sp.ptr;
    if (handle != 0)
    {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }
}
}   // namespace f4m_140059550

// @f4 0x140059620
namespace f4m_140059620 {
// addr: 0x140059620
// src: PC_PDB_2019 0x140059620
// src: public symbol name, PC_PDB_2019 0x140059620

// hkStringPtr
struct hkStringPtr_140059620
{
    const char* m_stringAndFlag;

    ~hkStringPtr_140059620() { FUN_1414b01c0(); }

    // destructor body
    void FUN_1414b01c0() throw();
};

// hknpMaterialId
struct hknpMaterialId_140059620
{
    unsigned short m_value;
};

struct hknpSurfaceVelocity_140059620;

// hknpMaterial
struct hknpMaterial_140059620
{
    hkStringPtr_140059620 m_name;                       // 0x00
    char pad08[0x28];
    hknpSurfaceVelocity_140059620* m_surfaceVelocity;   // 0x30
    char pad38[0x18];

    hknpMaterial_140059620(const hknpMaterial_140059620& other) { FUN_1414b0970(other); }

    // copy constructor body
    void FUN_1414b0970(const hknpMaterial_140059620& other) throw();
};

// hknpMaterialLibrary
struct hknpMaterialLibrary_140059620
{
    char pad00[0x28];
    hknpMaterial_140059620* m_entries;                  // 0x28

    hknpMaterial_140059620& getEntry(hknpMaterialId_140059620 id) { return m_entries[id.m_value]; }

    // updateEntry
    void FUN_1414b1680(hknpMaterialId_140059620 id, const hknpMaterial_140059620& material) throw();
};

// hknpThreadSafetyCheck
struct hknpThreadSafetyCheck_140059620
{
    // acquireReadAccess
    void FUN_1414b2500() throw();
    // releaseReadAccess
    void FUN_1414b2640() throw();
    // acquireWriteAccess
    void FUN_1414b2700() throw();
    // releaseWriteAccess
    void FUN_1414b28c0() throw();
};

// hknpBodyId
struct hknpBodyId_140059620
{
    hknpBodyId_140059620() throw() {}
    unsigned int m_value;
};

// hknpCollisionFlags
struct hknpCollisionFlags_140059620
{
    unsigned int m_value;
};

// hknpBody
struct hknpBody_140059620
{
    char pad00[0x70];
    hknpMaterialId_140059620 m_materialId;              // 0x70
};

// scoped read access
struct hknpReadLock_140059620
{
    hknpThreadSafetyCheck_140059620& m_check;

    hknpReadLock_140059620(hknpThreadSafetyCheck_140059620& check) : m_check(check) { m_check.FUN_1414b2500(); }
    ~hknpReadLock_140059620() { m_check.FUN_1414b2640(); }
};

// hknpWorld::RebuildCachesMode
enum RebuildCachesMode_140059620
{
    REBUILD_BROAD_PHASE_CACHES_140059620,
    DONT_REBUILD_CACHES_140059620
};

// hknpBSWorld
struct hknpBSWorld_140059620
{
    char pad0[0x5c8];
    hknpMaterialLibrary_140059620* m_materialLibrary;   // 0x5c8
    char pad1[0x690 - 0x5d0];
    hknpThreadSafetyCheck_140059620 m_threadSafetyCheck; // 0x690

    hknpMaterialLibrary_140059620* getMaterialLibrary()
    {
        hknpReadLock_140059620 lock(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    hknpMaterialLibrary_140059620* accessMaterialLibrary()
    {
        m_threadSafetyCheck.FUN_1414b2700();
        m_threadSafetyCheck.FUN_1414b2500();
        m_threadSafetyCheck.FUN_1414b2640();
        hknpMaterialLibrary_140059620* lib = m_materialLibrary;
        m_threadSafetyCheck.FUN_1414b28c0();
        return lib;
    }

    // enableBodyFlags
    void FUN_1414b5ca0(hknpBodyId_140059620 id, hknpCollisionFlags_140059620 flags, RebuildCachesMode_140059620 mode) throw();
    // disableBodyFlags
    void FUN_1414b5d60(hknpBodyId_140059620 id, hknpCollisionFlags_140059620 flags, RebuildCachesMode_140059620 mode) throw();
};

// bhkNPCollisionObject
struct bhkNPCollisionObject_140059620
{
    // GetBody
    const hknpBody_140059620* FUN_141d7f660() const throw();
    // GetBodyId
    hknpBodyId_140059620 FUN_141d7f7c0() const throw();
};

// BGSConveyorBelt::ConveyorBelt
struct ConveyorBelt_140059620
{
    // SetSurfaceVelocity
    void FUN_140059620(hknpBSWorld_140059620& arWorld, const bhkNPCollisionObject_140059620& arColObj, hknpSurfaceVelocity_140059620* apSurfaceVel);
};

void ConveyorBelt_140059620::FUN_140059620(hknpBSWorld_140059620& arWorld, const bhkNPCollisionObject_140059620& arColObj, hknpSurfaceVelocity_140059620* apSurfaceVel)
{
    hknpMaterialId_140059620 id = arColObj.FUN_141d7f660()->m_materialId;
    hknpMaterial_140059620 material(arWorld.getMaterialLibrary()->getEntry(id));
    material.m_surfaceVelocity = apSurfaceVel;
    arWorld.accessMaterialLibrary()->FUN_1414b1680(id, material);
    hknpCollisionFlags_140059620 flags;
    flags.m_value = 0x2000000;
    if (apSurfaceVel)
        arWorld.FUN_1414b5ca0(arColObj.FUN_141d7f7c0(), flags, REBUILD_BROAD_PHASE_CACHES_140059620);
    else
        arWorld.FUN_1414b5d60(arColObj.FUN_141d7f7c0(), flags, REBUILD_BROAD_PHASE_CACHES_140059620);
}
}   // namespace f4m_140059620

// @f4 0x140059740
namespace f4m_140059740 {
extern "C" void FUN_141d6d8f0(void*);
extern "C" void FUN_141d6d8b0(void*);

struct S_140059740 { void* f0; int f8; };

void FUN_140059740(S_140059740* self)
{
    void* p = self->f0;
    if (!p)
        return;
    if (self->f8 == 0)
        FUN_141d6d8f0(p);
    else
        FUN_141d6d8b0(p);
    self->f0 = 0;
    self->f8 = 2;
}
}   // namespace f4m_140059740

// @f4 0x140059780
namespace f4m_140059780 {
// The first sub-object reset.  src: traced callee
extern "C" void FUN_1414b2700(void* sub);

// The second sub-object reset.  src: traced callee
extern "C" void FUN_1414b2500(void* sub);

// The third sub-object reset.  src: traced callee
extern "C" void FUN_1414b2640(void* sub);

// The fourth sub-object reset.  src: traced callee
extern "C" void FUN_1414b28c0(void* sub);

// The sub-object reset four times in turn.  src: reasoned name
struct Sub {
    uint8_t m_pad000[0x30];
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x5c8];
    void* m_pField5c8;   // +0x5c8
    uint8_t m_pad5d0[0xc0];
    Sub m_sub690;        // +0x690
};

// A handle to the sub-object; the struct wrapper pins the register colouring.
// src: reasoned name
struct SubHandle {
    Sub* m_pSub;
};

// Resets the four sub-systems and returns the saved field.  src: reasoned name
void* FUN_140059780(Self* self)
{
    SubHandle handle;
    handle.m_pSub = &self->m_sub690;

    FUN_1414b2700(handle.m_pSub);
    FUN_1414b2500(handle.m_pSub);
    FUN_1414b2640(handle.m_pSub);

    void* r = self->m_pField5c8;

    FUN_1414b28c0(handle.m_pSub);
    return r;
}
}   // namespace f4m_140059780

// @f4 0x1400597d0
namespace f4m_1400597d0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
};

void FUN_1400597d0(Object* object)
{
    if (((object->unknown008 >> 16) & 0xFFFF) != 0)
    {
        _m_prefetchw(&object->unknown008);
        long* address = reinterpret_cast<long*>(&object->unknown008);
        uint32_t previous;
        uint32_t updated;
        do
        {
            previous = object->unknown008;
            updated = previous ^ ((previous ^ (previous + 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(address, updated, previous) != static_cast<long>(previous));
    }
}
}   // namespace f4m_1400597d0

// @f4 0x140059800
namespace f4m_140059800 {
extern "C" {
    void FUN_1414b2500(void* p);
    void FUN_1414b2640(void* p);
}

void FUN_140059800(char* self)
{
    char* p = self + 0x690;
    FUN_1414b2500(p);
    FUN_1414b2640(p);
}
}   // namespace f4m_140059800

// @f4 0x140059840
namespace f4m_140059840 {
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
};

struct ReadAccessGuard {
  hknpThreadSafetyCheck* check;

  ReadAccessGuard(hknpThreadSafetyCheck* value) : check(value) {
    check->acquireReadAccess();
  }
  ~ReadAccessGuard() {
    check->releaseReadAccess();
  }
};

uint64_t FUN_140059840(int64_t argument1)
{
  ReadAccessGuard guard((hknpThreadSafetyCheck*)(argument1 + 0x690));
  return *(uint64_t*)(argument1 + 0x5c8);
}
}   // namespace f4m_140059840

// @f4 0x140059890
namespace f4m_140059890 {
struct VT_140059890 { char pad[0x18]; void (*dtor)(void*); };
struct Obj_140059890 { VT_140059890* vt; uint32_t ref; };

void FUN_140059890(Obj_140059890** self, Obj_140059890* p)
{
    Obj_140059890* old = *self;
    if (old && old != p && (uint16_t)(old->ref >> 16) != 0) {
        uint32_t o, n;
        do {
            o = old->ref;
            n = (o & 0xffff0000u) | ((o - 1) & 0xffffu);
        } while (_InterlockedCompareExchange((long*)&old->ref, n, o) != o);
        if ((uint16_t)n == 0)
            old->vt->dtor(old);
    }
    *self = p;
}
}   // namespace f4m_140059890

// @f4 0x1400599c0
namespace f4m_1400599c0 {
struct ExtraInitActions;
struct InitActionI;
struct FanMotor;
struct ActionTemp;

struct ExtraData
{
    uint8_t pad0[0x20];
    volatile uint8_t flags;
};

struct FanMotor
{
    void* volatile vtable;
    void* m8;
    FanMotor* m10;
    BSFixedString mTarget;
    hkVector4f mVelForce;
    uint8_t mOn;
};

struct FanMotorVTable
{
    void* vf0;
    void (__fastcall* vf1)(FanMotor*, TESObjectREFR*);
};

struct ActionTemp
{
    void* action;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142c4ca58[];

ExtraInitActions* FUN_140044d90(TESObjectREFR&);
InitActionI* FUN_140044b40(ExtraInitActions*, unsigned int);
void FUN_140044b90(ExtraInitActions*, ActionTemp&);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b41d70(void*, void*);
void FUN_141b41ed0(void*, void*);

static inline void Help_1(FanMotor*& action)
{
    (&action->vtable)[0] = DAT_142c4ca58;
    action->m10 = 0;
}

static inline void Help_2(const hkVector4f& arVelForce, FanMotor*& existing)
{
    FanMotor* linked = existing->m10;
    hkVector4f vel = arVelForce;
    (&existing->mVelForce)[0] = vel;
    if (linked)
        (&linked->mVelForce)[0] = vel;
}

int FUN_1400599c0(TESObjectREFR& arReference, const BSFixedString& arTarget, const hkVector4f& arVelForce, bool abOn)
{
    int ret_p2;

    ExtraInitActions* actions;
    FanMotor* action;
    actions = FUN_140044d90(arReference);
    InitActionI* found = FUN_140044b40(actions, 1);

    if (!found)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        action = (FanMotor*)FUN_141b0efd0(DAT_1438cc980, 0x40, 0, 0);
        if (action)
        {
            action->m8 = 0;
            Help_1(action);
            FUN_141b41d70(&action->mTarget, (void*)(&arTarget));
            (&action->mVelForce)[0] = arVelForce;
            (&action->mOn)[0] = static_cast<uint8_t>(abOn);
        }
        else
        {
            action = 0;
        }
        ExtraData* extra = (ExtraData*)arReference.pLoadedData;
        uint8_t flag = 0;
        if (extra)
        {
            flag = extra->flags;
            flag = static_cast<uint8_t>(flag & 1);
        }
        if (flag) {
                ((FanMotorVTable*)((&action->vtable)[0]))->vf1(action, &arReference);
            }
        {
            ActionTemp temp;
            (&temp.action)[0] = action;
            FUN_140044b90(actions, temp);
        }
        { ret_p2 = 0; goto exit_p2; }
    }
    FanMotor* existing = (FanMotor*)found;
    FUN_141b41ed0(&existing->mTarget, (void*)(&arTarget));
    Help_2(arVelForce, existing);
    if ((&existing->mOn)[0] != static_cast<uint8_t>(abOn))
    {
        (&existing->mOn)[0] = static_cast<uint8_t>(abOn);
        if ((&existing->m10)[0])
            existing->m10->mOn = static_cast<uint8_t>(abOn);
    }
    ret_p2 = 4;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1400599c0

// @f4 0x140059b10
namespace f4m_140059b10 {
struct LockHolder;
struct Record;
struct Handle;
struct Owner;
struct DataList
{
    void* head;
};

struct LockedObject
{
    void* vtable;
    DataList list;
    void* unknown10;
    void* unknown18;
    uint8_t lock[0x20];
};

struct Owner
{
    uint8_t unknown00[0x100];
    LockedObject* target;
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
Record* FUN_140080680(DataList* list, uint8_t type);
Handle* FUN_140044b40(Record* record, uint32_t flags);
int32_t FUN_14005b030(Handle* handle, Owner* owner);
void FUN_140044cb0(Owner* owner, Handle* handle);

// Holds a lock for the length of a lookup; releases it only when it exists.
struct LockScope
{
    void* lock;

    void Enter(void* newLock)
    {
        lock = newLock;
        FUN_141b10930(newLock);
    }
    void Leave()
    {
        if (lock)
        {
            FUN_141b10bf0(lock);
        }
    }
};

int32_t FUN_140059b10(Owner* owner)
{
    LockedObject* target = owner->target;
    LockScope scope;
    scope.Enter(target->lock);
    Record* record = FUN_140080680(&target->list, 0x16);
    scope.Leave();
    if (record)
    {
        Handle* handle = FUN_140044b40(record, 1);
        if (handle)
        {
            int32_t result = FUN_14005b030(handle, owner);
            FUN_140044cb0(owner, handle);
            return result;
        }
    }
    return 5;
}
}   // namespace f4m_140059b10

// @f4 0x140059bb0
namespace f4m_140059bb0 {
class BSExtraData
{
public:
    BSExtraData* pNext;
    uint8_t eType;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList
{
public:
    uint64_t unk00;
    BaseExtraList baseExtraList;
    BSReadWriteLock lock;
};

class InitActionI;

class ExtraInitActions : public BSExtraData
{
public:
    InitActionI* Find(unsigned int aeType) const;
};

class TESObjectREFR
{
public:
    uint8_t unk000[0x100];
    ExtraDataList* spExtraList;
};

struct LockHolder
{
    BSReadWriteLock* pLock;
};

namespace BGSMotorAction
{
// src: PC_PDB_2019 0x140059bb0
// Whether the reference carries the motor action init data.
bool HasMotorAction(TESObjectREFR& arReference)
{
    ExtraDataList* pExtraList = arReference.spExtraList;
    LockHolder holder;
    holder.pLock = &pExtraList->lock;
    holder.pLock->LockForRead();
    BSExtraData* pExtraData = pExtraList->baseExtraList.GetExtraData(0x16);
    if (holder.pLock)
        holder.pLock->UnlockRead();
    if (pExtraData)
        return static_cast<ExtraInitActions*>(pExtraData)->Find(1) != 0;
    return false;
}
}  // namespace BGSMotorAction
}   // namespace f4m_140059bb0

// @f4 0x140059cb0
namespace f4m_140059cb0 {
void FUN_141b10930(void* lock) throw(); // locks for reading
void FUN_141b10bf0(void* lock) throw(); // unlocks

// Holds a read lock for its scope.
struct ReadLocker_140059cb0
{
    ReadLocker_140059cb0(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLocker_140059cb0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    void* lock;
};

// src: reasoned (a node holding a 16-byte value, with an optional linked copy)
struct ValueNode_140059cb0
{
    uint8_t              unk00[0x10];
    ValueNode_140059cb0* linked; // 0x10
    uint64_t             unk18;
    __m128               value;  // 0x20
};

void*                FUN_140080680(void* table, uint8_t type) throw();
ValueNode_140059cb0* FUN_140044b40(void* object, uint32_t index) throw();

// src: reasoned
struct Data_140059cb0
{
    uint64_t unk00;
    uint8_t  table[0x18]; // 0x08
    uint8_t  lock[0x10];  // 0x20
};

// src: reasoned
struct Owner_140059cb0
{
    bool FUN_140059cb0(const __m128* value);

    uint8_t         unk000[0x100];
    Data_140059cb0* data; // 0x100
};

// Sets the value on the type-0x16 entry's first node (and its linked copy); false when there is none.
bool Owner_140059cb0::FUN_140059cb0(const __m128* value)
{
    Data_140059cb0* d = data;
    void* object;
    {
        ReadLocker_140059cb0 locker(d->lock);
        object = FUN_140080680(d->table, 0x16);
    }
    if (object)
    {
        ValueNode_140059cb0* node = FUN_140044b40(object, 1);
        if (node)
        {
            __m128 v = *value;
            node->value = v;
            if (node->linked)
                node->linked->value = v;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140059cb0

// @f4 0x140059d50
namespace f4m_140059d50 {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoReadLock_140059d50
{
    explicit BSAutoReadLock_140059d50(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_140059d50() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSExtraData
{
public:
    char pad00[0x18];
};

class InitActionI
{
public:
    char pad00[0x10];
    InitActionI* linked;    // 0x10
    char pad18[0x18];
    bool enabled;           // 0x30
};

class ExtraInitActions : public BSExtraData
{
public:
    InitActionI* Find(uint32_t index) const throw();
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
};

class ExtraDataList
{
public:
    char pad00[8];
    BaseExtraList list;         // 0x08
    char pad09[0x17];
    BSReadWriteLock lock;       // 0x20
};

class TESObjectREFR
{
public:
    char pad00[0x100];
    ExtraDataList* extraList;   // 0x100
};

namespace BGSMotorAction
{
    // src: PC_PDB_2019 0x140059d50
    bool SetOn(TESObjectREFR& arReference, bool abOn);
}

bool BGSMotorAction::SetOn(TESObjectREFR& arReference, bool abOn)
{
    BSExtraData* extra;
    {
        ExtraDataList* extraList = arReference.extraList;
        BSAutoReadLock_140059d50 guard(&extraList->lock);
        extra = extraList->list.GetExtraData(0x16);
    }
    if (extra)
    {
        InitActionI* action = static_cast<ExtraInitActions*>(extra)->Find(1);
        if (action)
        {
            if (action->enabled != abOn)
            {
                InitActionI* linked = action->linked;
                action->enabled = abOn;
                if (linked)
                    linked->enabled = abOn;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140059d50

// @f4 0x140059e80
namespace f4m_140059e80 {
struct VT_140059e80 { char pad[8]; void (*fn1)(void*, void*); };
struct Obj_140059e80 { VT_140059e80* vt; };

bool FUN_140059e80(void* a, Obj_140059e80* b)
{
    b->vt->fn1(b, *(void**)a);
    return true;
}
}   // namespace f4m_140059e80

// @f4 0x140059eb0
namespace f4m_140059eb0 {
struct VT_140059eb0 { char pad[0x10]; void (*fn)(void*, void*); };
struct Obj_140059eb0 { VT_140059eb0* vt; };

bool FUN_140059eb0(void* a, Obj_140059eb0* b)
{
    b->vt->fn(b, *(void**)a);
    return true;
}
}   // namespace f4m_140059eb0

// @f4 0x140059ee0
namespace f4m_140059ee0 {
struct VT_140059ee0 { char pad[0x28]; void (*fn)(void*, void*); };
struct Obj_140059ee0 { VT_140059ee0* vt; };

bool FUN_140059ee0(void* a, Obj_140059ee0* b)
{
    b->vt->fn(b, *(void**)a);
    return true;
}
}   // namespace f4m_140059ee0

// @f4 0x140059f10
namespace f4m_140059f10 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140059f10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140059f10

// @f4 0x140059f90
namespace f4m_140059f90 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140059f90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140059f90
