// Functions of bssystem/BSFixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSSpinLock.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141b41a60  bssystem/BSFixedString.cpp:888
// Does nothing (an empty override or callback).
void BSStringPool_InitSDM()
{
}

// @f4 0x141b41a70  bssystem/BSFixedString.cpp:955
namespace ns_BSStringPool_IterationCallback_dtor {
// The destructor of BSStringPool::IterationCallback: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSStringPool {
// src: RTTI
class IterationCallback {
public:
    virtual ~IterationCallback();
};
}

BSStringPool::IterationCallback::~IterationCallback()
{
}
}   // namespace ns_BSStringPool_IterationCallback_dtor

// @f4 0x141b41a90  bssystem/BSFixedString.cpp:933
namespace ns_BSStringPool_Iterate {
// Walks every string in the pool, bucket by bucket under each bucket's shared lock, handing each entry's text to the
// callback (wide strings to the first slot, narrow ones to the second).

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

namespace BSStringPool
{
    class IterationCallback
    {
    public:
        virtual void VisitWide_(uint16_t ausBucket, void* apString) = 0;
        virtual void Visit_(uint16_t ausBucket, void* apString) = 0;
    };

    struct BucketLock_
    {
        long iState;
        uint32_t uiUnk04;
        uint64_t uiUnk08;
    };

    struct Entry
    {
        enum
        {
            FLAG_EXTERNAL_SHIFT = 14,
            FLAG_WIDE_SHIFT = 15
        };

        Entry* pNext;
        volatile uint32_t uiFlags;   // 0x08
        uint32_t uiUnk0C;
        Entry* pProxy;               // 0x10
        uint8_t ucData;              // 0x18
    };

    struct BucketTable_
    {
        Entry* pBuckets[0x10000];
        BucketLock_ Locks[0x80];
    };

    void Iterate(IterationCallback& aCallback);
}

BSStringPool::BucketTable_* GetBucketTable_BSFixedString();             // `anonymous namespace'::GetBucketTable
void* BSStringPool_Entry_GetStringC(BSStringPool::Entry* apEntry);       // BSStringPool::Entry::GetStringW (narrow)
void* BSStringPool_Entry_GetStringW(BSStringPool::Entry* apEntry);       // BSStringPool::Entry::GetStringW (wide)

// src: PC_PDB_2019 0x141b41a90
void BSStringPool::Iterate(BSStringPool::IterationCallback& aCallback)
{
    BucketTable_* pTable = GetBucketTable_BSFixedString();
    Entry** ppBucket = pTable->pBuckets;

    for (uint32_t i = 0; i < 0x10000; ++i, ++ppBucket)
    {
        uint16_t usBucket = static_cast<uint16_t>(i);
        uint32_t uiSpinCount = 0;
        BucketLock_* pLock = &pTable->Locks[usBucket & 0x7f];

        // Take the bucket's lock shared: bump the reader count while no writer holds the top bit.
        long iObserved = pLock->iState;
        long iExpected = iObserved & 0x7fffffffL;
        long iResult = _InterlockedCompareExchange(&pLock->iState, iExpected + 1, iExpected);
        if (iResult != iExpected)
        {
            for (;;)
            {
                if (iResult < 0)
                {
                    unsigned long uiMilliseconds;
                    if (uiSpinCount < 10000)
                    {
                        ++uiSpinCount;
                        uiMilliseconds = 0;
                    }
                    else
                    {
                        uiMilliseconds = 1;
                    }
                    Sleep(uiMilliseconds);
                    iResult = pLock->iState;
                }
                iExpected = iResult & 0x7fffffffL;
                iResult = _InterlockedCompareExchange(&pLock->iState, iExpected + 1, iExpected);
                if (iResult != iExpected)
                    continue;
                break;
            }
        }

        for (Entry* pEntry = *ppBucket; pEntry; pEntry = pEntry->pNext)
        {
            void* pString;
            if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_WIDE_SHIFT) & 1)
            {
                if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_EXTERNAL_SHIFT) & 1)
                    pString = BSStringPool_Entry_GetStringW(pEntry->pProxy);
                else
                    pString = &pEntry->ucData;
                aCallback.VisitWide_(usBucket, pString);
            }
            else
            {
                if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_EXTERNAL_SHIFT) & 1)
                    pString = BSStringPool_Entry_GetStringC(pEntry->pProxy);
                else
                    pString = &pEntry->ucData;
                aCallback.Visit_(usBucket, pString);
            }
        }

        _InterlockedDecrement(&pLock->iState);
    }
}
}   // namespace ns_BSStringPool_Iterate

// @f4 0x141b41be0  bssystem/BSFixedString.cpp:901
namespace ns_BSStringPool_KillSDM {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
uint64_t GetBucketTable_BSFixedString();
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSStringPool_KillSDM(void)

{
  char *destination1;
  uint64_t *value2;
  uint64_t *value3;
  uint64_t *destination4;
  int64_t value5;

  destination4 = (uint64_t *)GetBucketTable_BSFixedString();
  destination1 = (char *)(destination4 + 0x10100);
  if (*destination1 != '\0') {
    value5 = 0x10000;
    do {
      value3 = (uint64_t *)*destination4;
      while (value3 != (uint64_t *)0x0) {
        value2 = (uint64_t *)*value3;
        if (MemoryManager_Instance_uiinitFence != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value3),(uint64_t)(0));
        value3 = value2;
      }
      *destination4 = 0;
      destination4 = destination4 + 1;
      value5 = value5 + -1;
    } while (value5 != 0);
    *destination1 = '\0';
  }
  return;
}
}   // namespace ns_BSStringPool_KillSDM

// @f4 0x141b41ca0  bssystem/BSFixedString.cpp:963
namespace ns_BSFixedString_ctor {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern RefCountedNode* BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern uint8_t atexit_BSFixedString_QEmptyString_empty;

void GetEntry_char(RefCountedNode** global, void* data, int zero);
void atexit_atonexit(void* data);

RefCountedNode** BSFixedString_ctor(RefCountedNode** handle)
{
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_empty = 0;
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        GetEntry_char(&BSFixedString_QEmptyString_empty, &str_empty, 0);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    RefCountedNode* singleton = BSFixedString_QEmptyString_empty;
    if (singleton != 0) {
        uint32_t observed = singleton->refCount;
        uint32_t expected;
        do {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&singleton->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *handle = singleton;
    return handle;
}
}   // namespace ns_BSFixedString_ctor

// @f4 0x141b41d40  bssystem/BSFixedString.cpp:977
namespace ns_BSFixedString_ctor_char {
namespace BSStringPool {
struct Entry;
}

void GetEntry_char(BSStringPool::Entry*& result, const char* string, bool unk);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString(const char* string);

    BSStringPool::Entry* data;
};

// Looks the text up in the string pool (empty for a null pointer).  src: modding community (F4SE 0.6.23, Ref::ctor)
BSFixedString::BSFixedString(const char* apString)
    : data(0)
{
    if (apString) {
        GetEntry_char(data, apString, false);
    }
}
}   // namespace ns_BSFixedString_ctor_char

// @f4 0x141b41d70  bssystem/BSFixedString.cpp:987
namespace ns_BSFixedString_ctor_2 {
struct Entry {
    uint64_t pLeft;
    long refCountAndFlags;
};

struct BSFixedString {
    Entry* pData;
};

BSFixedString* BSFixedString_ctor_2(BSFixedString* self, Entry** aRhs)
{
    Entry* incoming = *aRhs;

    if (incoming != 0) {
        long current = incoming->refCountAndFlags;
        long expected;
        long incremented;
        do {
            expected = current;
            if ((unsigned int)(expected & 0x3fff) >= 0x3fffu) {
                break;
            }

            incremented = expected + 1;
            current = _InterlockedCompareExchange(&incoming->refCountAndFlags, incremented, expected);
        } while (current != expected);
    }

    self->pData = incoming;
    return self;
}
}   // namespace ns_BSFixedString_ctor_2

// @f4 0x141b41dc0  bssystem/BSFixedString.cpp:993
namespace ns_BSFixedString_ctor_BSFixedStringCS {
struct ChainedEntry;
char* ChainedEntry_GetData(ChainedEntry* entry);

namespace BSStringPool {
class Entry {
public:
    uint8_t pad0[8];
    uint32_t flags;                     // 0x08
    uint32_t pad1;
    ChainedEntry* chained;    // 0x10
    char data[1];                       // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }

    const char* GetData()
    {
        if (IsChained())
            return ChainedEntry_GetData(chained);
        return data;
    }

    static void Release(Entry*& arEntry);
};
}

class BSFixedStringCS {
public:
    const char* c_str() const { return pData ? pData->GetData() : 0; }

    BSStringPool::Entry* pData;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedStringCS& aRhs);

    BSStringPool::Entry* pData;
};

void GetEntry_char(BSFixedString* result, const char* str, bool abCS);

// src: PC_PDB_2019 0x141b41dc0
BSFixedString::BSFixedString(const BSFixedStringCS& aRhs)
{
    pData = 0;
    const char* str = aRhs.c_str();
    BSStringPool::Entry* old = pData;
    if (str)
        GetEntry_char(this, str, false);
    else
        pData = 0;
    BSStringPool::Entry::Release(old);
}
}   // namespace ns_BSFixedString_ctor_BSFixedStringCS

// @f4 0x141b41e40  bssystem/BSFixedString.cpp:1002
void* BSFixedString_ctor_3(void* rcx, void* rdx)
{
    void* temp = *static_cast<void**>(rdx);
    *static_cast<void**>(rcx) = temp;
    *static_cast<void**>(rdx) = nullptr;
    return rcx;
}

// @f4 0x141b41e60  bssystem/BSFixedString.cpp:970
void BSStringPool_Entry_Release();

void BSFixedString_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}

// @f4 0x141b41e70  bssystem/BSFixedString.cpp:1010
namespace ns_BSFixedString_operator_shl {
namespace BSStringPool {
struct Entry;
}

void GetEntry_char(BSStringPool::Entry*& result, const char* string, bool unk);
void BSStringPool_Entry_Release(BSStringPool::Entry** entry);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    BSStringPool::Entry* data;
};

// Points the string at the pooled copy of the text (empty for a null pointer), then releases the old entry.  src: modding community (F4SE 0.6.23, Ref::Set)
BSFixedString& BSFixedString::operator=(const char* string)
{
    BSStringPool::Entry* old = data;
    if (string) {
        GetEntry_char(data, string, false);
    } else {
        data = 0;
    }
    BSStringPool_Entry_Release(&old);
    return *this;
}
}   // namespace ns_BSFixedString_operator_shl

// @f4 0x141b41ed0  bssystem/BSFixedString.cpp:1031
namespace ns_BSFixedString_operator_assign {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void BSStringPool_Entry_Release(RefCountedNode** slot);

RefCountedNode** BSFixedString_operator_assign(RefCountedNode** handle, RefCountedNode** aRhs)
{
    RefCountedNode* incoming = *aRhs;
    RefCountedNode* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release(&oldValue);
    }

    return handle;
}
}   // namespace ns_BSFixedString_operator_assign

// @f4 0x141b41f40  bssystem/BSFixedString.cpp:1045
namespace ns_BSFixedString_operator_assign_BSFixedStringCS {
struct ChainedEntry;

char* ChainedEntry_GetData(ChainedEntry* a_entry);

struct PoolEntry
{
	bool IsShallow() const { return ((flags >> 14) & 1) != 0; }

