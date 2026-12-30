// Functions of gamebryo/corelibs/nimain/BSGeometrySegmentData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <float.h>
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/NiBinaryStream.h"

// @f4 0x141b9a670  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1181
namespace ns_BSGeometrySegmentFlagData_SetSegmentBoneName {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
private:
    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(K key) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
};


template <class E>
struct BSTScatterTableHeapAllocator
{
    uintptr_t allocationState;
    E* pTable;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef H hasher;
    typedef A allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

    struct AlwaysMatchExtractValueFunctor
    {
        value_type* pOut;
    };
    struct NoOpPreviousValueFunctor
    {
    };

    unsigned int tableState;
    unsigned int capacity;
    unsigned int free;
    unsigned int lastFree;
    entry_type* sentinel;

    template <class F>
    bool ConditionalRemoveAt(entry_type* table, unsigned int hash, const key_type& key, F& functor);
    template <class F>
    bool SetAt(entry_type* table, unsigned int hash, const key_type& key, const value_type& value, F& functor);
};

template <class Traits>
struct BSTScatterTableBase : BSTScatterTableKernel<Traits>, Traits::allocator_type
{
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

    __forceinline bool Remove(const key_type& key, value_type& out, key_type hashInput)
    {
        typename Traits::hasher hashKey;
        const unsigned int hash = hashKey(hashInput);
        typename kernel_type::AlwaysMatchExtractValueFunctor functor;
        functor.pOut = &out;
        return this->ConditionalRemoveAt(this->pTable, hash, key, functor);
    }
    __forceinline void Insert(const key_type& key, const value_type& value, key_type hashInput)
    {
        typename Traits::hasher hashKey;
        const unsigned int hash = hashKey(hashInput);
        typename kernel_type::NoOpPreviousValueFunctor functor;
        while (!kernel_type::SetAt(this->pTable, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

typedef BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage> SegEntry;
typedef BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SegEntry>, 8> SegTraits;

struct SegmentHashMap
{
    uintptr_t mapState;
    BSTScatterTableBase<SegTraits> table;
};

class BSGeometrySegmentFlagData
{
public:
    SegmentHashMap SegmentDeltas;
    BSFixedString BaseBoneName;
    void SetSegmentBoneName(unsigned int aSegmentID, const BSFixedString& arBoneName);
};

// src: PC_PDB_2019 0x141b9a670
void BSGeometrySegmentFlagData::SetSegmentBoneName(unsigned int aSegmentID, const BSFixedString& arBoneName)
{
    const unsigned int hashInput = aSegmentID;
    BSFixedString mappedBoneName;
    if (arBoneName == BaseBoneName)
        SegmentDeltas.table.Remove(aSegmentID, mappedBoneName, hashInput);
    else
        SegmentDeltas.table.Insert(aSegmentID, arBoneName, hashInput);
}
}   // namespace ns_BSGeometrySegmentFlagData_SetSegmentBoneName

// @f4 0x141b9a770  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1197
namespace ns_BSGeometrySegmentFlagData_GetSegmentBoneName {

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& arCRC, unsigned int auiVal, unsigned int auiSeed);
}

// src: PC_PDB_2019 BSTHashMap
template <class TKey, class TValue>
class BSTScatterTable
{
public:
    struct Entry
    {
        TKey key;
        uint32_t pad04;
        TValue value;
        Entry* next;
    };

    const Entry* GetEntryAt(unsigned int auiHash) const
    {
        if (!pEntries) {
            return 0;
        }
        return &pEntries[auiHash & (uiCapacity - 1)];
    }

    const Entry* FindEntry(const TKey& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        const Entry* pEntry = GetEntryAt(uiHash);
        if (pEntry && pEntry->next) {
            do {
                if (pEntry->key == arKey) {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != pSentinel);
        }
        return pFound;
    }

    bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        const Entry* pFound = FindEntry(arKey);
        bool bFound = (pFound != 0);
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint64_t unk10;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
};

// src: PC_PDB_2019 BSGeometrySegmentFlagData
class BSGeometrySegmentFlagData
{
public:
    const char* GetSegmentBoneName(unsigned int aSegmentID) const;

private:
    BSTScatterTable<unsigned int, BSFixedString> SegmentDeltas;
    BSFixedString BaseBoneName;
};

// src: PC_PDB_2019 0x141b9a770
const char* BSGeometrySegmentFlagData::GetSegmentBoneName(unsigned int aSegmentID) const
{
    const char* pResult = BaseBoneName.QString();
    BSFixedString mappedBoneName;
    if (SegmentDeltas.GetAt(aSegmentID, mappedBoneName)) {
        pResult = mappedBoneName.QString();
    }
    return pResult;
}
}   // namespace ns_BSGeometrySegmentFlagData_GetSegmentBoneName

// @f4 0x141b9aa00  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1286
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSGeometrySegmentFlagData_ReadFromJson {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
namespace Json {
class Value;
}
// The integer constructor takes the destination and a signed default value.
extern void Json_Value_ctor_int(Json::Value *, int);
namespace Json {
class Value {
  union {
    __int64 integer;
    double real;
    void *pointer;
  } value_;
  unsigned type_;
  void *comments_;
  size_t start_, limit_;

public:
  Value(bool);
  Value(int v) { Json_Value_ctor_int(this, v); }
  ~Value();
  bool isMember(const char *) const;
  Value get(const char *, const Value &) const;
  bool asBool() const;
  const char *asCString() const;
  unsigned asUInt() const;
  unsigned size() const;
  const Value &operator[](const char *) const;
  const Value &operator[](unsigned) const;
};
} // namespace Json
extern const char *DeltaBones_JSON_NAME, *DeltaCount_JSON_NAME, *AllSegmentsAreEnabled_JSON_NAME_Legacy,
    *BaseBoneName_JSON_NAME, *BaseCollisionFilter_JSON_NAME_Legacy, *BoneName_JSON_NAME, *BoneDeltaList_JSON_NAME,
    *CollisionFilterDeltas_JSON_NAME_Legacy, *Deltas_JSON_NAME_Legacy;
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC, BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned data, unsigned initial);
}
// SetAt receives the kernel, entry array and previous-value functor by address.
extern bool BSTScatterTableKernel_SetAt_BGSSaveLoadManager(void *, void *, unsigned, const unsigned &,
                          const BSFixedString &, void *);
// Rehash takes the same kernel address as SetAt.
extern void BSTScatterTableBase_Rehash_uint_BSFixedString(void *);
struct DeltaMap {
  void *tableBase;
  struct Kernel {
    struct Entry {
      unsigned key;
      BSFixedString value;
      Entry *next;
      Entry(unsigned index, const BSFixedString &bone, Entry *chain)
          : key(index), value(bone), next(chain) {}
      __forceinline void Create(const unsigned &index,
                                const BSFixedString &bone, Entry *chain) {
        new (this) Entry(index, bone, chain);
      }
    };
    unsigned state, capacity, freeCount, nextFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    __forceinline void Set(const unsigned& key, const BSFixedString& value) {
      SetAt(key, key, value);
    }
    __forceinline void SetFilter(unsigned segment, const char* filter) {
      // Q14: Keep the hash input separate from the key passed by reference.
      const unsigned key = segment;
      SetAt(key, segment, BSFixedString(filter));
    }
    __forceinline void SetAt(const unsigned& key, unsigned hashInput, const BSFixedString& value) {
      unsigned crc;
      BSCRC32::GenerateCRC(crc, hashInput, 0);
      const unsigned hash = crc;
      struct NoOpPreviousValueFunctor {} prev;
      while (!BSTScatterTableKernel_SetAt_BGSSaveLoadManager(this, entries, hash, key, value, &prev))
        BSTScatterTableBase_Rehash_uint_BSFixedString(this);
    }
    __forceinline Entry *FreeEntry(Entry *table, unsigned mask) {
      Entry *freeEntry = 0;
      const unsigned numFree = freeCount;
      if (!numFree)
        return 0;
      while (!freeEntry) {
        nextFree = (nextFree - 1) & mask;
        if (!table[nextFree].next)
          freeEntry = table + nextFree;
      }
      freeCount = numFree - 1;
      return freeEntry;
    }
    __forceinline bool Put(Entry *table, unsigned hash, const unsigned &key,
                           const BSFixedString &value) {
      if (!table)
        return false;
      unsigned mask = capacity - 1;
      Entry *slot = table + (hash & mask);
      if (!slot->next) {
        slot->Create(key, value, sentinel);
        --freeCount;
        return true;
      }
      Entry *it = slot;
      do {
        if (it->key == key) {
          it->value = value;
          return true;
        }
        it = it->next;
      } while (it != sentinel);
      Entry *freeEntry = FreeEntry(table, capacity - 1);
      if (!freeEntry)
        return false;
      unsigned previousHash;
      BSCRC32::GenerateCRC(previousHash, slot->key, 0);
      Entry *home = table + (previousHash & (capacity - 1));
      if (slot == home) {
        freeEntry->Create(key, value, slot->next);
        slot->next = freeEntry;
      } else {
        while (home->next != slot)
          home = home->next;
        memcpy_s(freeEntry, sizeof(Entry), slot, sizeof(Entry));
        home->next = freeEntry;
        slot->Create(key, value, sentinel);
      }
      return true;
    }
    __forceinline void SetBone(unsigned key, const BSFixedString &value) {
      unsigned crc;
      BSCRC32::GenerateCRC(crc, key, 0);
      const unsigned hash = crc;
      while (!Put(entries, hash, key, value))
        BSTScatterTableBase_Rehash_uint_BSFixedString(this);
    }
  } kernel;
};
class BSGeometrySegmentFlagData {
  DeltaMap SegmentDeltas;
  BSFixedString BaseBoneName;

public:
  void ReadFromJson(const Json::Value &arData);
};
// src: PC_PDB_2019 0x141b9aa00
void BSGeometrySegmentFlagData::ReadFromJson(const Json::Value &arData) {
  bool allEnabled = false;
  if (arData.isMember(AllSegmentsAreEnabled_JSON_NAME_Legacy)) {
    allEnabled = arData.get(AllSegmentsAreEnabled_JSON_NAME_Legacy, true).asBool();
    BaseBoneName = allEnabled ? BSGeometrySegmentFlagData_SegmentBoneDefaultC : BSGeometrySegmentFlagData_SegmentBoneDisabledC;
  } else if (arData.isMember(BaseCollisionFilter_JSON_NAME_Legacy)) {
    char filterAsString[5];
    BSsprintf_char_uint64(filterAsString, sizeof(filterAsString), "*%u",
                  arData[BaseCollisionFilter_JSON_NAME_Legacy].asUInt());
    BaseBoneName = filterAsString;
  } else if (arData.isMember(BaseBoneName_JSON_NAME)) {
    BaseBoneName = arData.get(BaseBoneName_JSON_NAME, true).asCString();
  }
  unsigned count = arData.get(DeltaCount_JSON_NAME, 0).asUInt();
  if (!count)
    return;
  if (arData.isMember(Deltas_JSON_NAME_Legacy)) {
    Json::Value deltas = arData.get(Deltas_JSON_NAME_Legacy, 0);
    for (unsigned i = 0; i < count; ++i)
      SegmentDeltas.kernel.Set(deltas[i].asUInt(),
                               allEnabled ? BSGeometrySegmentFlagData_SegmentBoneDisabledC : BSGeometrySegmentFlagData_SegmentBoneDefaultC);
  } else if (arData.isMember(CollisionFilterDeltas_JSON_NAME_Legacy)) {
    Json::Value deltas = arData.get(CollisionFilterDeltas_JSON_NAME_Legacy, 0);
    for (unsigned i = 0; i < count; ++i) {
      unsigned filter = deltas[i].asUInt();
      char filterAsString[5];
      BSsprintf_char_uint64(filterAsString, sizeof(filterAsString), "*%u",
                    filter >> 24);
      SegmentDeltas.kernel.SetFilter(filter & 0xffffff, filterAsString);
    }
  } else if (arData.isMember(DeltaBones_JSON_NAME)) {
    Json::Value deltas = arData.get(DeltaBones_JSON_NAME, 0);
    // The first pass visits every index list even though the sum is unused.
    unsigned total = 0;
    for (unsigned i = 0; i < count; ++i)
      total += deltas[i][BoneDeltaList_JSON_NAME].size();
    for (unsigned i = 0; i < count; ++i) {
      const Json::Value &bone = deltas[i];
      const Json::Value &indices = bone[BoneDeltaList_JSON_NAME];
      unsigned length = indices.size();
      for (unsigned j = 0; j < length; ++j) {
        BSFixedString name(bone[BoneName_JSON_NAME].asCString());
        if (BaseBoneName.pData != name.pData)
          SegmentDeltas.kernel.SetBone(indices[j].asUInt(), name);
      }
    }
  }
}
}   // namespace ns_BSGeometrySegmentFlagData_ReadFromJson
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141b9b3c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1602
namespace ns_BSGeometrySegmentSharedData_LoadBinary {
class NiStream {
public:
  virtual ~NiStream();
  unsigned uiUserVersion;
  char streamState[0x398 - 12];
  NiBinaryStream *m_pkIstr;
  template <class T> void Read(T *dest, unsigned n) { m_pkIstr->Read(dest, n * sizeof(T)); }
  template <class T> void Read(T &dest) { m_pkIstr->Read(&dest, sizeof(T)); }
};
class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted {
public:
  struct PerSegmentSharedData {
    unsigned uiUserIndex, uiBoneID;
    float fValidCutOffsets[8];
  };
  BSFixedString SSFFileName;
  unsigned uiNumSegments, uiTotalNumSegments;
  unsigned *pSegmentStarts;
  PerSegmentSharedData *pPerSegmentSharedData;
  void LoadBinary(NiStream &);
};

// src: PC_PDB_2019 0x141b9b3c0
void BSGeometrySegmentSharedData::LoadBinary(NiStream &kStream) {
  PerSegmentSharedData *const &segments = pPerSegmentSharedData;
  kStream.Read(uiNumSegments);
  kStream.Read(uiTotalNumSegments);
  if (kStream.uiUserVersion >= 127) {
    kStream.Read(pSegmentStarts, uiNumSegments);
    for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
      unsigned uiuserIndex, uiBoneID;
      kStream.Read(uiuserIndex);
      kStream.Read(uiBoneID);
      segments[i].uiUserIndex = uiuserIndex;
      segments[i].uiBoneID = uiBoneID;
      unsigned numValidCutOffsets;
      kStream.Read(numValidCutOffsets);
      for (unsigned j = 0; j < numValidCutOffsets; ++j) {
        float fcutoffset;
        kStream.Read(fcutoffset);
        segments[i].fValidCutOffsets[j] = fcutoffset;
      }
    }
  } else if (kStream.uiUserVersion >= 116) {
    kStream.Read(pSegmentStarts, uiNumSegments);
    for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
      unsigned uiuserIndex, uiBoneID;
      kStream.Read(uiuserIndex);
      kStream.Read(uiBoneID);
      pPerSegmentSharedData[i].uiUserIndex = uiuserIndex;
      pPerSegmentSharedData[i].uiBoneID = uiBoneID;
      for (unsigned j = 0; j < 8; ++j)
        pPerSegmentSharedData[i].fValidCutOffsets[j] = FLT_MAX;
    }
  } else {
    for (unsigned i = 0; i < uiNumSegments; ++i) {
      float fdirX, fdirY, fdirZ, fposX, fposY, fposZ;
      kStream.Read(pSegmentStarts[i]);
      kStream.Read(fdirX);
      kStream.Read(fdirY);
      kStream.Read(fdirZ);
      kStream.Read(fposX);
      kStream.Read(fposY);
      kStream.Read(fposZ);
    }
    if (kStream.uiUserVersion >= 114) {
      for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
        unsigned uiuserIndex;
        float frangeStart, frangeEnd;
        kStream.Read(uiuserIndex);
        kStream.Read(frangeStart);
        kStream.Read(frangeEnd);
        pPerSegmentSharedData[i].uiUserIndex = uiuserIndex;
        pPerSegmentSharedData[i].uiBoneID = ~0u;
      }
    } else {
      for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
        float frangeStart, frangeEnd;
        kStream.Read(frangeStart);
        kStream.Read(frangeEnd);
      }
      for (unsigned i = 0; i < uiNumSegments; ++i) {
        const unsigned first = pSegmentStarts[i];
        unsigned start = first + 1;
        unsigned end = i < uiNumSegments - 1 ? pSegmentStarts[i + 1] : uiTotalNumSegments;
        pPerSegmentSharedData[first].uiUserIndex = i;
        pPerSegmentSharedData[first].uiBoneID = ~0u;
        for (unsigned j = start; j < end; ++j) {
          pPerSegmentSharedData[j].uiUserIndex = j - start;
          pPerSegmentSharedData[j].uiBoneID = ~0u;
        }
      }
    }
  }
  if (kStream.uiUserVersion >= 130) {
    unsigned short nameLength = 0;
    kStream.Read(nameLength);
    if (nameLength) {
      MemoryManager::AutoScrapBuffer buf(nameLength + 1, 8);
      char *name = static_cast<char *>(buf.pPtr);
      kStream.Read(name, nameLength);
      name[nameLength] = 0;
      SSFFileName << name;
    }
  }
}
}   // namespace ns_BSGeometrySegmentSharedData_LoadBinary

