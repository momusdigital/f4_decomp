// src/f4staging/f4blk_1402c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_24.h"

// @f4 0x1402ce030
namespace f4m_1402ce030 {
extern const void* const DAT_142c6c998[];
extern void FUN_1402cfc20(void*);
extern void FUN_1404be970(void*);

// src: REASONED uses the class dispatch identified by RTTI, then destroys the member and base in order.
void DestroyBGSCompoundSoundDef(uint8_t* object) {
    *reinterpret_cast<const void* const**>(object) = DAT_142c6c998;
    FUN_1402cfc20(object + 0x20);
    FUN_1404be970(object);
}
}   // namespace f4m_1402ce030

// @f4 0x1402ce190
namespace f4m_1402ce190 {
enum ChunkID
{
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

class BGSSoundDescriptorForm;

// src: PC_PDB_2019 (BSTScatterTableEntry<BGSSoundDescriptorForm*, ..., BSTSetKeyValuePolicy>)
struct SoundSetEntry
{
    BGSSoundDescriptorForm* key;    // 00
    SoundSetEntry* next;            // 08
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTSet; layout from the code)
struct SoundSetTable
{
    void FUN_1402d0880();                                         // Rehash (grows the table)

    static uint32_t CalcHash(BGSSoundDescriptorForm* apKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)apKey, 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    SoundSetEntry* GetFreeEntry(SoundSetEntry* apEntries)
    {
        SoundSetEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                SoundSetEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    void Insert(BGSSoundDescriptorForm* apKey)
    {
        const uint64_t hash = CalcHash(apKey);
        for (;;) {
            SoundSetEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                SoundSetEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    SoundSetEntry* sentinel = m_sentinel;
                    entry->key = apKey;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                SoundSetEntry* iter = entry;
                do {
                    if (iter->key == apKey)
                        return;
                    iter = iter->next;
                } while (iter != m_sentinel);
                SoundSetEntry* free = GetFreeEntry(entries);
                if (free) {
                    SoundSetEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        SoundSetEntry* next = entry->next;
                        free->key = apKey;
                        free->next = next;
                        entry->next = free;
                    } else {
                        SoundSetEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(SoundSetEntry), entry, sizeof(SoundSetEntry));
                        prev->next = free;
                        entry->next = m_sentinel;
                        entry->key = apKey;
                    }
                    return;
                }
            }
            FUN_1402d0880();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    SoundSetEntry* m_sentinel;      // 10
    uint8_t pad18[0x20 - 0x18];
    SoundSetEntry* m_entries;       // 20
};

// src: PC_PDB_2019 (BSTSet<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy>)
struct SoundSet
{
    uint8_t pad00[0x08];
    SoundSetTable m_table;          // 08
};

// src: PC_PDB_2019
class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
    virtual void vf01();
    virtual void vf02();
    virtual void Load(TESFile* apFile);

    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019
class BGSCompoundSoundDef : public BGSSoundDescriptor
{
public:
    virtual void Load(TESFile* apFile);

    SoundSet kChildDescriptors;     // 18
};

// src: PC_PDB_2019 (BGSCompoundSoundDef::Load)
void BGSCompoundSoundDef::Load(TESFile* apFile)
{
    ChunkID chunk = apFile->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_DNAM: {
            uint32_t uitemp = 0;
            apFile->FUN_1401317f0(&uitemp, sizeof(uitemp));
            BGSSoundDescriptorForm* pDescriptor = (BGSSoundDescriptorForm*)(uintptr_t)uitemp;
            kChildDescriptors.m_table.Insert(pDescriptor);
            break;
        }
        case CHUNK_GNAM:
        case CHUNK_SNAM:
            BGSSoundDescriptor::Load(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->FUN_1401316e0();
    }
}
}   // namespace f4m_1402ce190

// @f4 0x1402ce390
namespace f4m_1402ce390 {
extern int DAT_1458e2e30;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1402ce390()
{
    if (DAT_1458e2e30 == 0)
    {
        FUN_141b10470(&DAT_1458e2e30, "BGSCompoundSoundDef", 0, 0);
    }
    return DAT_1458e2e30;
}
}   // namespace f4m_1402ce390

// @f4 0x1402ce3d0
namespace f4m_1402ce3d0 {
// Evaluates the compound sound through the sub-object at +0x20.  src: traced
// callee
extern "C" void FUN_1402cf540(void* pObject, float** ppValue);

// The compound sound definition.  src: RTTI (BGSCompoundSoundDef)
struct BGSCompoundSoundDef {
    uint8_t m_pad00[0x20];
};

// Returns the evaluated float value of the definition.  src: RTTI
// (BGSCompoundSoundDef, virtual function slot 8)
//
// The callee writes the value through the pointer pair: the pointer lives in
// the rdx home slot and points at the float in the rcx home slot.
float FUN_1402ce3d0(BGSCompoundSoundDef* self)
{
    float fValue = 0.0f;
    float* pValue = &fValue;

    FUN_1402cf540((char*)self + 0x20, &pValue);

    return fValue;
}
}   // namespace f4m_1402ce3d0

// @f4 0x1402ce410
namespace f4m_1402ce410 {
class BGSSoundDescriptorForm;

struct SoundDescriptorSet {
    struct Entry {
        BGSSoundDescriptorForm* descriptor;
        Entry* next;
    };

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    char unknown18[8];
    Entry* entries;

