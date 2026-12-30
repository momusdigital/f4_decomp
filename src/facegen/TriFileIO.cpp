// Functions of facegen/TriFileIO in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <string>
#include <cstdio>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "types/ShortVert.h"
#include "types/FffTriMorphS.h"
#include "types/ScrapHeap.h"
#include "types/FffTriDiffMorphS.h"
#include "types/FffTriStatMorphS.h"

// @f4 0x1429347a0  facegen/TriFileIO.cpp:635
namespace ns_FffTriFileDataS_GetDiffMorph {
struct FffTriFileDataS {
    FffTriDiffMorphS* diffMorphList_pBuffer;  // 00
    char pad08[8];
    uint32_t diffMorphList_iSize;         // 10
    FffTriDiffMorphS* GetDiffMorph(void* unused, uint32_t index);
};

// Entry index (relative to null when the array is empty).
FffTriDiffMorphS* FffTriFileDataS::GetDiffMorph(void* arAccessor, uint32_t auiIndex)
{
    FffTriDiffMorphS* data = diffMorphList_iSize ? diffMorphList_pBuffer : 0;
    return &data[auiIndex];
}
}   // namespace ns_FffTriFileDataS_GetDiffMorph

// @f4 0x1429347d0  facegen/TriFileIO.cpp:649
namespace ns_FffTriFileDataS_AccessDMVBuffer {
struct Entry {
    char pad00[0x10];
    void* value;   // 10
    char pad18[8];
    int32_t used;  // 20
    char pad24[0x14];
};
struct FffTriFileDataS {
    Entry* diffMorphList_pBuffer;  // 00
    char pad08[8];
    uint32_t diffMorphList_iSize;            // 10
    void* AccessDMVBuffer(void* unused, uint32_t index);
};

// The value of entry index, or null when the entry is unused.
void* FffTriFileDataS::AccessDMVBuffer(void* arAccessor, uint32_t auiIndex)
{
    Entry* entries = diffMorphList_iSize ? diffMorphList_pBuffer : 0;
    Entry* entry = entries + auiIndex;
    if (entry && entry->used) {
        return entry->value;
    }
    return 0;
}
}   // namespace ns_FffTriFileDataS_AccessDMVBuffer

// @f4 0x142934800  facegen/TriFileIO.cpp:670
namespace ns_FffTriFileDataS_AccessDMRunBuffer {
struct Entry {
    char pad00[0x10];
    uint16_t* data;   // 10
    char pad18[8];
    int32_t used;     // 20
    char pad24[8];
    uint32_t index;   // 2C
    char pad30[8];
};
struct FffTriFileDataS {
    Entry* diffMorphList_pBuffer;  // 00
    char pad08[8];
    uint32_t diffMorphList_iSize;            // 10
    uint16_t* AccessDMRunBuffer(void* unused, uint32_t index);
};

// The 3-element group index of entry index's data, or null when the entry is unused or empty.
uint16_t* FffTriFileDataS::AccessDMRunBuffer(void* arAccessor, uint32_t auiIndex)
{
    Entry* entries = diffMorphList_iSize ? diffMorphList_pBuffer : 0;
    Entry* entry = entries + auiIndex;
    if (entry && entry->used && entry->data) {
        return entry->data + entry->index * 3;
    }
    return 0;
}
}   // namespace ns_FffTriFileDataS_AccessDMRunBuffer

// @f4 0x142934840  facegen/TriFileIO.cpp:689
namespace ns_FffTriFileDataS_GetDMVertexCount {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CompactingStore
{
    struct Accessor
    {
        uint8_t unknown000[0x10];
        Accessor();
        ~Accessor();
    };
};

struct VertexRecord
{
    uint8_t unknown000[0x2c];
    uint32_t vertexCount;
    uint8_t unknown030[0x8];
};

struct FffTriFileDataS
{
    const VertexRecord* base;
    uint8_t unknown008[0x8];
    uint32_t count;
    unsigned int GetDMVertexCount(unsigned int index) const;
};

unsigned int FffTriFileDataS::GetDMVertexCount(unsigned int auiIndex) const
{
    CompactingStore::Accessor mAccess;
    unsigned int result = 0;
    const VertexRecord* records = count != 0 ? base : 0;
    uint64_t vertexIndex = auiIndex;
    const VertexRecord* record = records + vertexIndex;
    if (record != 0)
        result = record->vertexCount;
    return result;
}
}   // namespace ns_FffTriFileDataS_GetDMVertexCount

// @f4 0x1429348a0  facegen/TriFileIO.cpp:711
namespace ns_FffTriFileDataS_GetDMRunCount {
extern "C" void CompactingStore_Accessor_ctor(void* self);
extern "C" void CompactingStore_Accessor_dtor(void* self);

struct Accessor {
    Accessor() { CompactingStore_Accessor_ctor(this); }
    ~Accessor() { CompactingStore_Accessor_dtor(this); }
    uint8_t pad[0x10];
};
struct Item { uint8_t pad[0x34]; uint32_t runCount; };
struct CSArray { Item* data; uint8_t pad[8]; uint32_t count; };
    struct FffTriFileDataS { CSArray diffMorphList; uint8_t rest[0x30];
    uint32_t GetDMRunCount(uint32_t index);
};

// src: PC_PDB_2019 0x1429348a0
uint32_t FffTriFileDataS::GetDMRunCount(uint32_t auiIndex)
{
    Accessor mAccess;
    uint32_t result = 0;
    Item* data = diffMorphList.count ? diffMorphList.data : 0;
    Item* p = (Item*)((uint8_t*)data + (uint64_t)auiIndex * 0x38);
    if (p)
        result = p->runCount;
    return result;
}
}   // namespace ns_FffTriFileDataS_GetDMRunCount

// @f4 0x142934900  facegen/TriFileIO.cpp:700
namespace ns_FffTriFileDataS_GetDMDestVertexCount {
// src: reasoned (a scoped lock on the shared table)
struct TableLock
{
    uint8_t data[0x10];
};

void CompactingStore_Accessor_ctor(TableLock* lock) throw(); // locks
void CompactingStore_Accessor_dtor(TableLock* lock) throw(); // unlocks

// src: reasoned (a 56-byte entry with a value at 0x30)
struct Entry
{
    uint8_t  unk00[0x30];
    uint32_t value; // 0x30
    uint32_t unk34;
};

// src: reasoned
struct FffTriFileDataS
{
    uint32_t FffTriFileDataS_GetDMDestVertexCount(uint32_t index);

