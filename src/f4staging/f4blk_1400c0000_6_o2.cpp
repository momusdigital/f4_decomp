// src/f4staging/f4blk_1400c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x1400c6060
namespace f4m_1400c6060 {
// name: vtable ExtraInputEnableLayer slot 1 (BSExtraData compare)

struct TESFormComponent {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* form;
};

// src: reasoned name (compares the form IDs of two components; true when either is missing or they differ)
bool ExtraInputEnableLayer_IsNotEqual(TESFormComponent* lhs, TESFormComponent* rhs)
{
    void* lhsForm = lhs->form;
    if (lhsForm) {
        void* rhsForm = rhs->form;
        if (rhsForm) {
            if (*(uint32_t*)lhsForm == *(uint32_t*)rhsForm)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1400c6060

// @f4 0x1400c6090
namespace f4m_1400c6090 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDirectAtTarget : BSExtraData { W<unsigned int> m18; ExtraDirectAtTarget(); virtual ~ExtraDirectAtTarget(); };
ExtraDirectAtTarget::ExtraDirectAtTarget() : BSExtraData(0xc3), m18(0) {}
}   // namespace f4m_1400c6090

// @f4 0x1400c6130
namespace f4m_1400c6130 {
struct Obj {
    char m_pad_0[0x18];
    char m_arr[1];
};

extern "C" void FUN_140009f10(unsigned __int64, void*);
void FUN_1400c6130(Obj* self, unsigned __int64 a) { FUN_140009f10(a, self->m_arr); }
}   // namespace f4m_1400c6130

// @f4 0x1400c6150
namespace f4m_1400c6150 {
// src: PC_PDB_2019 0x1400c6150
class BSExtraData
{
public:
	virtual ~BSExtraData();
	virtual bool CompareImpl(const BSExtraData& arCompare) const;
	BSExtraData* pNext;
	unsigned short usFlags;
	unsigned char cEtype;
};

class ExtraProjectedDecalData : public BSExtraData
{
public:
	struct ProjectedDecalData
	{
		void* pDecal;

	};
	virtual bool CompareImpl(const BSExtraData& arCompare) const;
	ProjectedDecalData Data;
};

bool ExtraProjectedDecalData::CompareImpl(const BSExtraData& arCompare) const
{
	return memcmp(&Data, &static_cast<const ExtraProjectedDecalData&>(arCompare).Data, sizeof(Data)) != 0;
}
}   // namespace f4m_1400c6150

// @f4 0x1400c61a0
namespace f4m_1400c61a0 {
struct Value
{
    char reserved1[24];
    uint64_t component1;
};

bool FUN_1400c61a0(const Value& left, const Value& right)
{
    return left.component1 != right.component1;
}
}   // namespace f4m_1400c61a0

// @f4 0x1400c61c0
namespace f4m_1400c61c0 {
extern "C" void FUN_140d0a110(void* buffer, uint32_t size);
extern "C" void FUN_140d09a20(void* buffer, uint32_t value, uint32_t unused);

// The byte buffer being written.  src: reasoned name
struct Writer
{
    uint8_t m_auGap00[8];
    uint8_t* m_pData;      // 0x08
    uint32_t m_uCapacity;  // 0x10
    uint32_t m_uSize;      // 0x14
};

// The object referenced by the payload.  src: reasoned name
struct PayloadReference
{
    uint8_t m_auGap00[0x14];
    uint32_t m_uField14;  // 0x14
};

// The value source.  src: reasoned name
struct Payload
{
    uint8_t m_auGap00[0x18];
    PayloadReference* m_pField18;  // 0x18
    float m_fField20;              // 0x20
    float m_fField24;              // 0x24
    uint8_t m_bField28;            // 0x28
};

// Appends one value to the buffer.  src: reasoned name
template <class T>
static inline void WriteValue(Writer* writer, T value)
{
    uint32_t offset = writer->m_uSize;
    uint32_t next = offset + sizeof(T);

    if (next > writer->m_uCapacity)
        FUN_140d0a110(writer, next);

    *(T*)(writer->m_pData + writer->m_uSize) = value;
    writer->m_uSize = next;
}

// src: reasoned name — serialises the payload.
void FUN_1400c61c0(Payload* self, Writer* writer)
{
    WriteValue(writer, self->m_fField20);
    WriteValue(writer, self->m_fField24);
    WriteValue(writer, self->m_bField28);

    uint32_t value = self->m_pField18 ? self->m_pField18->m_uField14 : 0;
    FUN_140d09a20(writer, value, 0);
}
}   // namespace f4m_1400c61c0

// @f4 0x1400c6290
namespace f4m_1400c6290 {
class BGSSoundOutput : public TESForm
{
};

TESForm* FUN_140152c90(uint32_t formID);

// Read buffer: data pointer at +0x08, read offset at +0x24.
struct SaveLoadBuffer
{
    void FUN_140d06e20(void* destination, uint32_t size, uint32_t elementSize);
    bool FUN_140d06bc0(uint32_t& formID);
};

struct SoundOutputState
{
    void* unk00;
    void* unk08;
    void* unk10;
    BGSSoundOutput* output;
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28;

    void FUN_1400c6290(SaveLoadBuffer* buffer);
};

// Reads two dwords and a byte, then the output form id, resolved to a BGSSoundOutput.
void SoundOutputState::FUN_1400c6290(SaveLoadBuffer* buffer)
{
    buffer->FUN_140d06e20(&unk20, 4, 4);
    buffer->FUN_140d06e20(&unk24, 4, 4);
    buffer->FUN_140d06e20(&unk28, 1, 1);
    uint32_t formID = 0;
    buffer->FUN_140d06bc0(formID);
    output = dynamic_cast<BGSSoundOutput*>(FUN_140152c90(formID));
}
}   // namespace f4m_1400c6290

// @f4 0x1400c6490
namespace f4m_1400c6490 {
struct SaveReader;

struct SavedReferenceState
{
    const void* vtable;
    uint64_t state08;
    uint64_t state10;
    uint32_t referenceHandle;
    uint32_t referenceState1C;
    uint32_t referenceState20;
    uint8_t referenceFlags;
};

bool FUN_140009f10(SaveReader* reader, uint32_t* handle);
void FUN_140d06e20(SaveReader* reader, void* destination, uint32_t size, uint32_t capacity);

template <class Value>
inline void ReadSavedValue(SaveReader* reader, Value& value)
{
    FUN_140d06e20(reader, &value, sizeof(value), sizeof(value));
}

void FUN_1400c6490(SavedReferenceState* state, SaveReader* reader)
{
    FUN_140009f10(reader, &state->referenceHandle);
    ReadSavedValue(reader, state->referenceState1C);
    ReadSavedValue(reader, state->referenceState20);
    ReadSavedValue(reader, state->referenceFlags);
}
}   // namespace f4m_1400c6490

// @f4 0x1400c6500
namespace f4m_1400c6500 {
struct TESObjectREFR; // src: PDB 1.10.155

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int handle;
};

struct BSPointerHandleSmartPointer // src: PDB 1.10.155
{
    TESObjectREFR *m_pObject;
};

extern "C" void __fastcall FUN_14000ab60(void *a_handle, BSPointerHandleSmartPointer *a_out);
extern "C" void __fastcall FUN_140cc10c0(TESObjectREFR *a_ref, int a_unknown, TESObjectREFR *a_source);

struct BSHandleRefObject // src: PDB 1.10.155
{
    void *__vftable;
    volatile long m_uiRefCount;
};

struct ExtraRadioRepeater // src: PDB 1.10.155
{
    char pad[0x18];
    BSPointerHandle TransmitterToRepeat;
};

struct TESObjectREFR // src: PDB 1.10.155
{
    void *__vftable;
    unsigned int m_uiRefCount;
    char pad[0x10];
    BSHandleRefObject BSHandleRefObject;
};

void __fastcall FUN_1400c6500(ExtraRadioRepeater *a_this, TESObjectREFR *arRef) // src: PDB 1.10.155 ExtraRadioRepeater::FinishLoadGame
{
    BSPointerHandleSmartPointer spsourceRef;
    spsourceRef.m_pObject = nullptr;
    FUN_14000ab60(&a_this->TransmitterToRepeat, &spsourceRef);
    TESObjectREFR *sourceRef = spsourceRef.m_pObject;
    if (sourceRef != nullptr)
    {
        FUN_140cc10c0(arRef, 0, sourceRef);
        BSHandleRefObject *pHandleRef = &sourceRef->BSHandleRefObject;
        long newRefCount = _InterlockedDecrement(&pHandleRef->m_uiRefCount);
        if ((newRefCount & 0x3FF) == 0)
        {
            ((void (__fastcall *)(BSHandleRefObject *))((void **)pHandleRef->__vftable)[1])(pHandleRef);
        }
    }
}
}   // namespace f4m_1400c6500

// @f4 0x1400c65b0
namespace f4m_1400c65b0 {
extern "C" {
void FUN_140d09c70(void* output, uint32_t count);
void FUN_1400ce630(void* range, void*** outputRef);
}

// src: reasoned name
void CollectRangeEntries(void* self, void* output)
{
    uint8_t* range = static_cast<uint8_t*>(self) + 0x20;
    FUN_140d09c70(output, *reinterpret_cast<uint32_t*>(range + 4)
                       - *reinterpret_cast<uint32_t*>(range + 8));
    void** outputRef = &output;
    FUN_1400ce630(range, &outputRef);
}
}   // namespace f4m_1400c65b0

// @f4 0x1400c6600
namespace f4m_1400c6600 {
void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019 (constructors and destructor as placeholders: the function has no handler)
class BSFixedString
{
public:
    void FUN_141b41ca0();                               // BSFixedString::BSFixedString()
    void FUN_141b41d70(const BSFixedString& arOther);   // BSFixedString::BSFixedString(const BSFixedString&)
    void FUN_141b41e60();                               // BSFixedString::~BSFixedString()

    const char* m_data;         // 00
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    void FUN_140d06d40(BSFixedString& arString);     // loads a string
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;         // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>; released explicitly here)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(T* apPointer)
    {
        T* pold = m_pointer;
        if (pold != apPointer) {
            if (apPointer)
                _InterlockedIncrement(&apPointer->m_refCount);
            m_pointer = apPointer;
            if (pold && _InterlockedDecrement(&pold->m_refCount) == 0)
                delete pold;
        }
        return *this;
    }

    // The release a destructor would do, written out.  src: reasoned name
    void Release()
    {
        T* ppointer = m_pointer;
        if (ppointer && _InterlockedDecrement(&ppointer->m_refCount) == 0)
            delete ppointer;
    }

    T* operator->() const { return m_pointer; }

    T* m_pointer;
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy)
    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& arKey, const Value& arValue)
    {
        apEntry->key.FUN_141b41d70(arKey);
        apEntry->value.m_pointer = arValue.m_pointer;
        if (arValue.m_pointer)
            _InterlockedIncrement(&arValue.m_pointer->m_refCount);
        apEntry->next = apNext;
    }

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            ConstructEntry(entry, this->m_sentinel, arKey, arValue);
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key.m_data == arKey.m_data) {
                iter->value = arValue.m_pointer;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            ConstructEntry(free, entry->next, arKey, arValue);
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            ConstructEntry(entry, this->m_sentinel, arKey, arValue);
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

// src: PC_PDB_2019
class ExtraAnimSounds : public BSExtraData
{
public:
    // src: PC_PDB_2019
    class SoundData
    {
    public:
        // The inline constructor, on allocated memory.  src: reasoned name
        SoundData* Construct()
        {
            m_refCount = 0;
            sSound.FUN_141b41ca0();
            fValue = 0;
            return this;
        }

        ~SoundData() { sSound.FUN_141b41e60(); }

        static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

        volatile long m_refCount;   // 00
        BSFixedString sSound;       // 08
        uint32_t fValue;            // 10
    };

    typedef BSTSmartPointer<SoundData, BSTSmartPointerIntrusiveRefCount> SoundDataPointer;
    typedef BSTScatterTableTraits<BSFixedString, SoundDataPointer, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, SoundDataPointer,
                                                                                    BSTScatterTableDefaultKVStorage> >,
                                  8>
        SoundTraits;
    typedef BSTScatterTable<SoundTraits> SoundTable;

    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, BSTSmartPointer<SoundData>, BSTDefaultScatterTable>)
    struct SoundMap
    {
        uint8_t pad00[0x08];
        SoundTable m_table;         // 08
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    SoundMap SoundsMap;             // 18
};

// src: PC_PDB_2019 0x1400c6600
void ExtraAnimSounds::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        BSFixedString soundKey;
        soundKey.FUN_141b41ca0();
        SoundDataPointer spdata;
        apLoadGameBuffer->FUN_140d06d40(soundKey);
        void* pmemory = GetMemoryManager().Allocate(sizeof(SoundData), 0, false);
        spdata = pmemory ? static_cast<SoundData*>(pmemory)->Construct() : 0;
        apLoadGameBuffer->FUN_140d06d40(spdata->sSound);
        apLoadGameBuffer->LoadDataEndian(&spdata->fValue, sizeof(spdata->fValue), sizeof(spdata->fValue));
        SoundsMap.m_table.SetAt(soundKey, spdata);
        spdata.Release();
        soundKey.FUN_141b41e60();
    }
}
}   // namespace f4m_1400c6600

