// Functions of gamebryo/corelibs/nimain/BSGeometrySegmentData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <cstdint>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <float.h>
#include "NiObject.h"
#include <stddef.h>
#include <string.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NiBinaryStream.h"
#include "shared/RefCountedBlock.h"
#include "shared/VirtualObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSGeometrySegmentSharedData.h"
#include "types/ScrapHeap.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x141b9a610  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1155
namespace ns_BSGeometrySegmentFlagData_EnableAll {
extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDefaultC[];
extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
extern "C" void BSFixedString_operator_assign(__int64, __int64);
extern "C" __declspec(noalias) void BSTScatterTableBase_ConditionalRemoveImpl_lambda_41e01226(__int64, __int64);
extern "C" __declspec(noalias) void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2(__int64, __int64);

static __forceinline void Help_1(__int64& v1019, __int64& v1003, __int64& v1020, __int64& v_lh0)
{
    v1019 = (__int64)(v1003 + (__int64)8);
    v1020 = (__int64)((__int64)&v_lh0);
}

void BSGeometrySegmentFlagData_EnableAll(__int64 self)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1019;

    __int64 v1022;
    __int64 v1023;
    __int64 v_lh0;
    v1002 = (__int64)((__int64)(*(__int64*)BSGeometrySegmentFlagData_SegmentBoneDisabledC));
    v1003 = (__int64)((__int64)(self));
    v1004 = (__int64)((__int64)(self) + (__int64)48);
    __int64 v1020;
    if ((__int64)*(__int64*)((char*)(v1004)) == v1002) {
        v1005 = (__int64)((__int64)BSGeometrySegmentFlagData_SegmentBoneDefaultC);
        BSFixedString_operator_assign((__int64)(v1004), (__int64)(v1005));
        Help_1(v1019, v1003, v1020, v_lh0);
        BSTScatterTableBase_ConditionalRemoveImpl_lambda_41e01226((__int64)(v1019), (__int64)(v1020));
        return;
    } else {
      v1022 = (__int64)(v1003 + (__int64)8);
      v1023 = (__int64)((__int64)&v_lh0);
      BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2((__int64)(v1022), (__int64)(v1023));
      return;
    }
}
}   // namespace ns_BSGeometrySegmentFlagData_EnableAll

// @f4 0x141b9a840  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1210
namespace ns_BSGeometrySegmentFlagData_GetAllSegmentsAreEnabled {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pString == arRHS.pString; }
    bool operator!=(const BSFixedString& arRHS) const { return pString != arRHS.pString; }
    const char* pString;
};
// A static BSFixedString (unnamed in the symbol map; the same one the segment functors compare against).
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// The GetAllSegmentsAreEnabled lambda (captures the result by reference): stop at the first disabled segment.
struct FindDisabledSegmentFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, const BSFixedString& arName) const
    {
        if (arName == BSGeometrySegmentFlagData_SegmentBoneDisabledC)
            rbResult = false;
        return rbResult ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& rbResult;
};

class BSGeometrySegmentFlagData
{
public:
    bool GetAllSegmentsAreEnabled() const;

    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> SegmentDeltas;
    BSFixedString BaseBoneName;
};

// src: PC_PDB_2019 0x141b9a840
bool BSGeometrySegmentFlagData::GetAllSegmentsAreEnabled() const
{
    bool bResult = BaseBoneName != BSGeometrySegmentFlagData_SegmentBoneDisabledC;
    if (bResult)
    {
        FindDisabledSegmentFunctor kFunctor = {bResult};
        SegmentDeltas.ForEachImpl(kFunctor);
    }
    return bResult;
}
}   // namespace ns_BSGeometrySegmentFlagData_GetAllSegmentsAreEnabled

// @f4 0x141b9a900  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1228
namespace ns_BSGeometrySegmentFlagData_ApplyTo {

class BSGeometrySegmentData {
public:
    struct Segment {
        unsigned int startIndex;
        unsigned int triangleCount;
        unsigned int mapping;
        unsigned int childCount;
        unsigned char disableCount;
    };
    char niObjectStorage[16];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    struct DrawData;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws, uiNumSegments, uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives, uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;

    void UpdateDrawData();
};

struct SegmentDeltaMap {
    char prefix[8];
    char table[40];
};

class BSGeometrySegmentFlagData {
public:
    SegmentDeltaMap SegmentDeltas;
    BSFixedString BaseBoneName;
    void ApplyTo(BSGeometrySegmentData& arData) const;
};

struct SegmentVisitor { BSGeometrySegmentData& data; };
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e(const void*, const SegmentVisitor&);
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_19397571(const void*, const SegmentVisitor&);
extern "C" BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

// src: PC_PDB_2019 0x141b9a900
void BSGeometrySegmentFlagData::ApplyTo(BSGeometrySegmentData& arData) const
{
    if (BaseBoneName.pData != BSGeometrySegmentFlagData_SegmentBoneDisabledC.pData) {
        for (unsigned i = 0; i < arData.uiTotalNumSegments; ++i) {
            BSGeometrySegmentData::Segment& s = arData.pSegments[i];
            if (s.disableCount >= 1) {
                s.disableCount = 0;
                arData.bSegmentsChanged = true;
            }
        }
        SegmentVisitor visitor = { arData };
        BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e(SegmentDeltas.table, visitor);
    } else {
        for (unsigned i = 0; i < arData.uiTotalNumSegments; ++i) {
            BSGeometrySegmentData::Segment& s = arData.pSegments[i];
            const unsigned char previousCount = s.disableCount;
            if (previousCount == 0) {
                const unsigned char nextCount = s.disableCount + 1;
                s.disableCount = nextCount;
                if (s.disableCount > 0)
                    arData.bSegmentsChanged = true;

            }
        }
        SegmentVisitor visitor = { arData };
        BSTScatterTableBase_ForEachImpl_lambda_19397571(SegmentDeltas.table, visitor);
    }
    arData.UpdateDrawData();
}
}   // namespace ns_BSGeometrySegmentFlagData_ApplyTo

// @f4 0x141b9a9c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1262
namespace ns_BSGeometrySegmentFlagData_operator_assign {
void BSFixedString_operator_assign(unsigned __int64, unsigned __int64);
void BSTHashMapBase_CopyTo_uint_BSFixedString(unsigned __int64, unsigned __int64);

unsigned __int64 BSGeometrySegmentFlagData_operator_assign(unsigned __int64 auiArg0, unsigned __int64 arOther)
{
	BSFixedString_operator_assign(auiArg0 + 0x30, arOther + 0x30);
	BSTHashMapBase_CopyTo_uint_BSFixedString(arOther, auiArg0);
	return auiArg0;
}
}   // namespace ns_BSGeometrySegmentFlagData_operator_assign

// @f4 0x141b9bbb0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:21
namespace ns_BSGeometrySegmentData_CreateClone {
extern "C" {
void MemoryManager_UpdateInitState(void* a, void* b);
void* MemoryManager_Allocate(void* pool, uint32_t size, uint32_t arg3, uint32_t arg4);
void NiObject_ctor(void* obj);
void BSGeometrySegmentData_Init(void* obj, uint32_t a, uint32_t b);
void NiObject_CopyMembers(void* self, void* obj, void* arg);
void BSGeometrySegmentData_CopyFrom(void* obj, void* self);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char BSGeometrySegmentData_vftable;
__declspec(thread) extern int etMemContextS;
}

class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData {
    void* vptr;
    char pad08[8];
    BSGeometrySegmentSharedData* spSharedData_pPtr;
    void* pSegments;
    void* pSegmentDrawData;
    char pad28[0x10];
    uint32_t uiSegToZeroMap;
};

// Saves the thread-local state slot on entry and restores it on exit.
struct StateGuard {
    int saved;
    StateGuard() : saved(etMemContextS) { etMemContextS = 0x3b; }
    ~StateGuard() { etMemContextS = saved; }
};

void* BSGeometrySegmentData_CreateClone(BSGeometrySegmentData* self, void* kCloning)
{
    StateGuard guard;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSGeometrySegmentData* other =
        (BSGeometrySegmentData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, 0);
    if (other) {
        NiObject_ctor(other);
        other->vptr = &BSGeometrySegmentData_vftable;
        memset(&other->spSharedData_pPtr, 0, sizeof(other->spSharedData_pPtr));
        other->pSegments = nullptr;
        other->pSegmentDrawData = nullptr;
        other->uiSegToZeroMap = 0;
        BSGeometrySegmentData_Init(other, 0, 0);
    } else {
        other = nullptr;
    }

    NiObject_CopyMembers(self, other, kCloning);
    BSGeometrySegmentData_CopyFrom(other, self);
    return other;
}
}   // namespace ns_BSGeometrySegmentData_CreateClone

// @f4 0x141b9bcb0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:758
namespace ns_BSGeometrySegmentData_CopyMembers {
void NiObject_CopyMembers(void*, void*);
void BSGeometrySegmentData_CopyFrom(void*, void*);

void BSGeometrySegmentData_CopyMembers(void* apArg1, void* pkDest)
{
    NiObject_CopyMembers(apArg1, pkDest);
    BSGeometrySegmentData_CopyFrom(pkDest, apArg1);
}
}   // namespace ns_BSGeometrySegmentData_CopyMembers

// @f4 0x141b9c240  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:587
void NiObject_LinkObject();

void BSGeometrySegmentData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141b9c250  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:597
void NiObject_RegisterStreamables();

void BSGeometrySegmentData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141b9c260  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:604
namespace ns_BSGeometrySegmentData_SaveBinary {
// BSGeometrySegmentData_SaveBinary: 357 bytes, BSGeometrySegmentData, virtual function slot 30.
// Real name (PC_PDB_2019): BSGeometrySegmentData::SaveBinary
// src: PC_PDB_2019 0x141b9c260

class NiStream;

// The byte sink a NiStream writes through. The game calls its Write virtual at
// vtable offset 0x30 and accumulates the returned byte count in a 64-bit field
// at +0x8.
struct NiBinaryStream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual uint64_t Write(const void* pvData, uint32_t uiSize);  // +0x30

    uint64_t m_uiBytesWritten;  // +0x8
};

class NiStream {
public:
    uint8_t m_unknown000[0x3a0];
    NiBinaryStream* m_pkWriter;  // +0x3a0
};

// One saved segment. The runtime size of the array elements is 0x14.
struct Segment {
    uint32_t m_uiStartIndex;     // +0x00
    uint32_t m_uiNumPrimitives;  // +0x04
    uint32_t m_uiStartVertex;    // +0x08
    uint32_t m_uiNumVertices;    // +0x0c
    uint32_t m_uiUnk10;          // +0x10
};

struct BSGeometrySegmentSharedData;

class NiObject {
public:
    virtual void SaveBinary(NiStream& kStream);
};

class BSGeometrySegmentData : public NiObject {
public:
    virtual void SaveBinary(NiStream& kStream);

private:
    void RemoveEmptySubSegments();

    uint8_t m_unknown008[8];                      // +0x08
    BSGeometrySegmentSharedData* m_pkShared;      // +0x10
    Segment* m_pkSegments;              // +0x18
    uint8_t m_unknown020[0x0c];                   // +0x20
    uint32_t m_uiUnk2C;                           // +0x2c
    uint32_t m_uiSegmentCount;                    // +0x30
    uint32_t m_uiUnk34;                           // +0x34
};

struct BSGeometrySegmentSharedData {
    void SaveBinary(NiStream& kStream);
};

void BSGeometrySegmentData::SaveBinary(NiStream& kStream) {
    RemoveEmptySubSegments();
    NiObject::SaveBinary(kStream);

    {
        NiBinaryStream* pWriter = kStream.m_pkWriter;
        pWriter->m_uiBytesWritten += pWriter->Write(&m_uiUnk34, 4);
    }
    {
        NiBinaryStream* pWriter = kStream.m_pkWriter;
        pWriter->m_uiBytesWritten += pWriter->Write(&m_uiUnk2C, 4);
    }
    {
        NiBinaryStream* pWriter = kStream.m_pkWriter;
        pWriter->m_uiBytesWritten += pWriter->Write(&m_uiSegmentCount, 4);
    }

    for (uint32_t i = 0; i < m_uiSegmentCount; ++i) {
        Segment* pSegment = &m_pkSegments[i];
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiStartIndex, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiNumPrimitives, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiStartVertex, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiNumVertices, 4);
        }
    }

    if (m_pkShared)
        m_pkShared->SaveBinary(kStream);
}
}   // namespace ns_BSGeometrySegmentData_SaveBinary

// @f4 0x141b9c3d0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:686
void NiObject_IsEqual();

void BSGeometrySegmentData_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x141b9c4b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:55
namespace ns_BSGeometrySegmentData_ctor {
// BSGeometrySegmentData vtable.  src: RTTI (??_7BSGeometrySegmentData@@6B@)
extern "C" char BSGeometrySegmentData_vftable[];

// The base constructor.  src: traced callee
extern "C" void NiObject_ctor(void* p);

// The segment initialiser.  src: traced callee
extern "C" void BSGeometrySegmentData_Init(void* p, int a2, int a3);

// The geometry segment data.  src: RTTI (BSGeometrySegmentData)
struct BSGeometrySegmentData {
    void* m_pVTable;       // +0x00
    uint8_t m_pad008[8];
    uint64_t m_uField10;   // +0x10
    uint64_t m_uField18;   // +0x18
    uint64_t m_uField20;   // +0x20
    uint8_t m_pad028[0x10];
    uint32_t m_uField38;   // +0x38
};

// Constructs the geometry segment data.  src: RTTI (BSGeometrySegmentData)
BSGeometrySegmentData* BSGeometrySegmentData_ctor(BSGeometrySegmentData* self)
{
    NiObject_ctor(self);
    self->m_pVTable = BSGeometrySegmentData_vftable;

    uint64_t* pField10 = &self->m_uField10;
    *pField10 = 0;
    self->m_uField18 = 0;
    self->m_uField20 = 0;
    self->m_uField38 = 0;

    BSGeometrySegmentData_Init(self, 0, 0);
    return self;
}
}   // namespace ns_BSGeometrySegmentData_ctor

// @f4 0x141b9c500  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:35
namespace ns_BSGeometrySegmentData_ctor_BSTSmartPointer {
extern "C" void NiObject_ctor(void* self);
extern "C" void BSGeometrySegmentData_Init(void* self, uint32_t a, uint32_t b);
extern "C" void BSGeometrySegmentSharedData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSGeometrySegmentData_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData {
    void* vftable;
    uint8_t unk08[8];
    void* spSharedData;
    void* pSegments;
    void* pSegmentDrawData;
    uint8_t unk28[0x10];
    uint32_t uiSegToZeroMap;
};

extern "C" BSGeometrySegmentData* BSGeometrySegmentData_ctor_BSTSmartPointer(BSGeometrySegmentData* self, uint32_t auiNumSegments, uint32_t auiTotalPrimitives, void** aspSharedData)
{
    NiObject_ctor(self);
    self->vftable = &BSGeometrySegmentData_vftable;
    void* p = *aspSharedData;
    self->spSharedData = p;
    RefCounted* q = static_cast<RefCounted*>(*aspSharedData);
    if (q != nullptr) {
        _InterlockedIncrement(&q->refCount);
    }
    self->pSegments = nullptr;
    self->pSegmentDrawData = nullptr;
    self->uiSegToZeroMap = 0;
    BSGeometrySegmentData_Init(self, auiNumSegments, auiTotalPrimitives);
    RefCounted* r = static_cast<RefCounted*>(*aspSharedData);
    if (r != nullptr) {
        if (_InterlockedDecrement(&r->refCount) == 0) {
            BSGeometrySegmentSharedData_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, r, false);
        }
    }
    return self;
}
}   // namespace ns_BSGeometrySegmentData_ctor_BSTSmartPointer