    Entry* diffMorphList_pBuffer; // 0x00
    uint64_t         unk08;
    uint32_t         diffMorphList_iSize; // 0x10
};

// The value of the entry at the index, read under the lock (0 when there is no entry).
uint32_t FffTriFileDataS::FffTriFileDataS_GetDMDestVertexCount(uint32_t auiIndex)
{
    TableLock mAccess;
    CompactingStore_Accessor_ctor(&mAccess);
    uint32_t value = 0;
    Entry* entry = (diffMorphList_iSize ? diffMorphList_pBuffer : NULL) + auiIndex;
    if (entry)
        value = entry->value;
    CompactingStore_Accessor_dtor(&mAccess);
    return value;
}
}   // namespace ns_FffTriFileDataS_GetDMDestVertexCount

// @f4 0x142934960  facegen/TriFileIO.cpp:722
namespace ns_FffTriFileDataS_GetDMScale {
struct ScaledEntry
{
    uint8_t unk00[0x28];
    float value;
    uint8_t unk2c[0x0c];
};

struct FffTriFileDataS
{
    ScaledEntry* diffMorphList_pBuffer;
    uint8_t unk08[8];
    uint32_t diffMorphList_iSize;
    float GetDMScale(uint32_t index);
};

struct ScaleGuard
{
    uint8_t unk00[16];
};

void CompactingStore_Accessor_ctor(ScaleGuard* guard);
void CompactingStore_Accessor_dtor(ScaleGuard* guard);

float FffTriFileDataS::GetDMScale(uint32_t auiIndex)
{
    ScaleGuard mAccess;
    CompactingStore_Accessor_ctor(&mAccess);

    ScaledEntry* base = diffMorphList_iSize != 0 ? diffMorphList_pBuffer : 0;
    ScaledEntry* entry = base + auiIndex;

    float result;
    if (entry != 0)
        result = entry->value;
    else
        result = 0.0f;

    CompactingStore_Accessor_dtor(&mAccess);
    return result;
}
}   // namespace ns_FffTriFileDataS_GetDMScale

// @f4 0x1429349d0  facegen/TriFileIO.cpp:733
namespace ns_FffTriFileDataS_GetDMName {

void BSFixedString_ctor_char(BSFixedString* str, const char* text);
void atexit_atonexit(void* arg);

extern uint8_t atexit_BSFixedString_QEmptyString_empty;
extern BSFixedString BSFixedString_QEmptyString_empty;


inline BSFixedString const& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

namespace CompactingStore
{
    struct Accessor
    {
        void* pStoreBlock;
        void* pAddress;
        Accessor();
        ~Accessor();
    };
}

struct FffTriDiffMorphS
{
    BSFixedString name;
    uint8_t pad08[0x30];
};

struct CSArrayFffTriDiffMorphS
{
    FffTriDiffMorphS* data;
    uint8_t pad08[8];
    uint32_t count;
};

class FffTriFileDataS
{
public:
    BSFixedString const& GetDMName(unsigned int auiIndex) const;

    CSArrayFffTriDiffMorphS diffMorphList;
};

// src: PC_PDB_2019 0x1429349d0
BSFixedString const& FffTriFileDataS::GetDMName(unsigned int auiIndex) const
{
    CompactingStore::Accessor mAccess;

    FffTriDiffMorphS* diffMorph = diffMorphList.count ? diffMorphList.data : nullptr;
    BSFixedString* result = &diffMorph[auiIndex].name;

    if (!result) {
        result = const_cast<BSFixedString*>(&BSShaderDataEmptyPath());
    }

    return *result;
}
}   // namespace ns_FffTriFileDataS_GetDMName

// @f4 0x142934a70  facegen/TriFileIO.cpp:745
namespace ns_FffTriFileDataS_GetStatMorph {
struct FffTriFileDataS {
    char pad00[0x18];
    FffTriStatMorphS* statMorphList_pBuffer;  // 18
    char pad20[8];
    uint32_t statMorphList_iSize;         // 28
    FffTriStatMorphS* GetStatMorph(void* unused, uint32_t index);
};

// Entry index (relative to null when the array is empty).
FffTriStatMorphS* FffTriFileDataS::GetStatMorph(void* arAccessor, uint32_t auiIndex)
{
    FffTriStatMorphS* data = statMorphList_iSize ? statMorphList_pBuffer : 0;
    return &data[auiIndex];
}
}   // namespace ns_FffTriFileDataS_GetStatMorph

// @f4 0x142934aa0  facegen/TriFileIO.cpp:756
namespace ns_FffTriFileDataS_AccessSMVBuffer {
struct Entry {
    char pad00[0x18];
    void* value;   // 18
    char pad20[8];
    int32_t used;  // 28
    char pad2c[4];
};
struct FffTriFileDataS {
    char pad00[0x18];
    Entry* statMorphList_pBuffer;  // 18
    char pad20[8];
    uint32_t statMorphList_iSize;            // 28
    void* AccessSMVBuffer(void* unused, uint32_t index);
};

// The value of entry index, or null when the entry is unused.
void* FffTriFileDataS::AccessSMVBuffer(void* arAccessor, uint32_t auiIndex)
{
    Entry* entries = statMorphList_iSize ? statMorphList_pBuffer : 0;
    Entry* entry = entries + auiIndex;
    if (entry && entry->used) {
        return entry->value;
    }
    return 0;
}
}   // namespace ns_FffTriFileDataS_AccessSMVBuffer

// @f4 0x142934ae0  facegen/TriFileIO.cpp:775
namespace ns_FffTriFileDataS_GetSMVertexCount {
// src: reasoned name unknown; kept as the placeholder.
// Reads one 32-bit field of an indexed entry while holding a scoped lock.

struct Lock
{
    void* cs_DebugInfo;
    void* unk08;
};

void CompactingStore_Accessor_ctor(Lock* lock);
void CompactingStore_Accessor_dtor(Lock* lock);

struct ScopedLock
{
    Lock lock;