    unsigned int size() const { return capacity - freeCount; }
};

struct SoundLoopVisitor {
    bool& isLoop;
};

struct SoundSetVisitor {
    const SoundLoopVisitor& visitor;
};

// Visits the first occupied descriptor, then stops.
extern "C" void FUN_1402cf1a0(const SoundDescriptorSet*, const SoundSetVisitor&);

class BGSCompoundSoundDef {
protected:
    virtual bool DoGetIsLoop() const;

private:
    char unknown08[0x18];
    SoundDescriptorSet descriptors;
};

// src: PC_PDB_2019 0x1402ce410
bool BGSCompoundSoundDef::DoGetIsLoop() const
{
    bool isLoop = false;
    if (descriptors.size() != 0) {
        const SoundLoopVisitor visitor = { isLoop };
        const SoundSetVisitor setVisitor = { visitor };
        FUN_1402cf1a0(&descriptors, setVisitor);
    }
    return isLoop;
}
}   // namespace f4m_1402ce410

// @f4 0x1402ce460
namespace f4m_1402ce460 {
extern int DAT_1458e2e30;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1402ce460()
{
    if (DAT_1458e2e30 == 0)
    {
        FUN_141b10470(&DAT_1458e2e30, "BGSCompoundSoundDef", 0, 0);
    }
    return DAT_1458e2e30;
}
}   // namespace f4m_1402ce460

// @f4 0x1402ce4a0
namespace f4m_1402ce4a0 {
uint64_t FUN_1402cf390(uint64_t, uint64_t);

uint32_t FUN_1402ce4a0(uint64_t arg1, float arg2)
{
    struct LocalHelperState1 {
        float value1;
        uint8_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    localState1.value1 = arg2;
    localState1.value2 = 0;
    localState2 = reinterpret_cast<uintptr_t>(&localState1);
    FUN_1402cf390((arg1 + 0x20), reinterpret_cast<uintptr_t>(&localState2));
    const uint8_t value5 = localState1.value2;
    return static_cast<uint32_t>(value5);
}
}   // namespace f4m_1402ce4a0

// @f4 0x1402ce4e0
namespace f4m_1402ce4e0 {
namespace BSISoundDescriptor
{
    struct Resolution;
    struct ExtraResolutionData;
}

struct BGSSoundDescriptorForm;

struct BGSSoundDescriptor
{
    virtual ~BGSSoundDescriptor();
    virtual bool DoResolve(BSISoundDescriptor::Resolution& arkResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData* apData) const = 0;

    uint64_t unk08;
    uint64_t unk10;
};

struct CompoundSoundSetEntry
{
    BGSSoundDescriptorForm* key;
    CompoundSoundSetEntry* next;
};

struct CompoundSoundSet
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    CompoundSoundSetEntry* entries;

    struct Iterator
    {
        CompoundSoundSetEntry* entry;
        CompoundSoundSetEntry* end;

        Iterator(CompoundSoundSetEntry* aEntries, uint32_t aCapacity)
        {
            entry = 0;
            end = 0;
            if (aEntries)
            {
                entry = aEntries;
                end = aEntries + aCapacity;
                bool occupied = false;
                while (!occupied && entry < end)
                {
                    if (entry->next)
                    {
                        occupied = true;
                    }
                    else
                    {
                        ++entry;
                    }
                }
            }
        }

        Iterator(CompoundSoundSetEntry* aEntries, uint32_t aCapacity, bool)
        {
            entry = 0;
            end = 0;
            if (aEntries)
            {
                entry = aEntries + aCapacity;
                end = entry;
            }
        }