	const char* GetData()
	{
		return IsShallow() ? ChainedEntry_GetData(chained) : reinterpret_cast<const char*>(this + 1);
	}

	PoolEntry*              next;     // 00
	uint32_t                flags;    // 08
	uint32_t                length;   // 0C
	ChainedEntry* chained;  // 10
};

void BSStringPool_Entry_Release(PoolEntry** a_entry);  // release entry

class FixedString
{
public:
	void GetEntry_char(const char* a_string, bool a_caseSensitive);  // set from string
	FixedString& BSFixedString_operator_assign_BSFixedStringCS(const FixedString& a_rhs);

	const char* c_str() const { return data ? data->GetData() : 0; }

	PoolEntry* data;  // 00
};

FixedString& FixedString::BSFixedString_operator_assign_BSFixedStringCS(const FixedString& aRhs)
{
	const char* string = aRhs.c_str();
	PoolEntry* old = data;
	if (string)
		GetEntry_char(string, false);
	else
		data = 0;
	BSStringPool_Entry_Release(&old);
	return *this;
}
}   // namespace ns_BSFixedString_operator_assign_BSFixedStringCS

// @f4 0x141b41fc0  bssystem/BSFixedString.cpp:1057
extern "C" void* BSFixedString_operator_assign_2(void* dest, void* src)
{
    void* src_val = *static_cast<void**>(src);
    void* dest_val = *static_cast<void**>(dest);

    if (src_val != dest_val)
    {
        *static_cast<void**>(dest) = src_val;
        *static_cast<void**>(src) = dest_val;
    }

    return dest;
}

// @f4 0x141b41fe0  bssystem/BSFixedString.cpp:1068
namespace ns_BSFixedString_QString {
uint64_t BSStringPool_Entry_GetStringC(uint64_t);

uint64_t BSFixedString_QString(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value1 == 0)) {
        const uint32_t value81 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
        if (!((static_cast<uint8_t>((value81 >> 14)) & 1) == 0)) {
            const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
            return BSStringPool_Entry_GetStringC(value181);
        } else {
            return value1 + 0x18;
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace ns_BSFixedString_QString

// @f4 0x141b42010  bssystem/BSFixedString.cpp:1075
namespace ns_BSFixedString_operator_not {
struct Object
{
    bool BSFixedString_operator_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object::BSFixedString_operator_not() const
{
    return value == NULL;
}
}   // namespace ns_BSFixedString_operator_not

// @f4 0x141b42020  bssystem/BSFixedString.cpp:1090
namespace ns_operator_eq_BSFixedString_char {
struct ChainedEntry;
char* ChainedEntry_GetData(ChainedEntry* entry);

struct StringEntry {
    uint8_t pad0[8];
    uint32_t flags;                     // 0x08
    uint32_t pad1;
    ChainedEntry* chained;    // 0x10
    char data[1];                       // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }

    const char* GetData()
    {
        if (IsChained())
            return ChainedEntry_GetData(chained);
        return data;
    }
};

struct FixedString {
    StringEntry* entry;

    const char* c_str() const { return entry ? entry->GetData() : 0; }

    bool operator_eq_BSFixedString_char(const char* other) const;
};

bool FixedString::operator_eq_BSFixedString_char(const char* apRhs) const
{
    bool result = false;
    if (!c_str())
        result = apRhs == 0;
    else if (apRhs)
        result = _stricmp(c_str(), apRhs) == 0;
    return result;
}
}   // namespace ns_operator_eq_BSFixedString_char

// @f4 0x141b42100  bssystem/BSFixedString.cpp:1108
namespace ns_operator_ne_BSFixedString_char {
unsigned char operator_eq_BSFixedString_char();

bool operator_ne_BSFixedString_char()
{
    unsigned char result = operator_eq_BSFixedString_char();
    return result == 0;
}
}   // namespace ns_operator_ne_BSFixedString_char

// @f4 0x141b42120  bssystem/BSFixedString.cpp:1117
// src: reasoned name

void* operator_eq_BSFixedString_char(void*, void*);

void* operator_eq_char_BSFixedString(char* rcx, char* rdx)
{
    return operator_eq_BSFixedString_char(rdx, rcx);
}

// @f4 0x141b42140  bssystem/BSFixedString.cpp:1126
namespace ns_operator_ne_char_BSFixedString {
uint8_t operator_eq_BSFixedString_char(void*, void*);

bool operator_ne_char_BSFixedString(void* apLhs, void* aRhs)
{
    return operator_eq_BSFixedString_char(aRhs, apLhs) == 0;
}
}   // namespace ns_operator_ne_char_BSFixedString

// @f4 0x141b42170  bssystem/BSFixedString.cpp:1081
namespace ns_BSFixedString_QLength {
struct Entry
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    union
    {
        uint32_t value;  // 0x10
        void*    source; // 0x10
    };
};

uint32_t BSStringPool_Entry_GetLength(void* source);

// Reasoned: the value, direct or through its source when flagged (bit 14 at 0x08); 0 without data.
struct BSFixedString
{
    uint32_t BSFixedString_QLength() const;
    Entry* data;
};

uint32_t BSFixedString::BSFixedString_QLength() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetLength(data->source);
        return data->value;
    }
    return 0;
}
}   // namespace ns_BSFixedString_QLength

// @f4 0x141b421a0  bssystem/BSFixedString.cpp:1135
namespace ns_BSFixedStringW_ctor {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
};

extern uint32_t BSFixedStringW_QEmptyString_local_static_guard;
extern RefCountedNode* BSFixedStringW_QEmptyString_empty;
extern uint8_t str_empty_69;
extern uint8_t atexit_BSFixedStringW_QEmptyString_empty;

void GetEntry_wchar_t(RefCountedNode** slot, const void* source, int arg);
void atexit_atonexit(void* object);

RefCountedNode** BSFixedStringW_ctor(RefCountedNode** handle)
{
    uint32_t flags = BSFixedStringW_QEmptyString_local_static_guard;
    if (!(flags & 1))
    {
        flags |= 1;
        BSFixedStringW_QEmptyString_empty = 0;
        BSFixedStringW_QEmptyString_local_static_guard = flags;
        GetEntry_wchar_t(&BSFixedStringW_QEmptyString_empty, &str_empty_69, 0);
        atexit_atonexit(&atexit_BSFixedStringW_QEmptyString_empty);
    }

    RefCountedNode* ptr = BSFixedStringW_QEmptyString_empty;
    if (ptr != 0)
    {
        uint32_t observed = ptr->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&ptr->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *handle = ptr;
    return handle;
}
}   // namespace ns_BSFixedStringW_ctor

// @f4 0x141b42240  bssystem/BSFixedString.cpp:1149
namespace ns_BSFixedStringW_ctor_wchar_t {
class BSFixedStringW;
void GetEntry_wchar_t(void* object, void* source, uint8_t flag);

void* BSFixedStringW_ctor_wchar_t(void* object, void* apString)
{
    *static_cast<void**>(object) = nullptr;
    if (apString)
        GetEntry_wchar_t(object, apString, 0);
    return object;
}
}   // namespace ns_BSFixedStringW_ctor_wchar_t

// @f4 0x141b422c0  bssystem/BSFixedString.cpp:1165
namespace ns_BSFixedStringW_ctor_BSFixedStringWCS {
struct ChainedEntry;
char* ChainedEntry_GetData(ChainedEntry* chained) throw();

struct StringEntry
{
    char pad00[8];
    uint32_t flags;                     // 0x08
    char pad0c[4];
    ChainedEntry* chained;    // 0x10
    char chars[1];                      // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }
    const char* GetData() { return IsChained() ? ChainedEntry_GetData(chained) : chars; }
};

// A BSFixedString held in a local; released by BSStringPool_Entry_Release.
class BSFixedString_BSStringPool_Entry_Release
{
public:
    ~BSFixedString_BSStringPool_Entry_Release() throw();

    StringEntry* data;
};

class LocalBSFixedString
{
public:
    StringEntry* data;
};

void GetEntry_wchar_t(LocalBSFixedString* self, const char* string, bool collapse) throw();

LocalBSFixedString* BSFixedStringW_ctor_BSFixedStringWCS(LocalBSFixedString* self, const LocalBSFixedString* aRhs) throw()
{
    self->data = 0;
    const char* string = (const char*)aRhs->data;
    if (string)
    {
        StringEntry* entry = (StringEntry*)string;
        if (entry->IsChained())
            string = ChainedEntry_GetData(entry->chained);
        else
            string = entry->chars;
    }
    BSFixedString_BSStringPool_Entry_Release previous;
    previous.data = self->data;
    if (string)
        GetEntry_wchar_t(self, string, false);
    else
        self->data = 0;
    return self;
}
}   // namespace ns_BSFixedStringW_ctor_BSFixedStringWCS

// @f4 0x141b42370  bssystem/BSFixedString.cpp:1220
namespace ns_BSFixedStringW_operator_shl {
extern "C" void GetEntry_wchar_t(void* self, void* ptr, uint32_t flags);
extern "C" void BSStringPool_Entry_Release(void* self);

struct Cls {
    void* ptr;
};

extern "C" Cls* BSFixedStringW_operator_shl(Cls* self, void* apString)
{
    void* old = self->ptr;
    if (apString != nullptr) {
        GetEntry_wchar_t(self, apString, 0);
        BSStringPool_Entry_Release(&old);
    } else {
        self->ptr = nullptr;
        BSStringPool_Entry_Release(&old);
    }
    return self;
}
}   // namespace ns_BSFixedStringW_operator_shl

// @f4 0x141b423d0  bssystem/BSFixedString.cpp:1182
namespace ns_BSFixedStringW_operator_assign {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void BSStringPool_Entry_Release(RefCountedNode** slot);

RefCountedNode** BSFixedStringW_operator_assign(RefCountedNode** handle, RefCountedNode** aRhs)
{
    RefCountedNode* incoming = *aRhs;
    RefCountedNode* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release(&oldValue);
    }

    return handle;
}
}   // namespace ns_BSFixedStringW_operator_assign

// @f4 0x141b42440  bssystem/BSFixedString.cpp:1196
namespace ns_BSFixedStringW_operator_assign_BSFixedStringWCS {
extern "C" const wchar_t* BSStringPool_Entry_GetStringW(void* entry);
extern "C" void GetEntry_wchar_t(void* self, const wchar_t* data, int flag);
extern "C" void BSStringPool_Entry_Release(void** entry);

struct Entry { uint8_t pad[8]; uint32_t flags; uint8_t pad2[4]; void* field10; };
struct Rhs { Entry* entry; };
struct BSFixedStringW { Entry* entry; BSFixedStringW& operator=(const Rhs& rhs); };

// src: PC_PDB_2019 0x141b42440
BSFixedStringW& BSFixedStringW::operator=(const Rhs& rhs)
{
    Entry* e = rhs.entry;
    const wchar_t* s = e ? (((unsigned char)((uint32_t)e->flags >> 14) & 1)
        ? BSStringPool_Entry_GetStringW(e->field10)
        : (const wchar_t*)((uint8_t*)e + 0x18)) : 0;
    Entry* old = this->entry;
    if (s)
    {
        GetEntry_wchar_t(this, s, 0);
        BSStringPool_Entry_Release((void**)&old);
    }
    else
    {
        this->entry = 0;
        BSStringPool_Entry_Release((void**)&old);
    }
    return *this;
}
}   // namespace ns_BSFixedStringW_operator_assign_BSFixedStringWCS

