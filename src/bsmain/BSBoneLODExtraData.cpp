// Functions of bsmain/BSBoneLODExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray_inst.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/NiStream.h"
#include "types/BSBoneLODTuple.h"
#include "types/BSBoneLODExtraData.h"

// @f4 0x141cf8c00  bsmain/BSBoneLODExtraData.cpp:233
namespace ns_BSBoneLODTuple_SaveBinary {
struct BSBoneLODTuple
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(BSBoneLODTuple* result, int count);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

void NiStream_SaveFixedString(NiStream* source, uint8_t* data);

void BSBoneLODTuple_SaveBinary(BSBoneLODTuple* result, NiStream& arStream)
{
    NiBinaryStream* accumulator = arStream.m_pkOstr;
    uint64_t added = accumulator->DoWrite(result, 4);
    accumulator->m_uiAbsoluteCurrentPos += added;
    NiStream_SaveFixedString(&arStream, &result->unknown008);
}
}   // namespace ns_BSBoneLODTuple_SaveBinary

// @f4 0x141cf8c60  bsmain/BSBoneLODExtraData.cpp:225
namespace ns_BSBoneLODTuple_LoadBinary {
struct BinaryInput;
typedef size_t (*ReadBytes)(BinaryInput*, void*, uint32_t);

struct BinaryInput
{
    const char* dispatch;
    size_t bytesRead;

    size_t Read(void* data, uint32_t size)
    {
        return (*reinterpret_cast<const ReadBytes*>(dispatch + 0x28))(this, data, size);
    }
};

struct NiStream
{
    BinaryInput* Input()
    {
        return *reinterpret_cast<BinaryInput**>(reinterpret_cast<char*>(this) + 0x398);
    }
};

struct BSFixedString
{
    const char* pData;
};

struct BSBoneLODTuple
{
    uint32_t uiDistance;
    BSFixedString BoneName;
    void LoadBinary(NiStream& reader);
};

void NiStream_LoadFixedString(NiStream* reader, BSFixedString* name);

void BSBoneLODTuple::LoadBinary(NiStream& arStream)
{
    BinaryInput* input = arStream.Input();
    input->bytesRead += input->Read(&uiDistance, sizeof(uiDistance));
    NiStream_LoadFixedString(&arStream, &BoneName);
}
}   // namespace ns_BSBoneLODTuple_LoadBinary

// @f4 0x141cf8cc0  bsmain/BSBoneLODExtraData.cpp:60
namespace ns_BSBoneLODExtraData_CreateClone {
class BSBoneLODExtraData;

BSBoneLODExtraData* BSBoneLODExtraData_CreateClone(BSBoneLODExtraData* self)
{
    return self;
}
}   // namespace ns_BSBoneLODExtraData_CreateClone

// @f4 0x141cf8cd0  bsmain/BSBoneLODExtraData.cpp:68
namespace ns_BSBoneLODExtraData_CopyMembers {
struct BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString* name, const BSFixedString* other);
extern void BSFixedString_dtor(BSFixedString* name);

struct BSFixedString {
    const char* data;

    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, &other); }
    ~BSFixedString() { BSFixedString_dtor(this); }
};

struct Entry {
    uint32_t id;
    BSFixedString name;
};

struct EntryList {
    char header[0x18];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void NiExtraData_CopyMembers(EntryList* list, EntryList* target);
extern void BSBoneLODExtraData_AddBoneLODData(EntryList* target, uint32_t id, BSFixedString* name) throw();

// src: reasoned name (copies the base data, then adds every entry to the target)
void EntryList_CopyTo(EntryList* list, EntryList* pDest)
{
    NiExtraData_CopyMembers(list, pDest);
    for (uint32_t i = 0; i < list->base.size; ++i) {
        Entry boneLODData = static_cast<Entry*>(list->allocator.data)[i];
        BSBoneLODExtraData_AddBoneLODData(pDest, boneLODData.id, &boneLODData.name);
    }
}
}   // namespace ns_BSBoneLODExtraData_CopyMembers

// @f4 0x141cf8e40  bsmain/BSBoneLODExtraData.cpp:109
void NiExtraData_LinkObject();

void BSBoneLODExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141cf8e50  bsmain/BSBoneLODExtraData.cpp:119
namespace ns_BSBoneLODExtraData_RegisterStreamables {

// src: reasoned layout. One bone LOD entry (16 bytes): its bone name at +0x08.
struct BoneLODEntry {
    uint32_t distance;       // 00
    uint32_t unk04;
    BSFixedString boneName;  // 08
};

// src: RTTI (.?AVBSBoneLODExtraData@@); fields from this function
class BSBoneLODExtraData {
public:
    virtual ~BSBoneLODExtraData();

