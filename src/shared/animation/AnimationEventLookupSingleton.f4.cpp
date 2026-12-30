// Functions of shared/animation/AnimationEventLookupSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NiBinaryStream.h"
#include "types/ImportantEventData.h"

// @f4 0x14002b110  shared/animation/AnimationEventLookupSingleton.cpp:215
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BehaviorGraphSpecificDataLookupSingleton_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount);
};

template <class T> class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,   // names are guesses
    BSEventNotifyControl_Stop = 1
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    ~BSTSingletonSDM();
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent>
{
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T> >
    {
    public:
        BSTEventSource<T> source;
    };
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;     // EventSource<AnimationDataSetupEvent>::pinstanceS
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;   // EventSource<AnimationDataCleanupEvent>::pinstanceS

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

void BSTScatterTableBase_dtor_BehaviorGraphSpecificData(void* pTable);   // BSTScatterTableBase<...BehaviorGraphSpecificData*...>::~BSTScatterTableBase (PC_PDB_2019)

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    ~BSTScatterTableBase() { BSTScatterTableBase_dtor_BehaviorGraphSpecificData(this); }
    // Q14: __forceinline, so the table's own this pointer stays live as in the game's inlined member
    // (it clears the table and deletes the pointed-to values; only used for pointer-valued tables)
    __forceinline void ClearAndDeleteValues()
    {
        Entry* pEntry = this->pTable;
        if (pEntry)
        {
            for (unsigned remaining = this->uiSize; remaining--; ++pEntry)
            {
                if (pEntry->pNext)
                {
                    delete pEntry->value;
                    pEntry->pNext = 0;
                    pEntry->~BSTScatterTableEntry();
                }
            }
        }
        else
            this->uiSize = 0;
        this->uiLastFree = this->uiFree = this->uiSize;
    }

    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

namespace
{
    // Field names are guesses.
    struct BehaviorGraphSpecificData
    {
        BSTArray<ImportantEventData> ImportantEvents;
        BSFixedString GraphName;

        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
    };

    class BehaviorGraphSpecificDataLookupSingleton :
        public BSTSingletonSDM<BehaviorGraphSpecificDataLookupSingleton>,
        public BSTEventSink<AnimationDataSetupEvent>,
        public BSTEventSink<AnimationDataCleanupEvent>
    {
    public:
        virtual ~BehaviorGraphSpecificDataLookupSingleton();
        virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& arEvent, BSTEventSource<AnimationDataSetupEvent>* apSource);
        virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& arEvent, BSTEventSource<AnimationDataCleanupEvent>* apSource);

        BSTHashMap<BSFixedString, BehaviorGraphSpecificData*> DataMap;   // name is a guess
    };
}

extern BehaviorGraphSpecificDataLookupSingleton* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;   // BehaviorGraphSpecificDataLookupSingleton::pinstanceS

template <>
inline BSTSingletonSDM<BehaviorGraphSpecificDataLookupSingleton>::~BSTSingletonSDM()
{
    BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton = 0;
}

// src: PC_PDB_2019 0x14002b110
BehaviorGraphSpecificDataLookupSingleton::~BehaviorGraphSpecificDataLookupSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent)
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent->source.UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent)
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent->source.UnregisterSink(this);

    DataMap.ClearAndDeleteValues();
}
}   // namespace ns_BehaviorGraphSpecificDataLookupSingleton_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14002b6c0  shared/animation/AnimationEventLookupSingleton.cpp:377
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ReadInformationForBehaviorHelper {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS


class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
	uint32_t GetLine(char* apBuffer, uint32_t auiMaxBytes, int aiDelimiter);
};

namespace BSStringPool
{
	class Entry;
}

class BSFixedString
{
public:
	BSFixedString();
	BSFixedString(const char* apString);
	~BSFixedString();
	BSFixedString& operator=(const char* apString);
	const char* QString() const;
	uint32_t QLength() const;

	BSStringPool::Entry* pData;   // 00
};

namespace BSStringUtilities
{
	char* Rstrip(char* apString);
}

namespace BSSubBehaviorUtils
{
	bool DoesBehaviorWrap(const char* apBehaviorName);
}

// A heap allocator with room for N bytes of items inside the array itself.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return bLocal ? Buffer.cLocal : Buffer.pHeap; }
	uint32_t QAllocSize() const { return uiAllocSize; }

	uint32_t uiAllocSize : 31;   // 00
	uint32_t bLocal : 1;
	union
	{
		void* pHeap;
		char cLocal[N];
	} Buffer;                    // 08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
	T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

	bool SetAllocSize(uint32_t auiCount)
	{
		return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), auiCount,
		                                  sizeof(T));
	}

	template <class U>
	uint32_t Add(U aItem)
	{
		uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
		if (uiIndex != 0xFFFFFFFF)
			new (&QData()[uiIndex]) T(aItem);
		return uiIndex;
	}
};