// @f4 0x141b42520  bssystem/BSFixedString.cpp:1261
namespace ns_operator_eq_BSFixedStringW {
struct StringPoolEntry;
const wchar_t* BSStringPool_Entry_GetStringW(const StringPoolEntry* entry);

struct StringPoolEntry
{
    StringPoolEntry* next;
    uint32_t flags;
    uint32_t length;
    StringPoolEntry* forwardingEntry;
    wchar_t text[1];

    bool IsForwarding() const
    {
        return (flags >> 14) & 1;
    }

    const wchar_t* GetWideText() const
    {
        return IsForwarding() ? BSStringPool_Entry_GetStringW(forwardingEntry) : text;
    }
};

struct FixedWideString
{
    StringPoolEntry* entry;

    const wchar_t* Get() const { return entry ? entry->GetWideText() : 0; }
};

__forceinline bool EqualsIgnoringCase(const wchar_t* other, const FixedWideString& left)
{
    if (left.Get())
    {
        if (other)
            return _wcsicmp(left.Get(), other) == 0;
        return false;
    }
    return other == 0;
}

bool operator_eq_BSFixedStringW(const FixedWideString& aLhs, const wchar_t* apRhs)
{
    return EqualsIgnoringCase(apRhs, aLhs);
}
}   // namespace ns_operator_eq_BSFixedStringW

// @f4 0x141b42600  bssystem/BSFixedString.cpp:1279
namespace ns_operator_ne_BSFixedStringW_wchar_t {
unsigned char operator_eq_BSFixedStringW();

bool operator_ne_BSFixedStringW_wchar_t()
{
    unsigned char result = operator_eq_BSFixedStringW();
    return result == 0;
}
}   // namespace ns_operator_ne_BSFixedStringW_wchar_t

// @f4 0x141b42640  bssystem/BSFixedString.cpp:1297
uint8_t operator_eq_BSFixedStringW(void*, void*);

bool operator_ne_wchar_t_BSFixedStringW(void* object, void* object2)
{
    return operator_eq_BSFixedStringW(object2, object) == 0;
}

// @f4 0x141b426a0  bssystem/BSFixedString.cpp:1306
namespace ns_BSFixedStringCS_ctor {
struct Entry {
    uint64_t unk00;
    uint32_t refCount;
};

struct BSFixedStringCS {
    Entry* object;
};

extern uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern Entry* BSFixedStringCS_QEmptyString_empty;
extern char str_empty;
extern char atexit_BSFixedStringCS_QEmptyString_empty;

void GetEntry_char(Entry** target, const char* name, bool flag);
void atexit_atonexit(void* object);

BSFixedStringCS* BSFixedStringCS_ctor(BSFixedStringCS* result)
{
    uint32_t flags = BSFixedStringCS_QEmptyString_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSFixedStringCS_QEmptyString_empty = 0;
        BSFixedStringCS_QEmptyString_local_static_guard = flags;
        GetEntry_char(&BSFixedStringCS_QEmptyString_empty, &str_empty, true);
        atexit_atonexit(&atexit_BSFixedStringCS_QEmptyString_empty);
    }

    Entry* object = BSFixedStringCS_QEmptyString_empty;
    if (object != 0)
    {
        uint32_t observed = object->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((expected & 0x3fff) >= 0x3fff)
                break;
            observed = (uint32_t)_InterlockedCompareExchange((long*)&object->refCount, (long)(expected + 1), (long)expected);
        } while (observed != expected);
    }

    result->object = object;
    return result;
}
}   // namespace ns_BSFixedStringCS_ctor

// @f4 0x141b42740  bssystem/BSFixedString.cpp:1320
namespace ns_BSFixedStringCS_ctor_char {
struct BSFixedStringCS
{
    void* unknown000;
};

void GetEntry_char(BSFixedStringCS* object, void* source, bool flag);

BSFixedStringCS* BSFixedStringCS_ctor_char(BSFixedStringCS* object, void* apString)
{
    object->unknown000 = NULL;
    if (apString != NULL)
        GetEntry_char(object, apString, true);
    return object;
}
}   // namespace ns_BSFixedStringCS_ctor_char

// @f4 0x141b42770  bssystem/BSFixedString.cpp:1330
namespace BSStringPool {
struct Entry {
    Entry* next;
    volatile long flags;

    void Acquire()
    {
        long current = flags;
        long expected;
        do {
            expected = current;
            if (static_cast<unsigned long>(current & 0x3fff) >= 0x3fff)
                break;
            current = _InterlockedCompareExchange(&flags, current + 1, expected);
        } while (current != expected);
    }
};
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& other);

private:
    BSStringPool::Entry* entry;
};

// src: PC_PDB_2019 0x141b42770
BSFixedStringCS::BSFixedStringCS(const BSFixedStringCS& other)
{
    BSStringPool::Entry* value = other.entry;
    if (value)
        value->Acquire();
    entry = value;
}

// @f4 0x141b427c0  bssystem/BSFixedString.cpp:1335
extern "C" void* BSFixedStringCS_ctor_3(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}

// @f4 0x141b427e0  bssystem/BSFixedString.cpp:1313
namespace ns_BSFixedStringCS_dtor {
void BSStringPool_Entry_Release();

void BSFixedStringCS_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace ns_BSFixedStringCS_dtor

// @f4 0x141b427f0  bssystem/BSFixedString.cpp:1343
namespace ns_BSFixedStringCS_operator_shl {
// src: reasoned name — interns text and stores the resulting handle in *self.
void** GetEntry_char(void** self, const char* text, bool caseSensitive);
// src: reasoned name — releases the handle stored at *slot.
void BSStringPool_Entry_Release(void** slot);

// src: reasoned name — BSFixedString::operator=(const char*): replaces a string
// handle with the interned form of text and releases the previous handle.
void** AssignStringHandle(void** self, const char* apString)
{
    void* previous = *self;
    if (apString)
        GetEntry_char(self, apString, true);
    else
        *self = nullptr;
    BSStringPool_Entry_Release(&previous);
    return self;
}
}   // namespace ns_BSFixedStringCS_operator_shl

// @f4 0x141b42850  bssystem/BSFixedString.cpp:1364
namespace ns_BSFixedStringCS_operator_assign {
struct RefCountedNode;

struct LocalRefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
void BSStringPool_Entry_Release(RefCountedNode**);

LocalRefCountedNode** BSFixedStringCS_operator_assign(LocalRefCountedNode** handle, LocalRefCountedNode** aRhs)
{
    LocalRefCountedNode* incoming = *aRhs;
    LocalRefCountedNode* previous = *handle;

    if (incoming != previous)
    {
        LocalRefCountedNode* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release((RefCountedNode**)&oldValue);
    }

    return handle;
}
}   // namespace ns_BSFixedStringCS_operator_assign

// @f4 0x141b428c0  bssystem/BSFixedString.cpp:1378
extern "C" void BSStringPool_Entry_Release(void* self);

extern "C" void* BSFixedStringCS_operator_assign_2(void* self, void** other)
{
    void* value = *other;
    if (value != *reinterpret_cast<void**>(self)) {
        BSStringPool_Entry_Release(self);
        *reinterpret_cast<void**>(self) = *other;
        *other = nullptr;
    }
    return self;
}

// @f4 0x141b42900  bssystem/BSFixedString.cpp:1391
namespace ns_BSFixedStringCS_QString {
// A block whose data is either held inline after its header or reached through another object
// (bit 14 of the flags word says which).
struct DataBlock
{
	void*        m_header;    // 00
	unsigned int m_flags;     // 08
	unsigned int m_unk0C;     // 0C
	void*        m_external;  // 10
	char         m_inline;    // 18 (start of the inline data)

	bool IsExternal() const { return (m_flags >> 14) & 1; }
};

void* BSStringPool_Entry_GetStringC(void* a_external);

struct BSFixedStringCS
{
	DataBlock* pData;  // 00

	void* BSFixedStringCS_QString();
};

// Returns the block's data: the external object's data when the block is external, else the
// inline data after the header; none without a block.
void* BSFixedStringCS::BSFixedStringCS_QString()
{
	DataBlock* block = pData;
	if (block)
	{
		if (block->IsExternal())
			return BSStringPool_Entry_GetStringC(block->m_external);
		return &block->m_inline;
	}
	return 0;
}
}   // namespace ns_BSFixedStringCS_QString

// @f4 0x141b42930  bssystem/BSFixedString.cpp:1398
namespace ns_BSFixedStringCS_operator_not {
struct Object
{
    bool BSFixedStringCS_operator_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object::BSFixedStringCS_operator_not() const
{
    return value == NULL;
}
}   // namespace ns_BSFixedStringCS_operator_not

// @f4 0x141b42940  bssystem/BSFixedString.cpp:1413
namespace ns_operator_eq_BSFixedStringCS_char {
struct StringEntry
{
    StringEntry* next;
    uint32_t flags;
    StringEntry* target;
    char text[1];

    bool IsIndirect() const
    {
        return (flags & 0x4000) ? true : false;
    }
};

const char* BSStringPool_Entry_GetStringC(const StringEntry* entry);

struct FixedString
{
    const StringEntry* entry;

    const char* Data() const
    {
        return entry ? (entry->IsIndirect() ? BSStringPool_Entry_GetStringC(entry->target) : entry->text) : 0;
    }
};

__forceinline bool EqualText(const char* text, const FixedString* string)
{
    if (string->Data())
    {
        if (text)
            return _stricmp(string->Data(), text) == 0;
        return false;
    }
    return text == 0;
}

bool operator_eq_BSFixedStringCS_char(const FixedString* aLhs, const char* apRhs)
{
    return EqualText(apRhs, aLhs);
}
}   // namespace ns_operator_eq_BSFixedStringCS_char

// @f4 0x141b42a20  bssystem/BSFixedString.cpp:1431
namespace ns_operator_ne_BSFixedStringCS_char {
unsigned char operator_eq_BSFixedStringCS_char();

bool operator_ne_BSFixedStringCS_char()
{
    unsigned char result = operator_eq_BSFixedStringCS_char();
    return result == 0;
}
}   // namespace ns_operator_ne_BSFixedStringCS_char

// @f4 0x141b42a40  bssystem/BSFixedString.cpp:1440
namespace ns_operator_eq_char_BSFixedStringCS {
// src: reasoned name

void* operator_eq_BSFixedStringCS_char(void*, void*);

void* operator_eq_char_BSFixedStringCS(char* apLhs, char* aRhs)
{
    return operator_eq_BSFixedStringCS_char(aRhs, apLhs);
}
}   // namespace ns_operator_eq_char_BSFixedStringCS

// @f4 0x141b42a60  bssystem/BSFixedString.cpp:1449
namespace ns_operator_ne_char_BSFixedStringCS {
uint8_t operator_eq_BSFixedStringCS_char(void*, void*);

bool operator_ne_char_BSFixedStringCS(void* apLhs, void* aRhs)
{
    return operator_eq_BSFixedStringCS_char(aRhs, apLhs) == 0;
}
}   // namespace ns_operator_ne_char_BSFixedStringCS

// @f4 0x141b42a90  bssystem/BSFixedString.cpp:1404
namespace ns_BSFixedStringCS_QLength {
struct Entry
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    union
    {
        uint32_t value;  // 0x10
        void*    source; // 0x10
    };
};

uint32_t BSStringPool_Entry_GetLength(void* source);

// Reasoned: the value, direct or through its source when flagged (bit 14 at 0x08); 0 without data.
struct BSFixedStringCS
{
    uint32_t BSFixedStringCS_QLength() const;
    Entry* data;
};

uint32_t BSFixedStringCS::BSFixedStringCS_QLength() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetLength(data->source);
        return data->value;
    }
    return 0;
}
}   // namespace ns_BSFixedStringCS_QLength