// @f4 0x141b9c5c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:46
namespace ns_BSGeometrySegmentData_ctor_uint {
extern "C" {
void NiObject_ctor(void* obj);
void BSGeometrySegmentData_Init(void* obj, uint32_t a, uint32_t b);
extern char BSGeometrySegmentData_vftable;
}

class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData {
    void* vptr;
    char pad08[8];
    BSGeometrySegmentSharedData* spSharedData_pPtr;
    void* pSegments;
    void* pSegmentDrawData;
    char pad28[0x10];
    uint32_t uiSegToZeroMap;
};

// Constructs a geometry segment record and registers it with the segment table.
BSGeometrySegmentData* BSGeometrySegmentData_ctor_uint(BSGeometrySegmentData* self, uint32_t auiNumSegments, uint32_t auiTotalPrimitives)
{
    NiObject_ctor(self);
    self->vptr = &BSGeometrySegmentData_vftable;
    memset(&self->spSharedData_pPtr, 0, sizeof(self->spSharedData_pPtr));
    self->pSegments = nullptr;
    self->pSegmentDrawData = nullptr;
    self->uiSegToZeroMap = 0;
    BSGeometrySegmentData_Init(self, auiNumSegments, auiTotalPrimitives);
    return self;
}
}   // namespace ns_BSGeometrySegmentData_ctor_uint

// @f4 0x141b9c620  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:144
namespace ns_BSGeometrySegmentData_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state);

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

struct BSGeometrySegmentSharedData
{
    volatile long refCount;
};

void BSGeometrySegmentSharedData_dtor(BSGeometrySegmentSharedData* shared) throw();

// src: RTTI (vtable ??_7BSGeometrySegmentData@@6B@)
class BSGeometrySegmentData : public NiRefObject
{
public:
    virtual ~BSGeometrySegmentData() throw();

    BSGeometrySegmentSharedData* shared;   // 0x10
    void* buffer1;              // 0x18
    void* buffer2;              // 0x20
};

BSGeometrySegmentData::~BSGeometrySegmentData() throw()
{
    Free(buffer1);
    Free(buffer2);
    BSGeometrySegmentSharedData* p = shared;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
    {
        BSGeometrySegmentSharedData_dtor(p);
        Free(p);
    }
}
}   // namespace ns_BSGeometrySegmentData_dtor

// @f4 0x141b9c710  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:114
namespace ns_BSGeometrySegmentData_CopyFrom {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
struct SegmentAllocation {
  static void *operator new[](size_t size) { return GetMemoryManager().Allocate(size,0,false); }
  static void operator delete[](void *ptr) { GetMemoryManager().Deallocate(ptr,false); }
};
struct BSGeometrySegmentSharedData;
extern void *BSTSmartPointer_operator_assign_BSGeometrySegmentData(void *self, const void *aRhs);
class BSGeometrySegmentData {
  struct Segment : SegmentAllocation {
    unsigned start, count, parent, children;
    bool enabled;
    Segment() : start(0), count(0), parent(~0u), children(0), enabled(false) {}
  };
  struct DrawData : SegmentAllocation { unsigned start, count; };
  char niObject[16];
  BSGeometrySegmentSharedData *spSharedData;
  Segment *pSegments;
  DrawData *pSegmentDrawData;
  unsigned uiNumDraws,uiNumSegments,uiTotalNumSegments,uiTotalNumPrimitives,uiSegToZeroMap;
  bool bSegmentsChanged,bIgnoreSegments;
public:
  void CopyFrom(const BSGeometrySegmentData &arOther);
};
// src: PC_PDB_2019 0x141b9c710
void BSGeometrySegmentData::CopyFrom(const BSGeometrySegmentData &arOther) {
  BSTSmartPointer_operator_assign_BSGeometrySegmentData(&spSharedData,&arOther.spSharedData);
  if (arOther.uiTotalNumSegments != uiTotalNumSegments || arOther.uiNumSegments != uiNumSegments) {
    delete[] pSegments;
    delete[] pSegmentDrawData;
    pSegments=0;
    pSegmentDrawData=0;
    uiNumSegments=arOther.uiNumSegments;
    uiTotalNumSegments=arOther.uiTotalNumSegments;
    if (uiTotalNumSegments) {
      pSegments=new Segment[uiTotalNumSegments];
      pSegmentDrawData=new DrawData[uiTotalNumSegments];
    }
  }
  for (unsigned i=0;i<uiTotalNumSegments;++i)
    pSegments[i]=arOther.pSegments[i];
  uiTotalNumPrimitives=arOther.uiTotalNumPrimitives;
  bIgnoreSegments=arOther.bIgnoreSegments;
  memset(pSegmentDrawData,0,sizeof(DrawData)*uiTotalNumSegments);
  uiNumDraws=0;
  bSegmentsChanged=true;
}
}   // namespace ns_BSGeometrySegmentData_CopyFrom

// @f4 0x141b9c940  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:872
namespace ns_BSGeometrySegmentData_AdjustSegmentData {
struct Segment {
    unsigned firstIndex, triangles, parent, children, flags;
    void clear() {
        firstIndex = 0;
        triangles = 0;
    }
};

struct BSGeometrySegmentSharedData {
    void *metadata[3];
    unsigned *pSegmentStarts;
};

struct BSGeometrySegmentData {
    void *vtable;
    unsigned references;
    BSGeometrySegmentSharedData *map;
    Segment *segments;
    void *materials;
    unsigned capacity, segmentCount, totalCount, materialCount, defaultSegment;
    bool dirty;

    unsigned locate(unsigned segment, unsigned child = 0xff) const {
        segment = segment == defaultSegment ? 0u : segment;
        unsigned index = ~0u;
        if (segment < segmentCount) {
            if (map) {
                unsigned first = map->pSegmentStarts[segment];
                if (child == 0xff)
                    index = first;
                else if (segments[first].children > child)
                    index = (1 + child) + first;
            } else if (child == 0xff)
                index = segment;
        }
        return index;
    }
    void AdjustSegmentData(unsigned segment, unsigned child, unsigned triangles, bool reset);
};

void BSGeometrySegmentData::AdjustSegmentData(unsigned auiSegmentIndex, unsigned auiSubSegmentIndex, unsigned auiNumPrimitives,
                                          bool abDisableAllOtherSegments) {
    bool subsegment = auiSubSegmentIndex != 0xff;
    unsigned selected = locate(auiSegmentIndex, auiSubSegmentIndex);
    Segment &entry = segments[selected];
    unsigned parent = entry.parent;
    if (abDisableAllOtherSegments) {
        entry.firstIndex = 0;
        for (unsigned i = 0; i < totalCount; ++i) {
            Segment &part = segments[i];
            if (i == selected || i == parent) {
                part.firstIndex = 0;
                part.triangles = auiNumPrimitives;
            } else
                part.clear();
        }
        if (entry.children > 0)
            segments[locate(auiSegmentIndex) + 1].triangles = auiNumPrimitives;
    } else {
        unsigned delta = auiNumPrimitives - entry.triangles;
        entry.triangles = auiNumPrimitives;
        unsigned indices = 3 * delta;
        if (parent != ~0u) {
            Segment &owner = segments[parent];
            owner.triangles += delta;
            unsigned end = parent + 1 + owner.children;
            for (unsigned i = selected + 1; i < end; ++i)
                segments[i].clear();
        }
        if (entry.children) {
            unsigned last = entry.firstIndex / 3 + auiNumPrimitives;
            unsigned begin = selected + 1;
            unsigned end = begin + entry.children;
            for (unsigned i = begin; i < end; ++i) {
                Segment &part = segments[i];
                unsigned first = part.firstIndex / 3;
                unsigned stop = first + part.triangles;
                if (first >= last)
                    part.clear();
                else if (stop > last)
                    part.triangles = last - first;
            }
        }
        if (subsegment || auiSegmentIndex < segmentCount - 1) {
            unsigned next = subsegment ? selected + 1 : locate(auiSegmentIndex + 1);
            for (unsigned i = next; i < totalCount; ++i)
                segments[i].firstIndex += indices;
        }
    }
    dirty = true;
}
}   // namespace ns_BSGeometrySegmentData_AdjustSegmentData

// @f4 0x141b9cba0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:693
namespace ns_BSGeometrySegmentData_IsValid {
// Checks that the segment tree of a geometry is consistent: every parent and child index is in range, children
// follow their parent and fit inside it, and the shared sub-index table names only top-level segments.

// One segment of a geometry's index buffer.  src: reasoned name
struct Segment {
    uint32_t uiStartIndex;     // src: reasoned name
    uint32_t numPrimitives;  // src: reasoned name
    uint32_t uiParentArrayIndex;    // src: reasoned name
    uint32_t numChildren;    // src: reasoned name
    uint32_t unk10;
};

// The per-geometry table of top-level segments.  src: reasoned name
struct BSGeometrySegmentSharedData {
    uint64_t unk00;
    uint64_t SSFFileName_pData;
    uint32_t numTopLevelSegments;  // src: reasoned name
    uint32_t numSegments;          // src: reasoned name
    uint32_t* topLevelSegments;    // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class BSGeometrySegmentData {
public:
    enum {
        kNoParent = 0xFFFFFFFF  // src: reasoned name
    };

    bool IsValid() const;