struct ImportantEventData
{
	BSFixedString EventName;                                                // 00
	BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> > PayloadA;      // 08
	bool bEnabled;                                                          // 20
};

template <>
template <>
uint32_t BSTArray<ImportantEventData, BSTArrayHeapAllocator>::Add<const BSFixedString&>(const BSFixedString& aItem);

namespace A0xd245bb3f
{
	struct BehaviorGraphSpecificData
	{
		BSTArray<ImportantEventData, BSTArrayHeapAllocator> ImportantEventA;   // 00
		BSFixedString WrappedBehaviorName;                                    // 18
	};
}

// src: PC_PDB_2019 0x14002b6c0
// Reads one behavior's block of the event lookup file: a version line, the behavior name, the wrapped behavior's
// name (version 2 on), then the important events, each with its enabled flag and its payload names.
namespace
{
bool ReadInformationForBehaviorHelper(BSResourceNiBinaryStream& arFileToReadFrom, BSFixedString& arBehaviorName,
                                      A0xd245bb3f::BehaviorGraphSpecificData& arDataRead)
{
	char indata[512];
	arFileToReadFrom.GetLine(indata, 512, '\n');
	uint32_t uiVersion = atoi(indata + 1);

	arFileToReadFrom.GetLine(indata, 512, '\n');
	arBehaviorName = BSStringUtilities::Rstrip(indata);

	BSFixedString wrappedBehavior;
	if (uiVersion >= 2)
	{
		arFileToReadFrom.GetLine(indata, 512, '\n');
		arDataRead.WrappedBehaviorName = BSStringUtilities::Rstrip(indata);
	}

	arFileToReadFrom.GetLine(indata, 512, '\n');
	uint32_t uiEventCount = indata[0] == 0 ? 0 : atoi(indata);
	arDataRead.ImportantEventA.SetAllocSize(uiEventCount);

	for (uint32_t i = 0; i < uiEventCount; ++i)
	{
		arFileToReadFrom.GetLine(indata, 512, '\n');
		uint32_t uiIndex =
			arDataRead.ImportantEventA.Add<const BSFixedString&>(BSFixedString(BSStringUtilities::Rstrip(indata)));
		ImportantEventData& rEvent = arDataRead.ImportantEventA[uiIndex];

		arFileToReadFrom.GetLine(indata, 512, '\n');
		rEvent.bEnabled = atoi(indata) > 0;

		arFileToReadFrom.GetLine(indata, 512, '\n');
		int iPayloadCount = indata[0] == 0 ? 0 : atoi(indata);
		for (int j = 0; iPayloadCount > 0 && j < iPayloadCount; ++j)
		{
			arFileToReadFrom.GetLine(indata, 512, '\n');
			arDataRead.ImportantEventA[uiIndex].PayloadA.Add(BSStringUtilities::Rstrip(indata));
		}
	}

	if (BSSubBehaviorUtils::DoesBehaviorWrap(arBehaviorName.QString()))
		arDataRead.WrappedBehaviorName.QLength();
	else
		arDataRead.WrappedBehaviorName.QLength();
	return true;
}
}
}   // namespace ns_ReadInformationForBehaviorHelper
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14002cec0  bscore/BSTArray.inl:102
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const BSFixedString* item) : item(item) {}
    const BSFixedString& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const BSFixedString* item;
};

// A BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x14002cec0
class Unknown_Array {
public:
    BSFixedString* GetData()
    {
        BSFixedString* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<BSFixedString*>(&local);
        } else {
            pData = static_cast<BSFixedString*>(heap);
        }
        return pData;
    }
    const BSFixedString* GetData() const
    {
        const BSFixedString* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<const BSFixedString*>(&local);
        } else {
            pData = static_cast<const BSFixedString*>(heap);
        }
        return pData;
    }

    Unknown_Iterator begin() const
    {
        const BSFixedString* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const BSFixedString* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown_Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSFixedString));
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (GetData() + index) BSFixedString(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x14002cec0
    Unknown_Array* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton(const Unknown_Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton(const Unknown_Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (Unknown_Iterator it = aCopy.begin(), last = aCopy.end(); it != last; ++it) {
        Add(*it);
    }
    return this;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton

// @f4 0x14002e3f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The allocator of a BSTSmallArray with 8 bytes of local storage: the top bit of the capacity says the items sit in
// the local storage.  src: RTTI (BSTSmallArrayHeapAllocator<8>)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* data;
        const char* local;
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTSmallArray<BSFixedString, 1>.
struct Unknown_Array {
    BSFixedString* Data()
    {
        BSFixedString* items;
        if (allocator.capacity & 0x80000000) {
            items = reinterpret_cast<BSFixedString*>(&allocator.local);
        } else {
            items = static_cast<BSFixedString*>(allocator.data);
        }
        return items;
    }

    uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add(const BSFixedString& string);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Appends a copy of string; returns its index, or -1 when there is no room.
uint32_t Unknown_Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add(const BSFixedString& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(BSFixedString));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (&Data()[index]) BSFixedString(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add