    ScopedLock() { CompactingStore_Accessor_ctor(&lock); }
    ~ScopedLock() { CompactingStore_Accessor_dtor(&lock); }
};

struct Entry
{
    uint8_t cs_DebugInfo[0x28];
    uint32_t value;
    uint32_t unk2c;
};

struct FffTriFileDataS
{
    uint8_t cs_DebugInfo[0x18];
    Entry* statMorphList_pBuffer;
    void* unk20;
    uint32_t statMorphList_iSize;

    uint32_t FffTriFileDataS_GetSMVertexCount(uint32_t index);
};

uint32_t FffTriFileDataS::FffTriFileDataS_GetSMVertexCount(uint32_t auiIndex)
{
    ScopedLock mAccess;
    uint32_t value = 0;
    Entry* entry = &(statMorphList_iSize ? statMorphList_pBuffer : 0)[auiIndex];
    if (entry)
        value = entry->value;
    return value;
}
}   // namespace ns_FffTriFileDataS_GetSMVertexCount

// @f4 0x142934b40  facegen/TriFileIO.cpp:787
namespace ns_FffTriFileDataS_GetSMFirstVertex {
// CompactingStore::Accessor ctor/dtor are out of line in the original unit.
extern "C" void CompactingStore_Accessor_ctor(void* accessor);
extern "C" void CompactingStore_Accessor_dtor(void* accessor);

// Array of stat morph records.  src: PDB 1.10.155 (FffTriFileDataS::statMorphList)
struct MorphArray : BSTArrayHeapAllocator, BSTArrayBase {
};

//  src: PDB 1.10.155 (FffTriFileDataS)
struct FffTriFileDataS {
    MorphArray diffMorphList;
    MorphArray statMorphList;
    MorphArray additionalVertA;
};

//  src: PDB 1.10.155 (FffTriFileDataS::GetSMFirstVertex)
extern "C" __int64 FffTriFileDataS_GetSMFirstVertex(const FffTriFileDataS* self, unsigned int auiIndex)
{
    void* mAccess[2];
    CompactingStore_Accessor_ctor(mAccess);

    unsigned int result = 0;
    char* pBuffer;
    if (self->statMorphList.size != 0)
        pBuffer = static_cast<char*>(self->statMorphList.data);
    else
        pBuffer = nullptr;

    char* entry = pBuffer + 48 * (unsigned __int64)auiIndex;
    if (entry != nullptr)
        result = *reinterpret_cast<unsigned int*>(entry + 0x10);

    CompactingStore_Accessor_dtor(mAccess);
    return result;
}
}   // namespace ns_FffTriFileDataS_GetSMFirstVertex

// @f4 0x142934ba0  facegen/TriFileIO.cpp:798
namespace ns_FffTriFileDataS_GetSMName {
// src: PC_PDB_2019 0x142934ba0
namespace CompactingStore
{
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        // src: reasoned from the lifetime and size of the store access record
        void* store;
        Accessor* previous;
        Accessor* next;
    };
}

template <class T>
struct CSArray
{
    T* pData;
    void* allocation;
    unsigned int uiCount;
};

struct FffTriDiffMorphS;
template <class T> struct FR2Vect3TC;

// src: reasoned from the name at the start of each static morph and its record size
struct FffTriStatMorphS
{
    BSFixedString name;
    CSArray<FR2Vect3TC<float> > vertices;
    void* vertexData;
    unsigned int vertexCount;
};

struct FffTriFileDataS
{
    CSArray<FffTriDiffMorphS> diffMorphList;
    CSArray<FffTriStatMorphS> statMorphList;
    CSArray<FR2Vect3TC<float> > AdditionalVertA;

    const BSFixedString& GetSMName(unsigned int auiIndex) const;
};

static_assert(sizeof(FffTriFileDataS) == 72, "three store arrays");
static_assert(offsetof(FffTriFileDataS, statMorphList) == 24, "static morph array");
static_assert(sizeof(FffTriStatMorphS) == 48, "morph record stride");
static_assert(offsetof(FffTriStatMorphS, name) == 0, "name at start of record");
static_assert(sizeof(CompactingStore::Accessor) == 24, "access scope");

// src: PC_PDB_2019 0x1458d4170
extern BSFixedString BSFixedString_QEmptyString_empty;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*);

// Construct the empty path in its own storage and register its shutdown routine.
// A failed construction must leave initialization available for the next request.
struct EmptyPathRegistration
{
    EmptyPathRegistration()
    {
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static EmptyPathRegistration registration;
    return BSFixedString_QEmptyString_empty;
}

// src: PC_PDB_2019 0x142934ba0
const BSFixedString& FffTriFileDataS::GetSMName(unsigned int auiIndex) const
{
    CompactingStore::Accessor mAccess;
    const FffTriStatMorphS* base = statMorphList.uiCount ? statMorphList.pData : 0;
    // The caller supplies a valid index or asks for slot zero of an empty list.
    const FffTriStatMorphS* entry = base + auiIndex;
    return entry ? entry->name : BSShaderDataEmptyPath();
}
}   // namespace ns_FffTriFileDataS_GetSMName

// @f4 0x142934c40  facegen/TriFileIO.cpp:235
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_fffReadTriFile {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class FutBinaryFileC {
public:
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const std::string&);
    virtual bool openForOverwrite(const std::string&);
    virtual bool openForUpdate(const std::string&);
    virtual bool openForAppend(const std::string&);
    virtual bool writeHeader(const void*, unsigned, unsigned);
    virtual bool readHeader(void*, unsigned, unsigned);
    virtual bool write(const void*, unsigned, unsigned);
    virtual bool read(void*, unsigned, unsigned);
    std::string m_fname, fileId;
    FILE* fptr;
};

enum FutErrorCodeE { FutInvalidData = 1 };
void futSetLastError(FutErrorCodeE err, std::string txt);

struct FffTriHeaderS {
    unsigned numVtx, numTri, numQuad, numVtxLabel, numSurfLabel, numTexPts;
    unsigned extraInfo, numDiffMorphs, numStatMorphs, numStatMorphVtx;
    char reserve[16];
    FffTriHeaderS() { memset(static_cast<void*>(this), 0, sizeof(*this)); }
};