// @f4 0x141b9bce0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:361
namespace ns_BSGeometrySegmentData_LoadBinary {
// src: PC_PDB_2019 0x141b9bce0
class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    template<class T> void Read(T& value)
    {
        absoluteCurrentPos += DoRead(&value, sizeof(value));
    }

    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    unsigned char remaining[0x358];
};


extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t, unsigned int, bool);
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct HeapObject
{
    static void* operator new(size_t bytes) { return MemoryManager::GetSingleton()->Allocate(bytes, 0, false); }
    static void* operator new[](size_t bytes) { return MemoryManager::GetSingleton()->Allocate(bytes, 0, false); }
    static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    static void operator delete[](void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
};
class BSGeometrySegmentSharedData : public HeapObject
{
public:
    BSGeometrySegmentSharedData(unsigned int, unsigned int);
    ~BSGeometrySegmentSharedData();
    void LoadBinary(NiStream&);
    long refCount;
    unsigned char data[20];
    unsigned int* segmentMap;
    unsigned char remaining[72];
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer
{
public:
    void operator=(T* next)
    {
        T* old = ptr;
        if (next != old)
        {
            if (next) _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
private:
    T* ptr;
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void LoadBinary(NiStream&);
    void NiObject_LoadBinary(NiStream&);
    unsigned int refCount;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment : public HeapObject
    {
        unsigned int startIndex, numPrimitives, mappingIndex, childCount;
        unsigned char status;
        Segment() : startIndex(0), numPrimitives(0), mappingIndex(~0u), childCount(0), status(0) {}
    };
    struct DrawData : public HeapObject { unsigned int startIndex, numPrimitives; };
    void LoadBinary(NiStream& kStream);
    BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws, uiNumSegments, uiTotalNumSegments, uiTotalNumPrimitives, uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;
};

static_assert(sizeof(BSGeometrySegmentData) == 64, "segment data layout");
static_assert(sizeof(BSGeometrySegmentSharedData) == 104, "shared data layout");
static_assert(sizeof(BSGeometrySegmentData::Segment) == 20, "segment layout");
static_assert(sizeof(BSGeometrySegmentData::DrawData) == 8, "draw range layout");

void BSGeometrySegmentData::LoadBinary(NiStream& kStream)
{
    delete[] pSegments;
    delete[] pSegmentDrawData;
    pSegments = 0;
    pSegmentDrawData = 0;
    NiObject::NiObject_LoadBinary(kStream);
    if (kStream.m_BSStreamHeader.version >= 111)
    {
        kStream.m_pkIstr->Read(uiTotalNumPrimitives);
        kStream.m_pkIstr->Read(uiNumSegments);
        kStream.m_pkIstr->Read(uiTotalNumSegments);
        pSegments = new Segment[uiTotalNumSegments];
        for (unsigned int i = 0; i < uiTotalNumSegments; ++i)
        {
            Segment& segment = pSegments[i];
            kStream.m_pkIstr->Read(segment.startIndex);
            kStream.m_pkIstr->Read(segment.numPrimitives);
            kStream.m_pkIstr->Read(segment.mappingIndex);
            kStream.m_pkIstr->Read(segment.childCount);
            segment.status = 1;
        }
        if (uiNumSegments != uiTotalNumSegments)
        {
            spSharedData = new BSGeometrySegmentSharedData(uiNumSegments, uiTotalNumSegments);
            spSharedData->LoadBinary(kStream);
        }
    }
    else
    {
        kStream.m_pkIstr->Read(uiTotalNumPrimitives);
        kStream.m_pkIstr->Read(uiNumSegments);
        uiTotalNumSegments = uiNumSegments;
        pSegments = new Segment[uiNumSegments];
        for (unsigned int i = 0; i < uiNumSegments; ++i)
        {
            bool bjunk;
            kStream.m_pkIstr->Read(bjunk);
            kStream.m_pkIstr->Read(pSegments[i].startIndex);
            kStream.m_pkIstr->Read(pSegments[i].numPrimitives);
            pSegments[i].status = 1;
            pSegments[i].childCount = 0;
            pSegments[i].mappingIndex = ~0u;
            if (!pSegments[i].numPrimitives)
                pSegments[i].startIndex = 0;
        }
    }
    if (uiTotalNumSegments)
    {
        pSegmentDrawData = new DrawData[uiTotalNumSegments];
        memset(pSegmentDrawData, 0, sizeof(DrawData) * uiTotalNumSegments);
        uiNumDraws = 0;
    }
    if (kStream.m_BSStreamHeader.version <= 126)
    {
        uiTotalNumPrimitives = 0;
        for (unsigned int i = 0; i < uiNumSegments; ++i)
        {
            unsigned int index = spSharedData ? spSharedData->segmentMap[i] : i;
            uiTotalNumPrimitives += pSegments[index].numPrimitives;
        }
    }
    bSegmentsChanged = true;
}
}   // namespace ns_BSGeometrySegmentData_LoadBinary

// @f4 0x141b9c3e0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:20
namespace ns_BSGeometrySegmentData_CreateObject {
// BSGeometrySegmentData_CreateObject: creates a BSGeometrySegmentData on the default heap under memory
// context 0x3b, then initialises it.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSlot
{
	explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);

class SegmentDataBase_NiObject_ctor
{
public:
	SegmentDataBase_NiObject_ctor();
	virtual ~SegmentDataBase_NiObject_ctor();

	uint32_t refCount;
};

class BSGeometrySegmentSharedData;
class BSGeometrySegmentData : public SegmentDataBase_NiObject_ctor
{
public:
	BSGeometrySegmentData() : segments(0) {}
	void Reset() { subSegments = 0; extra = 0; count = 0; Init(0, 0); }
	virtual ~BSGeometrySegmentData();

	void Init(uint32_t a, uint32_t b);

	BSGeometrySegmentSharedData* segments;
	void* subSegments;
	void* extra;
	uint8_t pad28[0x10];
	uint32_t count;
};

BSGeometrySegmentData* BSGeometrySegmentData_CreateObject()
{
	ContextSlot context(0x3b);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(BSGeometrySegmentData), 0, false);
	if (memory) {
		BSGeometrySegmentData* data = new (memory) BSGeometrySegmentData;
		data->Reset();
		context.Restore();
		return data;
	}
	context.Restore();
	return 0;
}
}   // namespace ns_BSGeometrySegmentData_CreateObject