// @f4 0x1400c67e0
namespace f4m_1400c67e0 {
// src: PC_PDB_2019 0x1400c67e0

class BSExtraData {
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    BSExtraData* pNext;        // 0x08
    uint16_t usFlags;          // 0x10
    uint8_t cEtype;            // 0x12
};

// One bucket of the sound map's scatter table: the key, its value and the link to the next bucket of the chain.
// A bucket is free while the link is null.
struct AnimSoundEntry {
    void* pKey;                 // 0x00
    void* pValue;               // 0x08
    AnimSoundEntry* pNext;      // 0x10
};

// The sound map: a scatter table of sound entries, indexed by (capacity - 1) & crc.
struct AnimSoundMap {
    uint64_t unk00;             // 0x00
    uint32_t unk08;             // 0x08
    uint32_t uiCapacity;        // 0x0c  total buckets
    uint32_t uiFreeCount;       // 0x10  free buckets
    uint32_t unk14;             // 0x14
    void* pSentinel;            // 0x18  end of every bucket chain
    void* unk20;                // 0x20
    AnimSoundEntry* pArray;     // 0x28

    uint32_t GetSize() const { return uiCapacity - uiFreeCount; }

    // Walks the buckets in order, over the free ones.
    class iterator {
    public:
        iterator() : pCurrent(0), pEnd(0) {}
        iterator(AnimSoundEntry* apCurrent, AnimSoundEntry* apEnd) : pCurrent(apCurrent), pEnd(apEnd) {}
        AnimSoundEntry* operator->() const { return pCurrent; }
        AnimSoundEntry& operator*() const { return *pCurrent; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
        AnimSoundEntry* pCurrent;
        AnimSoundEntry* pEnd;
    };