// @f4 0x141b42ac0  bssystem/BSFixedString.cpp:1458
namespace ns_BSFixedStringWCS_ctor {
struct RefCountedNode
{
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
};

extern uint32_t BSFixedStringWCS_QEmptyString_local_static_guard;
extern RefCountedNode* BSFixedStringWCS_QEmptyString_empty;
extern uint8_t str_empty_69;
extern uint8_t atexit_BSFixedStringWCS_QEmptyString_empty;

void GetEntry_wchar_t(void* destination, void* source, uint8_t flag);
void atexit_atonexit(void* arg);

RefCountedNode** BSFixedStringWCS_ctor(RefCountedNode** out)
{
    uint32_t flags = BSFixedStringWCS_QEmptyString_local_static_guard;
    if (!(flags & 1))
    {
        flags |= 1;
        BSFixedStringWCS_QEmptyString_empty = 0;
        BSFixedStringWCS_QEmptyString_local_static_guard = flags;
        GetEntry_wchar_t(&BSFixedStringWCS_QEmptyString_empty, &str_empty_69, 1);
        atexit_atonexit(&atexit_BSFixedStringWCS_QEmptyString_empty);
    }

    RefCountedNode* node = BSFixedStringWCS_QEmptyString_empty;
    if (node != 0)
    {
        uint32_t observed = node->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&node->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *out = node;
    return out;
}
}   // namespace ns_BSFixedStringWCS_ctor

// @f4 0x141b42b60  bssystem/BSFixedString.cpp:1472
namespace BSStringPool {
struct Entry;
}

void GetEntry_wchar_t(BSStringPool::Entry*& result, const wchar_t* string, bool unk);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString(const wchar_t* string);

    BSStringPool::Entry* data;
};

// Looks the wide text up in the string pool (empty for a null pointer).  src: modding community (F4SE 0.6.23, Ref::ctor_w)
BSFixedString::BSFixedString(const wchar_t* string)
    : data(0)
{
    if (string) {
        GetEntry_wchar_t(data, string, true);
    }
}

// @f4 0x141b42b90  bssystem/BSFixedString.cpp:1482
namespace ns_BSFixedStringWCS_ctor_2 {
struct Entry {
    uint8_t pad00[8];
    volatile long refCount;
};

class BSFixedStringWCS
{
public:
    Entry* pData;
    BSFixedStringWCS(const BSFixedStringWCS& aRhs);
};

// src: PC_PDB_2019 0x141b42b90
BSFixedStringWCS::BSFixedStringWCS(const BSFixedStringWCS& aRhs)
{
    Entry* entry = aRhs.pData;
    if (entry)
    {
        long count = entry->refCount;
        long originalCount;
        do
        {
            originalCount = count;
            if (((uint32_t)originalCount & 0x3fff) >= 0x3fff)
                break;
            count = _InterlockedCompareExchange(&entry->refCount, originalCount + 1, originalCount);
        } while (count != originalCount);
    }
    pData = entry;
}
}   // namespace ns_BSFixedStringWCS_ctor_2

// @f4 0x141b42be0  bssystem/BSFixedString.cpp:1487
extern "C" void* BSFixedStringWCS_ctor_3(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}

// @f4 0x141b42c00  bssystem/BSFixedString.cpp:1465
namespace ns_BSFixedStringWCS_dtor {
void BSStringPool_Entry_Release();

void BSFixedStringWCS_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace ns_BSFixedStringWCS_dtor

// @f4 0x141b42c10  bssystem/BSFixedString.cpp:1523
namespace ns_BSFixedStringWCS_operator_shl {
namespace BSStringPool {
struct Entry;
}

void GetEntry_wchar_t(BSStringPool::Entry*& result, const wchar_t* string, bool unk);
void BSStringPool_Entry_Release(BSStringPool::Entry** entry);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString& operator=(const wchar_t* string);

    BSStringPool::Entry* data;
};

// Points the string at the pooled copy of the wide text (empty for a null pointer), then releases the old entry.  src: modding community (F4SE 0.6.23, SetWideString)
BSFixedString& BSFixedString::operator=(const wchar_t* string)
{
    BSStringPool::Entry* old = data;
    if (string) {
        GetEntry_wchar_t(data, string, true);
    } else {
        data = 0;
    }
    BSStringPool_Entry_Release(&old);
    return *this;
}
}   // namespace ns_BSFixedStringWCS_operator_shl

// @f4 0x141b42c70  bssystem/BSFixedString.cpp:1495
namespace ns_BSFixedStringWCS_operator_assign {
struct RefCountedNode;

struct LocalRefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
void BSStringPool_Entry_Release(RefCountedNode**);

LocalRefCountedNode** BSFixedStringWCS_operator_assign(LocalRefCountedNode** handle, LocalRefCountedNode** aRhs)
{
    LocalRefCountedNode* incoming = *aRhs;
    LocalRefCountedNode* previous = *handle;

    if (incoming != previous)
    {
        LocalRefCountedNode* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release((RefCountedNode**)&oldValue);
    }

    return handle;
}
}   // namespace ns_BSFixedStringWCS_operator_assign

// @f4 0x141b42ce0  bssystem/BSFixedString.cpp:1509
namespace ns_BSFixedStringWCS_operator_assign_2 {
extern "C" void BSStringPool_Entry_Release(void* self);

extern "C" void* BSFixedStringWCS_operator_assign_2(void* self, void** aRhs)
{
    void* value = *aRhs;
    if (value != *reinterpret_cast<void**>(self)) {
        BSStringPool_Entry_Release(self);
        *reinterpret_cast<void**>(self) = *aRhs;
        *aRhs = nullptr;
    }
    return self;
}
}   // namespace ns_BSFixedStringWCS_operator_assign_2

// @f4 0x141b42d20  bssystem/BSFixedString.cpp:1542
namespace ns_BSFixedStringWCS_QString {
struct BSFixedStringWCS_QString_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    void*    source; // 0x10
    uint8_t  value[8]; // 0x18
};

void* BSStringPool_Entry_GetStringW(void* source);

// Reasoned: the value storage, direct (0x18) or through its source when flagged (bit 14 at 0x08); none without data.
struct BSFixedStringWCS
{
    void* BSFixedStringWCS_QString() const;
    BSFixedStringWCS_QString_Data* data;
};

void* BSFixedStringWCS::BSFixedStringWCS_QString() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetStringW(data->source);
        return data->value;
    }
    return NULL;
}
}   // namespace ns_BSFixedStringWCS_QString

// @f4 0x141b42d50  bssystem/BSFixedString.cpp:1549
namespace ns_BSFixedStringWCS_operator_not {
struct Object
{
    bool BSFixedStringWCS_operator_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object::BSFixedStringWCS_operator_not() const
{
    return value == NULL;
}
}   // namespace ns_BSFixedStringWCS_operator_not

// @f4 0x141b42d60  bssystem/BSFixedString.cpp:1564
namespace ns_operator_eq_BSFixedStringWCS {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct StringPoolEntry;
const wchar_t* BSStringPool_Entry_GetStringW(const StringPoolEntry* entry);

struct StringPoolEntry
{
    StringPoolEntry* next;
    uint32_t flags;
    uint32_t length;
    StringPoolEntry* forwardingEntry;
    wchar_t text[1];

    bool IsForwarding() const
    {
        return (flags >> 14) & 1;
    }

    const wchar_t* GetWideText() const
    {
        return IsForwarding() ? BSStringPool_Entry_GetStringW(forwardingEntry) : text;
    }
};

struct FixedWideString
{
    StringPoolEntry* entry;

    const wchar_t* Get() const { return entry ? entry->GetWideText() : 0; }
};

__forceinline bool EqualsIgnoringCase(const wchar_t* other, const FixedWideString& left)
{
    if (left.Get())
    {
        if (other)
            return _wcsicmp(left.Get(), other) == 0;
        return false;
    }
    return other == 0;
}

// operator== in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): operator==)
bool operator_eq_BSFixedStringWCS(const FixedWideString& aLhs, const wchar_t* apRhs)
{
    return EqualsIgnoringCase(apRhs, aLhs);
}
}   // namespace ns_operator_eq_BSFixedStringWCS

// @f4 0x141b42e40  bssystem/BSFixedString.cpp:1582
namespace ns_operator_ne_BSFixedStringWCS_wchar_t {
unsigned char operator_eq_BSFixedStringWCS();

bool operator_ne_BSFixedStringWCS_wchar_t()
{
    unsigned char result = operator_eq_BSFixedStringWCS();
    return result == 0;
}
}   // namespace ns_operator_ne_BSFixedStringWCS_wchar_t

// @f4 0x141b42e80  bssystem/BSFixedString.cpp:1600
uint8_t operator_eq_BSFixedStringWCS(void*, void*);

bool operator_ne_wchar_t_BSFixedStringWCS(void* object, void* object2)
{
    return operator_eq_BSFixedStringWCS(object2, object) == 0;
}

// @f4 0x141b42eb0  bssystem/BSFixedString.cpp:1555
namespace ns_BSFixedStringWCS_QLength {
struct Entry
{
    char pad00[8];
    uint32_t uiFlags;         // 0x08
    uint32_t pad0c;
    union
    {
        void* ptr;
        uint32_t value;
    };                      // 0x10

    bool IsPtr() const { return (uiFlags >> 14) & 1; }
};

uint32_t BSStringPool_Entry_GetLength(void* ptr);

struct BSFixedStringWCS
{
    Entry* pData;   // 0x00

    uint32_t BSFixedStringWCS_QLength();
};

uint32_t BSFixedStringWCS::BSFixedStringWCS_QLength()
{
    Entry* d = pData;
    if (d)
    {
        if (d->IsPtr())
            return BSStringPool_Entry_GetLength(d->ptr);
        return d->value;
    }
    return 0;
}
}   // namespace ns_BSFixedStringWCS_QLength

// @f4 0x141b42ee0  bssystem/BSFixedString.cpp:1606
// Does nothing (an empty override or callback).
void UnitTestBSFixedString()
{
}

// @f4 0x141b42ef0  bssystem/BSFixedString.cpp:202
namespace ns_GetBucketTable {
extern uint32_t S1_BSFixedString;
extern uint8_t instance_bInitialized;
extern uint8_t instance_Locks_0_uiVal[128 * 16];
extern uint8_t instance_BSFixedString[0x80000];
extern void atexit_anonymous_namespace_GetBucketTable_instance();
extern "C" void* memset(void*, int, size_t);
extern "C" int atexit(void (*)());

namespace A0xa4725341 {
class BucketTable
{
public:
    uint8_t buckets[0x80000];
};
}

namespace {
A0xa4725341::BucketTable& GetBucketTable()
{
    if (!(S1_BSFixedString & 1))
    {
        S1_BSFixedString |= 1;
        int count = 0x7f;
        uint32_t value = 0;
        uint32_t* lock = (uint32_t*)instance_Locks_0_uiVal;
        do
        {
            --count;
            *lock = value;
            lock = (uint32_t*)((uint8_t*)lock + 0x10);
        } while (count >= 0);

        instance_bInitialized = 1;
        memset(instance_BSFixedString, 0, 0x80000);
        atexit(atexit_anonymous_namespace_GetBucketTable_instance);
    }
    return *(A0xa4725341::BucketTable*)instance_BSFixedString;
}
}
}   // namespace ns_GetBucketTable

// @f4 0x141b42fd0  bssystem/BSFixedString.cpp:375
namespace ns_BSStringPool_Entry_Release {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSStringPool {
    class Entry {
    public:
        enum {
            kRefCountMask = 0x3FFF,
            kShallow = 1 << 14
        };