    uint64_t unk00;
    uint64_t unk08;
    BSGeometrySegmentSharedData* sharedData;  // src: reasoned name
    Segment* segments;              // src: reasoned name
    uint64_t pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t numTopLevelSegments;  // src: reasoned name
    uint32_t numSegments;          // src: reasoned name
};

// src: PC_PDB_2019 0x141b9cba0
bool BSGeometrySegmentData::IsValid() const
{
    if (numTopLevelSegments > numSegments) {
        return false;
    }
    if (numTopLevelSegments < numSegments && !sharedData) {
        return false;
    }
    for (uint32_t i = 0; i < numSegments; ++i) {
        const Segment& segment = segments[i];
        if (segment.uiParentArrayIndex != kNoParent) {
            if (segment.uiParentArrayIndex >= numSegments || segment.numChildren != 0) {
                return false;
            }
        }
        if (segment.numChildren >= numSegments) {
            return false;
        }
        if (segment.uiParentArrayIndex != kNoParent) {
            const Segment& parent = segments[segment.uiParentArrayIndex];
            if (parent.numPrimitives < segment.numPrimitives) {
                return false;
            }
            if (segment.numPrimitives != 0 && parent.uiStartIndex > segment.uiStartIndex) {
                return false;
            }
        }
        uint32_t firstChild = i + 1;
        if (segment.numChildren != 0) {
            for (uint32_t child = firstChild; child < firstChild + segment.numChildren; ++child) {
                if (child >= numSegments || segments[child].uiParentArrayIndex != i) {
                    return false;
                }
            }
        }
        if (sharedData) {
            if (sharedData->numTopLevelSegments != numTopLevelSegments || sharedData->numSegments != numSegments) {
                return false;
            }
            for (uint32_t j = 0; j < numTopLevelSegments; ++j) {
                uint32_t index = sharedData->topLevelSegments[j];
                if (index >= numSegments || segments[index].uiParentArrayIndex != kNoParent) {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSGeometrySegmentData_IsValid

// @f4 0x141b9cd00  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:151
struct BSGeometrySegmentData_EnableAllSegments_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t data;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c;
};

extern "C" void BSGeometrySegmentData_EnableAllSegments(BSGeometrySegmentData_EnableAllSegments_Struct* self)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            uint8_t* entry = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(i) * 0x14;
            if (entry[0x10] >= 1) {
                entry[0x10] = 0;
                self->unk3c = 1;
            }
            ++i;
        } while (i < self->count);
    }
}

// @f4 0x141b9cd40  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:164

class BSGeometrySegmentData : public NiObject {
public:
    struct Segment {
        unsigned int startIndex;
        unsigned int numPrimitives;
        unsigned int parentIndex;
        unsigned int childCount;
        unsigned char disableCount;
    };
    struct DrawData;

    void DisableAllSegments();
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

// src: PC_PDB_2019 0x141b9cd40
void BSGeometrySegmentData::DisableAllSegments()
{
    for (unsigned int i = 0; i < uiTotalNumSegments; ++i) {
        unsigned char& count = pSegments[i].disableCount;
        const unsigned char previous = count;
        if (count == 0) {
            ++count;
            if (previous == 0 && count > previous)
                bSegmentsChanged = true;
        }
    }
}

// @f4 0x141b9cd80  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1720
namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBone {
// One hashed name entry in the index table.  src: reasoned name
struct PerSegmentSharedData {
    char pad00[4];
    uint32_t uiBoneID;      // +0x04
    char pad08[0x20];
};

// The per-object index: a name-to-slot map and the entries it names.
// src: reasoned name
struct BSGeometrySegmentSharedData {
    char pad00[0x18];
    uint32_t* pSegmentStarts;       // +0x18
    PerSegmentSharedData* pPerSegmentSharedData;    // +0x20
};

// One object's range of entries: the count sits at 0xC of a 0x14-byte record.
// src: reasoned name
struct Segment {
    char pad00[0xC];
    uint32_t count;        // +0x0C
    uint32_t extra;        // +0x10
};

// The stream object this lookup runs on.  src: reasoned name
struct BSGeometrySegmentData {
    char pad00[0x10];
    BSGeometrySegmentSharedData* spSharedData;      // +0x10
    Segment* pSegments;    // +0x18
    char pad20[0xC];
    uint32_t uiNumSegments;   // +0x2C
    char pad30[8];
    uint32_t uiSegToZeroMap;  // +0x38
    void GetSubSegmentIndicesForBone(uint32_t index, void* argument, void* context);
};

// Returns the name carried by the argument.  src: reasoned name
extern "C" const void* BSFixedString_QString(void* argument);

// Hashes the name into the caller's word.  src: reasoned name
extern "C" uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const void* name, int mode, int seed);

// Allocates the record that receives a matched slot.  src: reasoned name
extern "C" uint32_t* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void* context);

// Looks the argument's name up among the object's entries, from the object's
// starting slot to the end of its range, and records the relative slot in a
// freshly allocated record.  src: reasoned name
void BSGeometrySegmentData::GetSubSegmentIndicesForBone(uint32_t index, void* arBoneName, void* arOutSubSegmentIndices)
{
    const void* name = BSFixedString_QString(arBoneName);
    uint32_t hash;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, name, BSCRC32::FORCE_CASE_LOWER, 0);

    if (index == uiSegToZeroMap)
        index = 0;

    uint32_t slot = 0xFFFFFFFF;
    if (index < uiNumSegments)
        slot = spSharedData ? spSharedData->pSegmentStarts[index] : index;

    uint32_t first = slot + 1;
    uint32_t end = pSegments[slot].count + first;

    for (uint32_t i = first; i < end; ++i)
    {
        if (spSharedData->pPerSegmentSharedData[i].uiBoneID == hash)
        {
            uint32_t* found = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(arOutSubSegmentIndices);
            if (found)
                *found = i - first;
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBone

// @f4 0x141b9ce60  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1743
namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBoneName {
struct Name {
  const char *value;
};
struct SegmentNames {};
const char *BSGeometrySegmentFlagData_GetSegmentBoneName(SegmentNames *, unsigned);
void BSFixedString_ctor_char(Name *, const char *);
void BSFixedString_dtor(Name *);
extern const char *BSGeometrySegmentFlagData_SegmentBoneDefaultC;
struct SegmentMapping {
  char geometry[0x18];
  unsigned *indices;
  void *segmentState;
  SegmentNames names;
};
struct Segment {
  unsigned first, start, flags, count, bone;
};
struct Segments {
  char header[0x10];
  SegmentMapping *mapping;
  Segment *segments;
  char meshState[0xc];
  unsigned count;
  char indexState[8];
  unsigned root;
};
void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);
struct Block {
  unsigned values[32];
  Block *next;
};
struct IndexIter {
  unsigned *position;
  Block *block;
  IndexIter(unsigned *p, Block *b) : position(p), block(b) {}
  IndexIter(const IndexIter &rhs) : position(rhs.position), block(rhs.block) {}
  void next() {
    ++position;
    if (position >= block->values + 32) {
      block = block->next;
      if (block)
        position = block->values;
    }
  }
};
struct IndexList {
  ScrapHeap *heap;
  Block *head, **tailLink, *tail, *freeList;
  unsigned *write, *read;
  unsigned count;
  IndexIter end() const {
    unsigned *p = write;
    if (tail && p >= tail->values + 32 && tail->next)
      p = tail->next->values;
    return IndexIter(p, 0);
  }
  IndexIter begin() const {
    return read == write ? end() : IndexIter(head ? read : 0, head);
  }
};
// src: REASONED, segment-name lookup and unique index collection.
void CollectMatchingSubsegments(Segments *geometry, unsigned aSegmentIndex,
                                const Name &arBoneName, IndexList *arOutSubSegmentIndices,
                                bool aAllowDefaultBipedPart) {
  unsigned index = aSegmentIndex == geometry->root ? 0 : aSegmentIndex;
  unsigned mapped = ~0u;
  if (index < geometry->count)
    mapped = geometry->mapping ? geometry->mapping->indices[index] : index;
  unsigned count = geometry->segments[mapped].count;
  for (unsigned i = 0; i < count; ++i) {
    Name bone;
    BSFixedString_ctor_char(&bone,
                  BSGeometrySegmentFlagData_GetSegmentBoneName(&geometry->mapping->names,
                                ((aSegmentIndex & 255) << 16) | ((i & 255) << 8)));
    if (bone.value == arBoneName.value ||
        (aAllowDefaultBipedPart && bone.value == BSGeometrySegmentFlagData_SegmentBoneDefaultC)) {
      IndexIter it = arOutSubSegmentIndices->begin();
      IndexIter end = arOutSubSegmentIndices->end();
      bool found = false;
      for (; it.position != end.position; it.next())
        if (*it.position == i) {
          found = true;
          break;
        }
      if (!found) {
        if (!arOutSubSegmentIndices->tail || arOutSubSegmentIndices->write == arOutSubSegmentIndices->tail->values + 32) {
          Block *block = arOutSubSegmentIndices->freeList;
          if (block)
            arOutSubSegmentIndices->freeList = block->next;
          else
            block = static_cast<Block *>(
                ScrapHeap_Allocate(arOutSubSegmentIndices->heap, sizeof(Block), 16));
          if (block) {
            block->next = 0;
            *arOutSubSegmentIndices->tailLink = block;
            arOutSubSegmentIndices->tailLink = &block->next;
          } else
            block = 0;
          arOutSubSegmentIndices->tail = block;
          arOutSubSegmentIndices->write = reinterpret_cast<unsigned *>(block);
          if (!arOutSubSegmentIndices->read)
            arOutSubSegmentIndices->read = arOutSubSegmentIndices->write;
        }
        ++arOutSubSegmentIndices->count;
        new (arOutSubSegmentIndices->write++) unsigned(i);
      }
    }
    BSFixedString_dtor(&bone);
  }
}
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBoneName

// @f4 0x141b9d0a0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:769
namespace ns_BSGeometrySegmentData_SetSegmentData {
struct Segment {
    uint32_t value;
    uint32_t length;
    uint32_t unk08;
    uint32_t limit;
    uint32_t unk10;
};

struct BSGeometrySegmentSharedData {
    void* unk00;
    void* SSFFileName;
    void* unk10;
    uint32_t* indices;
};

struct BSGeometrySegmentData {
    void* unk00;
    void* unk08;
    BSGeometrySegmentSharedData* spSharedData;
    Segment* slots;
    void* pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    uint32_t uiTotalNumPrimitives;
    uint32_t uiSegToZeroMap;
    uint8_t bSegmentsChanged;

    void BSGeometrySegmentData_SetSegmentData(uint32_t index, uint32_t part, uint32_t value, uint32_t length);
};

void BSGeometrySegmentData::BSGeometrySegmentData_SetSegmentData(uint32_t auiSegmentIndex, uint32_t auiSubSegmentIndex, uint32_t auiStartIndex, uint32_t auiNumPrimitives)
{
    if (auiSegmentIndex == uiSegToZeroMap)
        auiSegmentIndex = 0;
    uint32_t found = 0xffffffff;
    if (auiSegmentIndex < uiNumSegments) {
        if (spSharedData) {
            uint32_t first = spSharedData->indices[auiSegmentIndex];
            if (auiSubSegmentIndex == 0xff)
                found = first;
            else if (slots[first].limit > auiSubSegmentIndex)
                found = first + auiSubSegmentIndex + 1;
        } else if (auiSubSegmentIndex == 0xff) {
            found = auiSegmentIndex;
        }
    }
    Segment* entry = &slots[found];
    if (auiSubSegmentIndex == 0xff)
        uiTotalNumPrimitives += auiNumPrimitives - entry->length;
    entry->value = auiStartIndex;
    entry->length = auiNumPrimitives;
    bSegmentsChanged = 1;
}
}   // namespace ns_BSGeometrySegmentData_SetSegmentData

// @f4 0x141b9d130  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:792
struct EntryIndexMap
{
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    void* metadata;
    uint32_t* entryIndices;
};

struct EntryHeader
{
    uint32_t state;
    uint32_t weight;
};

struct SectionEntry
{
    EntryHeader header;
    uint32_t firstChild;
    uint32_t childCount;
    uint32_t flags;

    void ClearHeader()
    {
        header.state = 0;
        header.weight = 0;
    }
};

struct SectionTable
{
    void* dispatch;
    void* allocator;
    EntryIndexMap* mapping;
    SectionEntry* entries;
    uint32_t entryCapacity;
    uint32_t sectionCapacity;
    uint32_t entryCount;
    uint32_t sectionCount;
    uint32_t flags;
    uint32_t totalWeight;
    uint32_t defaultSection;
    bool dirty;
};

void BSGeometrySegmentData_SetSegmentEmpty(SectionTable* table, uint32_t section, uint32_t child)
{
    const uint32_t wholeSection = 0xff;
    if (section == table->defaultSection)
    {
        section = 0;
    }
    if (section >= table->sectionCount)
    {
        return;
    }

    EntryIndexMap* mapping = table->mapping;
    if (mapping)
    {
        section = mapping->entryIndices[section];
        if (child != wholeSection)
        {
            if (table->entries[section].childCount <= child)
            {
                return;
            }
            section = section + 1 + child;
        }
    }
    else if (child != wholeSection)
    {
        return;
    }

    if (section != UINT32_MAX)
    {
        SectionEntry& entry = table->entries[section];
        if (child == wholeSection)
        {
            table->totalWeight -= entry.header.weight;
        }
        entry.ClearHeader();
        table->dirty = true;
    }
}

// @f4 0x141b9d1b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:817
namespace ns_BSGeometrySegmentData_SetAllSegmentsEmpty {
class BSGeometrySegmentData;

struct ClearSegmentFunctor
{
    BSGeometrySegmentData* self;
    void BSGeometrySegmentData_lambda_dbb55ffc_operator_call(unsigned int index) const;
};

class BSGeometrySegmentData
{
public:
    void SetAllSegmentsEmpty(unsigned int segmentID);

private:
    static const unsigned int AllSegments = 0xffffffffu;
    static const unsigned int WholeSegment = 0xffu;

    struct SharedData
    {
        unsigned char sharedSegmentData[0x18];
        unsigned int* segmentStarts;
    };

    struct DrawRange
    {
        unsigned int startIndex;
        unsigned int primitiveCount;
    };

    struct Segment
    {
        DrawRange range;
        unsigned int parentIndex;
        unsigned int subSegmentCount;
        unsigned int flags;
    };

    unsigned int GetSegmentIndex(unsigned int segmentID, unsigned int subSegmentID) const;
    void SetSegmentEmpty(unsigned int segmentID, unsigned int subSegmentID);

    unsigned char objectData[0x10];
    SharedData* sharedData;
    Segment* segments;
    unsigned char drawData[0xc];
    unsigned int segmentCount;
    unsigned int totalSegmentCount;
    unsigned int totalPrimitiveCount;
    unsigned int rootSegmentID;
    bool drawDataDirty;
};

inline unsigned int BSGeometrySegmentData::GetSegmentIndex(unsigned int segmentID, unsigned int subSegmentID) const
{
    if (segmentID == rootSegmentID) {
        segmentID = 0;
    }
    if (segmentID >= segmentCount) {
        return AllSegments;
    }
    if (sharedData) {
        segmentID = sharedData->segmentStarts[segmentID];
        if (subSegmentID != WholeSegment) {
            if (segments[segmentID].subSegmentCount <= subSegmentID) {
                return AllSegments;
            }
            segmentID += 1 + subSegmentID;
        }
    } else if (subSegmentID != WholeSegment) {
        return AllSegments;
    }
    return segmentID;
}

inline void BSGeometrySegmentData::SetSegmentEmpty(unsigned int segmentID, unsigned int subSegmentID)
{
    const unsigned int index = GetSegmentIndex(segmentID, subSegmentID);
    if (index != AllSegments) {
        Segment& segment = segments[index];
        if (subSegmentID == WholeSegment) {
            totalPrimitiveCount -= segment.range.primitiveCount;
        }
        segment.range.startIndex = 0;
        segment.range.primitiveCount = 0;
        drawDataDirty = true;
    }
}

// src: PC_PDB_2019 0x141b9d1b0
void BSGeometrySegmentData::SetAllSegmentsEmpty(unsigned int auiSegmentIndex)
{
    const ClearSegmentFunctor emptysegmentfn = { this };
    if (auiSegmentIndex != AllSegments) {
        emptysegmentfn.BSGeometrySegmentData_lambda_dbb55ffc_operator_call(auiSegmentIndex);
        return;
    }

    for (unsigned int index = 0; index < segmentCount; ++index) {
        const Segment& segment = segments[sharedData ? sharedData->segmentStarts[index] : index];
        for (unsigned int subSegmentID = 0; subSegmentID < segment.subSegmentCount; ++subSegmentID) {
            SetSegmentEmpty(index, subSegmentID);
        }
        SetSegmentEmpty(index, WholeSegment);
    }
}
}   // namespace ns_BSGeometrySegmentData_SetAllSegmentsEmpty

// @f4 0x141b9d300  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:221
namespace ns_BSGeometrySegmentData_SetSegmentDisableCount {
class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData {
    uint8_t unk00[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    void* pSegments;
    uint8_t unk20[0xc];
    uint32_t uiNumSegments;
    uint8_t unk30[0x8];
    uint32_t uiSegToZeroMap;
};

extern "C" void BSGeometrySegmentData_SetSegmentDisableCount(BSGeometrySegmentData* self, uint32_t aSegmentIndex, uint32_t aSubSegmentIndex, uint8_t aCount)
{
    uint32_t idx = aSegmentIndex;
    if (idx == self->uiSegToZeroMap) {
        idx = 0;
    }
    if (idx >= self->uiNumSegments) {
        return;
    }
    void* p = self->spSharedData;
    if (p != nullptr) {
        uint32_t* table = *reinterpret_cast<uint32_t**>(static_cast<uint8_t*>(p) + 0x18);
        uint32_t v = table[idx];
        if (aSubSegmentIndex == 0xFF) {
            idx = v;
        } else {
            uint8_t* base = static_cast<uint8_t*>(self->pSegments);
            uint64_t off = static_cast<uint64_t>(v) * 5;
            if (*reinterpret_cast<uint32_t*>(base + off * 4 + 0xC) <= aSubSegmentIndex) {
                return;
            }
            idx = v + 1 + aSubSegmentIndex;
        }
    } else {
        if (aSubSegmentIndex != 0xFF) {
            return;
        }
    }
    if (idx == 0xFFFFFFFF) {
        return;
    }
    uint8_t* base = static_cast<uint8_t*>(self->pSegments);
    uint64_t off = static_cast<uint64_t>(idx) * 5;
    *(base + off * 4 + 0x10) = aCount;
}
}   // namespace ns_BSGeometrySegmentData_SetSegmentDisableCount

// @f4 0x141b9d370  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:180
namespace ns_BSGeometrySegmentData_EnableSegment {
// src: PC_PDB_2019 0x141b9d370

struct BSGeometrySegmentSharedData {
    uint8_t unk00[0x18];
    uint32_t* pSegmentStarts;
};

struct Segment {
    uint32_t startIndex;
    uint32_t numTris;
    uint32_t parentIdx;
    uint32_t numSubSegments;
    uint8_t unk10;
    uint8_t unk11[3];
};

class BSGeometrySegmentData {
public:
    void EnableSegment(uint32_t seg, uint32_t sub, bool enable);

    uint8_t unk00[0x10];
    BSGeometrySegmentSharedData* map;
    Segment* segments;
    uint8_t unk20[0xc];
    uint32_t numSegments;
    uint8_t unk30[8];
    uint32_t specialIdx;
    uint8_t dirty;

    inline uint32_t getSegIdx(uint32_t seg, uint32_t sub) {
        if (seg == specialIdx) {
            seg = 0;
        }
        if (seg >= numSegments) {
            return (uint32_t)-1;
        }
        if (map) {
            uint32_t m = map->pSegmentStarts[seg];
            if (sub == 0xff) {
                return m;
            }
            if (segments[m].numSubSegments > sub) {
                return m + 1 + sub;
            }
            return (uint32_t)-1;
        }
        if (sub == 0xff) {
            return seg;
        }
        return (uint32_t)-1;
    }
};

void BSGeometrySegmentData::EnableSegment(uint32_t auiSegmentIndex, uint32_t auiSubSegmentIndex, bool abChildrenToo) {
    while (true) {
        uint32_t idx = getSegIdx(auiSegmentIndex, auiSubSegmentIndex);
        if (idx == (uint32_t)-1) {
            return;
        }
        Segment* s = &segments[idx];
        if (s->unk10 <= 0) {
            return;
        }
        s->unk10 = 0;
        dirty = 1;
        if (s->parentIdx != (uint32_t)-1) {
            uint32_t numSub = segments[s->parentIdx].numSubSegments;
            for (uint32_t j = 0; j < numSub; ++j) {
                uint32_t subIdx = getSegIdx(auiSegmentIndex, j);
                if (subIdx == (uint32_t)-1 || segments[subIdx].unk10 != 0) {
                    return;
                }
            }
            abChildrenToo = false;
            auiSubSegmentIndex = 0xff;
        } else {
            if (abChildrenToo && s->parentIdx == (uint32_t)-1 && auiSubSegmentIndex == 0xff) {
                for (uint32_t j = 0; j < s->numSubSegments; ++j) {
                    EnableSegment(auiSegmentIndex, j, false);
                }
            }
            return;
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_EnableSegment

// @f4 0x141b9d510  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:233
namespace ns_BSGeometrySegmentData_DisableSegment {
struct BSGeometrySegmentSharedData
{
    uint64_t unk00;
    uint64_t SSFFileName;
    uint64_t unk10;
    uint32_t* indices;  // 18
};

struct Segment
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t parent;       // 08
    uint32_t childCount;  // 0C
    uint8_t refCount;     // 10
    uint8_t pad11;
    uint16_t pad12;
};

struct BSGeometrySegmentData
{
    uint64_t unk00;
    uint64_t unk08;
    BSGeometrySegmentSharedData* spSharedData;          // 10
    Segment* entries;     // 18
    uint64_t pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;         // 2C
    uint64_t unk30;
    uint32_t uiSegToZeroMap;        // 38
    bool bSegmentsChanged;             // 3C

    uint32_t GetIndex(uint32_t id, uint32_t child) const
    {
        uint32_t index = (id == uiSegToZeroMap) ? 0 : id;
        if (index >= uiNumSegments)
            return 0xFFFFFFFF;
        if (spSharedData) {
            index = spSharedData->indices[index];
            if (child != 0xFF) {
                if (entries[index].childCount <= child)
                    return 0xFFFFFFFF;
                index = index + 1 + child;
            }
        } else if (child != 0xFF) {
            return 0xFFFFFFFF;
        }
        return index;
    }

    void BSGeometrySegmentData_DisableSegment(uint32_t id, uint32_t child, bool includeChildren);
};

void BSGeometrySegmentData::BSGeometrySegmentData_DisableSegment(uint32_t auiSegmentIndex, uint32_t auiSubSegmentIndex, bool abChildrenToo)
{
    uint32_t index = GetIndex(auiSegmentIndex, auiSubSegmentIndex);
    if (index == 0xFFFFFFFF)
        return;
    Segment* entry = &entries[index];
    if (++entry->refCount == 0)
        return;
    bSegmentsChanged = true;
    if (auiSubSegmentIndex != 0xFF) {
        uint32_t parentIndex = GetIndex(auiSegmentIndex, 0xFF);
        if (parentIndex != 0xFFFFFFFF && entries[parentIndex].refCount == 0)
            BSGeometrySegmentData_DisableSegment(auiSegmentIndex, 0xFF, false);
    }
    if (abChildrenToo && entry->parent == -1) {
        for (uint32_t i = 0; i < entry->childCount; ++i)
            BSGeometrySegmentData_DisableSegment(auiSegmentIndex, i, false);
    }
}
}   // namespace ns_BSGeometrySegmentData_DisableSegment

// @f4 0x141b9d650  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:850
namespace ns_BSGeometrySegmentData_GetSegmentEnabled {
// src: PC_PDB_2019 0x141b9d650
// BSGeometrySegmentData::GetSegmentEnabled (Gamebryo/CoreLibs/NiMain/BSGeometrySegmentData.cpp): looks up the
// segment (or one of its sub-segments) and reports whether it is drawn.

// src: PC_PDB_2019 (BSGeometrySegmentSharedData, reduced): where each segment starts in the segment table.
class BSGeometrySegmentSharedData
{
public:
    char unk00[0x18];
    unsigned int* pSegmentStarts;
};

// src: PC_PDB_2019 (BSTSmartPointer, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (NiObject, reduced)
// src: PC_PDB_2019 (BSGeometrySegmentData)
class BSGeometrySegmentData : public NiObject
{
public:
    enum
    {
        ALL_SUB_SEGMENTS = 0xff,
        INVALID_INDEX = 0xffffffff
    };

    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiNumSubSegments;
        bool bDisabled;
    };

    bool GetSegmentEnabled(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;

    unsigned int GetSegmentArrayIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
    {
        if (auiSegmentIndex == uiSegToZeroMap)
            auiSegmentIndex = 0;
        if (auiSegmentIndex < uiNumSegments)
        {
            if (spSharedData)
            {
                unsigned int uiIndex = spSharedData->pSegmentStarts[auiSegmentIndex];
                if (auiSubSegmentIndex == ALL_SUB_SEGMENTS)
                    return uiIndex;
                if (pSegments[uiIndex].uiNumSubSegments > auiSubSegmentIndex)
                    return uiIndex + 1 + auiSubSegmentIndex;
            }
            else if (auiSubSegmentIndex == ALL_SUB_SEGMENTS)
            {
                return auiSegmentIndex;
            }
        }
        return INVALID_INDEX;
    }

    BSTSmartPointer<BSGeometrySegmentSharedData> spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

bool BSGeometrySegmentData::GetSegmentEnabled(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    unsigned int uiIndex = GetSegmentArrayIndex(auiSegmentIndex, auiSubSegmentIndex);
    return uiIndex != INVALID_INDEX && !pSegments[uiIndex].bDisabled;
}
}   // namespace ns_BSGeometrySegmentData_GetSegmentEnabled

// @f4 0x141b9d6c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:860
namespace ns_BSGeometrySegmentData_GetSegmentEmpty {
// src: PC_PDB_2019 0x141b9d6c0

class BSGeometrySegmentSharedData
{
public:
    char pad00[0x18];
    unsigned int* pSegmentIndices;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int field_8;
        unsigned int uiSubSegmentCount;
        unsigned char uiDisableCount;
        unsigned char pad[3];
    };

    struct DrawData;

    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;

    unsigned int GetSegmentIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    bool GetSegmentEmpty(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
};

inline unsigned int BSGeometrySegmentData::GetSegmentIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    if (auiSegmentIndex == uiSegToZeroMap)
    {
        auiSegmentIndex = 0;
    }

    if (auiSegmentIndex >= uiNumSegments)
    {
        return (unsigned int)-1;
    }

    if (spSharedData)
    {
        auiSegmentIndex = spSharedData->pSegmentIndices[auiSegmentIndex];
        if (auiSubSegmentIndex != 0xFF)
        {
            if (pSegments[auiSegmentIndex].uiSubSegmentCount <= auiSubSegmentIndex)
            {
                return (unsigned int)-1;
            }
            auiSegmentIndex += auiSubSegmentIndex + 1;
        }
    }
    else
    {
        if (auiSubSegmentIndex != 0xFF)
        {
            return (unsigned int)-1;
        }
    }

    return auiSegmentIndex;
}

bool BSGeometrySegmentData::GetSegmentEmpty(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    unsigned int uiIndex = GetSegmentIndex(auiSegmentIndex, auiSubSegmentIndex);
    return (uiIndex == (unsigned int)-1) || (pSegments[uiIndex].uiNumPrimitives == 0);
}
}   // namespace ns_BSGeometrySegmentData_GetSegmentEmpty

// @f4 0x141b9d730  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:265
// BSGeometrySegmentData_GetStartIndex: resolves an entry of a table addressed by a two-level index.
// Unknown real name; kept as a placeholder.

// One 20-byte table entry. Only the result value and the sub-entry count are used.
struct TableEntry
{
    int           value;   // +0x00  value handed back for this entry
    int           unk04;   // +0x04
    int           unk08;   // +0x08
    unsigned int  count;   // +0x0c  number of sub-entries that follow
    int           unk10;   // +0x10
};

// Mapping from a top-level index to a first table entry.
struct TableIndexMap
{
    unsigned char pad00[0x18];
    unsigned int* items;   // +0x18
};

// The owning table.
struct IndexTable
{
    unsigned char pad00[0x10];
    TableIndexMap* map;      // +0x10  optional index map
    TableEntry*    entries;  // +0x18
    unsigned char  pad20[0x0c];
    unsigned int   count;    // +0x2c  number of top-level indices
    unsigned char  pad30[0x08];
    unsigned int   special;  // +0x38  index treated as 0
    unsigned char  pad3c[0x01];
    unsigned char  locked;   // +0x3d  when set, nothing resolves
};

int BSGeometrySegmentData_GetStartIndex(IndexTable* table, unsigned int index, unsigned int sub)
{
    int result = 0;
    unsigned int id;

    if (table->locked)
        goto done;
    if (index == table->special)
        index = 0;
    if (index >= table->count)
        goto done;

    if (table->map)
    {
        id = table->map->items[index];
        if (sub != 0xff)
        {
            if (table->entries[id].count <= sub)
                goto done;
            id = id + 1 + sub;
        }
    }
    else
    {
        // Without a map only the entry itself can be selected.
        if (sub != 0xff)
            goto done;
        id = index;
    }

    if (id == 0xffffffffu)
        goto done;
    result = table->entries[id].value;
done:
    return result;
}

// @f4 0x141b9d7a0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:284
namespace ns_BSGeometrySegmentData_GetNumPrimitives {
class BSGeometrySegmentSharedData
{
public:
    virtual ~BSGeometrySegmentSharedData();
    uint32_t uiRefCount;
    uint32_t uiNumSegments;      // not read here; name guessed
    uint32_t* pSegmentStarts;    // not read here; name guessed
    uint32_t* pSegmentMap;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        uint32_t uiStartIndex;
        uint32_t uiNumPrimitives;
        uint32_t uiField08;   // not read here; name unknown
        uint32_t uiNumSubSegments;
        uint32_t uiField10;   // not read here; name unknown
    };

    unsigned int GetNumPrimitives(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;

    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

// src: PC_PDB_2019 0x141b9d7a0
unsigned int BSGeometrySegmentData::GetNumPrimitives(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    unsigned int uiResult;
    if (!bIgnoreSegments)
    {
        uiResult = 0;
        if (auiSegmentIndex == uiSegToZeroMap)
            auiSegmentIndex = 0;
        if (auiSegmentIndex < uiNumSegments)
        {
            unsigned int uiIndex = auiSegmentIndex;
            if (spSharedData)
            {
                uiIndex = spSharedData->pSegmentMap[auiSegmentIndex];
                if (auiSubSegmentIndex != 0xff)
                {
                    if (pSegments[uiIndex].uiNumSubSegments > auiSubSegmentIndex)
                        uiIndex = uiIndex + 1 + auiSubSegmentIndex;
                    else
                        uiIndex = 0xFFFFFFFF;
                }
            }
            else if (auiSubSegmentIndex != 0xff)
            {
                uiIndex = 0xFFFFFFFF;
            }

            if (uiIndex != 0xFFFFFFFF)
                uiResult = pSegments[uiIndex].uiNumPrimitives;
        }
    }
    else
    {
        uiResult = uiTotalNumPrimitives;
    }
    return uiResult;
}
}   // namespace ns_BSGeometrySegmentData_GetNumPrimitives

// @f4 0x141b9d810  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:350
struct BSGeometrySegmentData_GetSubSegmentCount_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
};

extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentCount(BSGeometrySegmentData_GetSubSegmentCount_Struct* self, uint32_t index)
{
    uint32_t idx = index;
    if (idx == self->unk38) {
        idx = 0;
    }
    uint32_t result = 0xFFFFFFFF;
    if (idx < self->unk2c) {
        void* p = self->unk10;
        if (p != nullptr) {
            uint32_t* table = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(p) + 0x18);
            result = table[idx];
        } else {
            result = idx;
        }
    }
    uint64_t offset = static_cast<uint64_t>(result) * 5;
    uint32_t* arr = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    return arr[offset + 3];
}

// @f4 0x141b9d860  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:307
namespace ns_BSGeometrySegmentData_GetUserIndex {
struct BSGeometrySegmentSharedData
{
    struct Row { unsigned value; unsigned unk04[9]; };
    char unk00[0x18];
    unsigned* indices;
    Row* rows;
};
class BSGeometrySegmentData
{
public:
    struct Segment { unsigned unk00; unsigned unk04; unsigned unk08; unsigned count; unsigned unk10; };
    unsigned int GetUserIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    char unk00[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    char unk20[0x0c];
    unsigned uiNumSegments;
    char unk30[8];
    unsigned uiSegToZeroMap;
};
// src: PC_PDB_2019 0x141b9d860
unsigned int BSGeometrySegmentData::GetUserIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    BSGeometrySegmentSharedData* shared = spSharedData;
    if (shared)
    {
        unsigned seg = auiSegmentIndex;
        if (seg == uiSegToZeroMap)
            seg = 0;
        if (seg < uiNumSegments)
        {
            unsigned idx = shared->indices[seg];
            if (auiSubSegmentIndex == 0xff || pSegments[idx].count > auiSubSegmentIndex)
            {
                if (auiSubSegmentIndex != 0xff)
                    idx += auiSubSegmentIndex + 1;
                if (idx != 0xffffffffu)
                    return shared->rows[idx].value;
            }
        }
    }
    return 0xff;
}
}   // namespace ns_BSGeometrySegmentData_GetUserIndex

// @f4 0x141b9d8c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:325
namespace ns_BSGeometrySegmentData_GetSubSegmentIndex {
// src: PC_PDB_2019 0x141b9d8c0

class BSGeometrySegmentData {
public:
    struct SubSegment {
        uint32_t m_id;
        uint32_t m_unk4[9];
    };

    struct Data {
        void* m_unk0[3];
        uint32_t* m_segIndices;
        SubSegment* m_subSegments;
    };

    struct Segment {
        uint32_t m_unk0[3];
        uint32_t m_numSubSegments;
        uint32_t m_unk10;
    };

    void* m_unk0[2];
    Data* m_data;
    Segment* m_segments;
    void* m_unk20;
    uint32_t m_unk28;
    uint32_t m_numSegments;
    uint32_t m_unk30;
    uint32_t m_unk34;
    uint32_t m_sentinel;

    unsigned int GetSubSegmentIndex(unsigned int aSegIdx, unsigned int aSubIdx) const;
};

unsigned int BSGeometrySegmentData::GetSubSegmentIndex(unsigned int auiSegmentIndex, unsigned int auiUserIndex) const {
    Data* data = m_data;
    if (data) {
        if (auiSegmentIndex == m_sentinel) {
            auiSegmentIndex = 0;
        }
        uint32_t idx = 0xffffffff;
        if (auiSegmentIndex < m_numSegments) {
            idx = data->m_segIndices[auiSegmentIndex];
        }

        uint32_t start = idx + 1;
        uint32_t end = start + m_segments[idx].m_numSubSegments;
        for (uint32_t i = start; i < end; ++i) {
            if (data->m_subSegments[i].m_id == auiUserIndex) {
                return i - start;
            }
        }
        return 0xff;
    }
    return 0xff;
}
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentIndex

// @f4 0x141b9d950  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:447
namespace ns_BSGeometrySegmentData_IsSubSegmentCuttable {
struct BSGeometrySegmentData;

struct BSGeometrySegmentData
{
	char pad00[0x10];
	unsigned __int64 spSharedData;
    unsigned char IsSubSegmentCuttable(unsigned char auiArg1, unsigned char auiArg2);
};

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
unsigned __int64 BSGeometrySegmentFlagData_GetSegmentBoneName(unsigned __int64, unsigned int);
unsigned char operator_ne_char_BSFixedString(unsigned __int64, void*);

unsigned char BSGeometrySegmentData::IsSubSegmentCuttable(unsigned char auiSegmentIndex, unsigned char auiSubSegmentIndex)
{
	unsigned __int64 u102 = spSharedData;
	if (u102)
	{
	unsigned __int64 segmentBoneName = BSGeometrySegmentFlagData_GetSegmentBoneName(u102 + 0x28, (((unsigned char)auiSegmentIndex << 8) | (unsigned char)auiSubSegmentIndex) << 8);
	return operator_ne_char_BSFixedString(segmentBoneName, BSGeometrySegmentFlagData_SegmentBoneDisabledC);

	}
	return 1;
}
}   // namespace ns_BSGeometrySegmentData_IsSubSegmentCuttable

// @f4 0x141b9d9a0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:538
namespace ns_BSGeometrySegmentData_GetSegmentIDFromTriIndex {
class BSGeometrySegmentSharedData {
public:
    unsigned char prefix[0x18];
    unsigned int* segmentIndices;
};

class BSGeometrySegmentData {
public:
    unsigned int GetSegmentIDFromTriIndex(unsigned int triangleIndex);

private:
    struct Segment {
        unsigned int startIndex;
        unsigned int primitiveCount;
        unsigned int parentIndex;
        unsigned int subSegmentCount;
        unsigned char flags;
    };

    unsigned char objectHeader[0x10];
    BSGeometrySegmentSharedData* sharedData;
    Segment* segments;
    unsigned char drawData[0xc];
    unsigned int segmentCount;
    unsigned int totalSegmentCount;
    unsigned int totalPrimitiveCount;
    unsigned int firstSegmentAlias;
};

// src: PC_PDB_2019 0x141b9d9a0
unsigned int BSGeometrySegmentData::GetSegmentIDFromTriIndex(unsigned int aTriIndex)
{
    const unsigned int noSubSegment = 0xff;
    const unsigned int invalidIndex = static_cast<unsigned int>(-1);
    unsigned int segmentID = 0xffff00;
    unsigned int subSegmentID = noSubSegment;

    for (unsigned int segmentIndex = 0; segmentIndex < segmentCount; ++segmentIndex) {
        const unsigned int index = sharedData ? sharedData->segmentIndices[segmentIndex] : segmentIndex;
        const Segment* segment = &segments[index];
        const unsigned int firstTriangle = segment->startIndex / 3;
        if (aTriIndex >= firstTriangle && aTriIndex < firstTriangle + segment->primitiveCount) {
            segmentID = segmentIndex;
            if (const unsigned int numSubSegments = segment->subSegmentCount) {
                unsigned int subSegment = 0;
                do {
                    unsigned int index = segmentIndex;
                    if (index == firstSegmentAlias)
                        index = 0;
                    if (index >= segmentCount) {
                        index = invalidIndex;
                    } else if (sharedData) {
                        index = sharedData->segmentIndices[index];
                        if (subSegment != noSubSegment) {
                            if (segments[index].subSegmentCount > subSegment)
                                index = index + 1 + subSegment;
                            else
                                index = invalidIndex;
                        }
                    } else if (subSegment != noSubSegment) {
                        index = invalidIndex;
                    }

                    if (index != invalidIndex) {
                        const Segment* child = &segments[index];
                        const unsigned int firstTriangle = child->startIndex / 3;
                        if (aTriIndex >= firstTriangle && aTriIndex < firstTriangle + child->primitiveCount) {
                            subSegmentID = subSegment;
                            break;
                        }
                    }
                } while (++subSegment < numSubSegments);
            }
            break;
        }
    }

    return ((segmentID & 0xff) << 16) | ((subSegmentID & 0xff) << 8);
}
}   // namespace ns_BSGeometrySegmentData_GetSegmentIDFromTriIndex

// @f4 0x141b9dae0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1772
namespace ns_BSGeometrySegmentData_CalculateTotalNumPrimitives {
class BSGeometrySegmentSharedData
{
public:
    char unk00[0x18];
    unsigned int* pSegmentMap;
};
class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiNumSubSegments;
        unsigned int uiSubSegmentOffset;
    };
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
    void CalculateTotalNumPrimitives();
};
// src: PC_PDB_2019 0x141b9dae0
void BSGeometrySegmentData::CalculateTotalNumPrimitives()
{
    uiTotalNumPrimitives = 0;
    for (unsigned int i = 0; i < uiNumSegments; ++i)
    {
        unsigned int uiIndex;
        if (spSharedData)
            uiIndex = spSharedData->pSegmentMap[i];
        else
            uiIndex = i;
        uiTotalNumPrimitives += pSegments[uiIndex].uiNumPrimitives;
    }
}
}   // namespace ns_BSGeometrySegmentData_CalculateTotalNumPrimitives

// @f4 0x141b9db40  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:464
namespace ns_BSGeometrySegmentData_SetValidCutOffset {
struct Segment
{
    uint8_t unknown000[0xc];
    uint32_t unknown00c;
    uint8_t unknown010[0x4];
};

struct PerSegmentSharedData
{
    uint8_t unknown000[0x8];
    float unknown008[1];
};

struct BSGeometrySegmentSharedData
{
    uint8_t unknown000[0x18];
    uint32_t* pSegmentStarts;
    PerSegmentSharedData* pPerSegmentSharedData;
};

struct BSGeometrySegmentData
{
    uint8_t unknown000[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    uint8_t unknown020[0xc];
    uint32_t uiNumSegments;
    uint8_t unknown030[0x8];
    uint32_t uiSegToZeroMap;
    void SetValidCutOffset(uint32_t index, uint32_t value, uint32_t other, float data);
};

void BSGeometrySegmentData::SetValidCutOffset(uint32_t auiSegmentIndex, uint32_t auiSubSegmentIndex, uint32_t auiEntry, float afCutOffset)
{
    if (auiSegmentIndex == uiSegToZeroMap)
        auiSegmentIndex = 0;
    uint32_t mapped = -1;
    if (auiSegmentIndex < uiNumSegments)
    {
        BSGeometrySegmentSharedData* dataPtr = spSharedData;
        if (dataPtr)
        {
            uint32_t selected = dataPtr->pSegmentStarts[auiSegmentIndex];
            if (auiSubSegmentIndex == 0xff)
                mapped = selected;
            else if (pSegments[selected].unknown00c > auiSubSegmentIndex)
                mapped = selected + auiSubSegmentIndex + 1;
        }
        else if (auiSubSegmentIndex == 0xff)
            mapped = auiSegmentIndex;
    }
    spSharedData->pPerSegmentSharedData->unknown008[(uint64_t)mapped * 10 + auiEntry] = afCutOffset;
}
}   // namespace ns_BSGeometrySegmentData_SetValidCutOffset

// @f4 0x141b9dbc0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:476
// BSGeometrySegmentData_GetValidCutOffset: looks up a float for (a_slot, a_sub, a_component): the slot (the default slot
// maps to 0) is mapped through the group table to a row - the group's own row for a_sub 0xFF,
// else row base + 1 + a_sub when the group has that many entries - and component a_component
// of that row (10 floats per row, after a 2-float header) is returned.

struct RowGroup
{
    unsigned char pad00[0xc];
    unsigned int count;
    unsigned char pad10[0x4];
};

struct RowTables
{
    unsigned char pad00[0x18];
    unsigned int* groupBase;
    float* rows;
};

struct RowLookup
{
    float BSGeometrySegmentData_GetValidCutOffset(unsigned int a_slot, unsigned int a_sub, unsigned int a_component) const;

    unsigned char pad00[0x10];
    RowTables* tables;
    RowGroup* groups;
    unsigned char pad20[0xc];
    unsigned int slotCount;
    unsigned char pad30[0x8];
    unsigned int defaultSlot;
};

float RowLookup::BSGeometrySegmentData_GetValidCutOffset(unsigned int a_slot, unsigned int a_sub, unsigned int a_component) const
{
    if (a_slot == defaultSlot) {
        a_slot = 0;
    }
    unsigned int row = 0xffffffff;
    if (a_slot < slotCount) {
        if (tables) {
            unsigned int base = tables->groupBase[a_slot];
            if (a_sub == 0xff) {
                row = base;
            } else if (groups[base].count > a_sub) {
                row = a_sub + 1 + base;
            }
        } else if (a_sub == 0xff) {
            row = a_slot;
        }
    }
    return tables->rows[static_cast<unsigned long long>(row) * 10 + a_component + 2];
}

// @f4 0x141b9dc40  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:486
namespace ns_BSGeometrySegmentData_FindClosestValidCutOffset {

struct QueueChunk;

// src: symbol ??1ChunkQueue@@QEAA@XZ: a chunked queue of indices in scrap memory.
struct ChunkQueue : public BSTObjectArenaScrapAllocBase
{
    ChunkQueue()
        : pHead(0), ppTail(&pHead), pTailChunk(0), pReadPos(0), uiCount(0)
    {
    }
    ~ChunkQueue() throw();

    QueueChunk* pHead;         // +0x08
    QueueChunk** ppTail;       // +0x10
    QueueChunk* pTailChunk;   // +0x18
    struct Cursor
    {
        Cursor() : pChunk(0), pPos(0) {}

        QueueChunk* pChunk;
        void* pPos;
    };
    Cursor kWrite;              // +0x20
    unsigned int* pReadPos;     // +0x30
    unsigned int uiCount;      // +0x38
};

// src: symbol ?CollectMatchingSubsegments@@YAXPEAUSegments@@IAEBUName@@PEAUIndexList@@_N@Z
struct Segments
{
};
struct Name;
struct IndexList : public ChunkQueue
{
};

void CollectMatchingSubsegments(Segments* pSegments, unsigned int uiKey, const Name& name, IndexList* pIndices, bool bAppend) throw();

// Visits every collected subsegment and keeps the value nearest to the target.
struct FindClosestValueFunctor
{
    Segments* pSegments;
    unsigned int* pKey;
    float* pTarget;
    float* pBestDistance;
    float* pResult;
};

void BSTObjectArena_ForEach_lambda_b81da4bb(IndexList* pIndices, FindClosestValueFunctor& functor) throw();  // IndexList::ForEach

// src: PDB
class BSGeometrySegmentData : public Segments
{
public:
    float FindClosestValidCutOffset(unsigned int auiSegmentIndex, const Name& arBoneName, float afCutOffset) const;
};

float BSGeometrySegmentData::FindClosestValidCutOffset(unsigned int auiSegmentIndex, const Name& arBoneName, float afCutOffset) const
{
    float fclosest = FLT_MAX;
    float flastdiff = FLT_MAX;
    IndexList subSegsPerBipedPartA;
    BSGeometrySegmentData* pThis = const_cast<BSGeometrySegmentData*>(this);
    CollectMatchingSubsegments(pThis, auiSegmentIndex, arBoneName, &subSegsPerBipedPartA, true);
    FindClosestValueFunctor functor = { pThis, &auiSegmentIndex, &afCutOffset, &flastdiff, &fclosest };
    BSTObjectArena_ForEach_lambda_b81da4bb(&subSegsPerBipedPartA, functor);
    return fclosest;
}
}   // namespace ns_BSGeometrySegmentData_FindClosestValidCutOffset

// @f4 0x141b9ddb0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1035
namespace ns_BSGeometrySegmentData_UpdateDrawData {
// BSGeometrySegmentSharedData  // src: PDB 1.10.155
struct BSGeometrySegmentSharedData
{
    char pad0[0x18];                  // 0x00
    unsigned int* pSegmentStarts;     // 0x18
};

// BSGeometrySegmentData  // src: PDB 1.10.155
struct BSGeometrySegmentData
{
    struct Segment
    {
        unsigned int uiStartIndex;       // 0x00
        unsigned int uiNumPrimitives;    // 0x04
        unsigned int uiParentArrayIndex; // 0x08
        unsigned int uiChildCount;       // 0x0c
        unsigned char ucDisabledCount;   // 0x10
    };

    struct DrawData
    {
        unsigned int uiStartIndex;    // 0x00
        unsigned int uiNumPrimitives; // 0x04
    };

    char niObjectBase[0x10];                          // 0x00 NiObject
    BSGeometrySegmentSharedData* spSharedData;        // 0x10
    Segment* pSegments;                               // 0x18
    DrawData* pSegmentDrawData;                       // 0x20
    unsigned int uiNumDraws;                          // 0x28
    unsigned int uiNumSegments;                       // 0x2c
    unsigned int uiTotalNumSegments;                  // 0x30
    unsigned int uiTotalNumPrimitives;                // 0x34
    unsigned int uiSegToZeroMap;                      // 0x38
    bool bSegmentsChanged;                            // 0x3c
    bool bIgnoreSegments;                             // 0x3d
    void UpdateDrawData();
};

void BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(__int64 thisPtr, unsigned int segmentIndex); // BSGeometrySegmentData::AddSegmentToDrawDataIfEnabled  // src: PDB 1.10.155
void BSGeometrySegmentData_AddRangeToDrawData(__int64 thisPtr, unsigned int startIndex, unsigned int numPrimitives); // BSGeometrySegmentData::AddRangeToDrawData  // src: PDB 1.10.155
void memset_2(__int64 dest, int value, __int64 size); // memset  // src: PDB 1.10.155

// BSGeometrySegmentData::UpdateDrawData  // src: PDB 1.10.155
void BSGeometrySegmentData::UpdateDrawData()
{
    if (bSegmentsChanged)
    {
        memset_2((__int64)pSegmentDrawData, 0, 8LL * uiTotalNumSegments);
        uiNumDraws = 0;

        for (unsigned int i = 0; i < uiNumSegments; ++i)
        {
            unsigned int segmentIndex = i;
            if (i == uiSegToZeroMap)
                segmentIndex = 0;

            unsigned int segmentStart = 0xFFFFFFFFu;
            if (segmentIndex < uiNumSegments)
            {
                BSGeometrySegmentSharedData* sharedData = spSharedData;
                if (sharedData != nullptr)
                    segmentStart = sharedData->pSegmentStarts[segmentIndex];
                else
                    segmentStart = segmentIndex;
            }

            BSGeometrySegmentData::Segment* segment = &pSegments[segmentStart];
            if (segment->ucDisabledCount != 0 || segment->uiNumPrimitives == 0)
            {
                unsigned int childCount = segment->uiChildCount;
                if (childCount != 0)
                {
                    unsigned int childIndex = segmentStart + 1;
                    unsigned int childEnd = childIndex + childCount;
                    for (; childIndex < childEnd; ++childIndex)
                        BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled((__int64)this, childIndex);
                }
            }
            else
            {
                BSGeometrySegmentData_AddRangeToDrawData((__int64)this, segment->uiStartIndex, segment->uiNumPrimitives);
            }
        }

        bSegmentsChanged = false;
    }
}
}   // namespace ns_BSGeometrySegmentData_UpdateDrawData

// @f4 0x141b9dea0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:964
namespace ns_BSGeometrySegmentData_ClearDrawData {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct BSGeometrySegmentData {
    char unk00[0x20];
    void** pSegmentDrawData;       // 20
    unsigned int uiNumDraws;   // 28
    unsigned int uiNumSegments;   // 2c
    unsigned int uiTotalNumSegments;    // 30
    void ClearDrawData();
};

// src: reasoned; clears every bucket and the element count. Name unknown.
void BSGeometrySegmentData::ClearDrawData()
{
    memset(pSegmentDrawData, 0, (unsigned long long)uiTotalNumSegments * 8);
    uiNumDraws = 0;
}
}   // namespace ns_BSGeometrySegmentData_ClearDrawData

// @f4 0x141b9ded0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1051
namespace ns_BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BSGeometrySegmentData
{
public:
    void BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(unsigned int auiArrayIndex);
    void AddRangeToDrawData(unsigned int start, unsigned int count);

    struct Segment
    {
        uint32_t first;
        uint32_t count;
        uint8_t unknown008[0x4];
        uint32_t numPrimitives;
        uint8_t enabled;
        uint8_t unknown011[0x3];
    };

    uint8_t unknown000[0x18];
    Segment* pSegments;
};

void BSGeometrySegmentData::BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(unsigned int auiArrayIndex)
{
    if (!pSegments[auiArrayIndex].enabled && pSegments[auiArrayIndex].count != 0)
    {
        AddRangeToDrawData(pSegments[auiArrayIndex].first, pSegments[auiArrayIndex].count);
        return;
    }
    unsigned int numPrimitives = pSegments[auiArrayIndex].numPrimitives;
    if (numPrimitives != 0)
    {
        unsigned int start = auiArrayIndex + 1;
        unsigned int end = start + numPrimitives;
        for (unsigned int index = start; index < end; ++index)
            BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(index);
    }
}
}   // namespace ns_BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled

// @f4 0x141b9df50  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:996
namespace ns_BSGeometrySegmentData_AddRangeToDrawData {
class BSGeometrySegmentSharedData;

class BSGeometrySegmentData : public NiObject {
public:
    void AddRangeToDrawData(uint32_t startIndex, uint32_t numPrimitives);
    void MergeOverlappingDraws();

private:
    struct Segment;
    struct DrawData {
        uint32_t startIndex;
        uint32_t numPrimitives;
    };

    BSGeometrySegmentSharedData* sharedData;
    Segment* segments;
    DrawData* drawData;
    uint32_t drawCount;
};

inline void BSGeometrySegmentData::MergeOverlappingDraws()
{
    if (drawCount > 1) {
        for (uint32_t index = drawCount - 1; index > 0; --index) {
            const uint32_t currentStartIndex = drawData[index].startIndex;
            const uint32_t currentStart = currentStartIndex / 3;
            const uint32_t previousEnd = drawData[index - 1].startIndex / 3 + drawData[index - 1].numPrimitives;
            if (previousEnd >= currentStart) {
                const uint32_t currentEnd = currentStart + drawData[index].numPrimitives;
                DrawData& previous = drawData[index - 1];
                previous.startIndex = previous.startIndex < currentStartIndex ? previous.startIndex : currentStartIndex;
                previous.numPrimitives = (previousEnd > currentEnd ? previousEnd : currentEnd) - previous.startIndex / 3;
                --drawCount;
            }
        }
    }
}

// src: reasoned name (adds a triangle range to the draw list)
void BSGeometrySegmentData::AddRangeToDrawData(uint32_t auiStartIndex, uint32_t auiNumPrimitives)
{
    const uint32_t start = auiStartIndex / 3;
    const uint32_t end = start + auiNumPrimitives;
    if (drawCount != 0) {
        for (uint32_t index = 0; index < drawCount; ++index) {
            DrawData& draw = drawData[index];
            const uint32_t drawStart = draw.startIndex / 3;
            const uint32_t drawEnd = drawStart + draw.numPrimitives;
            if ((start >= drawStart && start <= drawEnd) || (end >= drawStart && end <= drawEnd) ||
                (start < drawStart && end > drawEnd)) {
                if (start >= drawStart && end <= drawEnd) {
                    return;
                }
                const uint32_t firstIndex = draw.startIndex < auiStartIndex ? draw.startIndex : auiStartIndex;
                const uint32_t last = end > drawEnd ? end : drawEnd;
                draw.startIndex = firstIndex;
                draw.numPrimitives = last - firstIndex / 3;
                MergeOverlappingDraws();
                return;
            }
        }
    }
    ++drawCount;
    DrawData& draw = drawData[drawCount - 1];
    draw.startIndex = auiStartIndex;
    draw.numPrimitives = auiNumPrimitives;
}
}   // namespace ns_BSGeometrySegmentData_AddRangeToDrawData

// @f4 0x141b9e0b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:971
namespace ns_BSGeometrySegmentData_MergeOverlappingDraws {
// Per-draw data: the first vertex index of the draw and its primitive count.
class BSGeometrySegmentData
{
public:
    struct DrawData
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
    };

    char pad0[0x20];
    DrawData* pSegmentDrawData; // 0x20
    unsigned int uiNumDraws;    // 0x28

    void MergeOverlappingDraws();
};

// src: PC_PDB_2019 0x141b9e0b0
void BSGeometrySegmentData::MergeOverlappingDraws()
{
    if (uiNumDraws <= 1)
        return;

    for (unsigned int i = uiNumDraws - 1; i > 0; i--)
    {
        unsigned int curStart = pSegmentDrawData[i].uiStartIndex / 3;
        DrawData* pPrev = &pSegmentDrawData[i - 1];
        unsigned int prevEnd = pSegmentDrawData[i - 1].uiStartIndex / 3 + pPrev->uiNumPrimitives;

        if (prevEnd < curStart)
            continue;

        unsigned int curEnd = curStart + pSegmentDrawData[i].uiNumPrimitives;
        unsigned int start = pPrev->uiStartIndex < pSegmentDrawData[i].uiStartIndex ? pPrev->uiStartIndex : pSegmentDrawData[i].uiStartIndex;
        unsigned int end = prevEnd > curEnd ? prevEnd : curEnd;

        pPrev->uiStartIndex = start;
        pPrev->uiNumPrimitives = end - start / 3;
        uiNumDraws--;
    }
}
}   // namespace ns_BSGeometrySegmentData_MergeOverlappingDraws

// @f4 0x141b9e150  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1075
namespace ns_BSGeometrySegmentData_StoreSegmentState {
// src: PDB 1.10.155
struct BSGeometrySegmentData;

extern "C"
{
    extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDefaultC[]; // SegmentBoneDefaultC
    extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDisabledC[]; // SegmentBoneDisabledC
    void BSGeometrySegmentFlagData_SetSegmentBoneName(void* arFlagData, unsigned int nameIndex, const unsigned char* boneName);
}

// src: PDB 1.10.155
struct Segment
{
    char pad0[8];
    unsigned int uiParentArrayIndex;
    unsigned int uiChildCount;
    unsigned char ucDisabledCount;
    char pad11[3];
};

// src: PDB 1.10.155
class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData
{
    char niObjectBase[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
    void StoreSegmentState(void* arFlagData);
};

// BSGeometrySegmentData::StoreSegmentState  // src: PDB 1.10.155
void BSGeometrySegmentData::StoreSegmentState(void* arFlagData)
{
    unsigned int v2 = 0;
    int v3 = -1;
    int i = 0;

    for (v2 = 0; v2 < uiTotalNumSegments; ++v2)
    {
        unsigned int v8 = 0xFF;
        if (pSegments[v2].uiParentArrayIndex == 0xFFFFFFFFu)
        {
            i = 0;
            ++v3;
        }
        else
        {
            v8 = (unsigned int)i;
            ++i;
        }
        if (pSegments[v2].uiChildCount == 0)
        {
            unsigned int uiSegToZeroMap;
            if (v3 == 0)
                uiSegToZeroMap = this->uiSegToZeroMap;
            else
                uiSegToZeroMap = (unsigned int)v3;

            const unsigned char* boneName =
                (pSegments[v2].ucDisabledCount == 0) ? BSGeometrySegmentFlagData_SegmentBoneDefaultC : BSGeometrySegmentFlagData_SegmentBoneDisabledC;

            BSGeometrySegmentFlagData_SetSegmentBoneName(arFlagData, ((unsigned char)v8 | ((unsigned int)(unsigned char)uiSegToZeroMap << 8)) << 8, boneName);
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_StoreSegmentState

// @f4 0x141b9e210  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:63
namespace ns_BSGeometrySegmentData_Init {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(HeapManager *, unsigned *);
extern void *MemoryManager_Allocate(HeapManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(HeapManager *, void *, bool);
struct SegmentStorage {
  static void *operator new[](size_t bytes) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
  }
  static void operator delete[](void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
  }
};
struct Segment : SegmentStorage {
  unsigned start, count, parent, children;
  bool enabled;
  Segment() : start(0), count(0), parent(~0u), children(0), enabled(false) {}
};
struct DrawData : SegmentStorage {
  unsigned start, count;
};
struct BSGeometrySegmentData {
  char state[0x10];
  BSGeometrySegmentSharedData *mapping;
  Segment *segments;
  DrawData *ranges;
  unsigned rangeCount, groupCount, totalCount, triangleCount, wrapIndex;
  unsigned short flags;
  unsigned index(unsigned i) const {
    if (i == wrapIndex)
      i = 0;
    unsigned result = ~0u;
    if (i < groupCount)
      result = mapping ? mapping->pSegmentStarts[i] : i;
    return result;
  }
    void Init(unsigned groups, unsigned triangles);
};
void BSGeometrySegmentData::Init(unsigned auiNumSegments,
                   unsigned auiTotalPrimitives) {
  delete[] segments;
  delete[] ranges;
  segments = 0;
  ranges = 0;
  groupCount = auiNumSegments;
  totalCount = mapping ? mapping->uiTotalNumSegments : auiNumSegments;
  if (totalCount) {
    segments = new Segment[totalCount];
    for (unsigned i = 0; i < totalCount; ++i)
      segments[i].enabled = true;
    for (unsigned i = 0; i < groupCount; ++i) {
      unsigned id = index(i);
      Segment &s = segments[id];
      s.parent = ~0u;
      if (mapping) {
        unsigned next =
            i < groupCount - 1 ? index(i + 1) : totalCount;
        unsigned numChildren = next - id - 1;
        s.children = numChildren;
        unsigned begin = id + 1;
        unsigned end = begin + numChildren;
        for (unsigned j = begin; j < end; ++j) {
          Segment &child = segments[j];
          child.parent = id;
          child.children = 0;
        }
      } else
        s.children = 0;
    }
    ranges = new DrawData[totalCount];
    memset(ranges, 0, sizeof(DrawData) * totalCount);
    rangeCount = 0;
  }
  triangleCount = auiTotalPrimitives;
  flags = 0;
}
}   // namespace ns_BSGeometrySegmentData_Init

// @f4 0x141b9e4d0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:627
namespace ns_BSGeometrySegmentData_RemoveEmptySubSegments {
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* memory, unsigned int* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class BSGeometrySegmentSharedData {
public:
    struct Segment {
        uint32_t userIndex;
        uint32_t material;
        float validCutOffsets[8];
    };

    ~BSGeometrySegmentSharedData();

    long referenceCount;
    const char* sourceName;
    uint32_t segmentCount;
    uint32_t totalSegmentCount;
    uint32_t* segmentIndices;
    Segment* segments;
};

class BSGeometrySegmentData : public NiObject {
    struct Segment {
        uint32_t startIndex;
        uint32_t numPrimitives;
        uint32_t parentIndex;
        uint32_t subSegmentCount;
        uint8_t disableCount;
    };

    struct DrawRange;

    void RemoveEmptySubSegments();

    uint32_t GetSegmentArrayIndex(uint32_t segmentIndex) const
    {
        if (segmentIndex == defaultSegmentIndex) {
            segmentIndex = 0;
        }
        uint32_t arrayIndex = UINT32_MAX;
        if (segmentIndex < segmentCount) {
            if (sharedData) {
                arrayIndex = sharedData->segmentIndices[segmentIndex];
            } else {
                arrayIndex = segmentIndex;
            }
        }
        return arrayIndex;
    }

    BSGeometrySegmentSharedData* sharedData;
    Segment* segments;
    DrawRange* drawRanges;
    uint32_t drawRangeCount;
    uint32_t segmentCount;
    uint32_t totalSegmentCount;
    uint32_t totalNumPrimitives;
    uint32_t defaultSegmentIndex;
};

// src: PC_PDB_2019 0x141b9e4d0
void BSGeometrySegmentData::RemoveEmptySubSegments()
{
    if (!sharedData) {
        return;
    }

    for (uint32_t segmentIndex = 0; segmentIndex < segmentCount; ++segmentIndex) {
        const uint32_t parentIndex = GetSegmentArrayIndex(segmentIndex);
        Segment& parent = segments[parentIndex];
        const uint32_t firstSubSegment = parentIndex + 1;
        const uint32_t endSubSegments = firstSubSegment + parent.subSegmentCount;
        // Compaction brings the next child to the first slot. Only an empty prefix is removed.
        for (uint32_t checked = firstSubSegment; checked < endSubSegments; ++checked) {
            if (segments[firstSubSegment].numPrimitives == 0) {
                --parent.subSegmentCount;
                for (uint32_t nextSegment = segmentIndex + 1; nextSegment < segmentCount; ++nextSegment) {
                    const uint32_t nextParentIndex = GetSegmentArrayIndex(nextSegment);
                    const uint32_t firstChild = nextParentIndex + 1;
                    const uint32_t endChildren = firstChild + segments[nextParentIndex].subSegmentCount;
                    for (uint32_t child = firstChild; child < endChildren; ++child) {
                        segments[child].parentIndex = nextParentIndex - 1;
                    }
                    --sharedData->segmentIndices[nextSegment];
                }

                for (uint32_t moved = firstSubSegment; moved < totalSegmentCount - 1; ++moved) {
                    const uint32_t source = moved + 1;
                    const Segment& sourceSegment = segments[source];
                    Segment& destinationSegment = segments[moved];
                    destinationSegment = sourceSegment;
                    const BSGeometrySegmentSharedData::Segment& sourceShared = sharedData->segments[source];
                    BSGeometrySegmentSharedData::Segment& destinationShared = sharedData->segments[moved];
                    destinationShared = sourceShared;
                }
                --totalSegmentCount;
                --sharedData->totalSegmentCount;
            }
        }
    }

    // The shared data is no longer needed once every remaining entry is a parent segment.
    if (sharedData->segmentCount == sharedData->totalSegmentCount) {
        BSGeometrySegmentSharedData* oldSharedData = sharedData;
        if (oldSharedData) {
            sharedData = 0;
            if (_InterlockedDecrement(&oldSharedData->referenceCount) == 0) {
                oldSharedData->~BSGeometrySegmentSharedData();
                MemoryManager::GetSingleton()->Deallocate(oldSharedData, false);
            }
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_RemoveEmptySubSegments

// @f4 0x141b9e950  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:819
namespace ns_BSGeometrySegmentData_lambda_dbb55ffc_operator_call {
struct Segment {
    unsigned int startIndex;
    unsigned int numPrimitives;
    unsigned int parent;
    unsigned int numSubSegments;
    unsigned int End_y;
};

struct SharedData {
    char unk00[0x18];
    unsigned int* segmentStarts;
};

struct SegmentData {
    char unk00[0x10];
    SharedData* shared;
    Segment* segments;
    char unk20[0xC];
    unsigned int numSegments;
    char unk30[4];
    unsigned int numPrimitives;
    unsigned int wrapSegment;
    bool dirty;

    unsigned int GetIndex(unsigned int aSegment, unsigned int aSubSegment) const
    {
        unsigned int index;
        if (shared) {
            index = shared->segmentStarts[aSegment];
            if (aSubSegment != 0xFF) {
                if (segments[index].numSubSegments <= aSubSegment) {
                    return 0xFFFFFFFF;
                }
                index = index + 1 + aSubSegment;
            }
        } else {
            if (aSubSegment != 0xFF) {
                return 0xFFFFFFFF;
            }
            index = aSegment;
        }
        return index;
    }

    void Disable(unsigned int aSegment, unsigned int aSubSegment)
    {
        unsigned int segment = aSegment == wrapSegment ? 0 : aSegment;
        if (segment < numSegments) {
            unsigned int index = GetIndex(segment, aSubSegment);
            if (index != 0xFFFFFFFF) {
                Segment& entry = segments[index];
                if (aSubSegment == 0xFF) {
                    numPrimitives -= entry.numPrimitives;
                }
                *reinterpret_cast<unsigned __int64*>(&entry.startIndex) = 0;
                dirty = true;
            }
        }
    }
};

struct Closure {
    SegmentData* data;
};

// src: PC_PDB_2019 0x141b9e950
void BSGeometrySegmentData_lambda_dbb55ffc_operator_call(const Closure* closure, unsigned int aSegment)
{
    const Segment& segment = closure->data->segments[closure->data->GetIndex(aSegment, 0xFF)];
    for (unsigned int i = 0; i < segment.numSubSegments; ++i) {
        closure->data->Disable(aSegment, i);
    }
    closure->data->Disable(aSegment, 0xFF);
}
}   // namespace ns_BSGeometrySegmentData_lambda_dbb55ffc_operator_call

// @f4 0x141b9eb60  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1232
namespace ns_BSGeometrySegmentData_lambda_ca1f0a0e_operator_call {
struct Segment
{
    uint32_t uiStartIndex;
    uint32_t uiNumPrimitives;
    uint32_t uiParentArrayIndex;
    uint32_t uiChildCount;
    uint8_t ucDisabledCount;
};
struct BSGeometrySegmentSharedData
{
    void* allocator;
    void* SSFFileName;
    uint64_t countAndCapacity;
    uint32_t* pSegmentStarts;
};
struct BSGeometrySegmentData
{
    void* allocator;
    void* owner;
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    uint64_t pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint64_t activeBank;
    uint32_t uiSegToZeroMap;
};
struct ChannelHandle
{
    BSGeometrySegmentData* registry;
};

void BSGeometrySegmentData_DisableSegment(BSGeometrySegmentData* registry, uint32_t bank, uint32_t channel, uint32_t flags);

uint32_t BSGeometrySegmentData_lambda_ca1f0a0e_operator_call(ChannelHandle* handle, uint32_t aSegmentID)
{
    BSGeometrySegmentData* registry = handle->registry;
    uint32_t bank = static_cast<uint8_t>(aSegmentID >> 16);
    uint32_t channel = static_cast<uint8_t>(aSegmentID >> 8);
    uint32_t index = bank == registry->uiSegToZeroMap ? 0 : bank;

    if (index < registry->uiNumSegments)
    {
        if (registry->spSharedData)
        {
            index = registry->spSharedData->pSegmentStarts[index];
            if (channel != 0xff)
            {
                if (registry->pSegments[index].uiChildCount <= channel)
                    return BSContainer::Continue;
                index += 1 + channel;
            }
        }
        else if (channel != 0xff)
        {
            return BSContainer::Continue;
        }

        if (index != UINT32_MAX && !registry->pSegments[index].ucDisabledCount)
            BSGeometrySegmentData_DisableSegment(registry, bank, channel, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSGeometrySegmentData_lambda_ca1f0a0e_operator_call

// @f4 0x141b9ec10  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1245
namespace ns_BSGeometrySegmentData_lambda_19397571_operator_call {
struct RecordEntry
{
    uint8_t reserved0[0xc];
    uint32_t subCount;
    uint8_t enabled;
    uint8_t reserved1[3];
};

struct GroupTable
{
    uint8_t reserved[0x18];
    uint32_t* firstEntry; // first record of each group
};

struct RecordSet
{
    uint8_t reserved0[0x10];
    GroupTable* groups;
    RecordEntry* entries;
    uint8_t reserved1[0xc];
    uint32_t groupCount;
    uint8_t reserved2[0x8];
    uint32_t defaultGroup;
};

struct RecordCursor
{
    RecordSet* set;

    int32_t BSGeometrySegmentData_lambda_19397571_operator_call(uint32_t packedId);
};

void BSGeometrySegmentData_EnableSegment(RecordSet* set, uint32_t group, uint32_t sub, uint32_t flags);

// Looks up the record named by a packed id (group in bits 16-23, sub-record in bits 8-15) and always returns 1;
// an unknown or enabled record is handed to the fallback routine.
int32_t RecordCursor::BSGeometrySegmentData_lambda_19397571_operator_call(uint32_t aSegmentID)
{
    RecordSet* recordSet = set;
    uint32_t group = (aSegmentID >> 16) & 0xff;
    uint32_t sub = (aSegmentID >> 8) & 0xff;
    uint32_t groupIndex = group == recordSet->defaultGroup ? 0 : group;
    bool found = false;
    uint32_t record = 0;
    if (groupIndex < recordSet->groupCount)
    {
        if (recordSet->groups)
        {
            record = recordSet->groups->firstEntry[groupIndex];
            if (sub == 0xff)
            {
                found = true;
            }
            else if (recordSet->entries[record].subCount > sub)
            {
                record = record + 1 + sub;
                found = true;
            }
        }
        else if (sub == 0xff)
        {
            record = groupIndex;
            found = true;
        }
    }
    if (!found || record == 0xffffffff || recordSet->entries[record].enabled)
    {
        BSGeometrySegmentData_EnableSegment(recordSet, group, sub, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSGeometrySegmentData_lambda_19397571_operator_call

// @f4 0x141b9ecc0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor {
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSFixedString_dtor(void* str);

struct BSFixedString {
    uint64_t pData;
    __forceinline BSFixedString& operator=(const BSFixedString& o) {
        BSFixedString_operator_assign(this, &o);
        return *this;
    }
    __forceinline ~BSFixedString() {
        BSFixedString_dtor(this);
    }
};

struct ScatterEntry {
    uint32_t key;
    BSFixedString value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    BSFixedString* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x141b9ecc0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, ExtractFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    *arFunctor->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor

// @f4 0x141b9edd0  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_41e01226 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern const char* BSGeometrySegmentFlagData_SegmentBoneDefaultC;
void* __fastcall BSFixedString_operator_assign(void* dst, const void* src);
void __fastcall BSFixedString_dtor(void* obj);
}

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    const char* val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // src: PC_PDB_2019 0x141b9edd0
    void PurgeMatchingEntries();
};

void IterScatterTable::PurgeMatchingEntries() {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        if (cur->val == BSGeometrySegmentFlagData_SegmentBoneDefaultC) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                cur->key = next->key;
                BSFixedString_operator_assign(&cur->val, &next->val);
                cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
            toFree->next = 0;
            BSFixedString_dtor(&toFree->val);
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_41e01226

// @f4 0x141b9ef40  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern const char* BSGeometrySegmentFlagData_SegmentBoneDisabledC;
void* __fastcall BSFixedString_operator_assign(void* dst, const void* src);
void __fastcall BSFixedString_dtor(void* obj);
}

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    const char* val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // src: PC_PDB_2019 0x141b9ef40
    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2();
};

void IterScatterTable::BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2() {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        if (cur->val == BSGeometrySegmentFlagData_SegmentBoneDisabledC) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                cur->key = next->key;
                BSFixedString_operator_assign(&cur->val, &next->val);
                cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
            toFree->next = 0;
            BSFixedString_dtor(&toFree->val);
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2

// @f4 0x141b9f0b0  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_uint_BSFixedString {
// An interned engine string; only its destruction is needed here.
// src: RTTI (??1BSFixedString@@QEAA@XZ)
class BSFixedString {
public:
    ~BSFixedString();

    void* data; // +0x00
};

// One entry of the string-keyed map: a hash word, the key and the value.
// src: reasoned name
struct MapEntry {
    uint64_t hash;     // +0x00
    BSFixedString key; // +0x08
    void* value;       // +0x10
};

// The map's counters and its entry array.  src: reasoned name
struct StringMap {
    uint32_t field00; // +0x00
    uint32_t count;   // +0x04
    uint32_t field08; // +0x08
    uint32_t field0c; // +0x0c
    uint8_t pad10[0x10];
    MapEntry* data;   // +0x20
};

// The object carrying the map.  src: reasoned name
struct MapHolder {
    uint8_t pad00[8];
    StringMap map; // +0x08
};

// Releases an entry's value and its key.  src: reasoned name
extern "C" void BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString(void* entry, void* key);

// Copies the source map's entries into the holder.  src: reasoned name
extern "C" void BSTScatterTableBase_ForEachImpl_uint_BSFixedString(StringMap* source, MapHolder** target);

// Empties the target map and then refills it from the source map.
// src: reasoned name
void AssignMap(MapHolder* source, MapHolder* arRhs)
{
    if (source == arRhs)
        return;

    if (arRhs->map.data != NULL) {
        MapEntry* entry = arRhs->map.data;
        uint32_t remaining = arRhs->map.count;
        while (remaining != 0) {
            --remaining;
            if (entry->value != NULL) {
                BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString(entry, &entry->key);
                entry->value = NULL;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
    } else {
        arRhs->map.count = 0;
    }

    arRhs->map.field08 = arRhs->map.count;
    arRhs->map.field0c = arRhs->map.count;

    MapHolder* holder = arRhs;
    BSTScatterTableBase_ForEachImpl_uint_BSFixedString(&source->map, &holder);
}
}   // namespace ns_BSTHashMapBase_CopyTo_uint_BSFixedString

// @f4 0x141b9f380  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_uint_BSFixedString {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_BGSSaveLoadManager(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_uint_BSFixedString(void* tbl);
}

struct BSFixedString {
    uint8_t data[8];
};

struct Entry {
    uint32_t key;
    uint8_t pad_kv[4];
    BSFixedString val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint32_t& k, const BSFixedString& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_BGSSaveLoadManager(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_uint_BSFixedString(this);
            } while (!BSTScatterTableKernel_SetAt_BGSSaveLoadManager(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct DstWrap {
    Outer* inner;
};

struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x141b9f380
    void ForEachImpl(DstWrap* dst);
};

void SrcTable::ForEachImpl(DstWrap* aFunctor)
{
    Entry* cur = NULL;
    Entry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        aFunctor->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_uint_BSFixedString

// @f4 0x141b9f4a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_19397571 {
struct Entry
{
    uint32_t code;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* next;
};

struct Container
{
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

struct ValueMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t* values;
};

struct Record
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t limit;
    uint8_t flag;
    uint8_t unk11;
    uint16_t unk12;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    ValueMap* valueMap;
    Record* records;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t count;
    uint64_t unk30;
    uint32_t sentinel;
    uint32_t unk3c;
};

void BSGeometrySegmentData_EnableSegment(Context* context, uint32_t category, uint32_t slot, uint32_t flags);

// src: PC_PDB_2019 0x141b9f4a0
void BSTScatterTableBase_ForEachImpl_lambda_19397571(Container* container, Context** aFunctor)
{
    Entry* entry = 0;
    Entry* firstEnd = 0;
    if (container->entries != 0)
    {
        entry = container->entries;
        firstEnd = entry + container->count;
        bool keepGoing = true;
        while (keepGoing)
        {
            if (entry >= firstEnd) break;
            if (entry->next != 0) break;
            ++entry;
        }
    }

    Entry* end = 0;
    if (container->entries != 0)
        end = container->entries + container->count;
    else
        end = 0;

    if (entry == end)
        return;

    while (entry != end)
    {
        uint32_t code = entry->code;
        uint32_t category = (code >> 16) & 0xFF;
        uint32_t slot = (code >> 8) & 0xFF;
        Context* context = *aFunctor;
        uint32_t index = category == context->sentinel ? 0 : category;
        uint32_t mapped = index;
        if (index >= context->count)
            goto issue;
        if (context->valueMap != 0)
        {
            mapped = context->valueMap->values[index];
            if (slot != 0xFF)
            {
                if (context->records[mapped].limit <= slot)
                    goto issue;
                mapped += slot + 1;
            }
        }
        else if (slot != 0xFF)
        {
            goto issue;
        }
        if (mapped == 0xFFFFFFFF)
            goto issue;
        if (context->records[mapped].flag == 0)
            goto advance;
    issue:
        BSGeometrySegmentData_EnableSegment(context, category, slot, 0);
    advance:
        do
        {
            ++entry;
        } while (entry < firstEnd && entry->next == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_19397571

// @f4 0x141b9f5d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c5a5463f {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pString == arRHS.pString; }
    const char* pString;
};
// A static BSFixedString (unnamed in the symbol map).
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

// The lambda passed to ForEach (captures the result by reference): stop at the first matching name.
struct FindDisabledSegmentFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, const BSFixedString& arName) const
    {
        if (arName == BSGeometrySegmentFlagData_SegmentBoneDisabledC)
            rbResult = false;
        return rbResult ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& rbResult;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<FindDisabledSegmentFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x141b9f5d0
void BSTScatterTableBase_ForEachImpl_lambda_c5a5463f(const TargetTable* apTable, const FindDisabledSegmentFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c5a5463f

// @f4 0x141b9f660  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e {
struct Segment {
  unsigned uiFirstIndex, uiTriangles, uiParent, uiChildren;
  unsigned char ucDisabledCount;
};

struct BSGeometrySegmentSharedData {
  void *pMetadata[3];
  unsigned *pSegmentStarts;
};

struct BSGeometrySegmentData {
  void *vtable;
  unsigned uiRefCount;
  BSGeometrySegmentSharedData *pMap;
  Segment *pSegments;
  void *pMaterials;
  unsigned uiCapacity, uiSegmentCount, uiTotalCount, uiMaterialCount, uiDefaultSegment;
  bool bDirty;

  __forceinline unsigned GetFlatIndex(unsigned auiSegment, unsigned auiSubSegment) const {
    auiSegment = auiSegment == uiDefaultSegment ? 0u : auiSegment;
    unsigned uiIndex = ~0u;
    if (auiSegment < uiSegmentCount) {
      if (pMap) {
        unsigned uiFirst = pMap->pSegmentStarts[auiSegment];
        if (auiSubSegment == 0xff)
          uiIndex = uiFirst;
        else if (pSegments[uiFirst].uiChildren > auiSubSegment)
          uiIndex = (1 + auiSubSegment) + uiFirst;
      } else if (auiSubSegment == 0xff)
        uiIndex = auiSegment;
    }
    return uiIndex;
  }
  __forceinline bool IsSegmentEnabled(unsigned auiSegment, unsigned auiSubSegment) const {
    unsigned uiIndex = GetFlatIndex(auiSegment, auiSubSegment);
    return uiIndex != ~0u && !pSegments[uiIndex].ucDisabledCount;
  }
  void DisableSegment(unsigned auiSegment, unsigned auiSubSegment, bool abForce);
  // the compiler inlines one level of DisableSegment; its inner call stays out of line
  __forceinline void DisableSegmentInline(unsigned auiSegment, unsigned auiSubSegment) {
    unsigned uiIndex = GetFlatIndex(auiSegment, auiSubSegment);
    if (uiIndex != ~0u && ++pSegments[uiIndex].ucDisabledCount) {
      bDirty = true;
      if (auiSubSegment != 0xff && IsSegmentEnabled(auiSegment, 0xff))
        DisableSegment(auiSegment, 0xff, false);
    }
  }
};

struct SegmentNameEntry {
  unsigned uiKey;
  BSFixedString value;
  SegmentNameEntry *pNext;
};

struct SegmentNameTable {
  unsigned uiPad;
  unsigned uiCapacity;
  char pad8[0x18];
  SegmentNameEntry *pTable;
};

struct SegmentNameIterator {
  SegmentNameEntry *pCurrent;
  SegmentNameEntry *pEnd;
  SegmentNameIterator() : pCurrent(0), pEnd(0) {}
  void Begin(SegmentNameEntry *apCurrent, SegmentNameEntry *apEnd) {
    pCurrent = apCurrent;
    pEnd = apEnd;
    while (!AtOccupiedOrEnd(pCurrent, pEnd))
      ++pCurrent;
  }
  static bool AtOccupiedOrEnd(const SegmentNameEntry *apEntry, const SegmentNameEntry *apEnd) {
    return apEntry >= apEnd || apEntry->pNext;
  }
  void operator++() {
    do
      ++pCurrent;
    while (pCurrent < pEnd && !pCurrent->pNext);
  }
};

// captures of the lambda, in order
struct DisableSegmentsLambda {
  BSGeometrySegmentData *pThis;
  __forceinline void operator()(unsigned auiKey, const BSFixedString &arName) const {
    unsigned uiSegment = (auiKey >> 16) & 0xff;
    unsigned uiSubSegment = (auiKey >> 8) & 0xff;
    if (pThis->IsSegmentEnabled(uiSegment, uiSubSegment))
      pThis->DisableSegmentInline(uiSegment, uiSubSegment);
  }
};

// src: PC_PDB_2019 0x141b9f660
// BSTScatterTableBase<...unsigned int, BSFixedString...>::ForEachImpl<lambda>
void BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e(const SegmentNameTable *self, const DisableSegmentsLambda &aFunctor) {
  SegmentNameIterator it;
  if (self->pTable)
    it.Begin(self->pTable, self->pTable + self->uiCapacity);
  SegmentNameEntry *pLast = self->pTable ? self->pTable + self->uiCapacity : 0;
  for (; it.pCurrent != pLast; ++it)
    aFunctor(it.pCurrent->uiKey, it.pCurrent->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e

// @f4 0x141b9f850  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_unsigned_short {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t source, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_unsigned_short(NiBinaryStream* is, uint64_t apValue, uint32_t auiNumEls)
{
    is->m_uiAbsoluteCurrentPos += is->DoRead(apValue, (uint64_t)auiNumEls * 2);
}
}   // namespace ns_NiBinaryStreamLoad_unsigned_short

// @f4 0x141b9f870  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
// Stream helper: writes a run of 16-bit characters and advances the position.
struct CharStream
{
    virtual ~CharStream();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual void Vf5();
    virtual unsigned long long WriteBytes(const void* data, unsigned long long byteCount);
    unsigned long long position;
};
void NiBinaryStreamSave_unsigned_short(CharStream* stream, const unsigned short* chars, unsigned int count)
{
    unsigned long long written = stream->WriteBytes(chars, count * 2u);
    stream->position += written;
}

// @f4 0x141b9f890  gamebryo/corelibs/nimain/NiStream.inl:28
namespace ns_NiStreamLoadBinary_char_NiStream_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<char>(NiStream& stream, char* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_char_NiStream_uint

// @f4 0x141b9f8c0  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_unsigned_short_BSGeometrySegmentData {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

void NiStreamLoadBinary_unsigned_short(NiStream* kStream, uint64_t value)
{
    NiBinaryStream* subObject = kStream->m_pkIstr;
    uint64_t result = subObject->DoRead(value, 2);
    subObject->m_uiAbsoluteCurrentPos += result;
}
}   // namespace ns_NiStreamLoadBinary_unsigned_short_BSGeometrySegmentData

// @f4 0x141b9f8f0  gamebryo/corelibs/nimain/NiStream.inl:28
namespace ns_NiStreamLoadBinary_unsigned_int_BSGeometrySegmentData {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<uint32_t>(NiStream& stream, uint32_t* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_int_BSGeometrySegmentData

// @f4 0x141b9f920  gamebryo/corelibs/nimain/NiStream.inl:22
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadBinary_bool_NiStream(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_bool_NiStream(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}

// @f4 0x141b9f950  gamebryo/corelibs/nimain/NiStream.inl:55
namespace ns_NiStreamSaveBinary_char_NiStream_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<char>(NiStream& stream, char* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace ns_NiStreamSaveBinary_char_NiStream_uint

// @f4 0x141b9f980  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_unsigned_short_BSGeometrySegmentData {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_unsigned_short(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_unsigned_short_BSGeometrySegmentData

// @f4 0x141b9f9b0  gamebryo/corelibs/nimain/NiStream.inl:55
namespace ns_NiStreamSaveBinary_unsigned_int_BSGeometrySegmentData {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint32_t>(NiStream& stream, uint32_t* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace ns_NiStreamSaveBinary_unsigned_int_BSGeometrySegmentData

// @f4 0x141b9fc70  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BSGeometrySegmentSharedData {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSGeometrySegmentSharedData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BSGeometrySegmentSharedData(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSGeometrySegmentSharedData_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_BSGeometrySegmentSharedData

// @f4 0x141b9fcd0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:124
namespace ns_BSGeometrySegmentSharedData_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableBase_dtor_uint_BSFixedString(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSGeometrySegmentSharedData {
    uint8_t unk00[8];
    uint8_t unk08[0x10];
    void* pSegmentStarts;
    void* pPerSegmentSharedData;
    uint8_t unk28[8];
    uint8_t unk30[0x28];
    uint8_t unk58[0x10];
};

extern "C" void BSGeometrySegmentSharedData_dtor(BSGeometrySegmentSharedData* self)
{
    void* p18 = self->pSegmentStarts;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p18, false);

    void* p20 = self->pPerSegmentSharedData;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p20, false);

    BSFixedString_dtor(&self->unk58);
    BSTScatterTableBase_dtor_uint_BSFixedString(&self->unk30);
    BSFixedString_dtor(&self->unk08);
}
}   // namespace ns_BSGeometrySegmentSharedData_dtor

// @f4 0x141b9fd90  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_uint_BSFixedString {
// Stand-in for BSFixedString; its copy constructor is BSFixedString_operator_assign.
class BSFixedString_operator_assign_
{
public:
    BSFixedString_operator_assign_(const BSFixedString_operator_assign_& other) throw();

    const char* data;
};

struct Entry
{
    Entry(const Entry& other) throw();

    uint32_t id;                            // 0x00
    BSFixedString_operator_assign_ name;       // 0x08
    uint64_t value;                         // 0x10
};

Entry::Entry(const Entry& aRhs) throw() : id(aRhs.id), name(aRhs.name), value(aRhs.value)
{
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_uint_BSFixedString

// @f4 0x141b9fdd0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSGeometrySegmentData {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSGeometrySegmentSharedData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSGeometrySegmentData(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            BSGeometrySegmentSharedData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSGeometrySegmentData

// @f4 0x141b9fe50  bssystem/BSTSmartPointer.h:175
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSGeometrySegmentSharedData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSGeometrySegmentData_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSGeometrySegmentSharedData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}

// @f4 0x141b9ff90  bscore/bsthashmap.h:435
void BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_uint_BSFixedString(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator(v1);
    return 1;
}

// @f4 0x141b9ffb0  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSFixedString {
void BSFixedString_operator_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSFixedString(void* apArg1, void* apArg2, void* arValue)
{
    BSFixedString_operator_assign(*(void**)apArg1, arValue);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSFixedString

// @f4 0x141b9ffd0
namespace ns_BSGeometrySegmentData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSGeometrySegmentData;

void BSGeometrySegmentData_dtor(BSGeometrySegmentData* object);  // BSGeometrySegmentData's destructor

// src: RTTI (slot 0 of BSGeometrySegmentData's vtable, .?AVBSGeometrySegmentData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSGeometrySegmentData* object, unsigned int flags)
{
    BSGeometrySegmentData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSGeometrySegmentData_scalar_deleting_dtor

// @f4 0x141ba0030
namespace ns_BSGeometrySegmentSharedData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGeometrySegmentSharedData_dtor(void*, int);

void* BSGeometrySegmentSharedData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGeometrySegmentSharedData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSGeometrySegmentSharedData_scalar_deleting_dtor

// @f4 0x141ba00a0  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData {
void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void*, void*);

int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData(void* apArg1, void* amValue)
{
    void* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(apArg1, amValue);
    if (result != 0)
    {
        *(int*)result = *(int*)amValue;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData

// @f4 0x141ba00d0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData_2 {
void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void*, void*);

int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData_2(void* apArg1, void* arElem)
{
    void* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(apArg1, arElem);
    if (result != 0)
    {
        *(int*)result = *(int*)arElem;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData_2

// @f4 0x141ba0100  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Begin {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Begin

// @f4 0x141ba0330  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:201
namespace ns_BSGeometrySegmentData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSGeometrySegmentData_ms_RTTI;

class BSGeometrySegmentData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGeometrySegmentData::GetRTTI() const
{
    return &BSGeometrySegmentData_ms_RTTI;
}
}   // namespace ns_BSGeometrySegmentData_GetRTTI

// @f4 0x141ba0340  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:341
namespace ns_BSGeometrySegmentData_Segment_QEnabled {
struct Record
{
    unsigned __int64 field00, field08;
    unsigned char value;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero(const Record* record)
{
    return record->value == 0;
}
}   // namespace ns_BSGeometrySegmentData_Segment_QEnabled

// @f4 0x141ba0350  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:156
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* BSGeometrySegmentSharedData_QSegmentsEnabledData(UnkObject* self) {
    return &self->unk28;
}

// @f4 0x141ba0360  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSGeometrySegmentSharedData_Release {
class MemoryManager;

struct BSGeometrySegmentSharedData {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSGeometrySegmentSharedData_dtor(BSGeometrySegmentSharedData* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(BSGeometrySegmentSharedData* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        BSGeometrySegmentSharedData_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSGeometrySegmentSharedData_Release

// @f4 0x141ba03b0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_BSFixedString {
// BSTHashMapBase_RemoveAt_uint_BSFixedString: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint_BSFixedString(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint_BSFixedString(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_BSFixedString

// @f4 0x141ba0410  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_BSTScatterTableHeapAllocator {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSFixedString_BSTScatterTableHeapAllocator(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x141ba0440  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_Iterator {
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, int seed);
    void BSFixedString_operator_assign(void* dst, const void* src);
    void BSFixedString_dtor(void* slot);
}

struct Entry {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;
    Iter RemoveAtImpl(Iter pos);
};

// Erases an occupied string-valued scatter-table entry and returns the next valid iterator.
// src: PC_PDB_2019 0x141ba0440
Iter Table::RemoveAtImpl(Iter aWhere) {
    Entry* cur = aWhere.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                BSFixedString_operator_assign(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            BSFixedString_dtor(&toFree->val);
            ++freeCount;
        }
        bool go = true;
        Entry* end = aWhere.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = aWhere.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_Iterator

// @f4 0x141ba0540  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString(Map* self, const uint32_t& aKey, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(self, self->m_table, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x141ba05a0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve {
extern "C" void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t align);

struct BSTObjectArena_Reserve_BGSBodyPartDefs_Struct
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(BSTObjectArena_Reserve_BGSBodyPartDefs_Struct* self)
{
    void* node = self->unk18;
    if (node != nullptr)
    {
        if (self->unk28 != (uint8_t*)node + 0x80)
        {
            goto have_node;
        }
    }

    {
        void* next = self->unk20;
        if (next != nullptr)
        {
            self->unk20 = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = ScrapHeap_Allocate(self->unk00, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->unk10) = node;
            self->unk10 = link;
        }

        self->unk18 = node;
        self->unk28 = node;
        if (self->unk30 == nullptr)
        {
            self->unk30 = node;
        }
    }

have_node:
    void* result = self->unk28;
    ++self->unk38;
    self->unk28 = (uint8_t*)result + 4;
    return result;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve

// @f4 0x141ba0690  bscore/BSTObjectArena.h:555
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x142aeea80  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:23
namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDefaultC {
class BSFixedString;

extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC();

// src: The initializer's string literal supplies the name.
void InitializeGenericFixedString()
{
    BSFixedString_ctor_char(&BSGeometrySegmentFlagData_SegmentBoneDefaultC, "Generic");
    atexit_atonexit(atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC);
}
}   // namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDefaultC

// @f4 0x142aeeab0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:24
namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDisabledC {
class BSFixedString;

extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSGeometrySegmentFlagData_SegmentBoneDisabledC()
{
    BSFixedString_ctor_char(&BSGeometrySegmentFlagData_SegmentBoneDisabledC, "Disabled");
    atexit_atonexit(atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC);
}
}   // namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDisabledC

// @f4 0x142aeeae0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:19
namespace ns_init_BSGeometrySegmentData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGeometrySegmentData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGeometrySegmentData type by name.  src: STRING "BSGeometrySegmentData"
void init_BSGeometrySegmentData_ms_RTTI()
{
    NiRTTI_ctor(&BSGeometrySegmentData_ms_RTTI, "BSGeometrySegmentData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSGeometrySegmentData_ms_RTTI

// @f4 0x142bfdfd0
namespace ns_atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSGeometrySegmentFlagData_SegmentBoneDefaultC;
void BSFixedString_dtor(void *object);

void atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC() { BSFixedString_dtor(&BSGeometrySegmentFlagData_SegmentBoneDefaultC); }
}   // namespace ns_atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC

// @f4 0x142bfdfe0
namespace ns_atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC;
void BSFixedString_dtor(void *object);

void atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC() { BSFixedString_dtor(&BSGeometrySegmentFlagData_SegmentBoneDisabledC); }
}   // namespace ns_atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC
