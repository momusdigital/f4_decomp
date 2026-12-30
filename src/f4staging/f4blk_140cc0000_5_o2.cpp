// src/f4staging/f4blk_140cc0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "Setting.h"

// @f4 0x140cc5430
namespace f4m_140cc5430 {
// addr: 0x140cc5430
// src: PC_PDB_2019 0x140cc5430
// src: public symbols

class BSISoundOutputModel;
class BSISoundCategory;

class BGSSoundOutput_140cc5430
{
public:
    void* vtbl;
    void* field08;
    void* field10;
    void* field18;
    char  outputModel[8];                 // +0x20
};

class BGSSoundCategory_140cc5430
{
public:
    void* vtbl;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    char  category[8];                    // +0x30
};

struct BSPointerHandle_140cc5430
{
    unsigned int value;
};

struct RadioTarget_140cc5430
{
    char pad[0x30];
    int  tunedId;                         // +0x30
};

struct RadioTargetRef_140cc5430
{
    RadioTarget_140cc5430* target;
};

struct RadioReceiver_140cc5430
{
    char pad[0x38];
    BSPointerHandle_140cc5430 object;     // +0x38
    BGSSoundOutput_140cc5430* output;     // +0x40
};

struct RadioCategoryRef_140cc5430
{
    BGSSoundCategory_140cc5430* category;
};

struct SetupSoundClosure_140cc5430
{
    RadioTargetRef_140cc5430*   targetRef;
    int*                        tunedId;
    bool*                       pipboyVoice;
    RadioReceiver_140cc5430*    receiver;
    RadioCategoryRef_140cc5430* categoryRef;
};

struct SoundBase_140cc5430
{
    unsigned int id;
    unsigned char flag;
    unsigned char flag2;
};

struct ManagerBase_140cc5430
{
};

class BSSoundHandle : public SoundBase_140cc5430
{
public:
    void SetOutputModel(const BSISoundOutputModel* apOutputModel);
    void SetSoundCategory(const BSISoundCategory* apCategory, unsigned short ausUnk);
    bool IsPlaying() const;
    bool IsPaused() const;
    bool Play();
};

class BSAudioManager : public ManagerBase_140cc5430
{
public:
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arhSource, BSSoundHandle& arhDestination, unsigned int auiFlags);
};

BSAudioManager* FUN_141ac9a70();
void  FUN_140cc4880(BSSoundHandle& arhDestination, const BSPointerHandle_140cc5430& ahObject);
BGSSoundOutput_140cc5430* FUN_14082fe60();

void FUN_140cc5430(SetupSoundClosure_140cc5430* apClosure, BSSoundHandle& arhSource,
                   BSSoundHandle& arhDestination, bool aIsVoice)
{
    unsigned int uiFlags = 0x8000;
    if (aIsVoice)
        uiFlags = 0;
    uiFlags |= 0x90;

    FUN_141ac9a70()->GetSyncedPlaybackSoundHandle(arhDestination, arhSource, uiFlags);

    apClosure->targetRef->target->tunedId = *apClosure->tunedId;

    if (!*apClosure->pipboyVoice)
    {
        BSPointerHandle_140cc5430 hObject = apClosure->receiver->object;
        FUN_140cc4880(arhDestination, hObject);
    }

    BGSSoundOutput_140cc5430* pOutput;
    if (*apClosure->pipboyVoice && aIsVoice)
        pOutput = FUN_14082fe60();
    else
        pOutput = apClosure->receiver->output;

    arhDestination.SetOutputModel(pOutput ? reinterpret_cast<const BSISoundOutputModel*>(pOutput->outputModel) : nullptr);

    BGSSoundCategory_140cc5430* pCategory = apClosure->categoryRef->category;
    arhDestination.SetSoundCategory(pCategory ? reinterpret_cast<const BSISoundCategory*>(pCategory->category) : nullptr, 0);

    if (arhSource.IsPlaying() || arhSource.IsPaused())
        arhDestination.Play();
}
}   // namespace f4m_140cc5430

// @f4 0x140cc5540
namespace f4m_140cc5540 {
void FUN_140cca530(char*, void*);
extern char DAT_1437895d8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cc5540(char* arg0)
{
    struct Local20 {
        char* f0;
        void* f8;
    };
    Local20 out1;
    uint8_t out2;
    out1.f0 = arg0;
    out2 = 0x0;
    out1.f8 = &out2;
    FUN_140cca530(DAT_1437895d8, &out1);
    uint8_t value2 = out2;
    return value2;
}
}   // namespace f4m_140cc5540

// @f4 0x140cc55a0
namespace f4m_140cc55a0 {
extern bool FUN_140cc3a70(void* receiver, void* apTransData);
extern bool FUN_140cc4f00(void* receiver, void* apTransData);

struct RadioSyncCapture {
    void* receiver;
    bool* flag;
};

// src: PC_PDB_2019 0x140cc55a0
int FUN_140cc55a0(RadioSyncCapture* self, void* __formal, void* apTransData) {
    if (FUN_140cc3a70(self->receiver, apTransData)) {
        *self->flag = FUN_140cc4f00(self->receiver, apTransData) || *self->flag;
    }
    return 1;
}
}   // namespace f4m_140cc55a0

// @f4 0x140cc5600
namespace f4m_140cc5600 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x4];
    uint64_t m40;
    int m48;
    uint8_t pad4c[0x4];
    uint64_t m50;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