        static void Release(Entry*& arpEntry);
        bool IsShallow() const { return (uiFlags >> 14) & 1; }

    private:
        static void Free(Entry* apEntry);

    public:
        Entry* pLeft;
        volatile unsigned int uiFlags;
        unsigned __int64 uiLengthOrPtr;
    };
};

struct BSSafeSleep {
    BSSafeSleep() : uiAttempts(0) {}
    void Wait() {
        if (uiAttempts < 10000) {
            ++uiAttempts;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    unsigned int uiAttempts;
};

struct BucketLock {
    void Lock() {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&lLock, (long)0x80000000, 0) != 0) {
            sleeper.Wait();
        }
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    volatile long lLock;
    char pad[12];
};

struct BucketTable {
    BSStringPool::Entry* pBuckets[0x10000];
    BucketLock Locks[0x80];
    bool bInitialized;
};

extern BucketTable& GetBucketTable_BSFixedString();

// src: PC_PDB_2019 0x141b42fd0
void BSStringPool::Entry::Release(Entry*& arpEntry) {
    if (arpEntry) {
        BucketTable& table = GetBucketTable_BSFixedString();
        if (table.bInitialized) {
            bool bFreed = false;
            unsigned int uiFlags = arpEntry->uiFlags;
            bool bDone;
            do {
                unsigned int uiExpected = uiFlags;
                if ((uiExpected & kRefCountMask) == 1) {
                    unsigned __int64 uiIndex = (unsigned short)(uiFlags >> 16);
                    BSAutoLock<BucketLock> lock(table.Locks[uiIndex & 0x7F]);
                    uiExpected = arpEntry->uiFlags;
                    if ((uiExpected & kRefCountMask) == 1) {
                        Entry** ppEntry = &table.pBuckets[uiIndex];
                        while (!bFreed && *ppEntry) {
                            if (*ppEntry == arpEntry) {
                                *ppEntry = (*ppEntry)->pLeft;
                                bFreed = true;
                            } else {
                                ppEntry = &(*ppEntry)->pLeft;
                            }
                        }
                        bDone = true;
                    } else {
                        uiFlags = _InterlockedCompareExchange((long*)&arpEntry->uiFlags, uiExpected - 1, uiExpected);
                        bDone = uiFlags == uiExpected;
                    }
                } else {
                    if ((uiExpected & kRefCountMask) >= kRefCountMask) {
                        break;
                    }
                    uiFlags = _InterlockedCompareExchange((long*)&arpEntry->uiFlags, uiExpected - 1, uiExpected);
                    bDone = uiFlags == uiExpected;
                }
            } while (!bDone);

            if (bFreed) {
                if (arpEntry->IsShallow()) {
                    Entry* premoteEntry = (Entry*)arpEntry->uiLengthOrPtr;
                    Release(premoteEntry);
                }
                Free(arpEntry);
            }
        }
    }
    arpEntry = 0;
}
}   // namespace ns_BSStringPool_Entry_Release

// @f4 0x141b43190  bssystem/BSFixedString.cpp:481
namespace ns_BSStringPool_Entry_Create {
extern "C" __declspec(dllimport) int memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

class BSStringPool
{
public:
    class Entry;
};

class BSStringPool::Entry
{
public:
    static void Create(Entry*& apResult, const void* apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar);

private:
    static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

public:
    Entry* pLeft;
    volatile unsigned int uiFlags;
    unsigned int pad;
    unsigned __int64 uiLengthOrPtr;
    char data[1];
};

BSStringPool::Entry** GetBucketTable_BSFixedString();

// src: PC_PDB_2019 0x141b43190
void BSStringPool::Entry::Create(Entry*& apResult, const void* apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar)
{
    Entry* pEntry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength)
        memcpy_s(pEntry->data, auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    pEntry->uiFlags = ((((unsigned int)ausCRC << 1) | (unsigned int)abIsWChar) << 15) | 1;
    Entry** ppBucket = GetBucketTable_BSFixedString() + ausCRC;
    pEntry->pLeft = *ppBucket;
    *ppBucket = pEntry;
    apResult = pEntry;
}
}   // namespace ns_BSStringPool_Entry_Create

// @f4 0x141b43230  bssystem/BSFixedString.cpp:500
namespace ns_BSStringPool_Entry_CreateAfter {
class BSStringPool
{
public:
    class Entry
    {
    public:
        static void CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                unsigned int auiStringLength, unsigned int auiLenInBytesWithNull,
                                bool abIsWChar);
        static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

        Entry* pLeft;
        volatile unsigned int uiFlags;
        uint32_t pad0c;
        unsigned __int64 uiLengthOrPtr;
    };
};

// src: PC_PDB_2019 0x141b43230
void BSStringPool::Entry::CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                      unsigned int auiStringLength,
                                      unsigned int auiLenInBytesWithNull, bool abIsWChar)
{
    Entry* newEntry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(newEntry + 1, auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    }

    // Keep the previous entry's high flag bits and start the new entry with a reference count of one.
    unsigned int uiFlags = ((apPrevEntry->uiFlags / 65536u) * 65536u) | 1u;
    if (apPrevEntry != nullptr) {
        uiFlags |= static_cast<unsigned int>(abIsWChar) << 15;
    }
    newEntry->uiFlags = uiFlags;
    newEntry->pLeft = apPrevEntry->pLeft;
    apResult = apPrevEntry->pLeft = newEntry;
}
}   // namespace ns_BSStringPool_Entry_CreateAfter

// @f4 0x141b432d0  bssystem/BSFixedString.cpp:515
namespace ns_BSStringPool_Entry_CreateIndirect {
struct Entry
{
    Entry* next;    // 0x00
    volatile uint32_t flags;            // 0x08
    uint32_t pad0c;
    Entry* source;  // 0x10
};

Entry* BSStringPool_Entry_Allocate(void* a, uint32_t b);
Entry** GetBucketTable_BSFixedString();

void BSStringPool_Entry_CreateIndirect(Entry** apResult, Entry* apTarget, uint16_t ausCRC)
{
    Entry* entry = BSStringPool_Entry_Allocate(0, 0);
    uint32_t packed = ((apTarget->flags >> 15) & 1) | (ausCRC * 2);
    entry->flags = (packed << 15) | 0x4001;
    entry->source = apTarget;
    uint32_t old = apTarget->flags;
    uint32_t seen;
    do
    {
        seen = old;
        if ((old & 0x3fff) >= 0x3fff)
            break;
        old = _InterlockedCompareExchange((long*)&apTarget->flags, old + 1, old);
    } while (old != seen);

    Entry** table = GetBucketTable_BSFixedString();
    if (ausCRC == (uint16_t)(apTarget->flags >> 16))
    {
        entry->next = apTarget->next;
        apTarget->next = entry;
    }
    else
    {
        entry->next = table[ausCRC];
        table[ausCRC] = entry;
    }
    *apResult = entry;
}
}   // namespace ns_BSStringPool_Entry_CreateIndirect

// @f4 0x141b43460  bssystem/BSFixedString.cpp:560
namespace ns_BSStringPool_Entry_CreateNoLink {
// BSStringPool::Entry  // src: PDB 1.10.155
struct Entry {
    Entry* pLeft;
    unsigned int uiFlags;
    unsigned __int64 uiLengthOrPtr;
};

// BSStringPool::Entry::Allocate  // src: PDB 1.10.155
extern "C" Entry* BSStringPool_Entry_Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

// BSStringPool::Entry::CreateNoLink  // src: PDB 1.10.155
void BSStringPool_Entry_CreateNoLink(Entry** apResult, const void* apString, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull)
{
    Entry* entry = BSStringPool_Entry_Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(&entry[1], auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
        *apResult = entry;
    } else {
        *apResult = entry;
    }
}
}   // namespace ns_BSStringPool_Entry_CreateNoLink

// @f4 0x141b434e0  bssystem/BSFixedString.cpp:576
namespace ns_BSStringPool_Entry_Free {
// BSStringPool::Entry  // src: PDB 1.10.155
struct Entry
{
    Entry* pLeft;        // 0x00
    volatile unsigned int uiFlags;   // 0x08
    unsigned __int64 uiLengthOrPtr;  // 0x10
};

extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager initFence

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" unsigned int BSStringPool_Entry_GetLength(Entry* entry);    // BSStringPool::Entry::GetLength  // src: PDB 1.10.155

// BSStringPool::Entry::Free  // src: PDB 1.10.155
void BSStringPool_Entry_Free(Entry* apEntry)
{
    unsigned char flagByte = (unsigned char)(apEntry->uiFlags >> 14);
    if ((flagByte & 1u) == 0)
    {
        flagByte = (unsigned char)(apEntry->uiFlags >> 14);
        if ((flagByte & 1u) != 0)
            BSStringPool_Entry_GetLength((Entry*)apEntry->uiLengthOrPtr);
        (void)apEntry->uiFlags;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
}
}   // namespace ns_BSStringPool_Entry_Free

// @f4 0x141b43570  bssystem/BSFixedString.cpp:635
namespace ns_GenerateCaseInsensitiveCRC_char {
extern "C" __declspec(dllimport) uint64_t tolower(...);

extern uint8_t usCRCTable;

int GenerateCaseInsensitiveCRC_char(uint16_t *ausCRC,char *apString)
{
    char v1;
    int v2;
    uint32_t v3;
    int index;

    v1 = *apString;
    v3 = 0;
    index = 0;
    if (v1 != '\0') {
        do {
            apString = apString + 1;
            v2 = (int)(tolower((int)v1));
            v3 = (uint32_t)*(uint16_t *)(&usCRCTable + (uint64_t)(((int)(char)v2 ^ v3) & 0xff) * 2) ^ v3 >> 8;
            index = index + 1;
            v1 = *apString;
        } while (v1 != '\0');
        *ausCRC = (short)v3;
    }
    else {
        *ausCRC = 0;
    }
    return index;
}
}   // namespace ns_GenerateCaseInsensitiveCRC_char

// @f4 0x141b43600  bssystem/BSFixedString.cpp:659
namespace ns_GenerateCaseSensitiveCRC_char {
extern const unsigned short usCRCTable[256];

// src: PC_PDB_2019 0x141b43600 (nonymous namespace'::GenerateCaseSensitiveCRC; ?A0x namespace hash cannot be reproduced)
unsigned int GenerateCaseSensitiveCRC_char(unsigned short& ausCRC, const char* apString)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    for (const char* p = apString; *p; ++p, ++i)
        crc = usCRCTable[(crc ^ *p) & 0xFF] ^ (crc >> 8);
    ausCRC = (unsigned short)crc;
    return i;
}
}   // namespace ns_GenerateCaseSensitiveCRC_char

// @f4 0x141b43670  bssystem/BSFixedString.cpp:681
extern "C" {
__declspec(dllimport) unsigned short towlower(unsigned short aChar); // msvcr110.dll!towlower
}

extern const unsigned short usCRCTable[256];