        void Advance()
        {
            do
            {
                ++entry;
            } while (entry < end && !entry->next);
        }

        bool operator!=(const Iterator& aOther) const
        {
            return entry != aOther.entry;
        }
    };

    Iterator begin() const
    {
        return Iterator(entries, capacity);
    }

    Iterator end() const
    {
        return Iterator(entries, capacity, true);
    }
};

struct ResolveLambda
{
    float* afDistance;
    BSISoundDescriptor::ExtraResolutionData** apData;
    float* fcurrMaxVol;
    bool* bresolved;
    BSISoundDescriptor::Resolution* arkResolution;
};

extern int FUN_1402ce950(ResolveLambda* lambda, BGSSoundDescriptorForm* descriptor);

class BGSCompoundSoundDef : public BGSSoundDescriptor
{
public:
    CompoundSoundSet kChildDescriptors;

protected:
    virtual bool DoResolve(BSISoundDescriptor::Resolution& arkResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData* apData) const;
};

// src: PC_PDB_2019 0x1402ce4e0
bool BGSCompoundSoundDef::DoResolve(BSISoundDescriptor::Resolution& arkResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData* apData) const
{
    bool bresolved = false;
    float fcurrMaxVol = 0.0f;

    ResolveLambda lambda;
    lambda.afDistance = &afDistance;
    lambda.apData = &apData;
    lambda.fcurrMaxVol = &fcurrMaxVol;
    lambda.bresolved = &bresolved;
    lambda.arkResolution = &arkResolution;

    CompoundSoundSet::Iterator it = kChildDescriptors.begin();
    CompoundSoundSet::Iterator endIt = kChildDescriptors.end();
    int result = 1;
    while (it != endIt)
    {
        if (result != 1)
        {
            break;
        }
        result = FUN_1402ce950(&lambda, it.entry->key);
        it.Advance();
    }

    return bresolved;
}
}   // namespace f4m_1402ce4e0

// @f4 0x1402ce5c0
namespace f4m_1402ce5c0 {
// src: RTTI
class BSISoundDescriptor {
public:
    struct Resolution;
    struct ExtraResolutionData;
};

// src: PC_PDB_2019 0x1402ce5c0
template <class T>
class BSScrapArray;

// src: RTTI
class BGSSoundDescriptorForm;

// src: reasoned from the compound descriptor's hash set layout
struct BSTScatterTableDefaultHashPolicy;

// src: PC_PDB_2019 0x1402ce5c0
template <class T, class HashPolicy>
class BSTSet {
public:
    // src: reasoned from the scatter table entry layout
    struct Entry {
        T value;
        Entry* next;
    };

    // src: reasoned from the const set traversal
    class const_iterator {
    public:
        const_iterator(const Entry* entry, const Entry* end) : entry(entry), end(end) {}

        explicit const_iterator(const BSTSet& set) : entry(0), end(0)
        {
            if (set.entries) {
                entry = set.entries;
                end = set.entries + set.capacity;
                while (entry < end ? !entry->next : false)
                    ++entry;
            }
        }

        bool operator!=(const const_iterator& other) const { return entry != other.entry; }
        const T& operator*() const { return entry->value; }

        void operator++()
        {
            do {
                ++entry;
            } while (entry < end && !entry->next);
        }

    private:
        const Entry* entry;
        const Entry* end;
    };

    const_iterator begin() const { return const_iterator(*this); }

    const_iterator end() const
    {
        if (!entries)
            return const_iterator(0, 0);
        const Entry* last = entries + capacity;
        return const_iterator(last, last);
    }

private:
    uint64_t hashPolicyStorage;
    uint32_t tableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocatorState;
    Entry* entries;
};

// src: PC_PDB_2019 0x1402ce5c0
class BGSSoundDescriptor {
protected:
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA,
                                BSISoundDescriptor::ExtraResolutionData* apData) const;

private:
    void* descriptorInterface;
    void* descriptorOwner;
};

// src: PC_PDB_2019 0x1402ce5c0
class BGSCompoundSoundDef : public BGSSoundDescriptor {
protected:
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA,
                                BSISoundDescriptor::ExtraResolutionData* apData) const;

private:
    BSTSet<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy> kChildDescriptors;
};

// src: reasoned from the resolution callback's reference captures
struct ResolveChildDescriptor {
    BSISoundDescriptor::ExtraResolutionData*& data;
    BSScrapArray<BSISoundDescriptor::Resolution>& resolutions;
    bool& resolved;
};