    void* unk08;
    void* m_kName_pData;
    BoneLODEntry* entries;   // 18 (array storage)
    uint32_t entryCapacity;  // 20
    uint32_t unk24;
    uint32_t entryCount;     // 28
};

bool NiExtraData_RegisterStreamables(BSBoneLODExtraData* data, NiStream& stream);  // NiExtraData::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSBoneLODExtraData) and RTTI.
// Registers the base extra data, then each bone name, stopping at the first that fails.
bool RegisterStreamables(BSBoneLODExtraData* data, NiStream& arStream)
{
    bool result = NiExtraData_RegisterStreamables(data, arStream);
    if (result) {
        BoneLODEntry* it = data->entryCount == 0 ? 0 : data->entries;
        BoneLODEntry* end = data->entryCount == 0 ? 0 : data->entries + data->entryCount;
        for (; it != end; ++it) {
            result = arStream.RegisterFixedString(it->boneName);
            if (!result) {
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_BSBoneLODExtraData_RegisterStreamables

// @f4 0x141cf8ed0  bsmain/BSBoneLODExtraData.cpp:138
namespace ns_BSBoneLODExtraData_SaveBinary {
// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    char pad[0x3a0];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};


// NiExtraData::SaveBinary // src: PDB 1.10.155
extern "C" void NiExtraData_SaveBinary(BSBoneLODExtraData *self, NiStream *stream);

// NiStream::SaveFixedString // src: PDB 1.10.155
extern "C" void NiStream_SaveFixedString(NiStream *stream, BSFixedString *string);

// BSBoneLODExtraData::SaveBinary // src: PDB 1.10.155
extern "C" void __fastcall BSBoneLODExtraData_SaveBinary(BSBoneLODExtraData *self, NiStream& arStream)
{
    NiExtraData_SaveBinary(self, &arStream);
    unsigned int boneLODCount = self->BoneLODA.size;
    NiBinaryStream *ostr = arStream.m_pkOstr;
    ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, &boneLODCount, 4u);

    for (unsigned int i = 0; i < boneLODCount; ++i)
    {
        ostr = arStream.m_pkOstr;
        BSFixedString *entry = (BSFixedString *)((char *)self->BoneLODA.data + (uint64_t)i * 16);
        ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, entry, 4u);
        NiStream_SaveFixedString(&arStream, entry + 1);
    }
}
}   // namespace ns_BSBoneLODExtraData_SaveBinary

// @f4 0x141cf8f80  bsmain/BSBoneLODExtraData.cpp:156
void NiExtraData_IsEqual();

void BSBoneLODExtraData_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}

// @f4 0x141cf9070  bsmain/BSBoneLODExtraData.cpp:31
namespace ns_BSBoneLODExtraData_ctor {
// Stand-in for the NiExtraData base object (0x18 bytes).
struct NiExtraData {
    NiExtraData();
    virtual ~NiExtraData();
    unsigned char pad[0x10];
};

// The BoneLODA array's two storage helpers; its constructor is inlined into
// the enclosing constructor by the compiler.
struct BoneLODArray {
    BSTArrayHeapAllocator allocator; // +0x00 (this+0x18)
    BSTArrayBase arrayBase;          // +0x10 (this+0x28)
    BoneLODArray();
};

// BSBoneLODExtraData: NiExtraData base at +0x00, BoneLODA at +0x18.
struct BSBoneLODExtraData : NiExtraData {
    BoneLODArray BoneLODA;
    BSBoneLODExtraData();
};

extern "C" {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);
void NiExtraData_SetName(void* self, const char* data);
extern char BSBoneLODExtraData_TagS[];
}

BoneLODArray::BoneLODArray()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&arrayBase);
}

// src: PC_PDB_2019 0x141cf9070
BSBoneLODExtraData::BSBoneLODExtraData()
{
    NiExtraData_SetName(this, BSBoneLODExtraData_TagS);
}
}   // namespace ns_BSBoneLODExtraData_ctor

// @f4 0x141cf90d0  bsmain/BSBoneLODExtraData.cpp:37
namespace ns_BSBoneLODExtraData_dtor {
// Stand-in for the base extra-data class; its destructor is NiExtraData_dtor.
class NiExtraData_dtor_
{
public:
    virtual ~NiExtraData_dtor_();

    char pad08[0x18 - 0x8];
};

// Stand-in for the member at 0x18; its destructor is BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor.
class BoneLODList_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor
{
public:
    ~BoneLODList_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor() throw();