    // The first bucket that holds a sound, or the end of the table when every bucket is free. The array is tested
    // again here so that a table without a block walks nowhere rather than reading through a stale end.
    iterator begin() const
    {
        AnimSoundEntry* p = 0;
        AnimSoundEntry* e = 0;
        if (pArray) {
            e = pArray + uiCapacity;
            p = pArray;
            while (pArray && p < e && !p->pNext)
                ++p;
        }
        return iterator(p, e);
    }

    // One past the last bucket.
    iterator end() const
    {
        AnimSoundEntry* e = pArray ? pArray + uiCapacity : 0;
        return iterator(e, e);
    }
};

class ExtraAnimSounds : public BSExtraData {
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
    AnimSoundMap SoundsMap;     // 0x18
};

// Looks one of this side's sounds up on the other side and records whether the two differ.
extern int FUN_1400c9ad0(void* apContext, const AnimSoundEntry* apEntry, const void* apValue);

struct AnimSoundCompareContext {
    bool* pbDifferent;                  // 0x00
    const ExtraAnimSounds** ppCompare;  // 0x08
};

// True when the two components hold different sounds: a different number of them, or any sound whose data differs.
bool ExtraAnimSounds::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraAnimSounds* pcomp = (const ExtraAnimSounds*)&arCompare;
    bool bdifferent = SoundsMap.GetSize() != pcomp->SoundsMap.GetSize();
    if (!bdifferent) {
        AnimSoundCompareContext context = { &bdifferent, &pcomp };
        AnimSoundMap::iterator it = SoundsMap.begin();
        AnimSoundMap::iterator end = SoundsMap.end();
        int bsame = 1;
        while (it != end && bsame == 1) {
            bsame = FUN_1400c9ad0(&context, &*it, &it->pValue);
            ++it;
        }
    }
    return bdifferent;
}
}   // namespace f4m_1400c67e0