extern Object* DAT_145a6be30;
extern unsigned char DAT_143789608[];
extern unsigned char DAT_145a6d678[];
extern unsigned char DAT_145a716b0[];
extern void* DAT_143789628;
extern void* DAT_145aa4388;
void FUN_140411410(void*, void*);
void* FUN_14082fe40(int);
unsigned char FUN_140ccc6e0(void*, void*, int, void*, void*, void*);
void* FUN_140cd0320(void*);
void FUN_140cd3f70(void*);
void FUN_141b107a0(void*, int, int);
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);

void FUN_140cc5600()
{
    int hplayerRef;
    char tmp3;
    int tmp2;
    FUN_141b109b0(DAT_145a6d678);
    DAT_145a6be30 = (Object*)FUN_140cd0320(DAT_145a716b0);
    FUN_140411410(DAT_145aa4388, &hplayerRef);
    Object* receiver = DAT_145a6be30;
    int handleValue = hplayerRef;
    receiver->m38 = handleValue;
    void* result = FUN_14082fe40(handleValue);
    DAT_145a6be30->m40 = result;
    FUN_141b107a0(&tmp2, hplayerRef, 0);
    int value = tmp2;
    Object** receiverPtr = &DAT_145a6be30;
    if ((FUN_140ccc6e0(DAT_143789608, DAT_143789628, tmp2, &hplayerRef, receiverPtr, &tmp3)) == 0)
    {
        do
        {
            FUN_140cd3f70(DAT_143789608);
        } while ((FUN_140ccc6e0(DAT_143789608, DAT_143789628, value, &hplayerRef, receiverPtr, &tmp3)) == 0);
    }
    FUN_141b10c00(DAT_145a6d678);
}
}   // namespace f4m_140cc5600

// @f4 0x140cc5700
namespace f4m_140cc5700 {
class TESObjectREFR;

class BSPathingLockData;

extern void* DAT_1458cd038;

void FUN_140768620(void* pathing, BSPathingLocation* location, const TESObjectREFR* refr);
float FUN_14076acd0(void* pathing, const BSPathingLocation* start, const BSPathingLocation* end, float maxRange, BSPathingLockData* lockData, int disposition);
void FUN_1424891c0(BSPathingLocation* location);

namespace
{

// src: PC_PDB_2019 0x140cc5700
float RadioPathSearch(TESObjectREFR& arTransmitter, TESObjectREFR& arReceiver, float aMaxRange)
{
    BSPathingLocation start;
    BSPathingLocation end;
    FUN_140768620(DAT_1458cd038, &start, &arTransmitter);
    FUN_140768620(DAT_1458cd038, &end, &arReceiver);
    float result = FUN_14076acd0(DAT_1458cd038, &start, &end, aMaxRange, nullptr, 3);
    FUN_1424891c0(&end);
    FUN_1424891c0(&start);
    return result;
}

}
}   // namespace f4m_140cc5700

// @f4 0x140cc5d60
namespace f4m_140cc5d60 {
void FUN_140cc5ba0(uint32_t, uint32_t*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cc5d60(char* arg0, void* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg0);
    out1 = value1;
    FUN_140cc5ba0(0, &out1, arg1);
}
}   // namespace f4m_140cc5d60

// @f4 0x140cc5e20
namespace f4m_140cc5e20 {
extern "C" uint8_t DAT_1437894e8;
extern "C" const char* DAT_14372f158;
extern SettingT<GameSettingCollection> sRadioStationDiscovered;
extern SettingT<GameSettingCollection> sRadioSignalLost;

const char* FUN_14040b760(void* p);
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void FUN_140ae2af0(const char* s);

void FUN_140cc5e20(bool discovered, void* obj) {
    if (DAT_1437894e8) {
        return;
    }
    Setting* s = discovered ? (Setting*)&sRadioStationDiscovered : (Setting*)&sRadioSignalLost;
    const char* name = obj ? FUN_14040b760(obj) : 0;
    if (!name || !*name) {
        name = DAT_14372f158;
    }
    char buf[1024];
    FormatTextBuffer(buf, 1024, s->uValue.str, name);
    FUN_140ae2af0(buf);
}
}   // namespace f4m_140cc5e20

// @f4 0x140cc5ea0
namespace f4m_140cc5ea0 {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x3e];
    bool bDetected;
};
}

struct DetectedVisitor {
    bool& botherDetected;
    const ObjectRefHandle& aQueryRepeater;
    A0xa30a2e76::TransmitterData*& potherTransData;
};

struct ConstShim {
    DetectedVisitor& functor;
};

namespace A0xa30a2e76 {
struct RepeaterData {
    uint64_t unk00;
    struct Set {
        void FUN_140ccaeb0(ConstShim& functor) const; // ForEachImpl<SetForEachConstShimFunctor<lambda>>
    } repeaters;
};
}

typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::TransmitterData*, BSTDefaultScatterTable> TransmitterMap;
typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::RepeaterData*, BSTDefaultScatterTable> RepeaterMap;

extern TransmitterMap DAT_1437895d0;
extern RepeaterMap DAT_143789660;

namespace {

// src: PC_PDB_2019 0x140cc5ea0
bool IsAnyOtherDetected(ObjectRefHandle aQueryRepeater, ObjectRefHandle aRepeaterSource)
{
    A0xa30a2e76::TransmitterData* potherTransData = 0;
    if (DAT_1437895d0.GetAt(aRepeaterSource, potherTransData) && potherTransData->bDetected)
        return true;

    bool botherDetected = false;
    A0xa30a2e76::RepeaterData* prepeaters;
    if (DAT_143789660.GetAt(aRepeaterSource, prepeaters)) {
        DetectedVisitor visitor = { botherDetected, aQueryRepeater, potherTransData };
        ConstShim shim = { visitor };
        prepeaters->repeaters.FUN_140ccaeb0(shim);
    }
    return botherDetected;
}

}
}   // namespace f4m_140cc5ea0