// src: reasoned from the child descriptor visitor's control flow
enum VisitResult { kStop, kContinue };

VisitResult FUN_1402ceb60(const ResolveChildDescriptor* resolve, BGSSoundDescriptorForm* child);

// src: PC_PDB_2019 0x1402ce5c0
bool BGSCompoundSoundDef::DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA,
                                       BSISoundDescriptor::ExtraResolutionData* apData) const
{
    bool bresult = false;
    ResolveChildDescriptor resolve = {apData, arResolutionA, bresult};
    auto child = kChildDescriptors.begin();
    const auto end = kChildDescriptors.end();
    VisitResult status = kContinue;
    for (; child != end && status == kContinue; ++child)
        status = FUN_1402ceb60(&resolve, *child);
    return bresult;
}
}   // namespace f4m_1402ce5c0

// @f4 0x1402ce6a0
namespace f4m_1402ce6a0 {
// Always true (a trivial override).
bool FUN_1402ce6a0()
{
    return true;
}
}   // namespace f4m_1402ce6a0

// @f4 0x1402ce6b0
namespace f4m_1402ce6b0 {
struct Request_1402ce6b0 {
    void* name;
    uint32_t value;
    bool found;
};

struct Member_1402ce6b0 { char data[8]; };
void FUN_1402cf460(Member_1402ce6b0* member, Request_1402ce6b0** request);

// src: RTTI (BGSCompoundSoundDef, virtual slot 10)
class BGSCompoundSoundDef {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual bool Lookup(void* name, uint32_t value);   // slot 10 placeholder
    char pad[0x20 - 8];
    Member_1402ce6b0 member;   // 0x20
    bool FUN_1402ce6b0(void* name, uint32_t value);
};

bool BGSCompoundSoundDef::FUN_1402ce6b0(void* name, uint32_t value)
{
    if (name) {
        Request_1402ce6b0 request;
        request.name = name;
        request.value = value;
        request.found = false;
        Request_1402ce6b0* pointer = &request;
        FUN_1402cf460(&member, &pointer);
        return request.found;
    }
    return false;
}
}   // namespace f4m_1402ce6b0