// @f4 0x1400c68e0
namespace f4m_1400c68e0 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// A playing sound.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

class BGSSoundKeywordMapping;

// The weapon sounds a reference plays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraRefWeaponSounds : public BSExtraData {
public:
    ExtraRefWeaponSounds(BGSSoundKeywordMapping& mapping);
    ~ExtraRefWeaponSounds();

    BGSSoundKeywordMapping* mapping;
    BSSoundHandle sound;
    BSSoundHandle tailSound;
};

// src: modding community (Buffout 4 PDB)
ExtraRefWeaponSounds::ExtraRefWeaponSounds(BGSSoundKeywordMapping& mapping) : BSExtraData(0xd2), mapping(&mapping)
{
}
}   // namespace f4m_1400c68e0

// @f4 0x1400c6920
namespace f4m_1400c6920 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400c6920(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400c6920

// @f4 0x1400c6940
namespace f4m_1400c6940 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_140e261f0(void*);

void FUN_1400c6940(Object* apArg1)
{
    FUN_140e261f0(&apArg1->m18);
}
}   // namespace f4m_1400c6940

// @f4 0x1400c6950
namespace f4m_1400c6950 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_140e263a0(void*);

void FUN_1400c6950(Object* apArg1)
{
    FUN_140e263a0(&apArg1->m18);
}
}   // namespace f4m_1400c6950