    void* data[2];
};

// src: RTTI (vtable ??_7BSBoneLODExtraData@@6B@)
class BSBoneLODExtraData : public NiExtraData_dtor_
{
public:
    virtual ~BSBoneLODExtraData();

    BoneLODList_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor bones;   // 0x18
};

BSBoneLODExtraData::~BSBoneLODExtraData()
{
}
}   // namespace ns_BSBoneLODExtraData_dtor

// @f4 0x141cf9230  bsmain/BSBoneLODExtraData.cpp:174
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBoneLODExtraData_CreateObject();

void CreateNS_BSBoneLODExtraData_Create(void)
{
    BSBoneLODExtraData_CreateObject();
    return;
}

// @f4 0x141cf9240  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSBoneLODTuple {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
private:
    const char* data;
};

class BSBoneLODTuple {
    unsigned distance;
    BSFixedString boneName;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141cf9240
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::ConstructItems<const BSBoneLODTuple&>(
    unsigned, unsigned, const BSBoneLODTuple&);
}   // namespace ns_BSTArray_ConstructItems_BSBoneLODTuple

// @f4 0x141cf92a0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSBoneLODTuple {

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted_BSBoneLODTuple(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x141cf92a0
template unsigned int FindFirstGreaterEqualSorted_BSBoneLODTuple<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace ns_FindFirstGreaterEqualSorted_BSBoneLODTuple

// @f4 0x141cf9320  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSBoneLODTuple_ArrayQuickSortFunctor_bool {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
class BGSProcedureTreeSimultaneousExecState
{
public:
    struct ChildInfo
    {
        bool operator>(const ChildInfo& arOther) const { return iIndex > arOther.iIndex; }
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted_141cf9320(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x141cf9320
template <>
unsigned int FindFirstGreaterEqualSorted_141cf9320<BGSProcedureTreeSimultaneousExecState::ChildInfo, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>, BSTArrayHeapAllocator, BGSProcedureTreeSimultaneousExecState::ChildInfo>(const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray, const BGSProcedureTreeSimultaneousExecState::ChildInfo& arKey, const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSBoneLODTuple_ArrayQuickSortFunctor_bool

// @f4 0x141cf93c0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BSBoneLODTuple {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_BSBoneLODTuple(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_BSBoneLODTuple(SortedPointerArray* arArray, ArrayEntry* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_BSBoneLODTuple(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BSBoneLODTuple

// @f4 0x141cf9400  bscore/bstarrayalg.inl:346
namespace ns_SortedInsert_BSBoneLODTuple_BSTArrayHeapAllocator {
class BSBoneLODTuple {
    unsigned distance;
    BSFixedString boneName;
public:
    bool operator>(const BSBoneLODTuple& other) const { return distance > other.distance; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141cf9400
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>&, const BSBoneLODTuple&);
}   // namespace ns_SortedInsert_BSBoneLODTuple_BSTArrayHeapAllocator

// @f4 0x141cf9490  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141cf94d0  bsmain/BSBoneLODExtraData.h:45
namespace ns_BSBoneLODTuple_ctor_BSBoneLODExtraData {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSBoneLODTuple_ctor_BSBoneLODExtraData(uint64_t self, const BSBoneLODTuple* aBoneLOD)
{
    const uint32_t value1 = aBoneLOD->uiDistance;
    *reinterpret_cast<uint32_t*>(self) = value1;
    BSFixedString_ctor_2((self + 8), (reinterpret_cast<uint64_t>(aBoneLOD) + 8));
    return self;
}
}   // namespace ns_BSBoneLODTuple_ctor_BSBoneLODExtraData

// @f4 0x141cf9500  bsmain/BSBoneLODExtraData.h:44
namespace ns_BSBoneLODTuple_ctor_uint {
void* BSFixedString_ctor_2(void* self, const void* src) throw();

struct Obj_BSBoneLODTuple_ctor_uint
{
    uint32_t id;
    void* sub;
};

Obj_BSBoneLODTuple_ctor_uint* BSBoneLODTuple_ctor_uint(Obj_BSBoneLODTuple_ctor_uint* self, uint32_t auiDistance, const void* aBoneName) throw()
{
    self->id = auiDistance;
    BSFixedString_ctor_2(&self->sub, aBoneName);
    return self;
}
}   // namespace ns_BSBoneLODTuple_ctor_uint

// @f4 0x141cf9520  bsmain/BSBoneLODExtraData.h:43
namespace ns_BSBoneLODTuple_ctor_BSBoneLODExtraData_2 {
uint64_t BSFixedString_ctor_char(uint64_t, uint64_t);

extern unsigned char str_empty[];

uint64_t BSBoneLODTuple_ctor_BSBoneLODExtraData_2(uint64_t self)
{
    *reinterpret_cast<uint32_t*>(self) = 0;
    BSFixedString_ctor_char((self + 8), reinterpret_cast<uintptr_t>(str_empty));
    return self;
}
}   // namespace ns_BSBoneLODTuple_ctor_BSBoneLODExtraData_2

// @f4 0x141cf9550  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedEntry {
    uint64_t key;
    BSFixedString name;
};

struct NamedEntryArray {
    void BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Destroys the array.
void NamedEntryArray::BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor() {
    if (allocator.data) {
        uint32_t count = base.size;
        if (count) {
            NamedEntry* entry = static_cast<NamedEntry*>(allocator.data);
            uint64_t remaining = count;
            do {
                entry->~NamedEntry();
                ++entry;
            } while (--remaining);
        }
        allocator.Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor

// @f4 0x141cf95f0  bsmain/BSBoneLODExtraData.h:49
void BSFixedString_operator_assign(void* apThis, void* apOther);

char* BSBoneLODTuple_operator_assign(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	BSFixedString_operator_assign(apThis + 8, apOther + 8);
	return apThis;
}

// @f4 0x141cf9690
namespace ns_BSBoneLODExtraData_scalar_deleting_dtor {
// BSBoneLODExtraData vftable  // src: RTTI
extern const unsigned char BSBoneLODExtraData_vftable[];
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// BSBoneLODExtraData  // src: PDB 1.10.155
struct BSBoneLODExtraData {
    const unsigned char* vftable;  // 0x00
    char pad_08[0x10];             // 0x08 - 0x17 (padding to BoneLODA at 0x18)
};

// BSTArray<BSBoneLODTuple,BSTArrayHeapAllocator>::~BSTArray  // src: PDB 1.10.155
void BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor(void* pBoneLODA);
// NiExtraData::~NiExtraData  // src: PDB 1.10.155
void NiExtraData_dtor(BSBoneLODExtraData* thisObj);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, bool zero);

// BSBoneLODExtraData::`scalar deleting destructor'  // src: PDB 1.10.155
BSBoneLODExtraData* BSBoneLODExtraData_scalar_deleting_dtor(BSBoneLODExtraData* thisObj, int flags)
{
    thisObj->vftable = BSBoneLODExtraData_vftable;
    BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_dtor((char*)thisObj + 0x18);
    NiExtraData_dtor(thisObj);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisObj, false);
    }
    return thisObj;
}
}   // namespace ns_BSBoneLODExtraData_scalar_deleting_dtor

// @f4 0x141cf9700
namespace ns_BSBoneLODTuple_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSBoneLODTuple_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSBoneLODTuple_scalar_deleting_dtor

// @f4 0x141cf9760  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void* member);

struct _141cf9760_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x8];
    ~_141cf9760_Elem() { BSFixedString_dtor(member); }
};

struct _ElementArray_141cf9760 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_141cf9760_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_141cf9760_Elem();
            ++p;
        }
    }

    void ClearElements_141cf9760(bool dealloc);
};