template<class T> class FR2Vect3TC {
public:
    T x1, x2, x3;
};

class CompactingStore {
public:
    struct StoreBlock;
    class Accessor {
        StoreBlock* pStoreBlock;
        void* pAddress;
    public:
        Accessor();
        ~Accessor();
    };
};

template<class T> class CSArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    T* access(CompactingStore::Accessor&) {
        return this->size ? static_cast<T*>(this->data) : 0;
    }
    __forceinline bool SetSize(unsigned count) {
        if (!count) {
            if (this->data)
                this->size = 0;
        } else if (count != this->size && count > this->capacity) {
            if (!(!this->capacity ? this->Allocate(count, sizeof(T))
                                  : this->Reallocate(count, this->size, 0, 0, sizeof(T))))
                return false;
        }
        this->size = count;
        return true;
    }
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    __forceinline BSScrapArray(unsigned count, unsigned reserve) {
        this->size = 0;
        const unsigned initial = count > reserve ? count : reserve;
        if (this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                 initial, sizeof(T))) {
            if (count)
                this->size = count;
        }
    }
    __forceinline ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T* begin() { return static_cast<T*>(this->data); }
    T& operator[](unsigned i) { return begin()[i]; }
};

struct FffTriDiffMorphS : FffTriMorphS {
    CSArray<short> vtxDelta;
    float fScale;
    unsigned uiVertCount, uiDestVertCount, uiRunCount;
};
struct FffTriStatMorphS : FffTriMorphS {
    unsigned firstVtxOffset;
    CSArray<unsigned> vtxIdxList;
};
struct FffTriFileDataS {
    CSArray<FffTriDiffMorphS> diffMorphList;
    CSArray<FffTriStatMorphS> statMorphList;
    CSArray<FR2Vect3TC<float> > AdditionalVertA;
};

// Each SetSize call passes the array as its first argument.
extern bool BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_SetSize(BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>* self, unsigned aiNewSize);
extern bool BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_SetSize(BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>* self, unsigned aiNewSize);
extern bool BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_SetSize(BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>* self, unsigned aiNewSize);
extern bool BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_SetSize(BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>* self, unsigned aiNewSize);
void RunLengthEncode(BSScrapArray<ShortVert>& arDataA, unsigned auiElements,
                     BSScrapArray<char>& arCodeA, unsigned& arVertCount, unsigned& arByteCount, float afMult);