// @f4 0x1402ce700
namespace f4m_1402ce700 {
struct _1402ce700_Form {
    uint8_t pad0[0x10];
    uint32_t flags;
    uint8_t pad14[6];
    uint8_t formType;
};

extern "C" {
void* FUN_140153690(void* pForm, int32_t iIdx);
void FUN_1401549f0(uint32_t* pFormID, void* pFile);
_1402ce700_Form* FUN_140152c90(uint32_t uiFormID);
void FUN_140152bc0(_1402ce700_Form* pForm);
bool FUN_1404bf0b0(_1402ce700_Form* pForm, void* pOwner, uint32_t uiType);
void FUN_141b10830(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void FUN_1402d0880(void* pBase);
}

struct _1402ce700_Entry {
    _1402ce700_Form* key;
    _1402ce700_Entry* next;
    __forceinline _1402ce700_Entry(_1402ce700_Form* k, _1402ce700_Entry* n) : key(k), next(n) {}
};

struct _1402ce700_Table {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    _1402ce700_Entry* sentinel;
    uint64_t pad20;
    _1402ce700_Entry* entries;

    static __forceinline uint32_t Hash(_1402ce700_Form* k) {
        uint32_t uiHash;
        FUN_141b10830(&uiHash, (uint64_t)k, 0);
        return uiHash;
    }

    __forceinline _1402ce700_Entry* GetFreeEntry(_1402ce700_Entry* pEntries) {
        _1402ce700_Entry* pSpare = 0;
        if (freeCount) {
            uint32_t uiMask = capacity - 1;
            do {
                freeIdx = (freeIdx - 1) & uiMask;
                _1402ce700_Entry* pCand = &pEntries[freeIdx];
                if (!pCand->next) {
                    pSpare = pCand;
                }
            } while (!pSpare);
            --freeCount;
        }
        return pSpare;
    }

    __forceinline int SetAtIfNotPresent(_1402ce700_Entry* pEntries, uint32_t uiHash, _1402ce700_Form* k) {
        int result = 0;
        if (pEntries) {
            _1402ce700_Entry* pSlot = &pEntries[(capacity - 1) & uiHash];
            if (!pSlot->next) {
                new (pSlot) _1402ce700_Entry(k, sentinel);
                --freeCount;
                result = 1;
            } else {
                _1402ce700_Entry* pCur = pSlot;
                bool bFound = false;
                do {
                    if (pCur->key == k) {
                        bFound = true;
                        break;
                    }
                    pCur = pCur->next;
                } while (pCur != sentinel);
                if (bFound) {
                    result = -1;
                } else {
                    _1402ce700_Entry* pSpare = GetFreeEntry(pEntries);
                    if (pSpare) {
                        uint32_t uiHomeHash = Hash(pSlot->key);
                        _1402ce700_Entry* pHome = &pEntries[(capacity - 1) & uiHomeHash];
                        if (pSlot == pHome) {
                            new (pSpare) _1402ce700_Entry(k, pSlot->next);
                            pSlot->next = pSpare;
                        } else {
                            _1402ce700_Entry* pPrev = pHome;
                            while (pPrev->next != pSlot) {
                                pPrev = pPrev->next;
                            }
                            memcpy_s(pSpare, sizeof(_1402ce700_Entry), pSlot, sizeof(_1402ce700_Entry));
                            pPrev->next = pSpare;
                            new (pSlot) _1402ce700_Entry(k, sentinel);
                        }
                        result = 1;
                    }
                }
            }
        }
        return result;
    }

    __forceinline void Insert(_1402ce700_Form* k) {
        uint32_t uiHash = Hash(k);
        while (!SetAtIfNotPresent(entries, uiHash, k)) {
            FUN_1402d0880(&pad08);
        }
    }
};

struct _1402ce700_Ctx {
    void* pOwner;
    _1402ce700_Table table;
};

// Resolves a sound descriptor form by ID and inserts it into the scatter set.
// src: PC_PDB_2019 0x1402ce700
uint32_t CollectSoundDescriptor_1402ce700(_1402ce700_Ctx* pCtx, uint64_t uiFormID) {
    uint32_t uiResolvedID = (uint32_t)uiFormID;
    void* pFile = FUN_140153690(pCtx->pOwner, -1);
    FUN_1401549f0(&uiResolvedID, pFile);
    _1402ce700_Form* pForm = FUN_140152c90(uiResolvedID);
    if (pForm && pForm->formType == 0x84) {
        if (!((uint8_t)(pForm->flags >> 3) & 1)) {
            FUN_140152bc0(pForm);
        }
        if (!FUN_1404bf0b0(pForm, pCtx->pOwner, 0x14)) {
            pCtx->table.Insert(pForm);
        }
    }
    return 1;
}
}   // namespace f4m_1402ce700

// @f4 0x1402ce8f0
namespace f4m_1402ce8f0 {
uint64_t FUN_1404bf080(uint64_t);

uint32_t FUN_1402ce8f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1404bf080(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    return 0;
}
}   // namespace f4m_1402ce8f0

// @f4 0x1402ce950
namespace f4m_1402ce950 {
extern unsigned DAT_1458d4178;
extern const unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142b57d10[];
extern const float DAT_142c48d60;

extern BSFixedString DAT_1458d4170;

void FUN_141b41d40(BSFixedString* self, const char* text);
const char* FUN_141b41fe0(const BSFixedString* self);
void FUN_141b6f0e0(void* id, const char* text);
void FUN_142936bcc(void* function);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b11be0(void* core);
void FUN_141b10fc0(BSTArrayBase* base);

struct Resolution;

struct Attenuation {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual float getVolume(float value);
};

struct OutputModel {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual Attenuation* getAttenuation();
};

struct DescriptorInterface {
    virtual void reserved0();
    virtual bool resolve(Resolution* resolution, float value, void* extraData);
    virtual void reserved2();
    virtual bool audibilityTest(float value);
};

struct AllocatorCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    void* external;
};

struct SmallAllocator {
    AllocatorCore core;
    unsigned char remaining[0x10];
};

struct Monitors {
    SmallAllocator allocator;
    BSTArrayBase array;
};

struct FileID {
    unsigned file;
    unsigned extension;
};

struct Resolution {
    FileID id;
    unsigned directory;
    unsigned sourceID;
    unsigned alternateID;
    unsigned flags;
    void* playback;
    OutputModel* output;
    void* category;
    Monitors monitors;
};

struct SourceFiles {
    void* elements;
};

struct Descriptor {
    float* volume;
    SourceFiles* sources;
    float* currentVolume;
    unsigned char* enabled;
    Resolution* target;
};

struct Owner {
    unsigned char reserved[0x20];
    DescriptorInterface descriptor;
};

void FUN_1402cedc0(Monitors* source, Monitors* destination);

__int64 FUN_1402ce950(Descriptor* descriptor, Owner* owner)  // src: PC_PDB_2019 0x1402ce950
{
    if (owner != 0) {
        DescriptorInterface* iface = &owner->descriptor;
        if (iface->audibilityTest(*descriptor->volume)) {
            if ((DAT_1458d4178 & 1) == 0) {
                DAT_1458d4178 |= 1;
                FUN_141b41d40(&DAT_1458d4170, (const char*)DAT_142c4bb83);
                FUN_142936bcc(DAT_142b57d10);
            }

            const char* emptyName = FUN_141b41fe0(&DAT_1458d4170);
            Resolution knew;
            FUN_141b6f0e0(&knew, emptyName);
            knew.sourceID = 0;
            knew.alternateID = 0;
            knew.flags = 0;
            knew.playback = 0;
            knew.output = 0;
            knew.category = 0;
            AllocatorCore* core = &knew.monitors.allocator.core;
            core->uiAllocSize = 0;
            core->uiUsingInternalBuffer = 1;
            FUN_141b10d00(&knew.monitors.array);

            void* files = descriptor->sources->elements;
            if (iface->resolve(&knew, *descriptor->volume, files) && knew.output != 0) {
                float volume;
                Attenuation* attenuation = knew.output->getAttenuation();
                if (attenuation != 0)
                    volume = attenuation->getVolume(*descriptor->volume);
                else
                    volume = DAT_142c48d60;
                if (volume > *descriptor->currentVolume) {
                    *descriptor->currentVolume = volume;
                    *descriptor->enabled = 1;
                    Resolution* target = descriptor->target;
                    target->directory = knew.directory;
                    unsigned long long combined = (unsigned long long)knew.id.extension << 32 | knew.id.file;
                    target->id.file = (unsigned)combined;
                    target->id.extension = (unsigned)(combined >> 32);
                    target->sourceID = knew.sourceID;
                    target->alternateID = knew.alternateID;
                    target->flags = knew.flags;
                    target->playback = knew.playback;
                    target->output = knew.output;
                    target->category = knew.category;
                    FUN_1402cedc0(&knew.monitors, &target->monitors);
                }
            }

            if (knew.monitors.allocator.core.uiUsingInternalBuffer || knew.monitors.allocator.core.external != 0) {
                FUN_141b11be0(&knew.monitors.allocator.core);
                knew.monitors.array.size = 0;
            }
            FUN_141b10fc0(&knew.monitors.array);
        }
    }
    return 1;
}
}   // namespace f4m_1402ce950