// @f4 0x1400c6960
namespace f4m_1400c6960 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_140e26440(void*);

void FUN_1400c6960(Object* apArg1)
{
    FUN_140e26440(&apArg1->m18);
}
}   // namespace f4m_1400c6960

// @f4 0x1400c6970
namespace f4m_1400c6970 {
// src: reasoned name

void* FUN_140e264c0(void*, void*);

void* FUN_1400c6970(char* rcx, char* rdx)
{
    return FUN_140e264c0(rcx + 24, rdx + 24);
}
}   // namespace f4m_1400c6970

// @f4 0x1400c6990
namespace f4m_1400c6990 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESForm;

// src: reasoned (the data handler: the forms the breakable effects are built from at 0x9f8)
class TESDataHandler
{
public:
    char cData[0x9f8];
    BSTArray<TESForm*> kForms;   // 0x9f8
};

extern TESDataHandler* DAT_1458cf080;   // the data handler

namespace BreakableFXManager
{
    // Registers the breakable effects of each form.
    struct FormVisitor
    {
        BSContainer::ForEachResult operator()(TESForm* apForm)
        {
            if (!apForm)
                return BSContainer::Continue;
            return FUN_1400c9ff0(apForm);
        }

        BSContainer::ForEachResult FUN_1400c9ff0(TESForm* apForm) throw();   // registers one form
    };

    void InitSDM();
}