// src: PC_PDB_2019 0x142934c40
bool fffReadTriFile(FutBinaryFileC& file, FffTriFileDataS& triData, unsigned auiBaseVerts)
{
    FffTriHeaderS triHdr;
    if (!file.readHeader(&triHdr, 1, sizeof(triHdr)))
        return false;

    BSScrapArray<FR2Vect3TC<float> > vtxList;
    BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_SetSize(&vtxList, triHdr.numVtx + triHdr.numStatMorphVtx);
    BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_SetSize(&triData.diffMorphList, triHdr.numDiffMorphs);
    BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_SetSize(&triData.statMorphList, triHdr.numStatMorphs);
    if (triHdr.numVtx + triHdr.numStatMorphVtx &&
        !file.read(vtxList.begin(), sizeof(FR2Vect3TC<float>), triHdr.numVtx + triHdr.numStatMorphVtx))
        return false;

    if (triHdr.numTri) {
        unsigned tmp3[3] = { 0, 0, 0 };
        for (unsigned nn = 0; nn < triHdr.numTri; ++nn)
            if (!file.read(tmp3, sizeof(tmp3), 1))
                return false;
    }
    if (triHdr.numQuad) {
        unsigned tmp4[4] = { 0, 0, 0, 0 };
        for (unsigned nn = 0; nn < triHdr.numQuad; ++nn)
            if (!file.read(tmp4, sizeof(tmp4), 1))
                return false;
    }
    char tmp[260];
    for (unsigned nn = 0; nn < triHdr.numVtxLabel; ++nn) {
        unsigned index, uitmp;
        if (!file.read(&index, sizeof(index), 1) || !file.read(&uitmp, sizeof(uitmp), 1))
            return false;
        if (uitmp && !file.read(tmp, 1, uitmp))
            return false;
    }
    for (unsigned nn = 0; nn < triHdr.numSurfLabel; ++nn) {
        unsigned index, uitmp;
        if (!file.read(&index, sizeof(index), 1))
            return false;
        FR2Vect3TC<float> vec;
        vec.x1 = 0;
        vec.x2 = 0;
        vec.x3 = 0;
        if (!file.read(&vec, sizeof(vec), 1) || !file.read(&uitmp, sizeof(uitmp), 1))
            return false;
        if (uitmp && !file.read(tmp, 1, uitmp))
            return false;
    }
    if (triHdr.extraInfo & 1) {
        if (!triHdr.numTexPts) {
            float tmp2[2] = { 0, 0 };
            for (unsigned nn = 0; nn < triHdr.numVtx; ++nn)
                if (!file.read(tmp2, sizeof(tmp2), 1))
                    return false;
        } else {
            float tmp2[2] = { 0, 0 };
            for (unsigned nn = 0; nn < triHdr.numTexPts; ++nn)
                if (!file.read(tmp2, sizeof(tmp2), 1))
                    return false;
            unsigned tmp3[3] = { 0, 0, 0 };
            for (unsigned nn = 0; nn < triHdr.numTri; ++nn)
                if (!file.read(tmp3, sizeof(tmp3), 1))
                    return false;
            unsigned tmp4[4] = { 0, 0, 0, 0 };
            for (unsigned nn = 0; nn < triHdr.numQuad; ++nn)
                if (!file.read(tmp4, sizeof(tmp4), 1))
                    return false;
        }
    }

    if (triHdr.numDiffMorphs) {
        BSScrapArray<ShortVert> shortVertA(triHdr.numVtx, triHdr.numVtx);
        BSScrapArray<char> runCodeA(triHdr.numVtx, triHdr.numVtx);
        unsigned destCount = triHdr.numVtx;
        if (auiBaseVerts && auiBaseVerts < destCount)
            destCount = auiBaseVerts;
        CompactingStore::Accessor dmAccessor;
        FffTriDiffMorphS* morphs = triData.diffMorphList.access(dmAccessor);
        unsigned length;
        for (unsigned nn = 0; nn < triHdr.numDiffMorphs; ++nn) {
            FffTriDiffMorphS& morph = morphs[nn];
            morph.uiDestVertCount = destCount;

            if (!file.read(&length, sizeof(length), 1))
                return false;
            if (length) {
                if (!file.read(tmp, 1, length))
                    return false;
                if (length > 1)
                    morph.label = tmp;
            }
            if (!file.read(&morph.fScale, sizeof(float), 1) ||
                !file.read(shortVertA.begin(), sizeof(short), 3 * shortVertA.size))
                return false;
            morph.uiVertCount = 0;
            morph.uiRunCount = 0;
            if (destCount) {
                unsigned packedVerts, uirunCount;
                {
                    unsigned uivertCount = 0;
                    uirunCount = 0;
                    RunLengthEncode(shortVertA, destCount, runCodeA, uivertCount,
                                    uirunCount, morph.fScale);
                    packedVerts = uivertCount;
                }
                morph.uiVertCount = packedVerts;
                morph.uiRunCount = uirunCount;
                const size_t runBytes = uirunCount;
                // The run codes follow the packed vertices, rounded up to a whole short.
                morph.vtxDelta.SetSize(unsigned(
                    (size_t(uirunCount) + sizeof(short) - 1) / sizeof(short) +
                    packedVerts * (sizeof(ShortVert) / sizeof(short))));
                const unsigned bytes = packedVerts * sizeof(ShortVert);
                if (bytes) {
                    CompactingStore::Accessor access;
                    memcpy_s(morph.vtxDelta.access(access), bytes, shortVertA.begin(), bytes);
                }
                if (uirunCount) {
                    CompactingStore::Accessor access;
                    short* delta = morph.vtxDelta.access(access);
                    short* runs;
                    if (delta) {
                        const unsigned vert = morph.uiVertCount;
                        runs = delta + 3 * vert;
                    } else {
                        runs = 0;
                    }
                    memcpy_s(runs, runBytes, runCodeA.begin(), runBytes);
                }
            }
        }
    }

    unsigned first = ~0u;
    if (triHdr.numStatMorphs) {
        CompactingStore::Accessor smAccessor;
        FffTriStatMorphS* morphs = triData.statMorphList.access(smAccessor);
        unsigned offset = triHdr.numVtx;
        for (unsigned nn = 0; nn < triHdr.numStatMorphs; ++nn) {
            unsigned uitmp;
            if (!file.read(&uitmp, sizeof(uitmp), 1))
                return false;
            if (uitmp) {
                if (!file.read(tmp, 1, uitmp))
                    return false;
                if (uitmp > 1)
                    morphs[nn].label = tmp;
            }
            morphs[nn].firstVtxOffset = offset;
            FffTriStatMorphS& statMorph = morphs[nn];
            if (offset < first)
                first = offset;
            if (!file.read(&uitmp, sizeof(uitmp), 1))
                return false;
            statMorph.vtxIdxList.SetSize(uitmp);
            if (uitmp) {
                CompactingStore::Accessor access;
                if (!file.read(statMorph.vtxIdxList.access(access), sizeof(unsigned), uitmp))
                    return false;
            }
            offset += uitmp;
        }
        if (offset != triHdr.numVtx + triHdr.numStatMorphVtx) {
            futSetLastError(FutInvalidData, file.m_fname);
            return false;
        }
    }
    if (vtxList.size < first)
        first = vtxList.size;
    const unsigned baseVerts = auiBaseVerts ? auiBaseVerts : first;
    if (baseVerts && vtxList.size > baseVerts && baseVerts == first) {
        const unsigned count = vtxList.size - baseVerts;
        if (count) {
            BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_SetSize(&triData.AdditionalVertA, count);
            CompactingStore::Accessor access;
            FR2Vect3TC<float>* output = triData.AdditionalVertA.access(access);
            for (unsigned nn = 0; nn < triData.AdditionalVertA.size; ++nn, ++first)
                output[nn] = vtxList[first];
        }
    }
    return true;
}
}   // namespace ns_fffReadTriFile
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1429359e0  bscore/BSScrapArray.inl:48
void BSTArray_char_BSScrapArrayAllocator_ctor_TriFileIO(void* apThis);

void* BSScrapArray_char_ctor_TriFileIO(void* apThis)
{
	BSTArray_char_BSScrapArrayAllocator_ctor_TriFileIO(apThis);
	return apThis;
}

// @f4 0x142935a00  bscore/BSScrapArray.inl:48
void BSTArray_ShortVert_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_ShortVert_ctor(void* apThis)
{
	BSTArray_ShortVert_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}

// @f4 0x142935a20  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_FR2Vect3TC_float_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSScrapArray_FR2Vect3TC_float_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSScrapArray_FR2Vect3TC_float_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSScrapArray_FR2Vect3TC_float_ctor