// @f4 0x1402ced40
namespace f4m_1402ced40 {
void FUN_141b10830(uint32_t* hash, uint64_t value, uint32_t seed);

uint32_t FUN_1402ced40(const uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402ced40

// @f4 0x1402ced60
namespace f4m_1402ced60 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_1402ced60(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1402ced60

// @f4 0x1402cedc0
namespace f4m_1402cedc0 {
class BSAudioMonitor
{
public:
    class Request
    {
    public:
        uint64_t uiValue;
    };
};


template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> > : public BSTSmallArrayHeapAllocator<24>, public BSTArrayBase
{
    typedef BSAudioMonitor::Request T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1402cedc0
template <>
bool BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >::CopyTo<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >(BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1402cedc0

// @f4 0x1402cef40
namespace f4m_1402cef40 {
void FUN_1402cf1a0(void* self, void** value);

void FUN_1402cef40(void* self, void* value)
{
    void* saved = value;
    FUN_1402cf1a0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402cef40

// @f4 0x1402cef60
namespace f4m_1402cef60 {
extern "C" uint32_t FUN_1402ce950(void* visitor, uint64_t key);

struct _1402cef60_Entry {
    uint64_t key;
    _1402cef60_Entry* next;
};

struct _1402cef60_Iter {
    _1402cef60_Entry* cur;
    _1402cef60_Entry* end;

    _1402cef60_Iter(_1402cef60_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _1402cef60_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1402cef60_Entry* entries;

    _1402cef60_Iter Begin() const {
        return _1402cef60_Iter(entries, cap);
    }

    _1402cef60_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _1402cef60_TraverseEntries(_1402cef60_Table* table, void* visitor) {
    _1402cef60_Iter it = table->Begin();
    _1402cef60_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1402ce950(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1402cef60