// Builds the breakable effect data from the loaded forms.
// src: PC_PDB_2019 0x1400c6990
void BreakableFXManager::InitSDM()
{
    ScopedMemoryContext kContext(0x5c);
    FormVisitor kVisitor;
    DAT_1458cf080->kForms.ForEach(kVisitor);
}
}   // namespace f4m_1400c6990

// @f4 0x1400c6a30
namespace f4m_1400c6a30 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// src: PC_PDB_2019 0x141b0f450
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);

public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);
};

// src: PC_PDB_2019 0x1401cc960
class BSMagicShaderParticles {
public:
    void Remove();
    ~BSMagicShaderParticles();

    static void operator delete(void* memory)
    {
        MemoryManager::GetSingleton()->Deallocate(memory, false);
    }
};

// src: reasoned from the active effects array element layout
struct ActiveBreakableEffect {
    BSMagicShaderParticles* particles;
    void* source;
    void* target;
    float startTime;
    float stopTime;
    float expireTime;
    unsigned flags;
};

// src: reasoned from the heap allocator and element count
struct ActiveBreakableEffects : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

extern ActiveBreakableEffects DAT_1458d0718;

// src: PC_PDB_2019 0x1400dab80
class BGSMaterialType;
template <class T, unsigned Capacity>
class BSTSmallArray;

typedef BSTSmallArray<BSMagicShaderParticles*, 5> CachedParticles;

// src: reasoned from the key, value, and chain link
struct MaterialParticleEntry {
    const BGSMaterialType* material;
    CachedParticles* particles;
    MaterialParticleEntry* next;
};

void FUN_1400dab80(const BGSMaterialType* const& material, CachedParticles* const& particles);

// src: reasoned from the material-to-particle scatter table
struct MaterialParticleCache {
    unsigned allocatorFlags;
    unsigned capacity;
    unsigned freeCount;
    unsigned freeOffset;
    MaterialParticleEntry* sentinel;
    unsigned allocatorSize;
    MaterialParticleEntry* entries;

    void Clear()
    {
        if (entries) {
            MaterialParticleEntry* entry = entries;
            unsigned remaining = capacity;
            if (remaining != 0) {
                do {
                    --remaining;
                    if (entry->next) {
                        FUN_1400dab80(entry->material, entry->particles);
                        entry->next = nullptr;
                    }
                    ++entry;
                } while (remaining);
                freeCount = capacity;
                freeOffset = capacity;
            } else {
                freeCount = capacity;
                freeOffset = capacity;
            }
        } else {
            capacity = 0;
            freeCount = 0;
            freeOffset = 0;
        }
    }
};

// src: reasoned from visiting the cached particle arrays before clearing the table
struct DestroyCachedParticles {
    void operator()(const BGSMaterialType* const& material, CachedParticles* const& particles) const;
};

void FUN_1400ce7f0(MaterialParticleCache* cache, const DestroyCachedParticles& destroy);
extern MaterialParticleCache DAT_1436d2ee8;

// src: PC_PDB_2019 0x1400c6a30
namespace BreakableFXManager {
    void KillSDM()
    {
        ActiveBreakableEffect* data = static_cast<ActiveBreakableEffect*>(DAT_1458d0718.data);
        unsigned count = DAT_1458d0718.size;
        ActiveBreakableEffect* first = count == 0 ? nullptr : data;
        ActiveBreakableEffect* last = count == 0 ? nullptr : data + count;
        for (ActiveBreakableEffect* effect = first; effect != last; ++effect) {
            effect->particles->Remove();
            delete effect->particles;
        }
        DAT_1458d0718.Clear();

        DestroyCachedParticles destroy;
        FUN_1400ce7f0(&DAT_1436d2ee8, destroy);
        DAT_1436d2ee8.Clear();
    }
}
}   // namespace f4m_1400c6a30