// @f4 0x142935a50  bscore/BSTArray.inl:72
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_char_BSScrapArrayAllocator_ctor_TriFileIO {
// The shared header's own switch: it declares the array base's constructor and destructor and the functor's const
// members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142935a50 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

class ScrapHeap;


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, InitialReserve, InitialSetup
// and ConstructDefaultItems and their parameters); the private members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize);

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }

    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
    {
        size = 0;
        unsigned int reserveSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
        bool result = InitialReserve(reserveSize);
        if (result && aiInitialSize)
        {
            ConstructDefaultItems(0, aiInitialSize);
            size = aiInitialSize;
        }
        return result;
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. An empty array with a block
// for the larger of the two sizes, holding the initial size's items.
template <>
BSTArray<char, BSScrapArrayAllocator>::BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    InitialSetup(aiReserveSize, aiInitialSize);
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_ctor_TriFileIO
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142935b10  bscore/BSTArray.inl:72
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_ctor {
// The shared header's own switch: it declares the array base's constructor and destructor and the functor's const
// members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142935b10 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)




// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, InitialReserve, InitialSetup
// and ConstructDefaultItems and their parameters); the private members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize);

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }

    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
    {
        size = 0;
        unsigned int reserveSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
        bool result = InitialReserve(reserveSize);
        if (result && aiInitialSize)
        {
            ConstructDefaultItems(0, aiInitialSize);
            size = aiInitialSize;
        }
        return result;
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. An empty array with a block
// for the larger of the two sizes, holding the initial size's items.
template <>
BSTArray<ShortVert, BSScrapArrayAllocator>::BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    InitialSetup(aiReserveSize, aiInitialSize);
}
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142935ba0  bscore/BSTArray.inl:43
namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_ctor

// @f4 0x142935c70  facegen/TriFileIO.hpp:244
namespace ns_FffTriDiffMorphS_ctor {
// src: PC_PDB_2019 0x142935c70


// Constructor: it runs the shared base constructor, marks the object's state byte, builds the
// element-count and heap allocator of the array member, then clears the state byte.  Neither
// BSTArrayBase constructor is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void BSFixedString_ctor(void* apThis);        // shared base constructor

struct BaseCtor
{
	void BSFixedString_ctor();

	unsigned char m_auPad00[0x08];
	unsigned char m_ucState;      // +0x08
	unsigned char m_auPad09[0x07];

	BaseCtor()
	{
		BSFixedString_ctor();
		m_ucState = 2;
	}
	~BaseCtor();     // the base is destructible, so the object needs a cleanup frame
};

struct ArrayCountCtor
{
	void BSTArrayHeapAllocator_ctor();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor() { BSTArrayHeapAllocator_ctor(); }
	~ArrayCountCtor();   // destructible: the array member needs its address for cleanup
};

struct HeapCtor
{
	void BSTArrayBase_ctor();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor() { BSTArrayBase_ctor(); }
};

struct ArrayPair
{
	ArrayCountCtor m_count;   // +0x00
	HeapCtor       m_alloc;   // +0x10
};

class LocalC : public BaseCtor
{
public:
	LocalC();

	ArrayPair m_arr;        // +0x10
};

LocalC::LocalC()
{
	m_ucState = 0;
}
}   // namespace ns_FffTriDiffMorphS_ctor

// @f4 0x142935d00  facegen/TriFileIO.hpp:226
namespace ns_FffTriMorphS_ctor {
void BSFixedString_ctor(FffTriMorphS* object);

// Initializes through BSFixedString_ctor and sets the kind at +8 to 2.
FffTriMorphS* FffTriMorphS_ctor(FffTriMorphS* object)
{
    BSFixedString_ctor(object);
    object->cType = 2;
    return object;
}
}   // namespace ns_FffTriMorphS_ctor

// @f4 0x142935d20  facegen/TriFileIO.hpp:278
namespace ns_FffTriStatMorphS_ctor {
// src: PC_PDB_2019 0x142935d20


// Constructor: it runs the shared base constructor, marks the object's state byte, builds the
// element-count and heap allocator of the array member, then clears the state byte.  Neither
// BSTArrayBase constructor is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void BSFixedString_ctor(void* apThis);        // shared base constructor

struct BaseCtor
{
	void BSFixedString_ctor();

	unsigned char m_auPad00[0x08];
	unsigned char m_ucState;      // +0x08
	unsigned char m_auPad09[0x0f];

	BaseCtor()
	{
		BSFixedString_ctor();
		m_ucState = 2;
	}
	~BaseCtor();     // the base is destructible, so the object needs a cleanup frame
};

struct ArrayCountCtor
{
	void BSTArrayHeapAllocator_ctor();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor() { BSTArrayHeapAllocator_ctor(); }
	~ArrayCountCtor();   // destructible: the array member needs its address for cleanup
};

struct HeapCtor
{
	void BSTArrayBase_ctor();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor() { BSTArrayBase_ctor(); }
};

struct ArrayPair
{
	ArrayCountCtor m_count;   // +0x00
	HeapCtor       m_alloc;   // +0x10
};

class LocalC : public BaseCtor
{
public:
	LocalC();

	ArrayPair m_arr;        // +0x18
};

LocalC::LocalC()
{
	m_ucState = 1;
}
}   // namespace ns_FffTriStatMorphS_ctor

// @f4 0x142935d80
namespace ns_BSScrapArray_ShortVert_dtor {
// src: PC_PDB_2019 0x142935d80


// BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray<FR2Vect3TC<float> >()
// TriFileIO.obj
//
// The array's destructor: free the allocator's block (clearing the element count), then run the
// shared BSTArrayBase destructor.  Neither callee is declared in include/BSTArray.h yet, so both are
// called by placeholder, exactly as the header asks.

void BSScrapArrayAllocator_Deallocate(void* apAllocator);   // BSScrapArrayAllocator::Deallocate
void BSTArrayBase_dtor(void* apBase);        // BSTArrayBase destructor

// The element count and the code every element type shares.  Its destructor is declared here and
// defined inline so that the array's own destructor runs it as a subobject destruction.
struct BSTArrayBaseStub
{
	void BSTArrayBase_dtor();   // BSTArrayBase destructor (0x141b10fc0)

	int m_iSize;      // +0x18
	int m_iCapacity;  // +0x1c

	~BSTArrayBaseStub() { BSTArrayBase_dtor(); }
};

class BSScrapArray
{
public:
	~BSScrapArray();

	unsigned char    m_auPad00[0x08];
	void*            m_pBlock;   // +0x08
	unsigned char    m_auPad10[0x08];
	BSTArrayBaseStub m_base;     // +0x18
};

BSScrapArray::~BSScrapArray()
{
	if (m_pBlock)
	{
		BSScrapArrayAllocator_Deallocate(this);
		m_base.m_iSize = 0;
	}
}
}   // namespace ns_BSScrapArray_ShortVert_dtor

// @f4 0x142935dc0
namespace ns_BSScrapArray_FR2Vect3TC_float_dtor {
struct BSTArrayBase_dtor_ : BSTArrayBase
{
    ~BSTArrayBase_dtor_();
};

template <class T>
class FR2Vect3TC
{
public:
    T x, y, z;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    ~BSScrapArray();

    BSTArrayBase_dtor_ base;    // 0x18
};

// src: PC_PDB_2019 0x142935dc0
template <>
BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray()
{
    if (data)
    {
        Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSScrapArray_FR2Vect3TC_float_dtor

// @f4 0x142935e00  bscore/BSTArray.inl:155
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_dtor {
// src: PC_PDB_2019 0x142935e00


// BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray<FR2Vect3TC<float> >() twin at 0x142935e00.
// Frees the allocator's block (clearing the element count), then runs the shared element-count
// destructor.  Neither callee is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void BSScrapArrayAllocator_Deallocate(void* apAllocator);   // BSScrapArrayAllocator::Deallocate

struct BSTArrayBaseStub
{
	void BSTArrayBase_dtor();   // BSTArrayBase destructor (0x141b10fc0)

	int m_iSize;      // +0x18
	int m_iCapacity;  // +0x1c

	~BSTArrayBaseStub() { BSTArrayBase_dtor(); }
};

class LocalBSScrapArray
{
public:
	~LocalBSScrapArray();

	unsigned char              m_auPad00[0x08];
	void*                      m_pBlock;   // +0x08
	unsigned char              m_auPad10[0x08];
	BSTArrayBaseStub m_base;     // +0x18
};

LocalBSScrapArray::~LocalBSScrapArray()
{
	if (m_pBlock)
	{
		BSScrapArrayAllocator_Deallocate(this);
		m_base.m_iSize = 0;
	}
}
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_dtor

// @f4 0x142935ef0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ShortVert_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ShortVert_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_Clear

// @f4 0x142935f20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_Clear

// @f4 0x142936000  bscore/BSTArray.inl:1313
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_ConstructDefaultItems {
#define BSTARRAY_SPECIAL_MEMBERS


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* ploc = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i, ++ploc)
            new (ploc) T();
    }
};

struct FffMorphS
{
    FffMorphS() : cType(2) {}
    BSFixedString kName;
    unsigned char cType;
};

struct FffTriStatMorphS : public FffMorphS
{
    FffTriStatMorphS() { cType = 1; }
    void* pUnk10;
    BSTArray<unsigned int, BSTArrayHeapAllocator> kVertices;
};

// src: PC_PDB_2019 0x142936000
template class BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_ConstructDefaultItems
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142936160  bscore/BSTArray.inl:1495
namespace ns_BSTArray_char_BSScrapArrayAllocator_InitialSetup {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
	FunctorScope(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

// src: PC_PDB_2019 0x142936160
// bool BSTArray<char,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSScrapArrayAllocator is not in the shared header. The BSTArrayBase subobject of an array built
// on it is reached with lea rdi, [rcx + 0x18], so the allocator occupies 24 bytes.

// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	// the functor is gone before the result is looked at
	__forceinline bool Reserve(BSTArrayBase* base, unsigned int requested)
	{
		FunctorScope<A> scope(this);
		return BSTArrayBase_InitialReserve(base, scope.functor, requested, sizeof(T));
	}

	bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
		bool reserved = Reserve(base, requested);
		if (reserved && aiInitialSize != 0)
		{
			base->size = aiInitialSize;
		}
		return reserved;
	}
};

template bool BSTArray<char, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_InitialSetup

// @f4 0x1429361d0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_InitialSetup {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
	FunctorScope(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

// src: PC_PDB_2019 0x1429361d0
// bool BSTArray<ShortVert,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);



template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	// the functor is gone before the result is looked at
	__forceinline bool Reserve(BSTArrayBase* base, unsigned int requested)
	{
		FunctorScope<A> scope(this);
		return BSTArrayBase_InitialReserve(base, scope.functor, requested, sizeof(T));
	}

	bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
		bool reserved = Reserve(base, requested);
		if (reserved && aiInitialSize != 0)
		{
			base->size = aiInitialSize;
		}
		return reserved;
	}
};

template bool BSTArray<ShortVert, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_InitialSetup

// @f4 0x1429362c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_short_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// The engine's dynamic array of 16-bit items, built on the shared allocator and base types.
class WordArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data)
            size = 0;
    }

    bool BSTArray_short_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