// anonymous namespace::GenerateCaseInsensitiveCRC  // src: PDB 1.10.155
unsigned int GenerateCaseInsensitiveCRC_wchar_t(unsigned short* ausCRC, const wchar_t* apString)
{
    unsigned short character = *apString;
    const wchar_t* cursor = apString;
    unsigned int crc = 0;
    unsigned int length = 0;

    if (*apString != 0)
    {
        do
        {
            ++cursor;
            unsigned short lowered = towlower(character);
            length++;
            unsigned int index = (crc ^ lowered) & 0xff;
            unsigned int mixed = (crc >> 8) ^ usCRCTable[index];
            unsigned int t0 = mixed;
            crc = (t0 >> 8) ^ usCRCTable[(mixed ^ lowered >> 8) & 0xff];
            character = *cursor;
        } while (*cursor != 0);

        *ausCRC = (unsigned short)crc;
    }
    else
    {
        *ausCRC = 0;
    }
    return length;
}

// @f4 0x141b43720  bssystem/BSFixedString.cpp:706
namespace ns_GenerateCaseSensitiveCRC_wchar_t {
extern const unsigned short usCRCTable[256];   // usCRCTable

// `anonymous namespace'::GenerateCaseSensitiveCRC (BSSystem/BSFixedString.cpp); the anonymous namespace
// decoration is unit-specific, so the target keeps its placeholder name.
// src: PC_PDB_2019 0x141b43720
unsigned int GenerateCaseSensitiveCRC_wchar_t(unsigned short& ausCRC, const wchar_t* apString)
{
    unsigned int uiCRC = 0;
    unsigned int uiLength = 0;
    while (*apString) {
        wchar_t c = *apString++;
        uiCRC = usCRCTable[(uiCRC ^ c) & 0xff] ^ (uiCRC >> 8);
        uiCRC = usCRCTable[(uiCRC ^ (c >> 8)) & 0xff] ^ (uiCRC >> 8);
        ++uiLength;
    }
    ausCRC = (unsigned short)uiCRC;
    return uiLength;
}
}   // namespace ns_GenerateCaseSensitiveCRC_wchar_t

// @f4 0x141b437f0  bssystem/BSFixedString.cpp:780
namespace ns_BSFixedString_lambda_bef22a03_operator_call {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create. Name unknown.
void BSFixedString_lambda_bef22a03_operator_call(Request* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
}
}   // namespace ns_BSFixedString_lambda_bef22a03_operator_call

// @f4 0x141b43880  bssystem/BSFixedString.cpp:814
namespace ns_BSFixedString_lambda_b0e97e04_operator_call {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create and marks it done. Name unknown.
void BSFixedString_lambda_b0e97e04_operator_call(Request* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
    *request->done = true;
}
}   // namespace ns_BSFixedString_lambda_b0e97e04_operator_call

// @f4 0x141b43940  bssystem/BSFixedString.cpp:863
extern "C" {
    void BSStringPool_Entry_CreateAfter(void* param_rcx, void* param_rdx, uint64_t param_r8, uint32_t param_r9, uint32_t param_r10, uint8_t param_rsp_28);
}

void BSFixedString_lambda_40be333a_operator_call(void* param_rcx)
{
    struct TargetStruct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t unk1c;
        uint8_t unk20;
    };

    TargetStruct* self = static_cast<TargetStruct*>(param_rcx);
    void* next_rcx = reinterpret_cast<void*>(self->unk00);
    void* param_rdx = reinterpret_cast<void*>(self->unk08);
    uint64_t param_r8 = self->unk10;
    uint32_t param_r9 = self->unk18;
    uint32_t param_r10 = self->unk1c;
    uint8_t param_rsp_28 = self->unk20;

    BSStringPool_Entry_CreateAfter(
        next_rcx,
        param_rdx,
        param_r8,
        param_r9,
        param_r10,
        param_rsp_28
    );
}

// @f4 0x141b439c0  bssystem/BSFixedString.cpp:780
namespace ns_BSFixedString_lambda_8d622647_operator_call {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create. Name unknown.
void BSFixedString_lambda_8d622647_operator_call(Request* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
}
}   // namespace ns_BSFixedString_lambda_8d622647_operator_call

// @f4 0x141b43a50  bssystem/BSFixedString.cpp:814
namespace ns_BSFixedString_lambda_dec0f289_operator_call {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create and marks it done. Name unknown.
void BSFixedString_lambda_dec0f289_operator_call(Request* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
    *request->done = true;
}
}   // namespace ns_BSFixedString_lambda_dec0f289_operator_call

// @f4 0x141b43b10  bssystem/BSFixedString.cpp:863
extern "C" {
    void BSStringPool_Entry_CreateAfter(void* param_rcx, void* param_rdx, uint64_t param_r8, uint32_t param_r9, uint32_t param_r10, uint8_t param_rsp_28);
}

void BSFixedString_lambda_01813361_operator_call(void* param_rcx)
{
    struct TargetStruct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t unk1c;
        uint8_t unk20;
    };

    TargetStruct* self = static_cast<TargetStruct*>(param_rcx);
    void* next_rcx = reinterpret_cast<void*>(self->unk00);
    void* param_rdx = reinterpret_cast<void*>(self->unk08);
    uint64_t param_r8 = self->unk10;
    uint32_t param_r9 = self->unk18;
    uint32_t param_r10 = self->unk1c;
    uint8_t param_rsp_28 = self->unk20;

    BSStringPool_Entry_CreateAfter(
        next_rcx,
        param_rdx,
        param_r8,
        param_r9,
        param_r10,
        param_rsp_28
    );
}

// @f4 0x141b43b50  bssystem/BSFixedString.cpp:733
namespace ns_FindEntry_char {
struct ChainedEntry {
    ChainedEntry* next;
    volatile long flags;
    void* extData;
    char inlineStr[1];

    bool IsNarrow() const { return (~((uint32_t)flags >> 15)) & 1; }
    bool IsChained() const { return ((uint32_t)flags >> 14) & 1; }
};

extern "C" {
ChainedEntry** GetBucketTable_BSFixedString();
char* BSStringPool_Entry_GetStringC(void*);
__declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
}

extern "C" bool FindEntry_char(ChainedEntry** apResult, const char* apString, uint16_t ausCRC, bool abCaseSensitive) {
    ChainedEntry** table = GetBucketTable_BSFixedString();
    ChainedEntry* e = table[ausCRC];
    if (abCaseSensitive) {
        while (e) {
            if (e->IsNarrow()) {
                const char* s = e->IsChained() ? BSStringPool_Entry_GetStringC(e->extData) : e->inlineStr;
                if (strcmp(s, apString) == 0) {
                    break;
                }
            }
            e = e->next;
        }
    } else {
        while (e) {
            if (e->IsNarrow()) {
                const char* s = e->IsChained() ? BSStringPool_Entry_GetStringC(e->extData) : e->inlineStr;
                if (_stricmp(s, apString) == 0) {
                    break;
                }
            }
            e = e->next;
        }
    }
    *apResult = e;
    if (e) {
        uint32_t cur = (uint32_t)e->flags;
        uint32_t prev;
        do {
            prev = cur;
            if ((prev & 0x3fff) >= 0x3fff) {
                break;
            }
            cur = (uint32_t)_InterlockedCompareExchange(&e->flags, (long)(prev + 1), (long)prev);
        } while (cur != prev);
    }
    return e != 0;
}
}   // namespace ns_FindEntry_char

// @f4 0x141b43c80  bssystem/BSFixedString.cpp:733
namespace ns_FindEntry_wchar_t {
// src: PC_PDB_2019 0x141b43c80
// `anonymous namespace'::FindEntry<wchar_t>  (BSSystem/BSFixedString.cpp)

class BSStringPool
{
public:
    class Entry
    {
    public:
        Entry* pLeft;                   // +0x00
        volatile unsigned int uiFlags;  // +0x08
        unsigned __int64 uiLengthOrPtr; // +0x10
        wchar_t str[1];                 // +0x18

        bool HasString() const
        {
            unsigned int shifted = uiFlags >> 15;
            return (shifted & 1) != 0;
        }

        const wchar_t* GetData() const;
    };
};

extern "C" BSStringPool::Entry** GetBucketTable_BSFixedString();
extern "C" const wchar_t* BSStringPool_Entry_GetStringW(const void* apEntry);

const wchar_t* BSStringPool::Entry::GetData() const
{
    unsigned int shifted = uiFlags >> 14;
    if ((shifted & 1) != 0)
        return BSStringPool_Entry_GetStringW((const void*)uiLengthOrPtr);
    return str;
}

namespace {
bool FindEntry(BSStringPool::Entry*& apResult, const wchar_t* apString,
               unsigned short ausCRC, bool abCaseSensitive)
{
    BSStringPool::Entry* pEntry = GetBucketTable_BSFixedString()[ausCRC];

    if (abCaseSensitive)
    {
        while (pEntry)
        {
            if (pEntry->HasString())
            {
                if (wcscmp(pEntry->GetData(), apString) == 0)
                    break;
            }
            pEntry = pEntry->pLeft;
        }
    }
    else
    {
        while (pEntry)
        {
            if (pEntry->HasString())
            {
                if (_wcsicmp(pEntry->GetData(), apString) == 0)
                    break;
            }
            pEntry = pEntry->pLeft;
        }
    }

    apResult = pEntry;
    if (pEntry)
    {
        unsigned int uiFlags = pEntry->uiFlags;
        unsigned int uiOld;
        do
        {
            uiOld = uiFlags;
            if ((uiFlags & 0x3fff) >= 0x3fff)
                break;
            uiFlags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pEntry->uiFlags, (long)(uiOld + 1), (long)uiOld);
        } while (uiFlags != uiOld);
    }
    return pEntry != 0;
}
}
}   // namespace ns_FindEntry_wchar_t

// @f4 0x141b44ab0  bssystem/BSFixedString.cpp:171
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_01813361 {
// BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_01813361: tries once to run a job under a state word. When the word goes from 1 to its busy bit (0x80000000) in
// one compare-exchange, the job's six values are handed to BSStringPool_Entry_CreateAfter between two memory fences and the word is
// cleared; otherwise the word is decremented and the caller's spin count decides the sleep (0 ms for the first 10000
// tries, then 1 ms). The answer is whether the job ran. The job is a private stand-in in own words.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Job
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint32_t unknown018;
    uint32_t unknown01c;
    bool unknown020;
};

void BSStringPool_Entry_CreateAfter(void* first, void* second, void* third, uint32_t fourth, uint32_t fifth, bool sixth);

bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_01813361(long* state, uint32_t* arSleeper, const Job* arFunctor)
{
    bool acquired = _InterlockedCompareExchange(state, static_cast<long>(0x80000000), 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_CreateAfter(arFunctor->unknown000, arFunctor->unknown008, arFunctor->unknown010, arFunctor->unknown018, arFunctor->unknown01c,
                      arFunctor->unknown020);
        _mm_mfence();
        _InterlockedExchange(state, 0);
    }
    else
    {
        _InterlockedDecrement(state);
        if (*arSleeper < 10000)
        {
            ++*arSleeper;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_01813361

// @f4 0x141b44bd0  bssystem/BSFixedString.cpp:171
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_40be333a {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StringPool;
struct StringKey;

struct InsertRequest
{
    StringPool* pool;
    const StringKey* key;
    const void* characters;
    uint32_t characterCount;
    uint32_t byteCount;
    bool wide;
};

void BSStringPool_Entry_CreateAfter(StringPool* pool, const StringKey* key, const void* characters,
                   uint32_t characterCount, uint32_t byteCount, bool wide);

bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_40be333a(long* lock, uint32_t& arSleeper, const InsertRequest& arFunctor)
{
    const bool acquired = _InterlockedCompareExchange(lock, static_cast<long>(0x80000000u), 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_CreateAfter(arFunctor.pool, arFunctor.key, arFunctor.characters, arFunctor.characterCount,
                      arFunctor.byteCount, arFunctor.wide);
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
    else
    {
        _InterlockedDecrement(lock);
        if (arSleeper < 10000)
        {
            ++arSleeper;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_40be333a

// @f4 0x141b44c70  bssystem/BSFixedString.cpp:171
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b56faa54 {
// src: reasoned name. One attempt at running a job under a shared/exclusive spin lock: when this thread is the only
// holder (count 1) it upgrades to exclusive (0x80000000), runs BSStringPool_Entry_CreateIndirect between full fences and releases the
// lock; otherwise it drops its share and backs off (Sleep(0) for the first 10000 tries, then Sleep(1)).

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct LockedJobArgs
{
    void* first;      // 00
    void* second;     // 08
    uint16_t count;   // 10
};

void BSStringPool_Entry_CreateIndirect(void* first, void* second, uint16_t count);

bool TryRunLockedJob(volatile long* lock, uint32_t* arSleeper, const LockedJobArgs& arFunctor)
{
    bool acquired = _InterlockedCompareExchange(lock, (long)0x80000000, 1) == 1;
    if (acquired) {
        _mm_mfence();
        BSStringPool_Entry_CreateIndirect(arFunctor.first, arFunctor.second, arFunctor.count);
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    } else {
        _InterlockedDecrement(lock);
        if (*arSleeper < 10000) {
            ++*arSleeper;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b56faa54

// @f4 0x141b44cf0  bssystem/BSFixedString.cpp:171
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_dec0f289 {
// Windows import: a plain prototype gives a direct call, so declare it dllimport.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int milliseconds);

struct AlignedLock {
    long uiVal;
};

struct WorkDesc {
    void* first;        // +0x00
    void* second;       // +0x08
    uint16_t word;      // +0x10
    uint32_t dword14;   // +0x14
    uint32_t dword18;   // +0x18
    uint8_t byte1c;     // +0x1c
    uint8_t* flag;      // +0x20
};

void BSStringPool_Entry_Create(void* first, void* second, uint16_t word, uint32_t dword14, uint32_t dword18, uint8_t byte1c);

bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_dec0f289(AlignedLock* lock, uint32_t* arSleeper, WorkDesc* arFunctor)
{
    bool acquired = _InterlockedCompareExchange(&lock->uiVal, (long)0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_Create(arFunctor->first, arFunctor->second, arFunctor->word, arFunctor->dword14, arFunctor->dword18, arFunctor->byte1c);
        *arFunctor->flag = 1;
        _mm_mfence();
        _InterlockedExchange(&lock->uiVal, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->uiVal);
        if (*arSleeper < 10000)
        {
            ++*arSleeper;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_dec0f289

// @f4 0x141b44da0  bssystem/BSFixedString.cpp:171
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_8d622647 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct TaskArguments
{
    void* first;
    void* second;
    uint16_t kind;
    uint32_t value14;
    uint32_t value18;
    bool flag;
};

void BSStringPool_Entry_Create(void* first, void* second, uint16_t kind, uint32_t value14, uint32_t value18, bool flag);

struct AlignedLock
{
    long uiVal;
    bool WithTryPromoteToWrite(uint32_t& spinCount, const TaskArguments& arguments);
};

// Takes the lock exclusively when it is held once (1 -> 0x80000000), runs the task and releases the lock;
// otherwise drops the hold and backs off.
bool AlignedLock::WithTryPromoteToWrite(uint32_t& arSleeper, const TaskArguments& arFunctor)
{
    bool acquired = _InterlockedCompareExchange(&uiVal, 0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_Create(arFunctor.first, arFunctor.second, arFunctor.kind, arFunctor.value14, arFunctor.value18, arFunctor.flag);
        _mm_mfence();
        _InterlockedExchange(&uiVal, 0);
    }
    else
    {
        _InterlockedDecrement(&uiVal);
        if (arSleeper < 10000)
        {
            ++arSleeper;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_8d622647

// @f4 0x141b44e40  bssystem/BSFixedString.cpp:171
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b0e97e04 {
// Windows import: a plain prototype gives a direct call, so declare it dllimport.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int milliseconds);

struct AlignedLock {
    long uiVal;
};

struct WorkDesc {
    void* first;        // +0x00
    void* second;       // +0x08
    uint16_t word;      // +0x10
    uint32_t dword14;   // +0x14
    uint32_t dword18;   // +0x18
    uint8_t byte1c;     // +0x1c
    uint8_t* flag;      // +0x20
};

void BSStringPool_Entry_Create(void* first, void* second, uint16_t word, uint32_t dword14, uint32_t dword18, uint8_t byte1c);

bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b0e97e04(AlignedLock* lock, uint32_t* arSleeper, WorkDesc* arFunctor)
{
    bool acquired = _InterlockedCompareExchange(&lock->uiVal, (long)0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_Create(arFunctor->first, arFunctor->second, arFunctor->word, arFunctor->dword14, arFunctor->dword18, arFunctor->byte1c);
        *arFunctor->flag = 1;
        _mm_mfence();
        _InterlockedExchange(&lock->uiVal, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->uiVal);
        if (*arSleeper < 10000)
        {
            ++*arSleeper;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b0e97e04

// @f4 0x141b44ef0  bssystem/BSFixedString.cpp:171
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_bef22a03 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct TaskArguments
{
    void* first;
    void* second;
    uint16_t kind;
    uint32_t value14;
    uint32_t value18;
    bool flag;
};

void BSStringPool_Entry_Create(void* first, void* second, uint16_t kind, uint32_t value14, uint32_t value18, bool flag);

struct AlignedLock
{
    long uiVal;
    bool WithTryPromoteToWrite(uint32_t& spinCount, const TaskArguments& arguments);
};

// Takes the lock exclusively when it is held once (1 -> 0x80000000), runs the task and releases the lock;
// otherwise drops the hold and backs off.
bool AlignedLock::WithTryPromoteToWrite(uint32_t& arSleeper, const TaskArguments& arFunctor)
{
    bool acquired = _InterlockedCompareExchange(&uiVal, 0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_Create(arFunctor.first, arFunctor.second, arFunctor.kind, arFunctor.value14, arFunctor.value18, arFunctor.flag);
        _mm_mfence();
        _InterlockedExchange(&uiVal, 0);
    }
    else
    {
        _InterlockedDecrement(&uiVal);
        if (arSleeper < 10000)
        {
            ++arSleeper;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_bef22a03

// @f4 0x141b44fa0  bscore/bsautolock.h:99
namespace ns_BSAutoLock_BucketTable_AlignedLock_BSAutoLockReadLockPolicy_ctor {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ReadGuard
{
    volatile long* lock;        // 0x00
};

ReadGuard* BSAutoLock_BucketTable_AlignedLock_BSAutoLockReadLockPolicy_ctor(ReadGuard* guard, volatile long* arLock)
{
    guard->lock = arLock;
    uint32_t spins = 0;
    long expected = *arLock & 0x7fffffff;
    long seen = _InterlockedCompareExchange(arLock, expected + 1, expected);
    while (seen != expected)
    {
        if (seen < 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
            seen = *arLock;
        }
        expected = seen & 0x7fffffff;
        seen = _InterlockedCompareExchange(arLock, expected + 1, expected);
    }
    return guard;
}
}   // namespace ns_BSAutoLock_BucketTable_AlignedLock_BSAutoLockReadLockPolicy_ctor

// @f4 0x141b45010  bscore/bsautolock.h:99
namespace ns_BSAutoLock_BucketTable_AlignedLock_BSAutoLockWriteLockPolicy_ctor {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A lock word whose top bit is set while a writer holds it.
struct WriteLockWord {
    // Takes the lock for writing, giving up the processor between tries: without sleeping for the first 10000
    // tries, then one millisecond at a time.
    void LockForWrite()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 0x80000000, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    }

    long state;
};

// Holds a lock for writing for as long as it lives.
struct WriteLockGuard {
    WriteLockGuard(WriteLockWord* lock);

    WriteLockWord* lock;
};

WriteLockGuard::WriteLockGuard(WriteLockWord* lock) : lock(lock)
{
    lock->LockForWrite();
}
}   // namespace ns_BSAutoLock_BucketTable_AlignedLock_BSAutoLockWriteLockPolicy_ctor

// @f4 0x141b450b0  bssystem/BSFixedString.cpp:65
namespace ns_BucketTable_ctor {
struct StringEntry;

struct AlignedLock
{
    uint32_t uiVal;
    uint32_t count;
    void* waiters;
};

struct BucketTable
{
    static const size_t BucketCount = 65536;
    static const int StripeCount = 128;

    StringEntry* buckets[BucketCount];
    AlignedLock locks[StripeCount];
    bool bInitialized;

    BucketTable* BucketTable_ctor();
};

BucketTable* BucketTable::BucketTable_ctor()
{
    AlignedLock* lock = locks;
    for (int remaining = StripeCount - 1; remaining >= 0; --remaining)
    {
        lock->uiVal = 0;
        ++lock;
    }

    bInitialized = true;
    memset(buckets, 0, sizeof(buckets));
    return this;
}
}   // namespace ns_BucketTable_ctor

// @f4 0x141b45160  bssystem/BSFixedString.cpp:66
// Does nothing (an empty override or callback).
void BucketTable_dtor()
{
}

// @f4 0x141b45170  bssystem/BSFixedString.h:168
namespace ns_BSFixedStringW_operator_cast_wchar_t {
struct BSFixedStringW_operator_cast_wchar_t_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    void*    source; // 0x10
    uint8_t  value[8]; // 0x18
};

void* BSStringPool_Entry_GetStringW(void* source);

// Reasoned: the value storage, direct (0x18) or through its source when flagged (bit 14 at 0x08); none without data.
struct BSFixedStringW_operator_cast_wchar_t_Ref
{
    void* BSFixedStringW_operator_cast_wchar_t() const;
    BSFixedStringW_operator_cast_wchar_t_Data* data;
};

void* BSFixedStringW_operator_cast_wchar_t_Ref::BSFixedStringW_operator_cast_wchar_t() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetStringW(data->source);
        return data->value;
    }
    return NULL;
}
}   // namespace ns_BSFixedStringW_operator_cast_wchar_t

// @f4 0x141b451a0  bssystem/BSFixedString.h:311
namespace ns_BSFixedStringWCS_operator_cast_wchar_t {
// BSStringPool::Entry                                       // src: PDB 1.10.155
struct BSStringPoolEntry
{
    BSStringPoolEntry* pLeft;        // 0x00
    volatile unsigned int uiFlags;   // 0x08
    unsigned int pad0C;              // 0x0C
    unsigned __int64 uiLengthOrPtr;  // 0x10
    wchar_t characters[1];           // 0x18
};

// BSFixedStringWCS                                          // src: PDB 1.10.155
struct BSFixedStringWCS
{
    BSStringPoolEntry* pData;  // 0x00
};

extern "C" wchar_t const* BSStringPool_Entry_GetStringW(unsigned __int64 lengthOrPtr);

// BSFixedStringWCS::operator wchar_t const *               // src: PDB 1.10.155
wchar_t const* BSFixedStringWCS_operator_cast_wchar_t(BSFixedStringWCS* self)
{
    BSStringPoolEntry* pData = self->pData;
    if (pData != nullptr)
    {
        unsigned char flagByte = (unsigned char)(pData->uiFlags >> 14);
        if ((flagByte & 1u) != 0)
            return BSStringPool_Entry_GetStringW(pData->uiLengthOrPtr);
        return pData->characters;
    }
    return nullptr;
}
}   // namespace ns_BSFixedStringWCS_operator_cast_wchar_t

// @f4 0x141b451d0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSStringPool_IterationCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSStringPool_IterationCallback_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSStringPool_IterationCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141b45220  bssystem/BSFixedString.cpp:93
namespace ns_BucketTable_AlignedLock_AcquireRead {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Acquires the lock word by atomically incrementing it while the busy bit is clear;
// backs off with Sleep when the lock is held. src: modding community (BSSpinLock)
void BucketTable_AlignedLock_AcquireRead(uint32_t* lock, uint32_t* arSleeper) {
    long* p = (long*)lock;
    long old = *p;
    long cleared = old & 0x7FFFFFFF;
    old = _InterlockedCompareExchange(p, cleared + 1, cleared);
    if (old == cleared)
        return;
    for (;;) {
        if (old < 0) {
            uint32_t c = *arSleeper;
            if (c < 10000) {
                *arSleeper = c + 1;
                Sleep(0);
            } else {
                Sleep(1);
            }
            old = *p;
        }
        cleared = old & 0x7FFFFFFF;
        old = _InterlockedCompareExchange(p, cleared + 1, cleared);
        if (old == cleared)
            break;
    }
}
}   // namespace ns_BucketTable_AlignedLock_AcquireRead

// @f4 0x141b452b0  bssystem/BSFixedString.cpp:268
namespace ns_BSStringPool_Entry_GetLength {
struct ChainedEntry
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry* next;

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

unsigned int BSStringPool_Entry_GetLength(ChainedEntry* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the dword at +0x10)
unsigned int ChainedEntry_GetValue(ChainedEntry* entry)
{
    if (entry->IsForwarded())
        return BSStringPool_Entry_GetLength(entry->next);
    return *(unsigned int*)&entry->next;
}
}   // namespace ns_BSStringPool_Entry_GetLength

// @f4 0x141b452d0  bssystem/BSFixedString.cpp:195
namespace ns_BucketTable_GetLock {
// src: reasoned; a 16-byte entry
struct BucketTable {
    void* unk[2];
    BucketTable* GetLock(unsigned short index);
};

// src: reasoned; address of entry 0x8000 + the low seven bits of the index. Name unknown.
BucketTable* BucketTable::GetLock(unsigned short ausCRC)
{
    return &this[(unsigned long long)(ausCRC & 0x7f) + 0x8000];
}
}   // namespace ns_BucketTable_GetLock

// @f4 0x141b452f0  bssystem/BSFixedString.cpp:311
namespace ns_BSStringPool_Entry_GetSizeInBytes {
// The object holding the flags and the value/slot at +0x10.  src: reasoned name
struct Entry
{
    uint8_t  pad8[8];
    uint32_t uiFlags;    // +0x08
    uint8_t  pad0c[4];
    uint64_t uiLengthOrPtr;   // +0x10
    uint64_t GetSizeInBytes();
};

// Resolves the value slot.  src: reasoned name
extern "C" uint32_t BSStringPool_Entry_GetLength(void* p);

// Computes the shifted value.  src: reasoned name
uint64_t Entry::GetSizeInBytes()
{
    uint32_t value;
    bool flag = ((uiFlags >> 14) & 1) != 0;
    if (flag)
        value = BSStringPool_Entry_GetLength((void*)uiLengthOrPtr);
    else
        value = (uint32_t)uiLengthOrPtr;

    uint8_t shift = (uint8_t)((uiFlags >> 15) & 1);
    return (uint64_t)(value + 1) << shift;
}
}   // namespace ns_BSStringPool_Entry_GetSizeInBytes

// @f4 0x141b45330  bssystem/BSFixedString.cpp:272
namespace ns_BSStringPool_Entry_GetStringC {
struct ChainedEntry
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry* next;
    char data[8];

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

char* BSStringPool_Entry_GetStringC(ChainedEntry* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the data at +0x18)
char* ChainedEntry_GetData(ChainedEntry* entry)
{
    if (entry->IsForwarded())
        return BSStringPool_Entry_GetStringC(entry->next);
    return entry->data;
}
}   // namespace ns_BSStringPool_Entry_GetStringC

// @f4 0x141b45350  bssystem/BSFixedString.cpp:276
namespace ns_BSStringPool_Entry_GetStringW {
struct ChainedEntry
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry* next;
    char data[8];

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

char* BSStringPool_Entry_GetStringW(ChainedEntry* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the data at +0x18)
char* ChainedEntry_GetData(ChainedEntry* entry)
{
    if (entry->IsForwarded())
        return BSStringPool_Entry_GetStringW(entry->next);
    return entry->data;
}
}   // namespace ns_BSStringPool_Entry_GetStringW

// @f4 0x141b45370  bscore/bsautolock.h:62
namespace ns_BSAutoLockReadLockPolicy_BucketTable_AlignedLock_Lock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Lock {
    volatile long raw;
};

void target(Lock* aLock) {
    uint32_t spins = 0;
    long expected = (long)((uint32_t)aLock->raw & 0x7FFFFFFFu);
    long prev = _InterlockedCompareExchange(&aLock->raw, expected + 1, expected);
    while (prev != expected) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            prev = aLock->raw;
        }
        expected = (long)((uint32_t)prev & 0x7FFFFFFFu);
        prev = _InterlockedCompareExchange(&aLock->raw, expected + 1, expected);
    }
}
}   // namespace ns_BSAutoLockReadLockPolicy_BucketTable_AlignedLock_Lock

// @f4 0x141b453d0  bscore/bsautolock.h:79
namespace ns_BSAutoLockWriteLockPolicy_BucketTable_AlignedLock_Lock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct AlignedLock
{
    long state;
    void BSAutoLockWriteLockPolicy_BucketTable_AlignedLock_Lock();
};

void AlignedLock::BSAutoLockWriteLockPolicy_BucketTable_AlignedLock_Lock()
{
    const long writerHeld = static_cast<long>(0x80000000u);
    uint32_t attempts = 0;
    while (_InterlockedCompareExchange(&state, writerHeld, 0) != 0)
    {
        unsigned long delay;
        if (attempts < 10000)
        {
            ++attempts;
            delay = 0;
        }
        else
        {
            delay = 1;
        }
        Sleep(delay);
    }
}
}   // namespace ns_BSAutoLockWriteLockPolicy_BucketTable_AlignedLock_Lock

// @f4 0x141b45430  bssystem/BSFixedString.cpp:121
namespace ns_BucketTable_AlignedLock_LockForRead {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct AlignedLock {
    volatile long raw;
    void LockForRead();
};

void AlignedLock::LockForRead() {
    uint32_t spins = 0;
    long expected = (long)((uint32_t)raw & 0x7FFFFFFFu);
    long prev = _InterlockedCompareExchange(&raw, expected + 1, expected);
    while (prev != expected) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            prev = raw;
        }
        expected = (long)((uint32_t)prev & 0x7FFFFFFFu);
        prev = _InterlockedCompareExchange(&raw, expected + 1, expected);
    }
}
}   // namespace ns_BucketTable_AlignedLock_LockForRead

// @f4 0x141b45490  bssystem/BSFixedString.cpp:145
namespace ns_BucketTable_AlignedLock_LockForWrite {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Read/write lock word: bit 31 is the writer, the low bits count readers.
struct AlignedLock
{
    long lockWord;

    void BucketTable_AlignedLock_LockForWrite();
};

// Takes the lock for writing, spinning (then sleeping) until no reader or writer holds it.
void AlignedLock::BucketTable_AlignedLock_LockForWrite()
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange(&lockWord, (long)0x80000000, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
}
}   // namespace ns_BucketTable_AlignedLock_LockForWrite

// @f4 0x141b45500  bssystem/BSFixedString.h:187
namespace ns_BSFixedStringW_QEmptyString {
extern int BSFixedStringW_QEmptyString_local_static_guard;
extern unsigned char str_empty_69[];
extern void* BSFixedStringW_QEmptyString_empty;
void GetEntry_wchar_t(void*, void*, int);
void atexit_atonexit(void (*)());
void atexit_BSFixedStringW_QEmptyString_empty();

void* BSFixedStringW_QEmptyString()
{
    if ((BSFixedStringW_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringW_QEmptyString_empty = 0;
        BSFixedStringW_QEmptyString_local_static_guard = BSFixedStringW_QEmptyString_local_static_guard | 1;
        GetEntry_wchar_t(&BSFixedStringW_QEmptyString_empty, str_empty_69, 0);
        atexit_atonexit(atexit_BSFixedStringW_QEmptyString_empty);
    }
    return &BSFixedStringW_QEmptyString_empty;
}
}   // namespace ns_BSFixedStringW_QEmptyString

// @f4 0x141b45560  bssystem/BSFixedString.h:330
extern int BSFixedStringWCS_QEmptyString_local_static_guard;
extern unsigned char str_empty_69[];
extern void* BSFixedStringWCS_QEmptyString_empty;
void GetEntry_wchar_t(void*, void*, unsigned char);
void atexit_atonexit(void (*)());
void atexit_BSFixedStringWCS_QEmptyString_empty();

void* BSFixedStringWCS_QEmptyString()
{
    if ((BSFixedStringWCS_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringWCS_QEmptyString_empty = 0;
        BSFixedStringWCS_QEmptyString_local_static_guard = BSFixedStringWCS_QEmptyString_local_static_guard | 1;
        GetEntry_wchar_t(&BSFixedStringWCS_QEmptyString_empty, str_empty_69, 1);
        atexit_atonexit(atexit_BSFixedStringWCS_QEmptyString_empty);
    }
    return &BSFixedStringWCS_QEmptyString_empty;
}

// @f4 0x142bfdd20
namespace ns_atexit_BSFixedStringW_QEmptyString_empty {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFixedStringW_QEmptyString_empty;
void BSStringPool_Entry_Release(void *object);

void atexit_BSFixedStringW_QEmptyString_empty() { BSStringPool_Entry_Release(&BSFixedStringW_QEmptyString_empty); }
}   // namespace ns_atexit_BSFixedStringW_QEmptyString_empty

// @f4 0x142bfdd30
namespace ns_atexit_BSFixedStringWCS_QEmptyString_empty {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFixedStringWCS_QEmptyString_empty;
void BSStringPool_Entry_Release(void *object);

void atexit_BSFixedStringWCS_QEmptyString_empty() { BSStringPool_Entry_Release(&BSFixedStringWCS_QEmptyString_empty); }
}   // namespace ns_atexit_BSFixedStringWCS_QEmptyString_empty

// @f4 0x142bfdd40
namespace ns_atexit_anonymous_namespace_GetBucketTable_instance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_BSFixedString;
void BucketTable_dtor(void *object);

void atexit_anonymous_namespace_GetBucketTable_instance() { BucketTable_dtor(&instance_BSFixedString); }
}   // namespace ns_atexit_anonymous_namespace_GetBucketTable_instance