// Destroys all array elements via BSFixedString_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_141cf9760::ClearElements_141cf9760(bool abFreeMemory) {
    if (data) {
        if (size) {
            DestroyItems((_141cf9760_Elem*)data, size);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_Clear

// @f4 0x141cf97d0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_ConstructDefaultItems {
class BSFixedString;
extern const char str_empty[];
extern void BSFixedString_ctor_char(BSFixedString* destination, const char* text) throw();

class BSFixedString {
public:
    explicit BSFixedString(const char* name) { BSFixedString_ctor_char(this, name); }
private:
    const char* data;
};

class BSBoneLODTuple {
public:
    BSBoneLODTuple() : distance(0), boneName(str_empty) {}
private:
    unsigned distance;
    BSFixedString boneName;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141cf97d0
void BSTArray<T, Allocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T;
}

template void BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned, unsigned);
}   // namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x141cf9830  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_DestructItems {
struct BSFixedString { ~BSFixedString(); void* data; };
struct KeyedString_141cf9830 { void* key; BSFixedString value; };
struct KeyedStringArray_141cf9830 { KeyedString_141cf9830* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyedStringArray_141cf9830::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount) { KeyedString_141cf9830* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) p[i].~KeyedString_141cf9830(); }
}   // namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_DestructItems