// Sets the number of items, growing the block when needed; returns false when it cannot grow.
bool WordArray::BSTArray_short_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        clear();
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(uint16_t));
        else
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(uint16_t));
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_short_BSTArrayHeapAllocator_SetSize

// @f4 0x1429365b0  bscore/BSTArray.inl:380
extern "C" bool BSScrapArrayAllocator_Allocate(void* self, uint32_t count, uint32_t elementSize);
extern "C" bool BSScrapArrayAllocator_Reallocate(void* self, uint32_t count, uint32_t oldCount,
                              uint32_t unused4, uint32_t unused5, uint32_t elementSize);

#pragma pack(push, 4)
// One stored element: a pointer and a 32-bit value.
// src: reasoned name
struct Element {
    uint64_t pointer;  // +0x00
    uint32_t value;    // +0x08
};
#pragma pack(pop)

// A growable array of elements, with the buffer at +0x08.
// src: reasoned name
struct ElementArray {
    void* unknown0;     // +0x00
    Element* data;      // +0x08
    uint32_t capacity;  // +0x10
    uint32_t unknown14; // +0x14
    uint32_t count;     // +0x18
};

// Clears the elements in [first, first + difference).
// src: reasoned name
static inline void ZeroElements(Element* item, uint32_t difference)
{
    if (difference == 0)
        return;
    uint64_t remaining = difference;
    do {
        if (item != NULL) {
            item->pointer = 0;
            item->value = 0;
        }
        ++item;
    } while (--remaining);
}

// Resizes the array to the requested element count, clearing the new elements.
// src: reasoned name
bool SetElementCount(ElementArray* self, uint32_t count)
{
    bool result = true;
    if (count == 0) {
        if (self->data)
            self->count = 0;
    } else if (count == self->count) {
        result = true;
    } else if (count > self->capacity) {
        if (self->capacity == 0)
            result = BSScrapArrayAllocator_Allocate(self, count, sizeof(Element));
        else
            result = BSScrapArrayAllocator_Reallocate(self, count, self->count, 0, 0, sizeof(Element));
        if (!result)
            goto finish;
        ZeroElements(&self->data[self->count], count - self->count);
    } else if (count >= self->count) {
        ZeroElements(&self->data[self->count], count - self->count);
    }
    self->count = count;
finish:
    return result;
}