// @f4 0x1400c6ba0
namespace f4m_1400c6ba0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class BSMagicShaderParticles {
public:
  void Stop();
  void Remove();
};
struct BreakableEffect {
  BSMagicShaderParticles *particles;
  unsigned __int64 key;
  unsigned __int64 removeTime, stopTime;
  bool stopped;
};
struct EffectIterator {
  BreakableEffect *current;
  explicit EffectIterator(unsigned index);
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  ~EffectIterator() {}
  EffectIterator &operator=(const EffectIterator &rhs) {
    if (this != &rhs)
      current = rhs.current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const {
    return current != rhs.current;
  }
};
extern long DAT_1458d0710;
struct EffectArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BreakableEffect *data() const {
    return static_cast<BreakableEffect *>(allocator.data);
  }
};
extern EffectArray DAT_1458d0718;
extern unsigned __int64 DAT_145b5b6d8;
extern unsigned DAT_1436d2eec;
struct EffectBucket {
  unsigned __int64 key;
  void *effects;
  EffectBucket *next;
};
extern EffectBucket *DAT_1436d2ef8, *DAT_1436d2f08;
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern unsigned FUN_1400d7d30(void *, BSMagicShaderParticles *const &);
inline EffectIterator::EffectIterator(unsigned index) {
  current = !DAT_1458d0718.count.size ? 0 : DAT_1458d0718.data() + index;
}
enum VisitAction { StopVisit, ContinueVisit };
struct UpdateEffect {
  VisitAction operator()(BreakableEffect &effect, bool &remove) const;
};
inline bool FindEffects(const unsigned __int64 &key, void *&result) {
  unsigned hash;
  FUN_141b10830(hash, key, 0);
  EffectBucket *found = 0;
  if (DAT_1436d2f08) {
    EffectBucket *entry = DAT_1436d2f08 + ((DAT_1436d2eec - 1) & hash);
    if (entry && entry->next) {
      do {
        if (entry->key == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != DAT_1436d2ef8);
    }
  }
  bool present = found != 0;
  if (present)
    result = found->effects;
  return present;
}
inline VisitAction UpdateEffect::operator()(BreakableEffect &effect,
                                            bool &remove) const {
  if (effect.removeTime <= DAT_145b5b6d8) {
    if (effect.particles) {
      effect.particles->Stop();
      effect.particles->Remove();
    }
    void *effects;
    if (FindEffects(effect.key, effects) && effects)
      FUN_1400d7d30(effects, effect.particles);
    remove = true;
  } else {
    if (!effect.stopped && effect.stopTime <= DAT_145b5b6d8) {
      effect.stopped = true;
      if (effect.particles)
        effect.particles->Stop();
    }
    remove = false;
  }
  return ContinueVisit;
}
namespace BreakableFXManager {
// src: PC_PDB_2019 0x1400c6ba0
void Update() {
  if (!DAT_1458d0718.count.size)
    return;
  unsigned spins = 0;
  while (_InterlockedCompareExchange(&DAT_1458d0710, 1, 0)) {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
  _mm_mfence();
  UpdateEffect visit;
  VisitAction action = ContinueVisit;
  EffectIterator it(0);
  while (it != EffectIterator(DAT_1458d0718.count.size) &&
         action == ContinueVisit) {
    BreakableEffect &effect = *it.current;
    bool remove;
    action = visit(effect, remove);
    if (remove) {
      unsigned index = static_cast<unsigned>(it.current - DAT_1458d0718.data());
      unsigned remaining = DAT_1458d0718.count.size - index - 1;
      unsigned moved = remaining < 1 ? remaining : 1;
      DAT_1458d0718.count.MoveItems(DAT_1458d0718.data(), index,
                                    DAT_1458d0718.count.size - moved, moved,
                                    sizeof(effect));
      --DAT_1458d0718.count.size;
      it = EffectIterator(index);
    } else {
      ++it.current;
    }
  }
  _mm_mfence();
  _InterlockedExchange(&DAT_1458d0710, 0);
}
} // namespace BreakableFXManager
}   // namespace f4m_1400c6ba0

// @f4 0x1400c6f80
namespace f4m_1400c6f80 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46(void*);
};

extern char DAT_1458d0708;

bool FUN_1400c6f80(I* self)
{
    return self->f46(&DAT_1458d0708) != nullptr;
}
}   // namespace f4m_1400c6f80