// @f4 0x141cf9870  bsmain/BSBoneLODExtraData.h:85
namespace ns_BSBoneLODExtraData_GetRTTI {
class NiRTTI;
class BSBoneLODExtraData;
extern const NiRTTI BSBoneLODExtraData_ms_RTTI;

// src: RTTI identifies the receiver of BSBoneLODExtraData_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSBoneLODExtraData_GetRTTI(const BSBoneLODExtraData*)
{
    return &BSBoneLODExtraData_ms_RTTI;
}
}   // namespace ns_BSBoneLODExtraData_GetRTTI

// @f4 0x141cf9880  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_Insert {
struct Object;
struct BSBoneLODTuple;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct BSBoneLODTuple
{
    int uiDistance; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
unsigned char BSTArrayBase_InsertUninitialized(void*, void*, void*, int, int, int);
void* BSFixedString_ctor_2(void*, void*, Object3*);

int BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_Insert(Object* apArg1, int aiIndex, BSBoneLODTuple* aValue)
{
    StackObj30 tmp;
    int value = apArg1->m8;
    void* value2 = apArg1->m0;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    unsigned char result = BSTArrayBase_InsertUninitialized(&apArg1->m10, &tmp, value2, value, aiIndex, 0x10);
    if (result != 0)
    {
        if (((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)aiIndex) << 4)) != 0)
        {
            Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)aiIndex) << 4));
            sub->m0 = aValue->uiDistance;
            BSFixedString_ctor_2(&sub->m8, &aValue->m8, sub);
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_Insert

// @f4 0x141cf9910  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 16);
}
}   // namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x141cf9950  bsmain/BSBoneLODExtraData.h:104
namespace ns_BSBoneLODExtraData_KeepForExport {
class BSBoneLODExtraData;

bool BSBoneLODExtraData_KeepForExport(const BSBoneLODExtraData*)
{
    return true;
}
}   // namespace ns_BSBoneLODExtraData_KeepForExport

// @f4 0x141cf9960  bscore/BSTArray.inl:492
namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_SetAt {
// A 16-byte entry: a 32-bit key and a handle copied through its own assignment routine.
struct BSBoneLODTuple
{
	unsigned int uiDistance;
	unsigned int m_pad04;
	void* BoneName;
};

void BSFixedString_operator_assign(void** a_destination, void* const* a_source);

struct KeyedHandleArray
{
	BSBoneLODTuple* m_entries;

	void BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_SetAt(unsigned int a_index, const BSBoneLODTuple* a_source);
};

// Sets entry a_index from a_source.
void KeyedHandleArray::BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_SetAt(unsigned int aiIndex, const BSBoneLODTuple* aValue)
{
	BSBoneLODTuple& entry = m_entries[aiIndex];
	entry.uiDistance = aValue->uiDistance;
	BSFixedString_operator_assign(&entry.BoneName, &aValue->BoneName);
}
}   // namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_SetAt

// @f4 0x141cf9980  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_SetSize {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct KeyedString {
    uint64_t key;           // 0x00
    BSFixedString name;     // 0x08
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

struct KeyedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t index, uint32_t count);
    void BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count);
    bool BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

bool KeyedStringArray::BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        KeyedString* items = static_cast<KeyedString*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].name.~BSFixedString();
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0)
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(KeyedString));
        else
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(KeyedString));
        if (result)
            BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_DestructItems(aiNewSize, size - aiNewSize);
    } else {
        BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_BSBoneLODTuple_BSTArrayHeapAllocator_SetSize

// @f4 0x142af5500  bsmain/BSBoneLODExtraData.cpp:27
class BSFixedString;

extern BSFixedString BSBoneLODExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSBoneLODExtraData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSBoneLODFixedString()
{
    BSFixedString_ctor_char(&BSBoneLODExtraData_TagS, "BSBoneLOD");
    atexit_atonexit(atexit_BSBoneLODExtraData_TagS);
}

// @f4 0x142af5530  bsmain/BSBoneLODExtraData.cpp:24
namespace ns_init_BSBoneLODExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBoneLODExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBoneLODExtraData type by name.  src: STRING "BSBoneLODExtraData"
void init_BSBoneLODExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSBoneLODExtraData_ms_RTTI, "BSBoneLODExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSBoneLODExtraData_ms_RTTI

// @f4 0x142bfebe0
namespace ns_atexit_BSBoneLODExtraData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBoneLODExtraData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSBoneLODExtraData_TagS() { BSFixedString_dtor(&BSBoneLODExtraData_TagS); }
}   // namespace ns_atexit_BSBoneLODExtraData_TagS