// @f4 0x1429366b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_SetSize {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem() : a(0), b(0), c(0) {}
};

struct Arr : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem* p = reinterpret_cast<Elem*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1429366b0
bool Arr::SetSize(uint32_t aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (data) {
            uiSize = 0;
        }
    } else if (aiNewSize == uiSize) {
        bResult = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Elem));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, uiSize, 0, 0, sizeof(Elem));
            }
            if (bResult) {
                ConstructRange(uiSize, aiNewSize - uiSize);
            }
        } else if (aiNewSize >= uiSize) {
            ConstructRange(uiSize, aiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_SetSize

// @f4 0x142b50f90  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_TriFileIO();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_Generic_object_TriFileIO()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_TriFileIO);
}

// @f4 0x142b50fa0  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_TriFileIO();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_Iostream_object_TriFileIO()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_TriFileIO);
}

// @f4 0x142b50fb0  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_TriFileIO();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_System_object_TriFileIO()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_TriFileIO);
}

// @f4 0x142b50fc0  VC/xmemory0:627
extern __int64 std_num_put_id_char;

void init_std_num_put_id_char_TriFileIO()
{
	std_num_put_id_char = 0;
}

// @f4 0x142b50fd0  VC/xmemory0:627
extern __int64 std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_TriFileIO()
{
	std_num_put_id_wchar_t = 0;
}

// @f4 0x142b50fe0  bscore/bscoremath.h:46
extern float DEG_1_TriFileIO;
extern float real_41200000;
extern float DEG_10_TriFileIO;

void init_DEG_10_TriFileIO()
{
	DEG_10_TriFileIO = real_41200000 * DEG_1_TriFileIO;
}

// @f4 0x142b51000  bscore/bscoremath.h:53
extern float DEG_1_TriFileIO;
extern float real_42f00000;
extern float DEG_120_TriFileIO;

void init_DEG_120_TriFileIO()
{
	DEG_120_TriFileIO = real_42f00000 * DEG_1_TriFileIO;
}

// @f4 0x142b51020  bscore/bscoremath.h:54
extern float DEG_1_TriFileIO;
extern float real_43070000;
extern float DEG_135_TriFileIO;

void init_DEG_135_TriFileIO()
{
	DEG_135_TriFileIO = real_43070000 * DEG_1_TriFileIO;
}

// @f4 0x142b51040  bscore/bscoremath.h:55
extern float DEG_1_TriFileIO;
extern float real_43160000;
extern float DEG_150_TriFileIO;

void init_DEG_150_TriFileIO()
{
	DEG_150_TriFileIO = real_43160000 * DEG_1_TriFileIO;
}

// @f4 0x142b51060  bscore/bscoremath.h:47
extern float DEG_1_TriFileIO;
extern float real_41700000;
extern float DEG_15_TriFileIO;

void init_DEG_15_TriFileIO()
{
	DEG_15_TriFileIO = real_41700000 * DEG_1_TriFileIO;
}

// @f4 0x142b51080  bscore/bscoremath.h:56
extern float DEG_1_TriFileIO;
extern float real_43340000;
extern float DEG_180_TriFileIO;

void init_DEG_180_TriFileIO()
{
	DEG_180_TriFileIO = real_43340000 * DEG_1_TriFileIO;
}

// @f4 0x142b510a0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TriFileIO;
extern float DEG_1_TriFileIO;

void init_DEG_1_TriFileIO()
{
    DEG_1_TriFileIO = DEG_TO_RAD_TriFileIO;
}

// @f4 0x142b510c0  bscore/bscoremath.h:57
extern float DEG_1_TriFileIO;
extern float real_43870000;
extern float DEG_270_TriFileIO;

void init_DEG_270_TriFileIO()
{
	DEG_270_TriFileIO = real_43870000 * DEG_1_TriFileIO;
}

// @f4 0x142b510e0  bscore/bscoremath.h:48
extern float DEG_1_TriFileIO;
extern float real_41f00000;
extern float DEG_30_TriFileIO;

void init_DEG_30_TriFileIO()
{
	DEG_30_TriFileIO = real_41f00000 * DEG_1_TriFileIO;
}

// @f4 0x142b51100  bscore/bscoremath.h:58
extern float DEG_1_TriFileIO;
extern float real_43b40000;
extern float DEG_360_TriFileIO;

void init_DEG_360_TriFileIO()
{
	DEG_360_TriFileIO = real_43b40000 * DEG_1_TriFileIO;
}

// @f4 0x142b51120  bscore/bscoremath.h:49
extern float DEG_1_TriFileIO;
extern float real_42340000;
extern float DEG_45_TriFileIO;

void init_DEG_45_TriFileIO()
{
	DEG_45_TriFileIO = real_42340000 * DEG_1_TriFileIO;
}

// @f4 0x142b51140  bscore/bscoremath.h:45
extern float DEG_1_TriFileIO;
extern float real_40a00000;
extern float DEG_5_TriFileIO;

void init_DEG_5_TriFileIO()
{
	DEG_5_TriFileIO = real_40a00000 * DEG_1_TriFileIO;
}

// @f4 0x142b51160  bscore/bscoremath.h:50
extern float DEG_1_TriFileIO;
extern float real_42700000;
extern float DEG_60_TriFileIO;

void init_DEG_60_TriFileIO()
{
	DEG_60_TriFileIO = real_42700000 * DEG_1_TriFileIO;
}

// @f4 0x142b51180  bscore/bscoremath.h:51
extern float DEG_1_TriFileIO;
extern float real_42960000;
extern float DEG_75_TriFileIO;

void init_DEG_75_TriFileIO()
{
	DEG_75_TriFileIO = real_42960000 * DEG_1_TriFileIO;
}

// @f4 0x142b511a0  bscore/bscoremath.h:52
extern float DEG_1_TriFileIO;
extern float real_42b40000;
extern float DEG_90_TriFileIO;

void init_DEG_90_TriFileIO()
{
	DEG_90_TriFileIO = real_42b40000 * DEG_1_TriFileIO;
}

// @f4 0x142c0bee0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_TriFileIO()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c0bef0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_TriFileIO()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c0bf00
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_TriFileIO()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