// @f4 0x1400c6fd0
namespace f4m_1400c6fd0 {
class bhkNPCollisionObject;

struct CollisionObject;
struct CollisionVtbl
{
    void* pad[25];
    bhkNPCollisionObject* (*asNP)(CollisionObject*);
};

struct CollisionObject
{
    CollisionVtbl* vtbl;
};

struct NiAVObject;
struct SceneVtbl
{
    void* pad[46];
    NiAVObject* (*find)(NiAVObject*, const BSFixedString&);
};

struct NiNode
{
    void* pad0[2];
    BSFixedString m_kName;
};

struct NiAVObject
{
    SceneVtbl* vtbl;
    char pad08[0x20];
    NiNode* m_pkParent;
    char pad30[0xd0];
    CollisionObject* m_spCollisionObject;
};

struct TESObjectREFR;
struct RefVtbl
{
    void* pad[140];
    NiAVObject* (*get3D)(const TESObjectREFR*);
};

struct TESObjectREFR
{
    RefVtbl* vtbl;
};

class ExtraObjectBreakable
{
    char pad0[0x18];
    float* BodyHealthA_data;
    char pad20[0x08];
    uint32_t BodyHealthA_size;

    void BreakOffBody(bhkNPCollisionObject& body) const;

public:
    bool DamageBodyHealth(float afDamageAmount, const TESObjectREFR& arRefr, NiAVObject& arBody3d);
};

struct DamageVisitor
{
    const NiAVObject* arBody3d;
    uint32_t* uicolObjIdx;
    ExtraObjectBreakable* owner;
    float* afDamageAmount;
    bool* bbreak;
};

struct SupportVisitor
{
    ExtraObjectBreakable* owner;
};

extern BSFixedString DAT_1458d0708;
extern BSFixedString DAT_1458d0760;
extern unsigned DAT_1458d0768;
extern void DAT_142b55180();

extern "C" void FUN_141b41d40(BSFixedString*, const char*);
extern "C" void FUN_1400d0880(NiAVObject*, DamageVisitor*);
extern "C" void FUN_1400d0ce0(NiAVObject*, SupportVisitor*);
extern "C" int atexit(void (*fn)());

// src: PC_PDB_2019 0x1400c6fd0
bool ExtraObjectBreakable::DamageBodyHealth(float afDamageAmount, const TESObjectREFR& arRefr, NiAVObject& arBody3d)
{
    CollisionObject* object = arBody3d.m_spCollisionObject;
    bhkNPCollisionObject* collision;
    if (object)
        collision = object->vtbl->asNP(object);
    else
        collision = nullptr;

    bool bbreak = false;
    NiAVObject* root = arRefr.vtbl->get3D(&arRefr);
    NiAVObject* destruction = root->vtbl->find(root, DAT_1458d0708);

    if (collision && destruction)
    {
        uint32_t uicolObjIdx = 0;
        DamageVisitor visitor;
        visitor.uicolObjIdx = &uicolObjIdx;
        visitor.afDamageAmount = &afDamageAmount;
        visitor.arBody3d = &arBody3d;
        visitor.bbreak = &bbreak;
        visitor.owner = this;
        FUN_1400d0880(destruction, &visitor);

        if (bbreak)
        {
            BreakOffBody(*collision);

            if (!(DAT_1458d0768 & 1))
            {
                DAT_1458d0768 |= 1;
                FUN_141b41d40(&DAT_1458d0760, "DestructionSupportNode");
                atexit(DAT_142b55180);
            }

            NiNode* parent = arBody3d.m_pkParent;
            if (parent && parent->m_kName.pData == DAT_1458d0760.pData && BodyHealthA_size != 0)
            {
                BodyHealthA_data[0] = 0.0f;
                SupportVisitor supportVisitor;
                supportVisitor.owner = this;
                FUN_1400d0ce0(destruction, &supportVisitor);
            }
        }
    }
    return bbreak;
}
}   // namespace f4m_1400c6fd0
