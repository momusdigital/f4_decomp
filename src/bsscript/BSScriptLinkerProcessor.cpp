// Functions of bsscript/BSScriptLinkerProcessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include <functional>
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "shared/ArrayCount.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/ChainTarget.h"
#include "shared/DatabaseHandles.h"
#include "shared/FixedString.h"
#include "shared/HashMap.h"
#include "shared/InitObject.h"
#include "shared/InitializedOwner.h"
#include "shared/MessageObject.h"
#include "shared/NoOpFunctor.h"
#include "shared/RefCountedObject.h"
#include "shared/RefObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/SortList.h"
#include "shared/StringHandle.h"
#include "shared/TableEntry.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "BSTArray_inst.h"
#include "shared/FixedStr.h"
#include "shared/RefCounted.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "enums/BSContainer.h"

// @f4 0x142799190  bsscript/BSScriptLinkerProcessor.cpp:1379
namespace ns_BSScript_Internal_LinkedType_dtor {
struct LinkedType;
struct Object2;
struct Object3;
struct Object4;
struct ObjectTypeInfo;

struct LinkedType
{
    uint8_t pad0[0x8];
    ObjectTypeInfo* m8;
    uint8_t pad10[0x8];
    unsigned char m18;
    uint8_t pad19[0x27];
    unsigned char m40;
    uint8_t pad41[0xf];
    unsigned char m50;
    uint8_t pad51[0x2f];
    unsigned char m80;
    uint8_t pad81[0x2f];
    unsigned char mb0;
    uint8_t padb1[0x2f];
    unsigned char me0;
    uint8_t pade1[0x2f];
    unsigned char m110;
    uint8_t pad111[0x2f];
    unsigned char m140;
    uint8_t pad141[0x2f];
    unsigned char m170;
    uint8_t pad171[0x2f];
    unsigned char m1a0;
    uint8_t pad1a1[0x27];
    unsigned char m1c8;
    uint8_t pad1c9[0x17];
    unsigned char m1e0;
    uint8_t pad1e1[0x7];
    unsigned char m1e8;
    uint8_t pad1e9[0xf];
    unsigned char m1f8;
};

struct Object2
{
    uint8_t pad0[0x4];
    uint32_t m4;
    uint32_t m8;
    uint32_t mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    void* m10;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct ObjectTypeInfo
{
    virtual void* vf0(int);
    int m8;
};

void BSTScatterTableBase_dtor_Variable(void*);
void BSTScatterTableBase_dtor_BSFixedString_bool_BSTScatterTableScrapAllocator(void*);
void BSTArrayBase_dtor(void*);
void ScrapHeap_Deallocate(void*, void*);
void BSFixedString_dtor(void*);
void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(void*);
void BSTScatterTableBase_dtor_uchar_BSTScatterTableScrapAllocator(void*);
void BSTScatterTableBase_KillTable_PropertyTypeInfo(void*, void*, unsigned char);
void BSTScatterTableBase_dtor_BSTScrapHashMap_IFunction(Object2*);
void BSTScatterTableBase_dtor_BSTSmartPointer_IFunction(void*);
void BSTScatterTableBase_dtor_TypeInfo(void*);
void BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(void*, unsigned char);
void BSTScatterTableKernel_NoOpFunctor_PropertyTypeInfo();

void BSScript_Internal_LinkedType_dtor(LinkedType* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1 + 0x1a0);
    Object3* cur = (Object3*)sub->m20;
    uint32_t count;
    void* zero;

    if (cur != 0)
    {
        count = sub->m4;
        if (count != 0)
        {
            zero = 0;
            do
            {
                count--;
                if (cur->m10 != zero)
                {
                    Object4* value6 = cur->m8;
                    if (value6 != 0)
                    {
                        BSTScatterTableBase_dtor_BSTSmartPointer_IFunction(&((Object4*)((uint8_t*)value6 - 0x8))->m10);
                        ScrapHeap_Deallocate(((Object4*)((uint8_t*)value6 - 0x8))->m0, (uint8_t*)value6 - 8);
                    }
                    cur->m10 = zero;
                    BSFixedString_dtor(cur);
                }
                cur = (Object3*)((uint8_t*)cur + 0x18);
            } while (count != 0);
        }
        else
        {
            zero = 0;
        }
    }
    else
    {
        zero = 0;
        sub->m4 = (uint32_t)zero;
    }
    uint32_t result = sub->m4;
    sub->m8 = result;
    sub->mc = result;
    BSTScatterTableBase_dtor_Variable((uint8_t*)apArg1 + 0x1f8);
    BSFixedString_dtor((uint8_t*)apArg1 + 0x1e8);
    BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator((uint8_t*)apArg1 + 0x1c8, 1);
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x1e0);
    BSTScatterTableBase_dtor_BSTScrapHashMap_IFunction(sub);
    BSTScatterTableBase_dtor_BSTSmartPointer_IFunction((uint8_t*)apArg1 + 0x170);
    BSTScatterTableBase_dtor_BSTSmartPointer_IFunction((uint8_t*)apArg1 + 0x140);
    BSTScatterTableBase_KillTable_PropertyTypeInfo((uint8_t*)apArg1 + 0x110, BSTScatterTableKernel_NoOpFunctor_PropertyTypeInfo, 1);
    BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator((uint8_t*)apArg1 + 0xe0);
    BSTScatterTableBase_dtor_BSFixedString_bool_BSTScatterTableScrapAllocator((uint8_t*)apArg1 + 0xb0);
    BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator((uint8_t*)apArg1 + 0x80);
    BSTScatterTableBase_dtor_TypeInfo((uint8_t*)apArg1 + 0x50);
    BSFixedString_dtor((uint8_t*)apArg1 + 0x40);
    BSTScatterTableBase_dtor_uchar_BSTScatterTableScrapAllocator((uint8_t*)apArg1 + 0x18);
    if (apArg1->m8 != 0)
    {
        ObjectTypeInfo* value28 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value28->vf0(1);
        }
    }
    BSFixedString_dtor(apArg1);
}
}   // namespace ns_BSScript_Internal_LinkedType_dtor

// @f4 0x142799310  bsscript/BSScriptLinkerProcessor.cpp:68
namespace ns_BSScript_LinkerProcessor_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0x4];
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    void* m90; // +0x90
    void* m98; // +0x98
};

extern unsigned char BSScript_LinkerProcessor_vftable[];
void BSTArrayBase_ctor(void*);

Object* BSScript_LinkerProcessor_ctor(Object* apArg1, void* arErrorHandler, void* arClassMap, void* arStructMap)
{
    apArg1->m10 = arErrorHandler;
    apArg1->m0 = BSScript_LinkerProcessor_vftable;
    apArg1->m8 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    BSTArrayBase_ctor(&apArg1->m48);
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    BSTArrayBase_ctor(&apArg1->m68);
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    BSTArrayBase_ctor(&apArg1->m88);
    apArg1->m90 = arClassMap;
    apArg1->m98 = arStructMap;
    return apArg1;
}
}   // namespace ns_BSScript_LinkerProcessor_ctor

// @f4 0x142799b50  bsscript/BSScriptLinkerProcessor.cpp:84
namespace ns_BSScript_LinkerProcessor_SetLoader {
struct LinkerProcessor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BSScript_LinkerProcessor_SetLoader(LinkerProcessor* self, void* apNewLoader) {
    self->unk18 = apNewLoader;
}
}   // namespace ns_BSScript_LinkerProcessor_SetLoader

// @f4 0x14279abf0  bsscript/BSScriptLinkerProcessor.cpp:423
namespace ns_BSScript_LinkerProcessor_ConvertProperties {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits;

// src: PC_PDB_2019 (BSTScatterTableBase: the capacity at 0x04, the free count at 0x08, the entries at 0x20; entry =
// key, value, next)
template <class Traits>
class BSTScatterTableBase;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    unsigned int size() const { return uiCapacity - uiFree; }
    void reserve(unsigned int auiCount) { ReserveImpl(auiCount); }

    // Calls the functor on every entry until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
    }

protected:
    void ReserveImpl(unsigned int auiCount);

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BSTScrapHashMap<Key, Value>: its scatter table at 0x08, over the scrap allocator with a minimum
// size of 8)
template <class Key, class Value>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;

    unsigned int size() const { return kTable.size(); }
    void reserve(unsigned int auiCount) { kTable.reserve(auiCount); }
    template <class Functor>
    __forceinline void ForEach(Functor& arFunctor) const { kTable.ForEach(arFunctor); }

    char cData00[0x8];
    Table kTable;   // 0x08
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::PropertyTypeInfo, 8 bytes as a hash map value; the member name assumed)
    class PropertyTypeInfo
    {
    public:
        void* pData;
    };

    namespace UnlinkedTypes
    {
        struct Property;

        // src: PC_PDB_2019 (BSScript::UnlinkedTypes::Object, 576 bytes: Properties at 0x110)
        struct Object
        {
            char cData00[0x110];
            BSTScrapHashMap<BSFixedString, Property*> Properties;   // 0x110
        };
    }

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::LinkedType, 552 bytes: Properties at 0x108)
        struct LinkedType
        {
            char cData00[0x108];
            BSTScrapHashMap<BSFixedString, PropertyTypeInfo> Properties;   // 0x108
        };
    }

    class LinkerProcessor
    {
    protected:
        bool ConvertProperties(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arLinkerOutput);
    };

    namespace
    {
        // The captures of the lambda that converts one unlinked property into the linked type, clearing the success
        // flag on failure.
        struct PropertyConverter;
    }
}

// The body of that lambda, compiled by the game as its own function.
BSContainer::ForEachResult BSScriptLinkerProcessor_lambda_7271a864_operator_call(const BSScript::PropertyConverter* apClosure, const BSFixedString& arName, BSScript::UnlinkedTypes::Property* apProperty);

namespace BSScript
{
    namespace
    {
        struct PropertyConverter
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arName, UnlinkedTypes::Property* apProperty) const
            {
                return BSScriptLinkerProcessor_lambda_7271a864_operator_call(this, arName, apProperty);
            }

            LinkerProcessor* pProcessor;
            const UnlinkedTypes::Object* pUnlinkedClass;
            bool* pbPropsValid;
            Internal::LinkedType* pLinkerOutput;
        };
    }

    // Converts every property of the unlinked class into the linker output; false when any of them fails.
    // src: PC_PDB_2019 0x14279abf0
    bool LinkerProcessor::ConvertProperties(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arLinkerOutput)
    {
        arLinkerOutput.Properties.reserve(aUnlinkedClass.Properties.size());
        bool bpropsValid = true;
        PropertyConverter kConverter = { this, &aUnlinkedClass, &bpropsValid, &arLinkerOutput };
        aUnlinkedClass.Properties.ForEach(kConverter);
        return bpropsValid;
    }
}
}   // namespace ns_BSScript_LinkerProcessor_ConvertProperties

// @f4 0x14279acf0  bsscript/BSScriptLinkerProcessor.cpp:515
namespace ns_BSScript_LinkerProcessor_ConvertStaticFunctions {
namespace BSScript
{
	namespace UnlinkedTypes { struct Function; }

	// One slot of a scrap scatter table: name, mapped value, chain link (null = empty slot).
	// src: PDB 1.10.155
	struct ScatterEntry
	{
		BSFixedString sName;
		UnlinkedTypes::Function* pFunc;
		ScatterEntry* pNext;
	};

	// src: PDB 1.10.155
	class ScrapScatterTable
	{
	public:
		char pad000[0xc];
		unsigned int uiSize;
		unsigned int uiFree;
		char pad014[0x14];
		ScatterEntry* pTable;
	};

	namespace UnlinkedTypes
	{
		// src: PDB 1.10.155
		struct Object
		{
			char pad000[0x140];
			ScrapScatterTable StaticFunctions;
		};
	}

	namespace Internal
	{
		// src: PDB 1.10.155
		struct LinkedType
		{
			char pad000[0x140];
			ScrapScatterTable StaticFunctions;
		};
	}

	class LinkerProcessor
	{
	public:
		bool ConvertStaticFunctions(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arLinkerOutput);
	};

	// What the per-function conversion step needs from this loop.
	struct StaticFunctionContext
	{
		LinkerProcessor* pProcessor;
		const UnlinkedTypes::Object* pUnlinkedClass;
		bool* pbFuncsValid;
		Internal::LinkedType* pLinkedType;
	};
}

// Reserves room for auiCount entries in a scrap scatter table.
extern "C" void BSTScatterTableBase_ReserveImpl_IFunction_BSTScatterTableScrapAllocator(BSScript::ScrapScatterTable* pTable, unsigned int auiCount);

// Converts and links one static function of the class.
extern "C" int BSScriptLinkerProcessor_lambda_61338f74_operator_call(BSScript::StaticFunctionContext* pContext, const BSFixedString& arName, BSScript::UnlinkedTypes::Function* pFunc);

// src: PC_PDB_2019 0x14279acf0
bool BSScript::LinkerProcessor::ConvertStaticFunctions(const BSScript::UnlinkedTypes::Object& aUnlinkedClass, BSScript::Internal::LinkedType& arLinkerOutput)
{
	BSTScatterTableBase_ReserveImpl_IFunction_BSTScatterTableScrapAllocator(&arLinkerOutput.StaticFunctions, aUnlinkedClass.StaticFunctions.uiSize - aUnlinkedClass.StaticFunctions.uiFree);

	bool bfuncsValid = true;

	BSScript::StaticFunctionContext context;
	context.pProcessor = this;
	context.pUnlinkedClass = &aUnlinkedClass;
	context.pbFuncsValid = &bfuncsValid;
	context.pLinkedType = &arLinkerOutput;

	BSScript::ScatterEntry* pTable = aUnlinkedClass.StaticFunctions.pTable;
	BSScript::ScatterEntry* pEnd = nullptr;
	BSScript::ScatterEntry* pCurr = nullptr;
	BSScript::ScatterEntry* pLast = nullptr;

	if (pTable != nullptr)
	{
		pCurr = aUnlinkedClass.StaticFunctions.pTable;
		pLast = &pTable[aUnlinkedClass.StaticFunctions.uiSize];

		while (pCurr < pLast ? pCurr->pNext == nullptr : false)
			++pCurr;
	}

	if (aUnlinkedClass.StaticFunctions.pTable != nullptr)
		pEnd = &pTable[aUnlinkedClass.StaticFunctions.uiSize];

	int result = 1;
	while (pCurr != pEnd)
	{
		if (result != 1)
			break;

		result = BSScriptLinkerProcessor_lambda_61338f74_operator_call(&context, pCurr->sName, pCurr->pFunc);

		do
		{
			++pCurr;
		} while (pCurr < pLast && pCurr->pNext == nullptr);
	}

	return bfuncsValid;
}
}   // namespace ns_BSScript_LinkerProcessor_ConvertStaticFunctions

// @f4 0x14279b610  bsscript/BSScriptLinkerProcessor.cpp:863
namespace ns_BSScript_LinkerProcessor_ConvertChildStructs {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer;
namespace BSContainer { enum ForEachResult { Stop, Continue }; }

namespace BSScript {
class ObjectTypeInfo;
typedef BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ParentTypePtr;
namespace UnlinkedTypes {
struct ObjStruct;
struct ChildStructTable {
    struct Entry {
        BSFixedString key;
        ObjStruct* value;
        Entry* next;
    };
    void* scrapHeap;
    unsigned int policy, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
struct Iterator {
  enum Position { First, Last };
  const Entry *current, *limit;
  Iterator(unsigned capacity, const Entry *data, Position pos)
      : current(0), limit(0) {
    if (pos == First) {
      if (data) {
        limit = data + capacity;
        current = data;
        while (!atOccupiedOrEnd())
          ++current;
      }
    } else {
      current = data ? data + capacity : 0;
      limit = current;
    }
  }
  bool atOccupiedOrEnd() const { return current >= limit || current->next != 0; }
  Iterator &operator++() {
    do {
      ++current;
    } while (current < limit && !current->next);
    return *this;
  }
  bool operator!=(const Iterator &other) const {
    return current != other.current;
  }
};
    template<class Visitor>
    __forceinline void ForEach(const Visitor& visitor) const {
        Iterator it(capacity, entries, Iterator::First);
        Iterator end(capacity, entries, Iterator::Last);
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end && result == BSContainer::Continue) {
            result = visitor(it.current->key, it.current->value);
            ++it;
        }
    }
};
struct Object {
    unsigned char objectMetadataAndMembers[0x170];
    ChildStructTable ChildStructs;
};
}
class LinkerProcessor {
protected:
    void ConvertChildStructs(const UnlinkedTypes::Object& aUnlinkedClass,
                             const ParentTypePtr& apParentType, bool abForceReload);
};
struct CreateChildStruct {
    const UnlinkedTypes::Object& object;
    LinkerProcessor* linker;
    const ParentTypePtr& parent;
    bool& forceReload;
    BSContainer::ForEachResult operator()(const BSFixedString&, UnlinkedTypes::ObjStruct*) const;
};
struct LinkChildStruct {
    const UnlinkedTypes::Object& object;
    LinkerProcessor* linker;
    BSContainer::ForEachResult operator()(const BSFixedString&, UnlinkedTypes::ObjStruct*) const;
};
}
extern BSContainer::ForEachResult BSScriptLinkerProcessor_lambda_d6df150a_operator_call(const BSScript::CreateChildStruct*, const BSFixedString&, BSScript::UnlinkedTypes::ObjStruct*);
extern BSContainer::ForEachResult BSScriptLinkerProcessor_lambda_686b088d_operator_call(const BSScript::LinkChildStruct*, const BSFixedString&, BSScript::UnlinkedTypes::ObjStruct*);
namespace BSScript {
inline BSContainer::ForEachResult CreateChildStruct::operator()(const BSFixedString& key, UnlinkedTypes::ObjStruct* child) const {
    return BSScriptLinkerProcessor_lambda_d6df150a_operator_call(this, key, child);
}
inline BSContainer::ForEachResult LinkChildStruct::operator()(const BSFixedString& key, UnlinkedTypes::ObjStruct* child) const {
    return BSScriptLinkerProcessor_lambda_686b088d_operator_call(this, key, child);
}
// src: PC_PDB_2019 0x14279b610
void LinkerProcessor::ConvertChildStructs(const UnlinkedTypes::Object& aUnlinkedClass,
                                         const ParentTypePtr& apParentType, bool abForceReload) {
    {
        CreateChildStruct create = {aUnlinkedClass, this, apParentType, abForceReload};
        aUnlinkedClass.ChildStructs.ForEach(create);
    }
    {
        LinkChildStruct link = {aUnlinkedClass, this};
        aUnlinkedClass.ChildStructs.ForEach(link);
    }
}
}
}   // namespace ns_BSScript_LinkerProcessor_ConvertChildStructs

// @f4 0x14279bb70  bsscript/BSScriptLinkerProcessor.cpp:1066
namespace ns_BSScript_LinkerProcessor_TypeCheckObjects {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

namespace BSScript {
// A script object type being linked.  src: modding community (Buffout 4 PDB)
class ObjectTypeInfo;

// Links the script types the virtual machine loads.  src: modding community (Buffout 4 PDB)
class LinkerProcessor {
public:
    // The check run on each object type (a lambda of the game, called as its own function).  src: reasoned
    struct TypeCheck {
        // _lambda_adca726c99bbb16ae76c37c241f2092b_::operator()  // src: modding community (Buffout 4 PDB)
        int32_t BSScriptLinkerProcessor_lambda_adca726c_operator_call(ObjectTypeInfo*& type);

        LinkerProcessor* processor;
    };

    // BSScript::LinkerProcessor::TypeCheckObjects  // src: modding community (Buffout 4 PDB)
    void TypeCheckObjects();

    uint8_t pad000[0x58];  // src: reasoned (the loaded types start at +0x58)
    PointerArray<ObjectTypeInfo> loadedTypes;
};

// Checks every loaded type, until a check does not ask to go on.
void LinkerProcessor::TypeCheckObjects()
{
    TypeCheck check = { this };
    for (ObjectTypeInfo*& type : loadedTypes) {
        if (check.BSScriptLinkerProcessor_lambda_adca726c_operator_call(type) != 1) {
            break;
        }
    }
}
}
}   // namespace ns_BSScript_LinkerProcessor_TypeCheckObjects

// @f4 0x14279bbd0  bsscript/BSScriptLinkerProcessor.cpp:1099
namespace ns_BSScript_LinkerProcessor_TypeCheckProperties {
// src: PC_PDB_2019 0x14279bbd0
// BSScript::LinkerProcessor::TypeCheckProperties (BSScript/BSScriptLinkerProcessor.cpp): type checks every property of
// the object type and of its parents (ObjectTypeInfo::ForEachProperty, parents last, inlined for the top level).

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    class LinkerProcessor;
    class ObjectTypeInfo;

    // src: PC_PDB_2019 (BSScript::PropertyTypeInfo, reduced)
    struct PropertyTypeInfo
    {
        char kData[0x40];
    };

    // src: PC_PDB_2019 (ObjectTypeInfo::PropertyInfo)
    struct PropertyInfo
    {
        BSFixedString sName;            // 00
        PropertyTypeInfo kInfo;         // 08
    };

    struct UserFlagInfo { void* pData; };                       // 08 bytes
    struct VariableInfo { void* pData[3]; };                    // 18 bytes
    struct InitialValueInfo { void* pData[3]; };                // 18 bytes

    // The lambda of TypeCheckProperties: [this, &aObjectType, &bsuccess]
    struct TypeCheckPropertyFunctor
    {
        BSContainer::ForEachResult BSScriptLinkerProcessor_lambda_3283f7c2_operator_call(const BSFixedString& asPropName, const PropertyTypeInfo& aPropInfo) const;

        LinkerProcessor* pThis;
        const ObjectTypeInfo* pObjectType;
        bool* pSuccess;
    };

    enum ParentOrder
    {
        kParentsFirst = 0,
        kParentsNone = 1,
        kParentsLast = 2
    };

    // src: PC_PDB_2019 (BSScript::ObjectTypeInfo, reduced)
    class ObjectTypeInfo
    {
    public:
        BSContainer::ForEachResult ForEachProperty(TypeCheckPropertyFunctor& aFunctor, ParentOrder aeOrder) const;

        const PropertyInfo* GetPropertyIter() const
        {
            const UserFlagInfo* pUserFlags = (const UserFlagInfo*)pData;
            const VariableInfo* pVariables = (const VariableInfo*)(pUserFlags + uiUserFlagCount);
            const InitialValueInfo* pInitialValues = (const InitialValueInfo*)(pVariables + uiVariableCount);
            return (const PropertyInfo*)(pInitialValues + uiInitialValueCount);
        }

        void* pVTable;                                  // 00
        unsigned int uiRefCount;                        // 08
        BSFixedString sName;                            // 10
        ObjectTypeInfo* pParentTypeInfo;                // 18 BSTSmartPointer
        BSFixedString sDocString;                       // 20
        char kPropertyGroups[0x18];                     // 28
        unsigned int eLinkedValid : 2;                  // 40
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;          // 44
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;  // 48
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;                                    // 50
    };

    // src: PC_PDB_2019 (BSScript::LinkerProcessor, reduced)
    class LinkerProcessor
    {
    protected:
        bool TypeCheckProperties(const ObjectTypeInfo& aObjectType);
    };

    bool LinkerProcessor::TypeCheckProperties(const ObjectTypeInfo& aObjectType)
    {
        bool bsuccess = true;
        TypeCheckPropertyFunctor kFunctor = { this, &aObjectType, &bsuccess };

        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (aObjectType.eLinkedValid == 3)
        {
            const PropertyInfo* pIter = aObjectType.GetPropertyIter();
            const PropertyInfo* pEnd = pIter + aObjectType.uiPropertyCount;
            for (; pIter != pEnd && eResult == BSContainer::kContinue; ++pIter)
            {
                eResult = kFunctor.BSScriptLinkerProcessor_lambda_3283f7c2_operator_call(pIter->sName, pIter->kInfo);
            }
            if (aObjectType.pParentTypeInfo && eResult == BSContainer::kContinue)
            {
                aObjectType.pParentTypeInfo->ForEachProperty(kFunctor, kParentsLast);
            }
        }
        return bsuccess;
    }
}
}   // namespace ns_BSScript_LinkerProcessor_TypeCheckProperties

// @f4 0x14279bd60  bsscript/BSScriptLinkerProcessor.cpp:1208
namespace ns_BSScript_LinkerProcessor_TypeCheckStates {
// The argument block handed to the traversal helper.  src: reasoned name
struct VisitContext
{
    void*    m_pFirst;    // +0x00
    void*    m_pSecond;   // +0x08
    uint8_t* m_pFlag;     // +0x10
};

extern "C" void BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(void* self, VisitContext** ppContext, uint32_t uiMode);

// Builds a context with the "keep going" flag set and visits the object with it.
// src: reasoned name
uint8_t BSScript_LinkerProcessor_TypeCheckStates(void* pFirst, void* pSecond)
{
    uint8_t ucFlag = 1;

    VisitContext context;
    context.m_pFirst = pFirst;
    context.m_pSecond = pSecond;
    context.m_pFlag = &ucFlag;

    VisitContext* pContext = &context;
    BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(pSecond, &pContext, 2);

    return ucFlag;
}
}   // namespace ns_BSScript_LinkerProcessor_TypeCheckStates

// @f4 0x14279c460  bsscript/BSScriptLinkerProcessor.cpp:42
namespace ns_BSScript_GetStructOrderInfo {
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
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

namespace BSScript
{
    namespace UnlinkedTypes
    {
        // The declared order of one struct's members (as written in the compiled script's debug info).
        struct StructOrderInfo
        {
            BSFixedString sObjectName;   // 0x00
            BSFixedString sStructName;   // 0x08
        };

        // src: PC_PDB_2019 (BSScript::UnlinkedTypes::DebugInfo, 0x68 bytes)
        struct DebugInfo
        {
            char cDebugInfo[0x50];
            BSTArray<StructOrderInfo*> StructOrder;   // 0x50
        };

        // src: PC_PDB_2019 (BSScript::UnlinkedTypes::Object, 0x240 bytes)
        struct Object
        {
            BSFixedString sSourceFilename;   // 0x00
            __int64 CompilationTime;         // 0x08
            BSFixedString sUsername;         // 0x10
            BSFixedString sComputerName;     // 0x18
            bool bHasDebugInfo;              // 0x20
            DebugInfo ObjDebugInfo;          // 0x28
            char cObjectData[0xc0 - 0x28 - sizeof(DebugInfo)];
            BSFixedString sName;             // 0xc0
        };
    }

    namespace
    {
        // Finds the order info of a struct declared in an object.
        struct FindStructOrderFunctor
        {
            BSContainer::ForEachResult operator()(UnlinkedTypes::StructOrderInfo* apInfo)
            {
                if (apInfo->sObjectName.pData == rsObjectName.pData && apInfo->sStructName.pData == rsStructName.pData)
                {
                    rpFound = apInfo;
                    return BSContainer::Stop;
                }
                return BSContainer::Continue;
            }

            const BSFixedString& rsObjectName;
            const BSFixedString& rsStructName;
            UnlinkedTypes::StructOrderInfo*& rpFound;
        };

        // Returns the member order of a struct of the class, if the class was compiled with debug info.
        // src: PC_PDB_2019 0x14279c460
        const UnlinkedTypes::StructOrderInfo* GetStructOrderInfo(const UnlinkedTypes::Object& aUnlinkedClass, const BSFixedString& arsName)
        {
            UnlinkedTypes::StructOrderInfo* pFound = 0;
            if (aUnlinkedClass.bHasDebugInfo)
            {
                FindStructOrderFunctor kFind = { aUnlinkedClass.sName, arsName, pFound };
                aUnlinkedClass.ObjDebugInfo.StructOrder.ForEach(kFind);
            }
            return pFound;
        }
    }
}
}   // namespace ns_BSScript_GetStructOrderInfo

// @f4 0x14279c4d0  bsscript/BSScriptLinkerProcessor.cpp:51
namespace ns_BSScriptLinkerProcessor_lambda_f8c6829c_ctor {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* BSScriptLinkerProcessor_lambda_f8c6829c_ctor(void* rcx, void* _AUnlinkedClass, void* _ArsName, void* _PretVal)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = _AUnlinkedClass;
    obj->ptr2 = _ArsName;
    obj->ptr3 = _PretVal;
    return rcx;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_f8c6829c_ctor

// @f4 0x14279c4f0  bsscript/BSScriptLinkerProcessor.cpp:47
namespace ns_BSScriptLinkerProcessor_lambda_f8c6829c_operator_call {
struct Key {
    uint64_t a;  // 00
    uint64_t b;  // 08
};
struct Owner {
    char pad00[0xc0];
    uint64_t a;  // C0
};
struct Context {
    Owner* owner;    // 00
    uint64_t* b;               // 08
    Key** found;     // 10
};

// Records the key when both parts match; true while nothing has been found.
bool BSScriptLinkerProcessor_lambda_f8c6829c_operator_call(Context* context, Key* apInfo)
{
    if (apInfo->a == context->owner->a && apInfo->b == *context->b) {
        *context->found = apInfo;
    }
    return *context->found == 0;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_f8c6829c_operator_call

// @f4 0x14279c530  bsscript/BSScriptLinkerProcessor.cpp:111
namespace ns_BSScriptLinkerProcessor_lambda_5fc1c900_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSScriptLinkerProcessor_lambda_5fc1c900_ctor(PairB220* self, void* _BnameIsStruct, void* _AsName)
{
    self->first = _BnameIsStruct;
    self->second = _AsName;
    return self;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_5fc1c900_ctor

// @f4 0x14279c550  bsscript/BSScriptLinkerProcessor.cpp:107
namespace ns_BSScriptLinkerProcessor_lambda_5fc1c900_operator_call {
extern "C" void* BSFixedString_QString(void* value);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The message fragments and the format string.
// src: string literals in the executable
extern "C" char str_struct[];  // "struct"
extern "C" char str_object[];  // "object"
extern "C" char str_Error_Cannot_link_s_s_without_a_loader[];  // the format

// The engine's interned string; its text assignment lives in the shared map.
// src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    BSFixedString& operator=(const char* text);
};

// The object being linked.
// src: reasoned name
struct LinkTarget {
    char* text;    // +0x00
    void* value;   // +0x08
};

// Formats the missing-loader error into the output string.
// src: reasoned name
void ReportLinkError(LinkTarget* self, BSFixedString* arsError)
{
    char serror[0x400];
    FormatTextBuffer(serror, 0x400, str_Error_Cannot_link_s_s_without_a_loader,
                     *self->text != 0 ? str_struct : str_object,
                     BSFixedString_QString(self->value));
    *arsError = serror;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_5fc1c900_operator_call

// @f4 0x14279c5f0  bsscript/BSScriptLinkerProcessor.cpp:260
namespace ns_BSScriptLinkerProcessor_lambda_5e79cd67_operator_call {
struct LinkedType {
    char pad00[0x224];
    bool flag;  // 224
};
struct Context {
    void* a;                   // 00
    void* b;                   // 08
    LinkedType* target;  // 10
};
bool BSScript_LinkerProcessor_ConvertState(void* a, void* b, void* item, LinkedType* target);

// Clears the target's flag when BSScript_LinkerProcessor_ConvertState fails for the item; always continues (1).
uint32_t BSScriptLinkerProcessor_lambda_5e79cd67_operator_call(Context* context, void* asName)
{
    if (!BSScript_LinkerProcessor_ConvertState(context->a, context->b, asName, context->target)) {
        context->target->flag = false;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_5e79cd67_operator_call

// @f4 0x14279c650  bsscript/BSScriptLinkerProcessor.cpp:299
namespace ns_BSScriptLinkerProcessor_lambda_2d49c3f2_operator_call {
extern char str_Error_Class_s_found_more_then_once_in_ob[];
struct Context {
    void* name;   // 00
    void* other;  // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082940) for the context's two names.
void BSScriptLinkerProcessor_lambda_2d49c3f2_operator_call(Context* context, void* arsError)
{
    char serrorText[0x400];
    BSsprintf_char_uint64(serrorText, 0x400, str_Error_Class_s_found_more_then_once_in_ob, BSFixedString_QString(context->name), BSFixedString_QString(context->other));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_2d49c3f2_operator_call

// @f4 0x14279c6f0  bsscript/BSScriptLinkerProcessor.cpp:326
namespace ns_BSScriptLinkerProcessor_lambda_681e88a3_operator_call {
extern char str_Error_Unable_to_link_s_the_parent_of_s[];
struct Context {
    void* name;   // 00
    void* other;  // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x1430829b0) for the context's two names.
void BSScriptLinkerProcessor_lambda_681e88a3_operator_call(Context* context, void* arsError)
{
    char serrorText[0x400];
    BSsprintf_char_uint64(serrorText, 0x400, str_Error_Unable_to_link_s_the_parent_of_s, BSFixedString_QString(context->name), BSFixedString_QString(context->other));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_681e88a3_operator_call

// @f4 0x14279cb20  bsscript/BSScriptLinkerProcessor.cpp:411
namespace ns_BSScriptLinkerProcessor_lambda_02c80cdd_operator_call {
const char* BSFixedString_QString(void*);

int BSScriptLinkerProcessor_lambda_02c80cdd_operator_call(void*, void* arsFirst, void* arsSecond)
{
    return _stricmp(BSFixedString_QString(arsFirst), BSFixedString_QString(arsSecond));
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_02c80cdd_operator_call

// @f4 0x14279cb60  bsscript/BSScriptLinkerProcessor.cpp:411
namespace ns_BSScriptLinkerProcessor_lambda_02c80cdd_helper_func_cdecl {
const char* BSFixedString_QString(void*);

int BSScriptLinkerProcessor_lambda_02c80cdd_helper_func_cdecl(void* arsFirst, void* arsSecond)
{
    return _stricmp(BSFixedString_QString(arsFirst), BSFixedString_QString(arsSecond));
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_02c80cdd_helper_func_cdecl

// @f4 0x14279cbd0  bsscript/BSScriptLinkerProcessor.cpp:370
namespace ns_BSScriptLinkerProcessor_lambda_193429bc_operator_call {
extern uint8_t str_s_on_object_s[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_ctor_char(uint64_t, uint64_t);

uint64_t BSScriptLinkerProcessor_lambda_193429bc_operator_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t string;
  uint64_t string2;
  uint8_t serrorString [1024];

  string = BSFixedString_QString((uint64_t)(argument1[1] + 0xc0));
  string2 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf_char_uint64((uint64_t)(serrorString),(uint64_t)(0x400),(uint64_t)(str_s_on_object_s),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_ctor_char((uint64_t)(argument2),(uint64_t)(serrorString));
  return argument2;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_193429bc_operator_call

// @f4 0x14279cc70  bsscript/BSScriptLinkerProcessor.cpp:380
namespace ns_BSScriptLinkerProcessor_lambda_ca49331d_operator_call {
extern char str_Error_Variable_s_on_object_s_is_not_cons[];
struct Owner {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context {
    void* name;            // 00
    Owner* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082a00) for the context's name and its owner's name.
void BSScriptLinkerProcessor_lambda_ca49331d_operator_call(Context* context, void* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, str_Error_Variable_s_on_object_s_is_not_cons, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_ca49331d_operator_call

// @f4 0x14279d350  bsscript/BSScriptLinkerProcessor.cpp:436
namespace ns_BSScriptLinkerProcessor_lambda_45e5f2e4_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Inner
{
    char pad00[0xc0];
    char name[8];       // 0xc0 BSFixedString
};

const char* BSFixedString_QString(const void* fixedString) throw();
extern const char str_Error_Unable_to_link_type_of_property_s[];

struct Ctx
{
    const void* first;          // 0x00
    Inner* second;    // 0x08

    void BSScriptLinkerProcessor_lambda_45e5f2e4_operator_call(BSFixedString* out);
};

void Ctx::BSScriptLinkerProcessor_lambda_45e5f2e4_operator_call(BSFixedString* arsError)
{
    char serrorString[0x400];
    FormatTextBuffer(serrorString, sizeof(serrorString), str_Error_Unable_to_link_type_of_property_s, BSFixedString_QString(first), BSFixedString_QString(second->name));
    *arsError = serrorString;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_45e5f2e4_operator_call

// @f4 0x14279d3f0  bsscript/BSScriptLinkerProcessor.cpp:459
namespace ns_BSScriptLinkerProcessor_lambda_aff48f6c_operator_call {
extern uint8_t str_Error_Auto_Property_s_on_object_s_uses_v[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void BSScriptLinkerProcessor_lambda_aff48f6c_operator_call(uint64_t *self,uint64_t arsError)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint8_t serrorText [1024];

  string = BSFixedString_QString((uint64_t)(*(int64_t *)self[2] + 0x20));
  string2 = BSFixedString_QString((uint64_t)(self[1] + 0xc0));
  string3 = BSFixedString_QString((uint64_t)(*self));
  BSsprintf_char_uint64((uint64_t)(serrorText),(uint64_t)(0x400),(uint64_t)(str_Error_Auto_Property_s_on_object_s_uses_v),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsError),(uint64_t)(serrorText));
  return;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_aff48f6c_operator_call

// @f4 0x14279d4b0  bsscript/BSScriptLinkerProcessor.cpp:472
namespace ns_BSScriptLinkerProcessor_lambda_22821478_operator_call {
extern uint8_t str_Error_Auto_Property_s_on_object_s_uses_v_2[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void BSScriptLinkerProcessor_lambda_22821478_operator_call(uint64_t *self,uint64_t arsError)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint8_t serrorText [1024];

  string = BSFixedString_QString((uint64_t)(*(int64_t *)self[2] + 0x20));
  string2 = BSFixedString_QString((uint64_t)(self[1] + 0xc0));
  string3 = BSFixedString_QString((uint64_t)(*self));
  BSsprintf_char_uint64((uint64_t)(serrorText),(uint64_t)(0x400),(uint64_t)(str_Error_Auto_Property_s_on_object_s_uses_v_2),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsError),(uint64_t)(serrorText));
  return;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_22821478_operator_call

// @f4 0x14279d570  bsscript/BSScriptLinkerProcessor.cpp:497
namespace ns_BSScriptLinkerProcessor_lambda_d95749bd_operator_call {
struct StringEntry;


struct ScriptObjectType
{
    uint8_t typeData[0xc0];
    FixedString name;
};

struct UnlinkedPropertyError
{
    const FixedString* property;
    const ScriptObjectType* objectType;
};

const char* BSFixedString_QString(const FixedString* string);
int BSsprintf_char_uint64(char* output, size_t capacity, const char* format, ...);
void BSFixedString_operator_shl(FixedString* output, const char* text);

void BSScriptLinkerProcessor_lambda_d95749bd_operator_call(const UnlinkedPropertyError* error, FixedString* arsError)
{
    char serrorText[1024];
    const char* objectName = BSFixedString_QString(&error->objectType->name);
    const char* propertyName = BSFixedString_QString(error->property);
    BSsprintf_char_uint64(serrorText, sizeof(serrorText), "Error: Property \"%s\" missing on unlinked object \"%s\".",
                  propertyName, objectName);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_d95749bd_operator_call

// @f4 0x14279d7d0  bsscript/BSScriptLinkerProcessor.cpp:526
namespace ns_BSScriptLinkerProcessor_lambda_1b434c7e_operator_call {
extern char str_Error_Unable_to_link_types_associated_wi[];
struct Owner {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context {
    void* name;            // 00
    Owner* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082bb0) for the context's name and its owner's name.
void BSScriptLinkerProcessor_lambda_1b434c7e_operator_call(Context* context, void* arsError)
{
    char serrorText[0x400];
    BSsprintf_char_uint64(serrorText, 0x400, str_Error_Unable_to_link_types_associated_wi, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_1b434c7e_operator_call

// @f4 0x14279d870  bsscript/BSScriptLinkerProcessor.cpp:560
namespace ns_BSScriptLinkerProcessor_lambda_71dece70_operator_call {
const char* BSFixedString_QString(const BSFixedString* string);
void BSFixedString_operator_shl(BSFixedString* string, const char* text);
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Script state; its name comes first.
struct ScriptState
{
    BSFixedString name;
};

// Script class; only its name is used here.
struct ScriptClass
{
    uint8_t pad00[0xc0];
    BSFixedString name;  // 0xc0
};

// Attempt to define a state in a class.
struct StateDefinition
{
    ScriptState* state;   // 0x00
    ScriptClass* owner;   // 0x08

    void BSScriptLinkerProcessor_lambda_71dece70_operator_call(BSFixedString& message);
};

// Builds the error reported when the owning class is still unlinked and const.
void StateDefinition::BSScriptLinkerProcessor_lambda_71dece70_operator_call(BSFixedString& arsError)
{
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText),
        "Error: State \"%s\" cannot be defined in unlinked class \"%s\" because the class is const.",
        BSFixedString_QString(&state->name), BSFixedString_QString(&owner->name));
    BSFixedString_operator_shl(&arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_71dece70_operator_call

// @f4 0x14279d910  bsscript/BSScriptLinkerProcessor.cpp:574
namespace ns_BSScriptLinkerProcessor_lambda_216c63ee_operator_call {
extern char str_Error_State_s_missing_from_unlinked_clas[];
struct Owner {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context {
    void* name;            // 00
    Owner* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082c68) for the context's name and its owner's name.
void BSScriptLinkerProcessor_lambda_216c63ee_operator_call(Context* context, void* arsError)
{
    char serrorText[0x400];
    BSsprintf_char_uint64(serrorText, 0x400, str_Error_State_s_missing_from_unlinked_clas, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_216c63ee_operator_call

// @f4 0x14279d9c0  bsscript/BSScriptLinkerProcessor.cpp:602
namespace ns_BSScriptLinkerProcessor_lambda_0ab67797_operator_call {
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable[];

struct BSScript_IFunction;
struct LinkerProcessor;
struct BSScript_UnlinkedTypes_Object;
struct BSScript_ErrorLogger;

// src: PDB 1.10.155
struct Function
{
    BSFixedString sReturnType;
};

// src: PDB 1.10.155
struct LinkerProcessor
{
    char pad[0x10];
    BSScript_ErrorLogger* pErrorLogger;
};

// src: PDB 1.10.155
struct LambdaCapture
{
    LinkerProcessor* pLinker;
    BSScript_UnlinkedTypes_Object* pUnlinkedClass;
    const BSFixedString* pStateName;
    const char* pLinkedType;
    bool* pbFuncsValid;
};

// src: PDB 1.10.155
struct SmartPointer_IFunction
{
    BSScript_IFunction* pPtr;
};

// src: PDB 1.10.155
struct BSScript_ICachedErrorMessage
{
    const void* pVftable;
    void* pMessages;
};

// src: PDB 1.10.155
struct BSScript_IFunctionType
{
    void** pVftable;
    volatile long refCount;
};

// src: PDB 1.10.155
struct ScrapAllocation
{
    void* pHeap;
};

// src: PDB 1.10.155
struct ErrorContext
{
    BSScript_ICachedErrorMessage error;
    BSFixedString emptyName;
    void* messageArgs[3];
};

extern "C"
{
    bool BSScript_LinkerProcessor_ConvertFunction(LinkerProcessor* pLinker,
                       const BSScript_UnlinkedTypes_Object* pUnlinkedClass,
                       Function* pFunc,
                       BSFixedString* pReturnType,
                       const BSFixedString* pStateName,
                       const void* pHashMap,
                       SmartPointer_IFunction* pOutFunc);

    void BSScript_LinkerProcessor_AddFunction(LinkerProcessor* pLinker,
                       SmartPointer_IFunction* pFunc,
                       const void* pLinkedType);

    void BSScript_ICachedErrorMessage_ctor(BSScript_ICachedErrorMessage* pMsg);
    void BSScript_ICachedErrorMessage_dtor(BSScript_ICachedErrorMessage* pMsg);

    void BSFixedString_ctor(BSFixedString* pString);
    void BSFixedString_dtor(BSFixedString* pString);

    void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript_ErrorLogger* pLogger,
                       BSScript_ICachedErrorMessage* pMsg,
                       int severity);

    void BSScript_UnlinkedTypes_Function_dtor(Function* pFunc);
    void ScrapHeap_Deallocate(void* pHeap, void* pBlock);
}

// <lambda_0ab67797c4ab6f588294c434ebbe7fff>::operator()  // src: PC_PDB_2019 0x14279d9c0
__int64 BSScriptLinkerProcessor_lambda_0ab67797_operator_call(LambdaCapture* pCapture,
                      Function* asName,
                      Function* pFunc)
{
    if (pFunc)
    {
        SmartPointer_IFunction func;
        func.pPtr = nullptr;

        if (!BSScript_LinkerProcessor_ConvertFunction(pCapture->pLinker,
                           pCapture->pUnlinkedClass,
                           pFunc,
                           &asName->sReturnType,
                           pCapture->pStateName,
                           pCapture->pLinkedType + 0xd8,
                           &func))
        {
            ErrorContext ctx;
            ctx.messageArgs[0] = asName;
            ctx.messageArgs[1] = (void*)pCapture->pStateName;
            ctx.messageArgs[2] = pCapture->pUnlinkedClass;

            BSScript_ErrorLogger* pLogger = pCapture->pLinker->pErrorLogger;
            BSScript_ICachedErrorMessage_ctor(&ctx.error);
            ctx.error.pVftable = BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable;
            ctx.error.pMessages = ctx.messageArgs;

            BSFixedString_ctor(&ctx.emptyName);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(pLogger, &ctx.error, 2);
            BSFixedString_dtor(&ctx.emptyName);
            BSScript_ICachedErrorMessage_dtor(&ctx.error);

            *pCapture->pbFuncsValid = false;
        }

        if (*pCapture->pbFuncsValid)
            BSScript_LinkerProcessor_AddFunction(pCapture->pLinker, &func, pCapture->pLinkedType);

        BSScript_UnlinkedTypes_Function_dtor(pFunc);

        ScrapAllocation* allocation =
            (ScrapAllocation*)((char*)pFunc - sizeof(ScrapAllocation));
        ScrapHeap_Deallocate(allocation->pHeap, allocation);

        BSScript_IFunctionType* pFunction = (BSScript_IFunctionType*)func.pPtr;
        if (pFunction && _InterlockedDecrement(&pFunction->refCount) == 0)
        {
            void(__fastcall* pDestructor)(BSScript_IFunctionType*, int) =
                (void(__fastcall*)(BSScript_IFunctionType*, int))pFunction->pVftable[0];
            pDestructor(pFunction, 1);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_0ab67797_operator_call

// @f4 0x14279db20  bsscript/BSScriptLinkerProcessor.cpp:610
namespace ns_BSScriptLinkerProcessor_lambda_86f5c463_operator_call {
extern uint8_t str_Error_Unable_to_link_types_associated_wi_2[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void BSScriptLinkerProcessor_lambda_86f5c463_operator_call(uint64_t *self,uint64_t arsError)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint8_t serrorText [1024];

  string = BSFixedString_QString((uint64_t)(self[2] + 0xc0));
  string2 = BSFixedString_QString((uint64_t)(self[1]));
  string3 = BSFixedString_QString((uint64_t)(*self));
  BSsprintf_char_uint64((uint64_t)(serrorText),(uint64_t)(0x400),(uint64_t)(str_Error_Unable_to_link_types_associated_wi_2),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsError),(uint64_t)(serrorText));
  return;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_86f5c463_operator_call

// @f4 0x14279dbd0  bsscript/BSScriptLinkerProcessor.cpp:642
namespace ns_BSScriptLinkerProcessor_lambda_3b524572_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BSTBTreePolicy_SetAtImpl_BSFixedString_BSTScrapSet(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int BSScriptLinkerProcessor_lambda_3b524572_operator_call(Object* apThis, unsigned __int64 asName)
{
	BSTBTreePolicy_SetAtImpl_BSFixedString_BSTScrapSet(apThis->u0, asName, asName);
	return BSContainer::Continue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_3b524572_operator_call

// @f4 0x14279df40  bsscript/BSScriptLinkerProcessor.cpp:714
namespace ns_BSScriptLinkerProcessor_lambda_3798780a_operator_call {
extern "C" {
void BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(void* target, void* arg);
void BSFixedString_ctor(void* guard);
void BSFixedString_dtor(void* guard);
void BSScript_ICachedErrorMessage_ctor(void* message);
void BSScript_ICachedErrorMessage_dtor(void* message);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* receiver, void* message, uint32_t count);
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_vftable;
}

struct ScriptCallContext { void* holders; void* receiverHolder; void* capture; };
struct Holder { void* value; };
struct ReceiverHolder { void* padding0; void* padding1; void* receiver; };
struct MessageCapture { void* argument; void* captured; };
struct CachedMessage { void* vtable; MessageCapture* capture; };
struct MessageGuard { void* owner; void* reserved; };

struct CallFrame {
    MessageCapture capture;
    CachedMessage message;
    MessageGuard guard;
};

int BSScriptLinkerProcessor_lambda_3798780a_operator_call(ScriptCallContext* context, void* asCurProperty)
{
    Holder* holder = (Holder*)context->holders;
    BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile((char*)holder->value + 0x20, asCurProperty);

    CallFrame frame;
    frame.capture.argument = asCurProperty;
    frame.capture.captured = context->capture;

    ReceiverHolder* receiverHolder = (ReceiverHolder*)context->receiverHolder;
    void* receiver = receiverHolder->receiver;

    BSScript_ICachedErrorMessage_ctor(&frame.message);
    frame.message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_vftable;
    frame.message.capture = &frame.capture;
    BSFixedString_ctor(&frame.guard);

    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(receiver, &frame.message, 1);
    BSFixedString_dtor(&frame.guard);
    BSScript_ICachedErrorMessage_dtor(&frame.message);
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_3798780a_operator_call

// @f4 0x14279e010  bsscript/BSScriptLinkerProcessor.cpp:665
namespace ns_BSScriptLinkerProcessor_lambda_ce12eb3e_operator_call {
// src: PC_PDB_2019 0x14279e010
// BSScript linker lambda (BSScript/BSScriptLinkerProcessor.cpp): for each property name, a name the type knows is
// moved from the pending set into the resolved list; an unknown one is reported as a warning.

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    const char* data;
};

void BSScript_ICachedErrorMessage_ctor(void* apMessage) throw();   // BSScript::ICachedErrorMessage::ICachedErrorMessage
void BSScript_ICachedErrorMessage_dtor(void* apMessage) throw();   // BSScript::ICachedErrorMessage::~ICachedErrorMessage

// BSTScatterTableBase<...BSFixedString, BSScript::PropertyTypeInfo...>::QContainsKeyImpl
bool BSTScatterTableBase_QContainsKeyImpl_PropertyTypeInfo(const void* apTable, const BSFixedString& arKey) throw();
// BSTBTreePolicy<BSFixedString, ..., BSTScrapSet<BSFixedString>::Entry, ...>::RemoveImpl
bool BSTBTreePolicy_RemoveImpl_BSTScrapSet(void* apSet, const BSFixedString& arKey) throw();

// src: modding community (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray
{
public:
    unsigned int Add(const T& arItem) throw();
};


namespace BSScript
{
    // src: RTTI (BSScript::ICachedErrorMessage, modelled with its vtable pointer as a field)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage(const void* apVftable)
        {
            BSScript_ICachedErrorMessage_ctor(this);
            vftable = apVftable;
        }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

        const void* vftable;   // 00
    };

    namespace Internal
    {
        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<lambda> vtable)
        extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_vftable[];

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<F>: formats the message lazily through F)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& arFunctor) : ICachedErrorMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_vftable), rFunctor(arFunctor) {}

            const F& rFunctor;          // 08
            BSFixedString kMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(const F& arFunctor, Severity aeSeverity)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(arFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
    };
}

// Reasoned: the object type being linked (its property table at +0x110).
struct LinkerTypeInfo
{
    char unk000[0x110];
    char kPropertyTable[0x30];   // 110 (BSTHashMap<BSFixedString, PropertyTypeInfo>)
};

// Reasoned: the owner of the resolved-name list (+0x20).
struct LinkerNameList
{
    char unk00[0x20];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kNames;   // 20
};

// Reasoned: the linker's error-log holder (+0x10).
struct LinkerLog
{
    char unk00[0x10];
    BSScript::ErrorLogger* pErrorLogger;   // 10
};

// Reasoned: the inner lambda that formats the warning (name and two outer values, all by reference).
struct UnknownPropertyMessage
{
    const BSFixedString& rName;
    const void* const& rObjectName;
    const void* const& rScriptName;
};

// Reasoned: the lambda's captures (all by reference).
struct LinkPropertyCaptures
{
    LinkerTypeInfo& rTypeInfo;
    LinkerNameList*& rpResolved;
    void* rPending;
    LinkerLog*& rpLog;
    const void* const& rObjectName;
    const void* const& rScriptName;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 0x14279e010 (<lambda>::operator())
BSContainer::ForEachResult BSScriptLinkerProcessor_lambda_ce12eb3e_operator_call(const LinkPropertyCaptures* apCaptures, const BSFixedString& asCurProperty)
{
    if (BSTScatterTableBase_QContainsKeyImpl_PropertyTypeInfo(apCaptures->rTypeInfo.kPropertyTable, asCurProperty)) {
        apCaptures->rpResolved->kNames.Add(asCurProperty);
        BSTBTreePolicy_RemoveImpl_BSTScrapSet(apCaptures->rPending, asCurProperty);
    } else {
        UnknownPropertyMessage kMessage = { asCurProperty, apCaptures->rObjectName, apCaptures->rScriptName };
        apCaptures->rpLog->pErrorLogger->PostError(kMessage, BSScript::ErrorLogger::kWarning);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_ce12eb3e_operator_call

// @f4 0x14279e110  bsscript/BSScriptLinkerProcessor.cpp:691
namespace ns_BSScriptLinkerProcessor_lambda_4d412be8_operator_call {
extern uint8_t str_Warning_Property_group_s_in_object_s_is[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void BSScriptLinkerProcessor_lambda_4d412be8_operator_call(uint64_t *self,uint64_t arsWarning)

{
  uint64_t string;
  uint64_t string2;
  uint8_t swarningText [1024];

  string = BSFixedString_QString((uint64_t)(self[1] + 0xc0));
  string2 = BSFixedString_QString((uint64_t)(*(int64_t *)*self + 8));
  BSsprintf_char_uint64((uint64_t)(swarningText),(uint64_t)(0x400),(uint64_t)(str_Warning_Property_group_s_in_object_s_is),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsWarning),(uint64_t)(swarningText));
  return;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_4d412be8_operator_call

// @f4 0x14279e1b0  bsscript/BSScriptLinkerProcessor.cpp:718
namespace ns_BSScriptLinkerProcessor_lambda_f5d7b5b7_operator_call {
extern char str_Warning_Property_s_in_object_s_is_missin[];
struct Owner {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context {
    void* name;            // 00
    Owner* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082d30) for the context's name and its owner's name.
void BSScriptLinkerProcessor_lambda_f5d7b5b7_operator_call(Context* context, void* arsWarning)
{
    char swarningText[0x400];
    BSsprintf_char_uint64(swarningText, 0x400, str_Warning_Property_s_in_object_s_is_missin, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_operator_shl(arsWarning, swarningText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_f5d7b5b7_operator_call

// @f4 0x14279e250  bsscript/BSScriptLinkerProcessor.cpp:674
namespace ns_BSScriptLinkerProcessor_lambda_af63e1f7_operator_call {
extern uint8_t str_Warning_Property_s_in_group_s_does_not_e[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void BSScriptLinkerProcessor_lambda_af63e1f7_operator_call(uint64_t *self,uint64_t arsWarning)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint8_t swarningText [1024];

  string = BSFixedString_QString((uint64_t)(self[2] + 0xc0));
  string2 = BSFixedString_QString((uint64_t)(*(int64_t *)self[1] + 8));
  string3 = BSFixedString_QString((uint64_t)(*self));
  BSsprintf_char_uint64((uint64_t)(swarningText),(uint64_t)(0x400),(uint64_t)(str_Warning_Property_s_in_group_s_does_not_e),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsWarning),(uint64_t)(swarningText));
  return;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_af63e1f7_operator_call

// @f4 0x14279ebe0  bsscript/BSScriptLinkerProcessor.cpp:932
namespace ns_BSScriptLinkerProcessor_lambda_1ce07dc8_operator_call {
struct Error;
struct RefSlot;
struct String;

struct Object {
    void* data;
};

struct Slot;

struct HashTable {
    uint64_t m_flags;
    uint32_t unk08;
    uint32_t size;
    uint64_t m_meta;
    Slot* end;
    uint64_t m_hashPart;
    Slot* slots;
};

struct Slot {
    uint64_t key;
    Object name;
    uint32_t data;
    uint8_t flag;
    uint8_t unk15[3];
    Slot* next;
};

struct Value {
    Object name;
    uint32_t data;
    uint8_t flag;
};

struct Key {
    uint64_t key;
};

struct LoggerHolder {
    uint64_t unk00;
    uint64_t unk08;
    void* logger;
};

struct LoggerOwner {
    LoggerHolder* holder;
};

struct Context {
    HashTable** tableHolder;
    void* target;
    void* set;
    LoggerOwner* loggerOwner;
    void* errorText;
};

struct ErrorMessage {
    void* vtable;
    void** args;
    Object text;
};

extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_vftable;
void BSFixedString_dtor(RefSlot*);
extern "C" void BSFixedString_ctor(String*);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_operator_assign(Object* dest, const Object* src);
void BSScriptLinkerProcessor_lambda_084677c3_operator_call(void* target, Key* key, const Value* value);
bool BSTBTreePolicy_SetAtImpl_BSFixedString_BSTScrapSet(void* set, const Key* key, const Key* value);
extern "C" void BSScript_ICachedErrorMessage_ctor(Error*);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*,Error*,int);
extern "C" void BSScript_ICachedErrorMessage_dtor(Error*);

static inline bool Find(HashTable* table, Key* key, uint32_t hash, Slot** result)
{
    Slot* found = 0;
    if (table->slots) {
        Slot* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key->key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }
    bool any = found != 0;
    if (any)
        *result = found;
    return any;
}

int BSScriptLinkerProcessor_lambda_1ce07dc8_operator_call(Context* context, Key* asVarName)
{
    Value var;
    BSFixedString_ctor((String*)&var.name);

    HashTable** holder = context->tableHolder;
    Slot* found;
    var.data = 0;
    var.flag = 0;
    HashTable* table = holder[0];

    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, asVarName->key, 0);

    if (Find(table, asVarName, hash, &found)) {
        BSFixedString_operator_assign(&var.name, &found->name);
        var.data = found->data;
        var.flag = found->flag;
        BSScriptLinkerProcessor_lambda_084677c3_operator_call(context->target, asVarName, &var);
        BSTBTreePolicy_SetAtImpl_BSFixedString_BSTScrapSet(context->set, asVarName, asVarName);
    } else {
        void* args[2];
        args[0] = asVarName;
        args[1] = context->errorText;

        LoggerHolder* loggerHolder = context->loggerOwner->holder;
        void* logger = loggerHolder->logger;

        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor((Error*)&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_vftable;
        message.args = args;
        BSFixedString_ctor((String*)&message.text);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, (Error*)&message, 1);
        BSFixedString_dtor((RefSlot*)&message.text);
        BSScript_ICachedErrorMessage_dtor((Error*)&message);
    }

    BSFixedString_dtor((RefSlot*)&var.name);
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_1ce07dc8_operator_call

// @f4 0x14279ed70  bsscript/BSScriptLinkerProcessor.cpp:957
namespace ns_BSScriptLinkerProcessor_lambda_0683644a_operator_call {
struct LookupTable;

struct ContainerNode {
    void* unused0;
    void* unused8;
    LookupTable* lookupTable;
};

struct Owner {
    ContainerNode* node;
    void* handler;
};

bool BSTBTreePolicy_Search_BSFixedString_BSTScrapSet(LookupTable* table, const void* key, void* outValue);
void BSScriptLinkerProcessor_lambda_084677c3_operator_call(void* handler, const void* key, void* data);

int BSScriptLinkerProcessor_lambda_0683644a_operator_call(Owner* owner, const void* asVarName, void* aVar)
{
    if (owner->node->lookupTable) {
        void* foundValue;
        if (BSTBTreePolicy_Search_BSFixedString_BSTScrapSet(owner->node->lookupTable, asVarName, &foundValue))
            return BSContainer::Continue;
    }
    BSScriptLinkerProcessor_lambda_084677c3_operator_call(owner->handler, asVarName, aVar);
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_0683644a_operator_call

// @f4 0x14279edf0  bsscript/BSScriptLinkerProcessor.cpp:915
namespace ns_BSScriptLinkerProcessor_lambda_42508bb0_operator_call {

struct StructMemberName
{
    const char* memberName;
    const char* structName;
};

const char* BSFixedString_QString(const char* name);
int BSsprintf_char_uint64(char* buffer, size_t capacity, const char* format, ...);
void BSFixedString_ctor_char(FixedString* result, const char* text);

FixedString* BSScriptLinkerProcessor_lambda_42508bb0_operator_call(const StructMemberName* name, FixedString* result)
{
    char serrorString[1024];
    const char* owner = BSFixedString_QString(name->structName);
    const char* member = BSFixedString_QString(name->memberName);
    BSsprintf_char_uint64(serrorString, sizeof(serrorString), "\"%s\" on struct \"%s\"", member, owner);
    BSFixedString_ctor_char(result, serrorString);
    return result;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_42508bb0_operator_call

// @f4 0x14279ee90  bsscript/BSScriptLinkerProcessor.cpp:942
namespace ns_BSScriptLinkerProcessor_lambda_a2400bae_operator_call {
extern char str_Order_information_contains_var_s_but_str[];
struct Context {
    void* name;   // 00
    void* other;  // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082de0) for the context's two names.
void BSScriptLinkerProcessor_lambda_a2400bae_operator_call(Context* context, void* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, str_Order_information_contains_var_s_but_str, BSFixedString_QString(context->name), BSFixedString_QString(context->other));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_a2400bae_operator_call

// @f4 0x14279ef20  bsscript/BSScriptLinkerProcessor.cpp:985
namespace ns_BSScriptLinkerProcessor_lambda_cd1bdde0_operator_call {
class BSFixedString
{
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    void* data;
};

extern const char str_Error_Unable_to_link_type_of_variable_s[];
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(BSFixedString* s);

struct CallImpl {
    virtual void _Copy();
    virtual void _Move();
    virtual void Call(BSFixedString* result);
};

struct Callback {
    CallImpl* impl;
};

struct Source {
    uint8_t pad[0x18];
    Callback getName;
};

struct Formatter {
    Source* source;

    void BSScriptLinkerProcessor_lambda_cd1bdde0_operator_call(BSFixedString* out);
};

void Formatter::BSScriptLinkerProcessor_lambda_cd1bdde0_operator_call(BSFixedString* arError)
{
    char errorString[0x400];
    void* storage[1];
    BSFixedString* name = (BSFixedString*)storage;
    CallImpl* impl = source->getName.impl;
    if (!impl)
        std::_Xbad_function_call();
    impl->Call(name);
    FormatTextBuffer(errorString, 0x400, str_Error_Unable_to_link_type_of_variable_s, BSFixedString_QString(name));
    name->~BSFixedString();
    *arError = errorString;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_cd1bdde0_operator_call

// @f4 0x14279efb0  bsscript/BSScriptLinkerProcessor.cpp:1034
namespace ns_BSScriptLinkerProcessor_lambda_a7eab265_operator_call {
class BSFixedString
{
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    void* data;
};

extern const char str_Error_Unable_to_convert_the_initial_valu[];
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(BSFixedString* s);

struct CallImpl {
    virtual void _Copy();
    virtual void _Move();
    virtual void Call(BSFixedString* result);
};

struct Callback {
    CallImpl* impl;
};

struct Source {
    uint8_t pad[0x18];
    Callback getName;
};

struct Formatter {
    Source* source;

    void BSScriptLinkerProcessor_lambda_a7eab265_operator_call(BSFixedString* out);
};

void Formatter::BSScriptLinkerProcessor_lambda_a7eab265_operator_call(BSFixedString* arError)
{
    char errorString[0x400];
    void* storage[1];
    BSFixedString* name = (BSFixedString*)storage;
    CallImpl* impl = source->getName.impl;
    if (!impl)
        std::_Xbad_function_call();
    impl->Call(name);
    FormatTextBuffer(errorString, 0x400, str_Error_Unable_to_convert_the_initial_valu, BSFixedString_QString(name));
    name->~BSFixedString();
    *arError = errorString;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_a7eab265_operator_call

// @f4 0x14279f040  bsscript/BSScriptLinkerProcessor.cpp:1049
namespace ns_BSScriptLinkerProcessor_lambda_4c8747d9_operator_call {
struct String;

struct Object
{
    void* data;
};

struct Callable
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call(Object& result);
};

struct Impl
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Callable* callable;
};

struct Holder
{
    Impl* impl;
};

extern char str_Error_Initial_value_for_variable_s_does;
extern void (*imp_Xbad_function_call_std_YAXXZ)();

const char* BSFixedString_QString(const Object* str);
extern "C" void BSFixedString_dtor(String* str);
void BSFixedString_operator_shl(Object* str, const char* text);
void BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);

void BSScriptLinkerProcessor_lambda_4c8747d9_operator_call(Holder* holder, Object& arError)
{
    Impl* impl = holder->impl;
    Callable* callable = impl->callable;
    if (!callable)
    {
        imp_Xbad_function_call_std_YAXXZ();
        __debugbreak();
        __assume(0);
    }

    Object temp;
    char errorString[0x400];
    callable->_Do_call(temp);
    BSsprintf_char_uint64(errorString, 0x400, &str_Error_Initial_value_for_variable_s_does, BSFixedString_QString(&temp));
    BSFixedString_dtor((String*)&temp);
    BSFixedString_operator_shl(&arError, errorString);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_4c8747d9_operator_call

// @f4 0x14279f820  bsscript/BSScriptLinkerProcessor.cpp:1121
namespace ns_BSScriptLinkerProcessor_lambda_e0106635_operator_call {
extern char str_Error_Property_get_function_for_property[];
struct Owner {
    char pad00[0x10];
    char name[8];  // 10
};
struct Context {
    void* name;            // 00
    Owner* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082ee0) for the context's name and its owner's name.
void BSScriptLinkerProcessor_lambda_e0106635_operator_call(Context* context, void* arsError)
{
    char serrorText[0x400];
    BSsprintf_char_uint64(serrorText, 0x400, str_Error_Property_get_function_for_property, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_e0106635_operator_call

// @f4 0x14279f8c0  bsscript/BSScriptLinkerProcessor.cpp:1150
namespace ns_BSScriptLinkerProcessor_lambda_d33580e7_operator_call {
extern char str_Error_Property_set_function_for_property[];
struct Owner {
    char pad00[0x10];
    char name[8];  // 10
};
struct Context {
    void* name;            // 00
    Owner* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082f40) for the context's name and its owner's name.
void BSScriptLinkerProcessor_lambda_d33580e7_operator_call(Context* context, void* arsError)
{
    char serrorText[0x400];
    BSsprintf_char_uint64(serrorText, 0x400, str_Error_Property_set_function_for_property, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_d33580e7_operator_call

// @f4 0x14279f960  bsscript/BSScriptLinkerProcessor.cpp:1180
namespace ns_BSScriptLinkerProcessor_lambda_16150e0f_operator_call {
struct ErrorHandler
{
    void* unk00;
    void* unk08;
    void* dispatcher;
};

struct Context
{
    ErrorHandler* handler;
    void** source;
    uint64_t unk10;
    uint8_t* status;
};


struct Lambda
{
    void** flagAddress;
    uint64_t unk08;
    void** source;
};

struct ErrorMessage
{
    const void* vtbl;
    Lambda* capture;
    FixedString text;
    Lambda lambda;
};

extern "C" const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_vftable[1];

extern "C" bool BSScript_LinkerProcessor_InheritedFunctionMatch(ErrorHandler* handler, void* flag, void* sourceData, uint32_t flags);
extern "C" void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
extern "C" void BSFixedString_ctor(FixedString* text);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* dispatcher, ErrorMessage* message, uint32_t severity);
extern "C" void BSFixedString_dtor(FixedString* text);
extern "C" void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);

int BSScriptLinkerProcessor_lambda_16150e0f_operator_call(Context* ctx, void* apFunction)
{
    if (apFunction == 0)
        return BSContainer::Continue;

    void* sourceData = *ctx->source;
    if (BSScript_LinkerProcessor_InheritedFunctionMatch(ctx->handler, apFunction, sourceData, 0))
        return BSContainer::Continue;

    ErrorMessage message;
    message.lambda.flagAddress = &apFunction;
    message.lambda.unk08 = ctx->unk10;
    message.lambda.source = ctx->source;

    void* dispatcher = ctx->handler->dispatcher;

    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtbl = BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_vftable;
    message.capture = &message.lambda;
    BSFixedString_ctor(&message.text);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(dispatcher, &message, 2);
    BSFixedString_dtor(&message.text);
    BSScript_ICachedErrorMessage_dtor(&message);
    *ctx->status = 0;
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_16150e0f_operator_call

// @f4 0x14279fa50  bsscript/BSScriptLinkerProcessor.cpp:1187
namespace ns_BSScriptLinkerProcessor_lambda_75b59144_operator_call {
// An interned string: the pointer names a shared, reference-counted string block.
// src: RTTI (BSFixedString)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);

    void* data;  // 0x00
};

// A script object descriptor; the declared type name sits at offset 0x10.
// src: reasoned name (Papyrus type descriptor used in signature checks)
struct ScriptObjectInfo
{
    uint8_t padding[0x10];
    BSFixedString typeName;  // 0x10
};

// A wrapper that holds a pointer to a script object descriptor.
// src: reasoned name
struct ScriptObjectRef
{
    ScriptObjectInfo* object;  // 0x00
};

// A script function descriptor; its declared name is fetched virtually.
// src: reasoned name
class IFunction
{
public:
    virtual void reservedSlot();
    virtual const BSFixedString* getName();
};

// The context captured when the loader detects an overridden function with a
// mismatched signature: the override, the defining object and the parent object.
// src: reasoned name
struct SignatureMismatchContext
{
    IFunction** overrideFunction;  // 0x00
    ScriptObjectInfo* thisObject;       // 0x08
    ScriptObjectRef* parentObject;      // 0x10
};

// Returns the C string held by an interned string block.  src: modding community
extern "C" const char* BSFixedString_QString(const BSFixedString* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Formats the loader's "overridden function has a different signature" diagnostic
// into outMessage.  src: STRING "Error: Overridden function"
void BSScript_LogOverriddenSignatureMismatch(SignatureMismatchContext* self, BSFixedString& arsError)
{
    char serrorText[0x400];
    const char* parent = BSFixedString_QString(&self->parentObject->object->typeName);
    const char* object = BSFixedString_QString(&self->thisObject->typeName);
    FormatTextBuffer(serrorText, sizeof(serrorText),
        "Error: Overridden function \"%s\" in object \"%s\" does not have the same signature as in parent object \"%s\".",
        BSFixedString_QString((*self->overrideFunction)->getName()),
        object, parent);
    arsError = serrorText;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_75b59144_operator_call

// @f4 0x14279fb20  bsscript/BSScriptLinkerProcessor.cpp:1211
namespace ns_BSScriptLinkerProcessor_lambda_38be3886_operator_call {
struct IFunction;
struct ObjectTypeInfo;
struct ErrorLogger;

struct LinkerProcessor
{
    uint8_t pad00[0x10];
    ErrorLogger* errorLogger;
};

struct FormatLambda
{
    const IFunction** function;
    ObjectTypeInfo* objectType;
};


struct CachedError
{
    const void* const* vptr;
    FormatLambda* lambda;
    BSFixedString string;
};

struct Capture
{
    LinkerProcessor* processor;
    ObjectTypeInfo* objectType;
    bool* result;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_vftable[];

bool BSScript_LinkerProcessor_InheritedFunctionMatch(LinkerProcessor* processor, const IFunction* function, const ObjectTypeInfo* objectType, bool flag);
void BSScript_ICachedErrorMessage_ctor(CachedError* error);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ErrorLogger* logger, const CachedError* error, uint32_t severity);
void BSScript_ICachedErrorMessage_dtor(CachedError* error);
void BSFixedString_ctor(BSFixedString* string);
void BSFixedString_dtor(BSFixedString* string);

// src: PC_PDB_2019 0x14279fb20
int BSScriptLinkerProcessor_lambda_38be3886_operator_call(Capture* self, const IFunction* apFunction)
{
    if (apFunction != 0 && !BSScript_LinkerProcessor_InheritedFunctionMatch(self->processor, apFunction, self->objectType, true))
    {
        FormatLambda lambda;
        lambda.function = &apFunction;
        lambda.objectType = self->objectType;
        ErrorLogger* logger = self->processor->errorLogger;
        CachedError error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vptr = BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_vftable;
        error.lambda = &lambda;
        BSFixedString_ctor(&error.string);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &error, 2);
        BSFixedString_dtor(&error.string);
        BSScript_ICachedErrorMessage_dtor(&error);
        *self->result = false;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_38be3886_operator_call

// @f4 0x14279fc00  bsscript/BSScriptLinkerProcessor.cpp:1218
namespace ns_BSScriptLinkerProcessor_lambda_dbe18e55_operator_call {

struct IFunction {
    virtual void Unk00();
    virtual void* GetA();
    virtual void Unk02();
    virtual void* GetB();
};

struct Outer {
    IFunction** unk00;
    void* unk08;
};

void* BSFixedString_QString(void* object);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
BSFixedString& BSFixedString_operator_shl(BSFixedString* self, const char* text);

extern const char str_Error_State_function_s_in_state_s_in_obj;

void BSScriptLinkerProcessor_lambda_dbe18e55_operator_call(Outer* outer, BSFixedString* arsError)
{
    void* a = BSFixedString_QString((char*)outer->unk08 + 0x10);

    IFunction* inner = *outer->unk00;
    void* b = BSFixedString_QString(inner->GetB());

    IFunction* inner2 = *outer->unk00;
    void* c = BSFixedString_QString(inner2->GetA());

    char serrorText[0x400];
    FormatTextBuffer(serrorText, 0x400, &str_Error_State_function_s_in_state_s_in_obj, c, b, a);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_dbe18e55_operator_call

// @f4 0x14279fcd0  bsscript/BSScriptLinkerProcessor.cpp:1305
namespace ns_BSScriptLinkerProcessor_lambda_edce4f99_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* name);
extern const char str_Warning_Function_s_has_no_state_s_in_obj[];

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Object
{
    void* first;    // 0x00
    void* second;   // 0x08
    void* third;    // 0x10

    void BSScriptLinkerProcessor_lambda_edce4f99_operator_call(BSFixedString* out);
};

void Object::BSScriptLinkerProcessor_lambda_edce4f99_operator_call(BSFixedString* arsWarning)
{
    char swarningText[0x400];
    const char* c = BSFixedString_QString(third);
    const char* b = BSFixedString_QString(second);
    const char* a = BSFixedString_QString(first);
    FormatTextBuffer(swarningText, sizeof(swarningText), str_Warning_Function_s_has_no_state_s_in_obj, a, b, c);
    *arsWarning = swarningText;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_edce4f99_operator_call

// @f4 0x14279fd80  bsscript/BSScriptLinkerProcessor.cpp:1324
namespace ns_BSScriptLinkerProcessor_lambda_ca150dd4_operator_call {
extern char str_Warning_Function_s_in_state_s_in_object[];
struct Context {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x1430830c0) for the context's three names.
void BSScriptLinkerProcessor_lambda_ca150dd4_operator_call(Context* context, void* arsWarning)
{
    char swarningText[0x400];
    BSsprintf_char_uint64(swarningText, 0x400, str_Warning_Function_s_in_state_s_in_object, BSFixedString_QString(context->a), BSFixedString_QString(context->b), BSFixedString_QString(context->c));
    BSFixedString_operator_shl(arsWarning, swarningText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_ca150dd4_operator_call

// @f4 0x14279fe30  bsscript/BSScriptLinkerProcessor.cpp:1337
namespace ns_BSScriptLinkerProcessor_lambda_1ab21519_operator_call {
extern char str_Warning_Function_s_in_state_s_in_object_2[];
struct Context {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143083130) for the context's three names.
void BSScriptLinkerProcessor_lambda_1ab21519_operator_call(Context* context, void* arsWarning)
{
    char swarningText[0x400];
    BSsprintf_char_uint64(swarningText, 0x400, str_Warning_Function_s_in_state_s_in_object_2, BSFixedString_QString(context->a), BSFixedString_QString(context->b), BSFixedString_QString(context->c));
    BSFixedString_operator_shl(arsWarning, swarningText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_1ab21519_operator_call

// @f4 0x14279fee0  bsscript/BSScriptLinkerProcessor.cpp:1353
namespace ns_BSScriptLinkerProcessor_lambda_e8d4e30e_operator_call {
extern char str_Error_Native_function_s_in_state_s_in_ob[];
struct Context {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
void* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x1430831a0) for the context's three names.
void BSScriptLinkerProcessor_lambda_e8d4e30e_operator_call(Context* context, void* arsError)
{
    char serrorText[0x400];
    BSsprintf_char_uint64(serrorText, 0x400, str_Error_Native_function_s_in_state_s_in_ob, BSFixedString_QString(context->a), BSFixedString_QString(context->b), BSFixedString_QString(context->c));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_e8d4e30e_operator_call

// @f4 0x1427a04a0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_02c80cdd {

// The engine's dynamic array: the allocator's block at +0, the element count at +0x10.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

// Exchanges two 8-byte elements bit for bit, without copying them as objects.
template <class T>
inline void ArraySwap(T& arA, T& arB) {
    static_assert(sizeof(T) == sizeof(uint64_t), "ArraySwap exchanges 8-byte elements");
    uint64_t* pA = reinterpret_cast<uint64_t*>(&arA);
    uint64_t* pB = reinterpret_cast<uint64_t*>(&arB);
    uint64_t temp = *pA;
    *pA = *pB;
    *pB = temp;
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex,
                                     unsigned int aiHighIndex);

// BSScriptObjectTypeInfo sorts names case-insensitively.
static auto CompareNames = [](const BSFixedString& arA, const BSFixedString& arB) {
    return _stricmp(arA.QString(), arB.QString());
};

// src: PC_PDB_2019 0x1427a04a0
template <>
unsigned int ArrayPartitionRecursive<BSFixedString, decltype(CompareNames), BSScrapArrayAllocator>(
    BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const decltype(CompareNames)& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex) {
    const BSFixedString& pivot = arArray[aiLowIndex];
    unsigned int low = aiLowIndex;
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && arFunctor(arArray[high], pivot) > 0) {
            --high;
        }
        while (low < high && arFunctor(arArray[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            ArraySwap(arArray[low], arArray[high]);
        }
    }
    ArraySwap(arArray[aiLowIndex], arArray[high]);
    return high;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_02c80cdd

// @f4 0x1427a05a0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_02c80cdd {
struct CaseInsensitiveStringArray {
    const void* unknown00;
    const void* strings;
    uint32_t unknown10;
    uint32_t unknown14;
    uint32_t size;
};

uint32_t ArrayPartitionRecursive_lambda_02c80cdd(CaseInsensitiveStringArray* strings, void* sortContext,
                      uint32_t first, uint32_t last);

// src: reasoned name from the partition and its case-insensitive string comparison.
void QuickSortCaseInsensitiveStrings(CaseInsensitiveStringArray* arArray, void* arFunctor,
                                     uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        uint32_t pivot = ArrayPartitionRecursive_lambda_02c80cdd(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot != 0) {
            QuickSortCaseInsensitiveStrings(arArray, arFunctor, aiLowIndex, pivot - 1);
        }
        if (pivot >= arArray->size - 1) {
            break;
        }
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_02c80cdd

// @f4 0x1427a06f0  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_BSFixedString_uchar {
// Private stand-ins for the engine types the shared headers do not carry yet.
// The owning object holds a name table at offset 0x08.

class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// One 24-byte entry of the table.
struct NameEntry {
    BSFixedString name;   // 0x00
    uint32_t      unk08;  // 0x08
    uint32_t      unk0c;  // 0x0c
    void*         ptr10;  // 0x10
};

struct NameTable {
    uint32_t   unk08;    // 0x08
    uint32_t   count;    // 0x0c
    uint32_t   unk10;    // 0x10
    uint32_t   unk14;    // 0x14
    void*      unk18;    // 0x18
    void*      heap;     // 0x20
    NameEntry* entries;  // 0x28
};

struct NameOwner {
    uint64_t  unk00;  // 0x00
    NameTable table;  // 0x08
};

void BSTScatterTableKernel_NoOpFunctor_uchar_BSTScatterTableScrapAllocator(NameEntry* entry, void* value);
void ScrapHeap_Deallocate(void* heap, void* memory);
void BSTScatterTableBase_ForEachImpl_uchar_BSTDefaultScrapScatterTable(NameTable* table, NameOwner** owner);

// src: BSTHashMapBase_CopyTo_BSFixedString_uchar
void BSTHashMapBase_CopyTo_BSFixedString_uchar(NameOwner* self, NameOwner* arRhs)
{
    if (self == arRhs)
        return;

    NameEntry* entry = arRhs->table.entries;
    if (entry != 0) {
        uint32_t count = arRhs->table.count;
        while (count > 0) {
            --count;
            if (entry->ptr10 != 0) {
                BSTScatterTableKernel_NoOpFunctor_uchar_BSTScatterTableScrapAllocator(entry, &entry->unk08);
                entry->ptr10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        ScrapHeap_Deallocate(arRhs->table.heap, arRhs->table.entries);
        arRhs->table.count = 0;
        arRhs->table.entries = 0;
    } else {
        arRhs->table.count = 0;
    }

    arRhs->table.unk10 = 0;
    arRhs->table.unk14 = 0;
    NameOwner* source = arRhs;
    BSTScatterTableBase_ForEachImpl_uchar_BSTDefaultScrapScatterTable(&self->table, &source);
}
}   // namespace ns_BSTHashMapBase_CopyTo_BSFixedString_uchar

// @f4 0x1427a07a0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_lambda_193429bc {
// Installs the stored callback of a script functor.  src: RTTI (the target's
// vtable is std::_Func_impl<_Callable_obj<lambda_193429bc9a476f2b0613b82566cacb70>,
// BSTThreadScrapSTLAllocator<void>, BSFixedString, ...>).

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_193429bc[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, unsigned int bytes, unsigned int align);
}

// The per-thread scrap allocator for the stored callable.  src: RTTI
struct ScrapAllocator {
    ScrapAllocator() {}
    ~ScrapAllocator() {}
};

// The two words captured by the lambda.
struct CapturedState {
    void* first;
    void* second;
};

// One allocated _Func_impl: vptr, the captured lambda and the empty allocator.
struct StoredCallback {
    StoredCallback(const CapturedState& value, const ScrapAllocator& alloc)
        : vtable(std_Func_impl_vftable_lambda_193429bc), captured(value), allocator(alloc)
    {
    }
    void* vtable;
    CapturedState captured;
    ScrapAllocator allocator;
};

// The owning functor; the installed callback lives at offset 0x18.
struct ScriptFunctor {
    void* eventSource;
    void* argumentList;
    void* resultSlot;
    StoredCallback* callback;
};

// src: RTTI (lambda_193429bc9a476f2b0613b82566cacb70)
ScriptFunctor* BindScriptCallback(ScriptFunctor* self, const CapturedState* arFunctor)
{
    __declspec(align(16)) CapturedState value = *arFunctor;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer),
                                 (unsigned int)sizeof(StoredCallback),
                                 (unsigned int)__alignof(StoredCallback));
    if (memory)
        self->callback = new (memory) StoredCallback(value, ScrapAllocator());
    else
        self->callback = 0;
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_lambda_193429bc

// @f4 0x1427a0910  bscore/BSTArray.h:712
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_1ce07dc8 {
struct VisitedItema0910;

// The visitor call for one element; it returns 1 to go on.
int BSScriptLinkerProcessor_lambda_1ce07dc8_operator_call(void* a_visitor, VisitedItema0910** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArraya0910
{
	void*               unk00;       // 00
	VisitedItema0910**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItema0910** begin() { return empty() ? 0 : m_data; }
	VisitedItema0910** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_1ce07dc8(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArraya0910::BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_1ce07dc8(void* functor)
{
	int result = 1;
	for (VisitedItema0910*& item : *this) {
		result = BSScriptLinkerProcessor_lambda_1ce07dc8_operator_call(functor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_1ce07dc8

// @f4 0x1427a0a00  bscore/bstscrapset.h:82
namespace ns_BSTScrapSet_BSFixedString_ForEach_lambda_3798780a {
extern "C" int BSTBTreePolicy_IterateNode_lambda_3798780a(void* a, void** b);
extern "C" int BSScriptLinkerProcessor_lambda_3798780a_operator_call(void* a, void* b);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void BSTScrapSet_BSFixedString_ForEach_lambda_3798780a(Cls* self, void* arFunctor)
{
    uint8_t* rsi = self->unk10;
    void* local = arFunctor;
    if (rsi == nullptr) {
        return;
    }
    uint32_t edi = *reinterpret_cast<uint32_t*>(rsi + 0x68);
    if (edi == 0) {
        return;
    }
    uint8_t* rbx = rsi + 0x30;
    ptrdiff_t off = rsi - rbx;
    do {
        void* rcx = *reinterpret_cast<void**>(rbx);
        if (rcx != nullptr) {
            if (BSTBTreePolicy_IterateNode_lambda_3798780a(rcx, &local) != 1) {
                return;
            }
        }
        if (BSScriptLinkerProcessor_lambda_3798780a_operator_call(local, rbx + off) != 1) {
            return;
        }
        rbx += 8;
        --edi;
    } while (edi != 0);
    void* rcx = *reinterpret_cast<void**>(rbx);
    if (rcx != nullptr) {
        BSTBTreePolicy_IterateNode_lambda_3798780a(rcx, &local);
    }
}
}   // namespace ns_BSTScrapSet_BSFixedString_ForEach_lambda_3798780a

// @f4 0x1427a0b80  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_adca726c {
struct VisitedItema0b80;

// The visitor call for one element; it returns 1 to go on.
int BSScriptLinkerProcessor_lambda_adca726c_operator_call(void* a_visitor, VisitedItema0b80** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArraya0b80
{
	void*               unk00;       // 00
	VisitedItema0b80**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItema0b80** begin() { return empty() ? 0 : m_data; }
	VisitedItema0b80** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_adca726c(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArraya0b80::BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_adca726c(void* functor)
{
	int result = 1;
	for (VisitedItema0b80*& item : *this) {
		result = BSScriptLinkerProcessor_lambda_adca726c_operator_call(functor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_adca726c

// @f4 0x1427a0bf0  bscore/BSTArray.h:712
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_ce12eb3e {
struct VisitedItema0bf0;

// The visitor call for one element; it returns 1 to go on.
int BSScriptLinkerProcessor_lambda_ce12eb3e_operator_call(void* a_visitor, VisitedItema0bf0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArraya0bf0
{
	void*               unk00;       // 00
	VisitedItema0bf0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItema0bf0** begin() { return empty() ? 0 : m_data; }
	VisitedItema0bf0** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_ce12eb3e(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArraya0bf0::BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_ce12eb3e(void* functor)
{
	int result = 1;
	for (VisitedItema0bf0*& item : *this) {
		result = BSScriptLinkerProcessor_lambda_ce12eb3e_operator_call(functor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_ce12eb3e

// @f4 0x1427a0c70  bscore/BSTArray.h:712
class Item;

class ItemVisitor
{
public:
    uint32_t BSScriptLinkerProcessor_lambda_d986a7f5_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_lambda_d986a7f5(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_d986a7f5(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->BSScriptLinkerProcessor_lambda_d986a7f5_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x1427a0d00  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_uchar_BSTDefaultScrapScatterTable {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    uint64_t m_meta;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void BSCRC32_GenerateCRC_uint64(HashKey* hash, uint64_t key, uint32_t flags);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void BSTScatterTableBase_Rehash_uchar_BSTScatterTableScrapAllocator(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    BSCRC32_GenerateCRC_uint64(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            BSTScatterTableBase_Rehash_uchar_BSTScatterTableScrapAllocator(state);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void BSTScatterTableBase_ForEachImpl_uchar_BSTDefaultScrapScatterTable(HashTable* table, VisitOwner** aFunctor) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*aFunctor)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_uchar_BSTDefaultScrapScatterTable

// @f4 0x1427a0e20  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0683644a {

// An entry in the scatter table.  src: PDB 1.10.155
struct ScatterEntry {
    BSFixedString Key;
    uint8_t Value[0x10];
    void* pNext;
};

// The scatter table header.  src: PDB 1.10.155
struct ScatterTable {
    uint8_t pad0[4];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    ScatterEntry* pTable;
};

// A node of the B-tree used by the already-handled set.  src: PDB 1.10.155
struct HandledNode {
    BSFixedString Entries[1];
    uint8_t pad0[0x28];
    HandledNode* pNodes[1];
    uint8_t pad1[0x30];
    uint32_t uiUsedEntries;
};

// The already-handled set wrapper.  src: PDB 1.10.155
struct HandledSet {
    uint8_t pad0[0x10];
    HandledNode* pRoot;
};

// The functor passed to ForEach.  src: PDB 1.10.155
struct ForEachFunctor {
    HandledSet* alreadyHandledVars;
    void* addVarFunctor;
};

extern "C" const char* BSFixedString_QString(const BSFixedString* str);  // BSFixedString::QString
extern "C" void BSScriptLinkerProcessor_lambda_084677c3_operator_call(void* addVar, const BSFixedString* key, const void* value);

// BSTScatterTableBase::ForEachImpl  src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_lambda_0683644a(ScatterTable* table, ForEachFunctor* functor)
{
    ForEachFunctor* aFunctor = functor;
    ScatterEntry* pTable = table->pTable;
    ScatterEntry* end;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        current = table->pTable;
        scanEnd = pTable + table->uiSize;
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = pTable + table->uiSize;
    else
        end = nullptr;
    while (current != end)
    {
        HandledNode* pRoot = aFunctor->alreadyHandledVars->pRoot;
        if (pRoot == nullptr)
            goto call_add;

        while (true)
        {
            uint32_t used = pRoot->uiUsedEntries;
            uint32_t low = 0;
            uint32_t high = used;
            if (used != 0)
            {
                do
                {
                    uint32_t mid = (low + high) >> 1;
                    const char* keyStr = BSFixedString_QString(&current->Key);
                    const char* elemStr = BSFixedString_QString(&pRoot->Entries[mid]);
                    if (keyStr <= elemStr)
                        high = mid;
                    else
                        low = mid + 1;
                } while (low < high);
                if (high < used && pRoot->Entries[high].pData == current->Key.pData)
                    goto advance;
            }
            pRoot = pRoot->pNodes[high];
            if (pRoot == nullptr)
                goto call_add;
        }

    call_add:
        BSScriptLinkerProcessor_lambda_084677c3_operator_call(aFunctor->addVarFunctor, &current->Key, &current->Value);
    advance:
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0683644a

// @f4 0x1427a0f70  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_PropertyTypeInfo {
// BSTScatterTableBase_ForEachImpl_PropertyTypeInfo
// Iterates occupied entries in a scatter table and inserts each BSFixedString key into a BSTScrapSet B-tree.
// src: PC_PDB_2019 0x1427a0f70

extern "C" {
    void* BSTObjectArenaScrapAlloc_Allocate(const void* alloc, uint32_t size);
    void BSFixedString_ctor(BSFixedString* self);
    void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* other);
    void BSFixedString_dtor(BSFixedString* self);
    bool BSTBTreePolicy_InsertEntry_BSFixedString_PreviousValueInvokedDetect(
        void* tree,
        void* node,
        uint32_t* split,
        void* accum,
        const BSFixedString* key,
        const BSFixedString* val,
        void* detect,
        bool replace);
}

struct ScatterEntry {
    BSFixedString key;
    uint8_t value[0x40];
    ScatterEntry* next;
};

struct BTreeNode {
    BSFixedString entries[6];
    BTreeNode* children[7];
    uint32_t count;
    uint8_t pad6C[0x14];
};

struct EntryAccum {
    BSFixedString entry;
    BTreeNode* rightChild;
};

struct PreviousValueInvokedDetect {
    NoOpFunctor* functor;
    uint32_t added;
};

struct BTree {
    uint64_t allocBase;
    uint32_t size;
    uint32_t capacity;
    BTreeNode* root;
    BTreeNode* freeList;

    BTreeNode* AllocNode()
    {
        BTreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = static_cast<BTreeNode*>(BSTObjectArenaScrapAlloc_Allocate(this, 0x80));
            capacity += 6;
        }
        return node;
    }

    void Insert(const BSFixedString& key, const BSFixedString& val)
    {
        if (!root) {
            BTreeNode* node = AllocNode();
            node->count = 0;
            root = node;
            node->children[0] = NULL;
        }
        EntryAccum accum;
        BSFixedString_ctor(&accum.entry);
        BTreeNode* oldRoot = root;
        NoOpFunctor noOp;
        PreviousValueInvokedDetect detect;
        detect.functor = &noOp;
        accum.rightChild = NULL;
        uint32_t split = 0;
        detect.added = 1;
        BSTBTreePolicy_InsertEntry_BSFixedString_PreviousValueInvokedDetect(this, oldRoot, &split, &accum, &key, &val, &detect, false);
        if (split) {
            BTreeNode* newRoot = AllocNode();
            newRoot->children[0] = NULL;
            newRoot->count = 1;
            newRoot->children[0] = oldRoot;
            BSFixedString_ctor_2(&newRoot->entries[0], &accum.entry);
            newRoot->children[1] = accum.rightChild;
            root = newRoot;
        }
        size += detect.added;
        BSFixedString_dtor(&accum.entry);
    }
};

struct InsertFunctor {
    BTree* tree;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    ScatterEntry* entries;

    void ForEachImpl(InsertFunctor* functor);
};

void ScatterTable::ForEachImpl(InsertFunctor* aFunctor)
{
    ScatterEntry* cur = NULL;
    ScatterEntry* end = NULL;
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
    ScatterEntry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        aFunctor->tree->Insert(cur->key, cur->key);
        ++cur;
        bool go2 = true;
        while (go2) {
            if (cur >= end || cur->next) {
                go2 = false;
            } else {
                ++cur;
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_PropertyTypeInfo

// @f4 0x1427a1130  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSTScrapHashMap {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A hash map kept on a scrap heap.  src: modding community (Buffout 4 PDB, name)
template <class K, class V>
class BSTScrapHashMap;

namespace BSScript {
namespace UnlinkedTypes {
// A script function before linking.  src: modding community (Buffout 4 PDB, name)
struct Function;
// A script object type before linking.  src: modding community (Buffout 4 PDB, name)
class Object;
}

namespace Internal {
// A script type after linking.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a flag at +0x224)
class LinkedType {
public:
    uint8_t pad000[0x224];
    bool flag224;
};
}

// Links the scripts that were loaded.  src: modding community (Buffout 4 PDB, name)
class LinkerProcessor {
public:
    // BSScript::LinkerProcessor::ConvertState  // src: modding community (Buffout 4 PDB)
    bool ConvertState(UnlinkedTypes::Object& object, BSFixedString& stateName, Internal::LinkedType& linked);
};
}

// A hash table: state names to their functions.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StateTable {
public:
    struct Entry {
        BSFixedString key;
        BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_5e79cd6789a791a08dcc9e1705dd2b3b_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BSTScrapHashMap(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_5e79cd6789a791a08dcc9e1705dd2b3b_: converts each state, and clears the flag of the linked type when one fails (its type has no name in C++).
struct ConvertStates {
    BSContainer::ForEachResult operator()(BSFixedString& stateName, BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>*& functions)
    {
        if (!processor->ConvertState(object, stateName, linked)) {
            linked.flag224 = false;
        }
        return BSContainer::kContinue;
    }

    BSScript::LinkerProcessor* processor;
    BSScript::UnlinkedTypes::Object& object;
    BSScript::Internal::LinkedType& linked;
};

// Calls the functor on each used entry until it says to stop.
template <>
void StateTable::BSTScatterTableBase_ForEachImpl_BSTScrapHashMap<ConvertStates>(ConvertStates& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSTScrapHashMap

// @f4 0x1427a11e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_61338f74 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int BSScriptLinkerProcessor_lambda_61338f74_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_61338f74(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BSScriptLinkerProcessor_lambda_61338f74_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_61338f74

// @f4 0x1427a1280  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_686b088d {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int BSScriptLinkerProcessor_lambda_686b088d_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_686b088d(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BSScriptLinkerProcessor_lambda_686b088d_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_686b088d

// @f4 0x1427a1320  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_Property {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int BSScriptLinkerProcessor_lambda_7271a864_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_Property(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BSScriptLinkerProcessor_lambda_7271a864_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Property

// @f4 0x1427a13c0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d6df150a {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int BSScriptLinkerProcessor_lambda_d6df150a_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_d6df150a(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BSScriptLinkerProcessor_lambda_d6df150a_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d6df150a

// @f4 0x1427a1460  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ee10085e {
struct HashEntry {
    uint64_t key;
    uint64_t value[2];
    HashEntry* next;
};

struct HashIterator {
    typedef HashEntry Entry;

    HashIterator(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    HashIterator& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }

    Entry* current;
    Entry* end;
};

struct HashTable {
    typedef HashEntry Entry;
    typedef HashIterator Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

int BSScriptLinkerProcessor_lambda_ee10085e_operator_call(void* visitor, HashEntry* entry, uint64_t* value);

// Hands every occupied entry to the visitor until it stops returning 1.
void BSTScatterTableBase_ForEachImpl_lambda_ee10085e(HashTable* table, void* aFunctor)
{
    HashTable::Iterator it = table->begin();
    HashEntry* last = table->end();
    int result = 1;
    for (; it != last && result == 1; ++it) {
        result = BSScriptLinkerProcessor_lambda_ee10085e_operator_call(aFunctor, it.current, it.current->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ee10085e

// @f4 0x1427a1510  bsscript/BSScriptObjectTypeInfo.h:633
namespace ns_BSScript_ObjectTypeInfo_ForEachProperty_lambda_3283f7c2 {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

namespace BSScript
{
    class IComplexType
    {
    public:
        virtual ~IComplexType();

    private:
        unsigned int uiRefCount;
    };

    class PropertyTypeInfo
    {
        __declspec(align(8)) unsigned char TypeData[64];
    };

    class LinkPropertyFunctor;

    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum ParentTraversalOrder { kParentFirst, kThisTypeOnly, kParentLast };
        enum { kLinkedValid = 3 };

        struct PropertyInfo
        {
            BSFixedString sName;
            PropertyTypeInfo TypeInfo;
        };

        BSFixedString sName;
        ObjectTypeInfo* pParentTypeInfo;
        BSFixedString sDocString;
        struct PropertyGroupArray : BSTArrayHeapAllocator, BSTArrayBase {} kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int : 8;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int : 3;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };
}

BSContainer::ForEachResult BSScriptLinkerProcessor_lambda_3283f7c2_operator_call(BSScript::LinkPropertyFunctor& arFunctor,
    const BSFixedString& arName, const BSScript::PropertyTypeInfo& arTypeInfo);

// src: PC_PDB_2019 0x1427a1510
BSContainer::ForEachResult BSScript_ObjectTypeInfo_ForEachProperty_lambda_3283f7c2(const BSScript::ObjectTypeInfo* apType,
    BSScript::LinkPropertyFunctor& arFunctor, BSScript::ObjectTypeInfo::ParentTraversalOrder aeTraverseParents)
{
    using namespace BSScript;
    using namespace BSContainer;

    ForEachResult result = kContinue;
    if (apType->eLinkedValid != ObjectTypeInfo::kLinkedValid)
        return result;

    if (aeTraverseParents == ObjectTypeInfo::kParentFirst && apType->pParentTypeInfo)
        result = BSScript_ObjectTypeInfo_ForEachProperty_lambda_3283f7c2(apType->pParentTypeInfo, arFunctor, aeTraverseParents);

    // Variable and initial-value records occupy three words each. User flags occupy one.
    const size_t propertyOffset =
        (static_cast<size_t>(apType->uiVariableCount) + apType->uiInitialValueCount) * 3 + apType->uiUserFlagCount;
    const ObjectTypeInfo::PropertyInfo* entry = reinterpret_cast<const ObjectTypeInfo::PropertyInfo*>(
        static_cast<const uintptr_t*>(apType->pData) + propertyOffset);
    const ObjectTypeInfo::PropertyInfo* end = entry + apType->uiPropertyCount;
    for (; entry != end && result == kContinue; ++entry)
        result = BSScriptLinkerProcessor_lambda_3283f7c2_operator_call(arFunctor, entry->sName, entry->TypeInfo);

    if (aeTraverseParents == ObjectTypeInfo::kParentLast && apType->pParentTypeInfo && result == kContinue)
    {
        // Q14: Keep the recursive return in its own scope.
        const ForEachResult parentResult = BSScript_ObjectTypeInfo_ForEachProperty_lambda_3283f7c2(apType->pParentTypeInfo, arFunctor, aeTraverseParents);
        return parentResult;
    }

    return result;
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachProperty_lambda_3283f7c2

// @f4 0x1427a1630  bsscript/BSScriptObjectTypeInfo.h:706
namespace ns_BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb {
struct Source
{
    void* value;
};

struct Node
{
    uint8_t unk00[0x18];
    Node* pParentTypeInfo;
    uint8_t unk20[0x20];
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint8_t unk4c[0x04];
    uint8_t* pData;
};

extern uint8_t sEmptyStateNameC_BSScriptLinkerProcessor;

int BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSFixedString(Node* apThis, void* target, void* value, int aeTraverseParents);

// Q14: the game's final call re-enters this function through its full entry (a tail jump, prologue run again),
// not the loop the compiler makes from a call it can see is to itself; the same function declared once more under
// another scope gives that call. It is this function, at this address.
namespace reenter { int BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(Node* apThis, Source* arFunctor, int aeTraverseParents); }

// src: PC_PDB_2019 0x1427a1630
// BSScript::ObjectTypeInfo::ForEachState<lambda>(lambda& arFunctor, ParentTraversalOrder aeTraverseParents) const
int BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(Node* apThis, Source* arFunctor, int aeTraverseParents)
{
    if ((apThis->unk40 & 3) == 3)
    {
        if (aeTraverseParents == 0 && apThis->pParentTypeInfo != 0)
            BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(apThis->pParentTypeInfo, arFunctor, aeTraverseParents);

        int result = BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSFixedString(apThis, &sEmptyStateNameC_BSScriptLinkerProcessor, arFunctor->value, 1);

        uint64_t f44 = apThis->unk44;
        uint64_t f40 = apThis->unk40;
        uint64_t f48 = apThis->unk48;

        uint64_t a = (f44 >> 10) & 0x3ff;
        uint64_t e = (f40 >> 3) & 0x1f;
        uint64_t b = (f40 >> 8) & 0x3ff;
        uint64_t low = a * 3 + b;
        uint64_t c = f44 & 0x3ff;
        uint64_t d = (f44 >> 20) & 0x1ff;
        low += c;
        uint64_t f = f48 & 0x7ff;
        uint64_t count = (f48 >> 11) & 0x7f;
        uint64_t index = low * 3 + d + e + f;

        uint8_t* current = apThis->pData + index * 8;
        uint8_t* end = current + count * 16;

        while (current != end && result == 1)
        {
            result = BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSFixedString(apThis, current, arFunctor->value, result);
            current += 16;
        }

        if (aeTraverseParents != 2 || apThis->pParentTypeInfo == 0 || result != 1)
            return result;

        return reenter::BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(apThis->pParentTypeInfo, arFunctor, result + 1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb

// @f4 0x1427a1790  bsscript/BSScriptObjectTypeInfo.h:747
namespace ns_BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_16150e0f {
// A script function entry (one pointer each in the type's packed table).
struct ScriptFunctionEntry;


// A named state of a script type: its member functions sit at an offset from the state itself.
struct ScriptNamedState
{
	BSFixedString m_name;
	unsigned int m_memberFunctionCount : 9;
	unsigned int m_memberFunctionOffset : 23;

	ScriptFunctionEntry** MemberFunctionsBegin()
	{
		return reinterpret_cast<ScriptFunctionEntry**>(reinterpret_cast<char*>(this) + m_memberFunctionOffset);
	}
	ScriptFunctionEntry** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }
};

struct ScriptFunctionVisitor;

const char* BSFixedString_QString(const BSFixedString* a_string);
int BSScriptLinkerProcessor_lambda_16150e0f_operator_call(ScriptFunctionVisitor* a_visitor, ScriptFunctionEntry* a_function);

extern void* sEmptyStateNameC_BSScriptLinkerProcessor;

struct ScriptVariableEntry { void* m_name; void* m_type; void* m_extra; };
struct ScriptInitialValueEntry { void* m_index; void* m_type; void* m_value; };
struct ScriptPropertyEntry { void* m_0; void* m_8; void* m_10; void* m_18; void* m_20; void* m_28; void* m_30; void* m_38; void* m_40; };
struct ScriptUserFlagEntry { void* m_name; };
struct ScriptStaticFunctionEntry { void* m_function; };

// A script type's link information: counts packed in bitfields, one table holding every kind of entry in turn.
struct ObjectTypeInfo
{
	void* m_vtable;
	void* m_refCount;
	BSFixedString sName;
	ObjectTypeInfo* m_parent;
	void* sDocString;
	void* kPropertyGroups_pBuffer;
	void* m_30;
	void* m_38;
	unsigned int m_linkState : 2;
	unsigned int m_isConst : 1;
	unsigned int m_userFlagCount : 5;
	unsigned int m_variableCount : 10;
	unsigned int m_variableUserFlagCount : 10;
	unsigned int m_initialValueCount : 10;
	unsigned int m_propertyCount : 10;
	unsigned int m_staticFunctionCount : 9;
	unsigned int m_memberFunctionCount : 11;
	unsigned int m_namedStateCount : 7;
	unsigned int m_initialState : 7;
	void* pData;

	ScriptUserFlagEntry* UserFlags() { return static_cast<ScriptUserFlagEntry*>(pData); }
	ScriptVariableEntry* Variables() { return reinterpret_cast<ScriptVariableEntry*>(UserFlags() + m_userFlagCount); }
	ScriptInitialValueEntry* InitialValues() { return reinterpret_cast<ScriptInitialValueEntry*>(Variables() + m_variableCount); }
	ScriptPropertyEntry* Properties() { return reinterpret_cast<ScriptPropertyEntry*>(InitialValues() + m_initialValueCount); }
	ScriptStaticFunctionEntry* StaticFunctions() { return reinterpret_cast<ScriptStaticFunctionEntry*>(Properties() + m_propertyCount); }
	ScriptFunctionEntry** MemberFunctionsBegin() { return reinterpret_cast<ScriptFunctionEntry**>(StaticFunctions() + m_staticFunctionCount); }
	ScriptFunctionEntry** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }

	ScriptNamedState* BSScript_ObjectTypeInfo_FindLinkedState(const char* a_stateName);
	int BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_16150e0f(const BSFixedString* a_stateName, ScriptFunctionVisitor* a_visitor, int a_order);
};

// Visits the member functions of one state of this script type (the empty state when the name is the empty string),
// stopping once the visitor returns anything but 1; parents are visited first for order 0 and after for order 2.
int ObjectTypeInfo::BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_16150e0f(const BSFixedString* asName, ScriptFunctionVisitor* arFunctor, int aeTraverseParents)
{
	int result = 1;
	if (m_linkState == 3) {
		if (aeTraverseParents == 0 && m_parent) {
			result = m_parent->BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_16150e0f(asName, arFunctor, aeTraverseParents);
		}
		if (asName->pData == sEmptyStateNameC_BSScriptLinkerProcessor) {
			ScriptFunctionEntry** it = MemberFunctionsBegin();
			ScriptFunctionEntry** end = it + m_memberFunctionCount;
			for (; it != end && result == 1; ++it) {
				result = BSScriptLinkerProcessor_lambda_16150e0f_operator_call(arFunctor, *it);
			}
		} else {
			ScriptNamedState* state = BSScript_ObjectTypeInfo_FindLinkedState(BSFixedString_QString(asName));
			if (state) {
				ScriptFunctionEntry** it = state->MemberFunctionsBegin();
				ScriptFunctionEntry** end = it + state->m_memberFunctionCount;
				for (; it != end && result == 1; ++it) {
					result = BSScriptLinkerProcessor_lambda_16150e0f_operator_call(arFunctor, *it);
				}
			}
		}
		if (aeTraverseParents == 2 && m_parent && result == 1) {
			result = m_parent->BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_16150e0f(asName, arFunctor, 2);
		}
	}
	return result;
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_16150e0f

// @f4 0x1427a1930  bsscript/BSScriptObjectTypeInfo.h:800
namespace ns_BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSScriptLinkerProcessor {
// Second argument points at an 8-byte value the callee reads.
void BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(void* owner, void* value);

void BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSScriptLinkerProcessor(void* owner, void* value)
{
    void* saved = value;
    BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(owner, &saved);
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSScriptLinkerProcessor

// @f4 0x1427a1950  bsscript/BSScriptObjectTypeInfo.h:790
namespace ns_BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSScriptLinkerProcessor_2 {
// Second argument points at an 8-byte value the callee reads.
void BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(void* owner, void* value);

void BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSScriptLinkerProcessor_2(void* owner, void* value)
{
    void* saved = value;
    BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(owner, &saved);
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSScriptLinkerProcessor_2

// @f4 0x1427a1970  bsscript/BSScriptObjectTypeInfo.h:747
namespace ns_BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSFixedString {
// A script function entry (one pointer each in the type's packed table).
struct ScriptFunctionEntry;


// A named state of a script type: its member functions sit at an offset from the state itself.
struct ScriptNamedState
{
	BSFixedString m_name;
	unsigned int m_memberFunctionCount : 9;
	unsigned int m_memberFunctionOffset : 23;

	ScriptFunctionEntry** MemberFunctionsBegin()
	{
		return reinterpret_cast<ScriptFunctionEntry**>(reinterpret_cast<char*>(this) + m_memberFunctionOffset);
	}
	ScriptFunctionEntry** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }
};

struct ScriptFunctionVisitor;

const char* BSFixedString_QString(const BSFixedString* a_string);
int BSScriptLinkerProcessor_lambda_38be3886_operator_call(ScriptFunctionVisitor* a_visitor, ScriptFunctionEntry* a_function);

extern void* sEmptyStateNameC_BSScriptLinkerProcessor;

struct ScriptVariableEntry { void* m_name; void* m_type; void* m_extra; };
struct ScriptInitialValueEntry { void* m_index; void* m_type; void* m_value; };
struct ScriptPropertyEntry { void* m_0; void* m_8; void* m_10; void* m_18; void* m_20; void* m_28; void* m_30; void* m_38; void* m_40; };
struct ScriptUserFlagEntry { void* m_name; };
struct ScriptStaticFunctionEntry { void* m_function; };

// A script type's link information: counts packed in bitfields, one table holding every kind of entry in turn.
struct ObjectTypeInfo
{
	void* m_vtable;
	void* m_refCount;
	BSFixedString sName;
	ObjectTypeInfo* m_parent;
	void* sDocString;
	void* kPropertyGroups_pBuffer;
	void* m_30;
	void* m_38;
	unsigned int m_linkState : 2;
	unsigned int m_isConst : 1;
	unsigned int m_userFlagCount : 5;
	unsigned int m_variableCount : 10;
	unsigned int m_variableUserFlagCount : 10;
	unsigned int m_initialValueCount : 10;
	unsigned int m_propertyCount : 10;
	unsigned int m_staticFunctionCount : 9;
	unsigned int m_memberFunctionCount : 11;
	unsigned int m_namedStateCount : 7;
	unsigned int m_initialState : 7;
	void* pData;

	ScriptUserFlagEntry* UserFlags() { return static_cast<ScriptUserFlagEntry*>(pData); }
	ScriptVariableEntry* Variables() { return reinterpret_cast<ScriptVariableEntry*>(UserFlags() + m_userFlagCount); }
	ScriptInitialValueEntry* InitialValues() { return reinterpret_cast<ScriptInitialValueEntry*>(Variables() + m_variableCount); }
	ScriptPropertyEntry* Properties() { return reinterpret_cast<ScriptPropertyEntry*>(InitialValues() + m_initialValueCount); }
	ScriptStaticFunctionEntry* StaticFunctions() { return reinterpret_cast<ScriptStaticFunctionEntry*>(Properties() + m_propertyCount); }
	ScriptFunctionEntry** MemberFunctionsBegin() { return reinterpret_cast<ScriptFunctionEntry**>(StaticFunctions() + m_staticFunctionCount); }
	ScriptFunctionEntry** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }

	ScriptNamedState* BSScript_ObjectTypeInfo_FindLinkedState(const char* a_stateName);
	int BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSFixedString(const BSFixedString* a_stateName, ScriptFunctionVisitor* a_visitor, int a_order);
};

// Visits the member functions of one state of this script type (the empty state when the name is the empty string),
// stopping once the visitor returns anything but 1; parents are visited first for order 0 and after for order 2.
int ObjectTypeInfo::BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSFixedString(const BSFixedString* asName, ScriptFunctionVisitor* arFunctor, int aeTraverseParents)
{
	int result = 1;
	if (m_linkState == 3) {
		if (aeTraverseParents == 0 && m_parent) {
			result = m_parent->BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSFixedString(asName, arFunctor, aeTraverseParents);
		}
		if (asName->pData == sEmptyStateNameC_BSScriptLinkerProcessor) {
			ScriptFunctionEntry** it = MemberFunctionsBegin();
			ScriptFunctionEntry** end = it + m_memberFunctionCount;
			for (; it != end && result == 1; ++it) {
				result = BSScriptLinkerProcessor_lambda_38be3886_operator_call(arFunctor, *it);
			}
		} else {
			ScriptNamedState* state = BSScript_ObjectTypeInfo_FindLinkedState(BSFixedString_QString(asName));
			if (state) {
				ScriptFunctionEntry** it = state->MemberFunctionsBegin();
				ScriptFunctionEntry** end = it + state->m_memberFunctionCount;
				for (; it != end && result == 1; ++it) {
					result = BSScriptLinkerProcessor_lambda_38be3886_operator_call(arFunctor, *it);
				}
			}
		}
		if (aeTraverseParents == 2 && m_parent && result == 1) {
			result = m_parent->BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSFixedString(asName, arFunctor, 2);
		}
	}
	return result;
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachStateFunction_lambda_38be3886_BSFixedString

// @f4 0x1427a1b00  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_PropertyTypeInfo_NoOpPreviousValueFunctor {
struct Entry
{
    const char* key;
    uintptr_t valueStorage[8];
    Entry* next;
};

struct EntryTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    Entry* entries;
    Entry* chainEnd;

    Entry* Find(Entry* buckets, uint32_t hash, const char* const& key) const
    {
        Entry* found = 0;
        if (buckets)
        {
            Entry* entry = buckets + (size_t(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt_PropertyTypeInfo_NoOpPreviousValueFunctor(const EntryTable* table, Entry* apTable, uint32_t auiHashValue, const char* const& aKey)
{
    return table->Find(apTable, auiHashValue, aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PropertyTypeInfo_NoOpPreviousValueFunctor

// @f4 0x1427a1b70  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ObjVariable {
struct BSFixedString
{
	BSFixedString& BSFixedString_operator_assign(const BSFixedString& a_rhs);  // assign

	const char* pData;  // 00
};

struct ObjVariable
{
	ObjVariable& operator=(const ObjVariable& a_rhs)
	{
		name.BSFixedString_operator_assign(a_rhs.name);
		number = a_rhs.number;
		flag = a_rhs.flag;
		return *this;
	}

	BSFixedString name;    // 00
	uint32_t    number;  // 08
	uint8_t     flag;    // 0C
};

struct LookupEntry
{
	uint64_t     key;    // 00
	ObjVariable  value;  // 08
	LookupEntry* next;   // 18
};

class LookupTable
{
public:
	bool BSTScatterTableKernel_GetAt_ObjVariable(LookupEntry* a_entries, uint32_t a_hash, const uint64_t& a_key, ObjVariable& a_value);

	uint32_t     pad00;     // 00
	uint32_t     capacity;  // 04
	uint32_t     free;      // 08
	uint32_t     good;      // 0C
	LookupEntry* sentinel;  // 10
};

bool LookupTable::BSTScatterTableKernel_GetAt_ObjVariable(LookupEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey, ObjVariable& aValue)
{
	LookupEntry* found = 0;
	if (apTable) {
		LookupEntry* probe = &apTable[auiHashValue & (capacity - 1)];
		if (probe && probe->next) {
			do {
				if (probe->key == aKey) {
					found = probe;
					break;
				}
				probe = probe->next;
			} while (probe && probe != sentinel);
		}
	}
	bool result = found != 0;
	if (result)
		aValue = found->value;
	return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ObjVariable

// @f4 0x1427a1c00  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor {
struct IFunction
{
    void** dispatch;
    long references;
};

struct ResourcePointer
{
    IFunction* resource;

    void Assign(IFunction* replacement)
    {
        IFunction* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            resource = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                reinterpret_cast<void (*)(IFunction*, unsigned)>(previous->dispatch[0])(previous, 1);
        }
    }
};

struct ResourceKey;

struct ResourceEntry
{
    const ResourceKey* key;
    ResourcePointer resource;
    ResourceEntry* next;
};

struct ResourceTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ResourceEntry* chainEnd;

    bool BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor(ResourceEntry* entries, uint32_t hash, const ResourceKey* const& key, ResourcePointer& result);
};

bool ResourceTable::BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor(ResourceEntry* apTable, uint32_t auiHashValue, const ResourceKey* const& aKey, ResourcePointer& aValue)
{
    ResourceEntry* found = 0;
    if (apTable)
    {
        size_t bucket = size_t(capacity - 1) & size_t(auiHashValue);
        ResourceEntry* entry = apTable + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }

    bool present = found != 0;
    if (present)
        aValue.Assign(found->resource.resource);
    return present;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor

// @f4 0x1427a1ca0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ByteCode {
// BSTScatterTableKernel<...>::GetAt<BSScript::ByteCode::Argument>  // src: PDB 1.10.155

struct Argument {
    char data[16];
};


struct ArgumentEntry {
    BSFixedString Key;          // 0x00
    Argument Value;   // 0x08
    ArgumentEntry* pNext;   // 0x18
};

struct ScatterTableKernel {
    char gap0;
    uint32_t uiSize;             // 0x04
    uint32_t uiFree;
    uint32_t uiLastFree;
    ArgumentEntry* pTerminator;  // 0x10
};

// BSScript::ByteCode::Argument::operator=  // src: PDB 1.10.155
void BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(Argument* destination, const Argument* source);

bool BSTScatterTableKernel_GetAt_ByteCode(ScatterTableKernel* table, const ArgumentEntry* apTable,
                   uint32_t auiHashValue, const BSFixedString* aKey,
                   Argument* aValue)
{
    const ArgumentEntry* found = nullptr;
    if (apTable != nullptr)
    {
        const ArgumentEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
        checkEntry:
            if (entry->Key.pData == aKey->pData)
                goto foundEntry;
            entry = entry->pNext;
            if (entry == nullptr)
                goto done;
            if (entry != table->pTerminator)
                goto checkEntry;
            goto done;
        foundEntry:
            found = entry;
        }
    }
done:

    const bool result = found != nullptr;
    if (result)
        BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(aValue, &found->Value);
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ByteCode

// @f4 0x1427a1d10  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor

// @f4 0x1427a1d80  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_3798780a {
struct Visitor {
    void* context;
};

struct Node {
    int BSTBTreePolicy_IterateNode_lambda_3798780a(Visitor* visitor);

    uint64_t keys[6];
    Node* children[7];
    uint32_t count;
};

int BSScriptLinkerProcessor_lambda_3798780a_operator_call(void* context, uint64_t* key);

int Node::BSTBTreePolicy_IterateNode_lambda_3798780a(Visitor* arFunctor)
{
    uint32_t n = count;
    if (n != 0) {
        int result;
        Node** it = children;
        uint64_t* key = keys;
        do {
            if (*it) {
                result = (*it)->BSTBTreePolicy_IterateNode_lambda_3798780a(arFunctor);
                if (result != 1)
                    return result;
            }
            result = BSScriptLinkerProcessor_lambda_3798780a_operator_call(arFunctor->context, key);
            if (result != 1)
                return result;
            ++it;
            ++key;
            --n;
        } while (n != 0);
        result = 1;
        if (*it)
            result = (*it)->BSTBTreePolicy_IterateNode_lambda_3798780a(arFunctor);
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_3798780a

// @f4 0x1427a1e10  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScrapHashMap_BSScript_IFunction_BSTScatterTableScrapAllocator {
struct BlockHeap;

// Returns a block to the heap it came from.
void ScrapHeap_Deallocate(BlockHeap* heap, void* block);
// Releases a pooled string reference.
void BSFixedString_dtor(void* string);

// One slot of the scatter table: a string key, its value and the chain link (null when the slot is free).
struct ScatterTableEntry
{
    void* key;                 // 00
    void* value;               // 08
    ScatterTableEntry* next;   // 10
};

typedef void (*ScatterTableEntryVisitor)(void* key, void** value);

// A hash table keyed by pooled strings whose slots live in a block heap.
struct StringScatterTable
{
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04
    uint32_t freeCount;          // 08
    uint32_t freeOffset;         // 0C
    ScatterTableEntry* eolPtr;   // 10
    BlockHeap* heap;             // 18
    ScatterTableEntry* entries;  // 20

    void BSTScatterTableBase_KillTable_BSTScrapHashMap_BSScript_IFunction_BSTScatterTableScrapAllocator(ScatterTableEntryVisitor visit, bool releaseMemory);
};

// Calls visit on every used slot, frees each key and optionally returns the slot block to the heap.
void StringScatterTable::BSTScatterTableBase_KillTable_BSTScrapHashMap_BSScript_IFunction_BSTScatterTableScrapAllocator(ScatterTableEntryVisitor aFunctor, bool abFreeMemory)
{
    ScatterTableEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                aFunctor(&entry->key, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(heap, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScrapHashMap_BSScript_IFunction_BSTScatterTableScrapAllocator

// @f4 0x1427a1eb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_IFunction {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// A shared object released by reference count.  src: reasoned name
struct IFunction
{
    virtual ~IFunction();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry
{
    BSFixedString key;              // 0x00
    IFunction* value;  // 0x08
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, IFunction** value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_BSScript_IFunction(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                    IFunction* object = entry->value;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_IFunction

// @f4 0x1427a1f80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PropertyTypeInfo {

void BSFixedString_dtor(BSFixedString* key);
void ScrapHeap_Deallocate(void* allocator, void* block);

// Releases one reference and deletes the object when it was the last.
inline void ReleaseRef(RefCountedObject* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
}

struct PropertyTypeInfo {
    BSFixedString name;
    BSFixedString path;
    char pad18[0x10];
    RefCountedObject* first;
    RefCountedObject* second;
    char pad38[8];
    BSFixedString extra;
};

// One slot of the scatter table: key, value, chain link (null = slot free).
struct ScatterEntry {
    BSFixedString key;
    PropertyTypeInfo value;
    ScatterEntry* next;
};

typedef void (*EntryVisitor)(BSFixedString* key, PropertyTypeInfo* value);

struct ScatterTable {
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;

    void BSTScatterTableBase_KillTable_PropertyTypeInfo(EntryVisitor visit, bool freeMemory);
};

// Visits and destroys every used slot, optionally frees the slot array, then marks all slots free.
void ScatterTable::BSTScatterTableBase_KillTable_PropertyTypeInfo(EntryVisitor aFunctor, bool abFreeMemory)
{
    ScatterEntry* entry = entries;
    if (entry) {
        unsigned int count = capacity;
        while (count) {
            --count;
            PropertyTypeInfo& value = entry->value;
            if (entry->next) {
                aFunctor(&entry->key, &value);
                entry->next = 0;
                BSFixedString_dtor(&value.extra);
                ReleaseRef(value.second);
                ReleaseRef(value.first);
                BSFixedString_dtor(&value.path);
                BSFixedString_dtor(&value.name);
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFree = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PropertyTypeInfo

// @f4 0x1427a2080  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TypeInfo {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_TypeInfo(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    aFunctor(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TypeInfo

// @f4 0x1427a2300  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScrapHashMap_BSScript_IFunction_BSContainer {
extern "C" void BSTScatterTableBase_dtor_BSTSmartPointer_IFunction(void* self);
extern "C" void ScrapHeap_Deallocate(void* a1, void* a2);
extern "C" void BSFixedString_dtor(void* self);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_BSTScrapHashMap_BSScript_IFunction_BSContainer(Cls* self, void* aFunctor, uint8_t abFreeMemory)
{
    Entry* rbx = static_cast<Entry*>(self->unk20);
    uint32_t r14d = 0;
    uint8_t r15b = abFreeMemory;
    if (rbx != nullptr) {
        uint32_t edi = self->unk04;
        if (edi != 0) {
            do {
                --edi;
                if (rbx->unk10 != nullptr) {
                    void* rbp = rbx->unk08;
                    if (rbp != nullptr) {
                        BSTScatterTableBase_dtor_BSTSmartPointer_IFunction(reinterpret_cast<uint8_t*>(rbp) + 8);
                        void* a1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbp) - 8);
                        ScrapHeap_Deallocate(a1, reinterpret_cast<uint8_t*>(rbp) - 8);
                    }
                    rbx->unk10 = nullptr;
                    BSFixedString_dtor(rbx);
                }
                rbx = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (edi != 0);
        }
        if (r15b != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = r14d;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14d;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScrapHashMap_BSScript_IFunction_BSContainer

// @f4 0x1427a23b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_1ab21519 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_1ab21519(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_1ab21519

// @f4 0x1427a2430  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_1b434c7e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_1b434c7e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_1b434c7e

// @f4 0x1427a24b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_216c63ee {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_216c63ee(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_216c63ee

// @f4 0x1427a2530  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_22821478 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_22821478(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_22821478

// @f4 0x1427a25b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_2d49c3f2 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_2d49c3f2(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_2d49c3f2

// @f4 0x1427a2630  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_45e5f2e4 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_45e5f2e4(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_45e5f2e4

// @f4 0x1427a26b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_4c8747d9 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_4c8747d9(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_4c8747d9

// @f4 0x1427a2730  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_4d412be8 {
struct ScriptErrorLogger;
struct ErrorDetails;


struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorDetails* details;
    FixedString message;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage*);
void BSFixedString_ctor(FixedString*);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ScriptErrorLogger*, CachedErrorMessage*, uint32_t severity);
void BSFixedString_dtor(FixedString*);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage*);

void BSScript_ErrorLogger_PostError_lambda_4d412be8(ScriptErrorLogger* logger, const ErrorDetails* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_vftable;
    error.details = aFunctorOrString;
    BSFixedString_ctor(&error.message);

    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &error, aSeverity);

    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_4d412be8

// @f4 0x1427a27b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_5fc1c900 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_5fc1c900(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_5fc1c900

// @f4 0x1427a2830  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_681e88a3 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_681e88a3(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_681e88a3

// @f4 0x1427a28b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_71dece70 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_71dece70(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_71dece70

// @f4 0x1427a2930  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_75b59144 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_75b59144(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_75b59144

// @f4 0x1427a29b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_86f5c463 {
// Pooled string handle held by a cached error message.
struct CachedString {
    const char* data;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda> (src: RTTI): the error text is
// produced on demand by the captured lambda and cached in the string.
struct CachedErrorMessageImpl {
    const void* const* vtable;
    const void* capture;
    CachedString message;
};

// CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007> vtable (src: RTTI)
extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageImpl* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl* object);
void BSFixedString_ctor(CachedString* string);
void BSFixedString_dtor(CachedString* string);

struct ErrorLogger {
    void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(CachedErrorMessageImpl* error, uint32_t severity);
    void BSScript_ErrorLogger_PostError_lambda_86f5c463(const void* capture, uint32_t severity);
};

// Builds a lazily formatted error message on the stack, logs it, then destroys it.
void ErrorLogger::BSScript_ErrorLogger_PostError_lambda_86f5c463(const void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable;
    error.capture = aFunctorOrString;
    BSFixedString_ctor(&error.message);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&error, aSeverity);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_86f5c463

// @f4 0x1427a2a30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_a2400bae {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_a2400bae(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_a2400bae

// @f4 0x1427a2ab0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_a7eab265 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_a7eab265(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_a7eab265

// @f4 0x1427a2b30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_af63e1f7 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_af63e1f7(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_af63e1f7

// @f4 0x1427a2bb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_aff48f6c {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_aff48f6c(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_aff48f6c

// @f4 0x1427a2c30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_ca150dd4 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_ca150dd4(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_ca150dd4

// @f4 0x1427a2cb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_ca49331d {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_ca49331d(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_ca49331d

// @f4 0x1427a2d30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_cd1bdde0 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_cd1bdde0(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_cd1bdde0

// @f4 0x1427a2db0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_d33580e7 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_d33580e7(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_d33580e7

// @f4 0x1427a2e30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_d95749bd {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_d95749bd(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_d95749bd

// @f4 0x1427a2eb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_dbe18e55 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_dbe18e55(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_dbe18e55

// @f4 0x1427a2f30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_e0106635 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_e0106635(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_e0106635

// @f4 0x1427a2fb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_e8d4e30e {
// BSScript::ErrorLogger::PostError<<lambda_e8d4e30e0e52d536051cc32bac3eeaca>>  // src: PDB 1.10.155
void BSScript_ErrorLogger_PostError_lambda_e8d4e30e();

extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_vftable[];

// BSScript::ICachedErrorMessage::ICachedErrorMessage  // src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_ctor(void* obj);
// BSFixedString::BSFixedString  // src: PDB 1.10.155
extern void BSFixedString_ctor(void* obj);
// BSScript::ErrorLogger::PostCachedError  // src: PDB 1.10.155
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* error, int severity);
// BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern void BSFixedString_dtor(void* obj);
// BSScript::ICachedErrorMessage::~ICachedErrorMessage  // src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_dtor(void* obj);

// Lambda captured by LinkerProcessor::AddFunction  // src: PDB 1.10.155
struct AddFunctionFunctor
{
    const BSFixedString* sname;
    const BSFixedString* sstateName;
    void* arObjectTypeInfo;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda>  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const unsigned char* vftable;
    const AddFunctionFunctor* functor;
    BSFixedString cachedValue;
};

void BSScript_ErrorLogger_PostError_lambda_e8d4e30e(void* self, const AddFunctionFunctor* aFunctorOrString, int aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.functor = aFunctorOrString;
    error.vftable = BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_vftable;
    BSFixedString_ctor(&error.cachedValue);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, &error, aSeverity);
    BSFixedString_dtor(&error.cachedValue);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_e8d4e30e

// @f4 0x1427a3030  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_edce4f99 {
struct ScriptLogger;

struct CachedErrorMessage
{
    const void* vtable;
    const char* messageText;
    FixedString cachedText;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSFixedString_ctor(FixedString* string);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ScriptLogger* logger, CachedErrorMessage* message, uint32_t severity);
void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);

void BSScript_ErrorLogger_PostError_lambda_edce4f99(ScriptLogger* logger, const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.messageText = aFunctorOrString;
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_vftable;
    BSFixedString_ctor(&message.cachedText);

    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);

    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_edce4f99

// @f4 0x1427a30b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_f5d7b5b7 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_f5d7b5b7(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_f5d7b5b7

// @f4 0x1427a3130  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BSFixedString_lambda_02c80cdd_BSScrapArrayAllocator {
uint32_t ArrayPartitionRecursive_lambda_02c80cdd(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_lambda_02c80cdd(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BSFixedString_lambda_02c80cdd_BSScrapArrayAllocator(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_lambda_02c80cdd(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_lambda_02c80cdd(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_lambda_02c80cdd(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BSFixedString_lambda_02c80cdd_BSScrapArrayAllocator

// @f4 0x1427a31b0  bscore/bstbtree.h:666
namespace ns_BSTBTreePolicy_RemoveEntry_BSFixedString_BSTScrapSet {
template <class T>
class BSTScrapSet {
public:
	struct Entry {
		T Key;
	};
};


template <class Key, class Value, class EntryT, class Alloc, int Size, int Unk>
class BSTBTreePolicy : public Alloc {
public:
	struct Node {
		EntryT Entries[6];
		Node* pNodes[7];
		unsigned int uiUsedEntries;
	};

	struct NoOpFunctor {};

private:
	template <class F>
	bool RemoveEntry(Node*& arpNode, const Key& arKey, F& arFunctor);
	template <class F>
	bool RemoveEntry(Node* apNode, unsigned int& auiHeightModified, const Key& arKey, F& arFunctor);

public:
	void FreeNode(Node* apNode)
	{
		apNode->pNodes[0] = pAvailNodes;
		apNode->uiUsedEntries = 0;
		pAvailNodes = apNode;
	}

	unsigned int uiActiveEntry;
	unsigned int uiAllocatedSize;
	Node* pRoot;
	Node* pAvailNodes;
};

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;

// src: PC_PDB_2019 0x1427a31b0
template <>
template <>
bool ScrapSetPolicy::RemoveEntry<ScrapSetPolicy::NoOpFunctor>(Node*& arpNode, const BSFixedString& arKey, NoOpFunctor& arFunctor)
{
	Node* pNode = arpNode;
	unsigned int uiheightModified = 0;
	bool bResult = RemoveEntry(pNode, uiheightModified, arKey, arFunctor);
	if (uiheightModified && pNode->uiUsedEntries == 0) {
		Node* pChild = pNode->pNodes[0];
		if (pChild) {
			arpNode = pChild;
			FreeNode(pNode);
		}
	}
	uiActiveEntry -= bResult;
	return bResult;
}
}   // namespace ns_BSTBTreePolicy_RemoveEntry_BSFixedString_BSTScrapSet

// @f4 0x1427a33b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSTScrapHashMap_IFunction(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_IFunction(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_IFunction(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSTScrapHashMap_IFunction(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSTScrapHashMap_IFunction(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor

// @f4 0x1427a3520  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2 {
struct FixedStr {
    const void* pData;
};

extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);

struct RefObj {
    virtual ~RefObj();
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline void InitFrom(const SmartPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr& o) {
        RefObj* old = ptr;
        RefObj* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" void BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_IFunction(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_IFunction(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1427a3520
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value.Assign(*aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_IFunction(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_IFunction(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_IFunction(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2

// @f4 0x1427a36d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_3 {
struct FixedStr {
    const void* pData;
};

extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);

struct RefObj {
    virtual ~RefObj();
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline void InitFrom(const SmartPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr& o) {
        RefObj* old = ptr;
        RefObj* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptLinkerProcessor(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1427a36d0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value.Assign(*aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptLinkerProcessor(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptLinkerProcessor(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_3

// @f4 0x1427a3880  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor {
struct PropertyTypeInfo { uint64_t unk00[8]; };
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSScript_PropertyTypeInfo_ctor_BSScriptObjectTypeInfo(PropertyTypeInfo* dst, const PropertyTypeInfo* src);
void BSScript_PropertyTypeInfo_operator_assign(PropertyTypeInfo* dst, const PropertyTypeInfo* src);
}
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_PropertyTypeInfo(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const PropertyTypeInfo* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PropertyTypeInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    PropertyTypeInfo value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const PropertyTypeInfo& newValue) {
        BSFixedString_ctor_2(&key, &newKey); BSScript_PropertyTypeInfo_ctor_BSScriptObjectTypeInfo(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const PropertyTypeInfo* value);
};

// src: PC_PDB_2019 0x1427a3880
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const PropertyTypeInfo* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    BSScript_PropertyTypeInfo_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PropertyTypeInfo(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_PropertyTypeInfo(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_PropertyTypeInfo(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor

// @f4 0x1427a39f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2 {
struct BSFixedString;
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);
struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
};
struct TypeInfo {
    uint64_t raw;
    TypeInfo() : raw(0) {}
    TypeInfo(const TypeInfo& o) : raw(o.raw) {}
};
struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_TypeInfo(ScatterEntry* dst, ScatterEntry* next, const BSFixedString* key, const TypeInfo* value);
struct ScatterEntry {
    BSFixedString key;
    TypeInfo value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const BSFixedString& newKey, const TypeInfo& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};
struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TypeInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);
struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, const TypeInfo* value);
};
// src: PC_PDB_2019 0x1427a39f0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const TypeInfo* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TypeInfo(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_TypeInfo(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_TypeInfo(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2

// @f4 0x1427a3b60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor {
void BSTScatterTableBase_Rehash_BSTScrapHashMap_IFunction(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSTScrapHashMap_IFunction(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor

// @f4 0x1427a3bf0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_2 {
void BSTScatterTableBase_Rehash_BSScript_IFunction(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSScript_IFunction(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_2

// @f4 0x1427a3c80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_3 {
void BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_3(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_3(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_3

// @f4 0x1427a3d10  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor {
void BSTScatterTableBase_Rehash_PropertyTypeInfo(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_PropertyTypeInfo(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor

// @f4 0x1427a3da0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2 {
void BSTScatterTableBase_Rehash_TypeInfo(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TypeInfo(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2

// @f4 0x1427a3e30  VC/xrefwrap:431
namespace ns_std_Callable_obj_lambda_193429bc_0_ApplyX_BSFixedString {
void BSScriptLinkerProcessor_lambda_193429bc_operator_call(void*, void*);

void* std_Callable_obj_lambda_193429bc_0_ApplyX_BSFixedString(void* apArg1, void* apArg2)
{
    BSScriptLinkerProcessor_lambda_193429bc_operator_call(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_std_Callable_obj_lambda_193429bc_0_ApplyX_BSFixedString

// @f4 0x1427a3e50  VC/xrefwrap:431
namespace ns_std_Callable_obj_lambda_42508bb0_0_ApplyX_BSFixedString {
void BSScriptLinkerProcessor_lambda_42508bb0_operator_call(void*, void*);

void* std_Callable_obj_lambda_42508bb0_0_ApplyX_BSFixedString(void* apArg1, void* apArg2)
{
    BSScriptLinkerProcessor_lambda_42508bb0_operator_call(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_std_Callable_obj_lambda_42508bb0_0_ApplyX_BSFixedString

// @f4 0x1427a4250  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_ctor {
struct ArraySize {
    uint32_t count;
    ArraySize* BSTArrayBase_ctor();
};

struct BufferStorage {
    void* heap;
    void* buffer;
    uint32_t capacity;
};

struct BufferArray : BufferStorage {
    ArraySize size;
    BufferArray* BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_ctor();
};

BufferArray* BufferArray::BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_ctor() {
    heap = 0;
    buffer = 0;
    capacity = 0;
    size.BSTArrayBase_ctor();
    return this;
}
}   // namespace ns_BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_ctor

// @f4 0x1427a4280  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_ctor

// @f4 0x1427a42b0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSScript_UnlinkedTypes_StructOrderInfo_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_BSScript_UnlinkedTypes_StructOrderInfo_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_BSScript_UnlinkedTypes_StructOrderInfo_ctor

// @f4 0x1427a42e0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_PropertyGroupInfo {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_ctor_PropertyGroupInfo(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_ctor_PropertyGroupInfo

// @f4 0x1427a4310  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_FunctionDebugInfo {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_FunctionDebugInfo(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_FunctionDebugInfo

// @f4 0x1427a4340  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_UnlinkedTypes_PropertyGroupInfo {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_UnlinkedTypes_PropertyGroupInfo(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_UnlinkedTypes_PropertyGroupInfo

// @f4 0x1427a4370  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_StructOrderInfo {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_StructOrderInfo(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_StructOrderInfo

// @f4 0x1427a43a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_ctor

// @f4 0x1427a43c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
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

    Holder* BSTArray_ctor_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSTArray_ctor_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1427a43f0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_unsigned_char_ctor {
extern const char BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BSFixedString_unsigned_char_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_unsigned_char_ctor

// @f4 0x1427a4450  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_UnlinkedTypes_ObjStruct {
extern const char BSTScatterTableKernel_deadbeef_ObjStruct[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_BSScript_UnlinkedTypes_ObjStruct(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_ObjStruct;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_UnlinkedTypes_ObjStruct

// @f4 0x1427a44b0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_UnlinkedTypes_Property {
extern const char BSTScatterTableKernel_deadbeef_Property[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_BSScript_UnlinkedTypes_Property(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_Property;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_UnlinkedTypes_Property

// @f4 0x1427a4510  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_BSTScrapHashMap_BSScript_UnlinkedTypes_Function {
extern const char BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_BSTScrapHashMap_BSScript_UnlinkedTypes_Function(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSTScrapHashMap_BSScript_UnlinkedTypes_Function

// @f4 0x1427a4570  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_BSTScrapHashMap_IFunction {
extern const char BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_BSTScrapHashMap_IFunction(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSTScrapHashMap_IFunction

// @f4 0x1427a45d0  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_BSTSmartPointer_IFunction_BSTSmartPointerIntrusiveRefCount_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSTSmartPointer_IFunction_BSTSmartPointerIntrusiveRefCount_uint(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSTSmartPointer_IFunction_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x1427a45f0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_BSTSmartPointer_BSScript_IFunction_BSTSmartPointerIntrusiveRefCount {
extern const char BSTScatterTableKernel_deadbeef_BSScript_IFunction[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_BSTSmartPointer_BSScript_IFunction_BSTSmartPointerIntrusiveRefCount(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSScript_IFunction;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSTSmartPointer_BSScript_IFunction_BSTSmartPointerIntrusiveRefCount

// @f4 0x1427a4650  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_PropertyTypeInfo_ctor {
extern const char BSTScatterTableKernel_deadbeef_PropertyTypeInfo[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BSFixedString_BSScript_PropertyTypeInfo_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_PropertyTypeInfo;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_PropertyTypeInfo_ctor

// @f4 0x1427a46b0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_TypeInfo_ctor {
extern const char BSTScatterTableKernel_deadbeef_TypeInfo[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BSFixedString_BSScript_TypeInfo_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_TypeInfo;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_TypeInfo_ctor

// @f4 0x1427a4710  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_uchar {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSFixedString_uchar(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_uchar

// @f4 0x1427a4770  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptLinkerProcessor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ObjStruct;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptLinkerProcessor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ObjStruct;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptLinkerProcessor

// @f4 0x1427a47d0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptLinkerProcessor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_Property;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptLinkerProcessor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_Property;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptLinkerProcessor

// @f4 0x1427a4830  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptLinkerProcessor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptLinkerProcessor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptLinkerProcessor

// @f4 0x1427a4890  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSTScrapHashMap_IFunction {
// Constructs a handle that references a lazily initialized global manager.
// src: reasoned name (from the global-manager init/getter pattern)
extern "C" void MemoryManager_UpdateInitState(void* memory, void* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction[];

struct HandleObj {
    uint64_t f00;
    uint32_t f08;
    uint32_t f0c;
    uint32_t f10;
    uint32_t f14;
    void*    f18;
    // The manager pointer and its reserved word are read by other threads,
    // so they are kept as synchronised, ordered stores.
    void* volatile f20;
    uint64_t volatile f28;
};

HandleObj* TrackedHandleInit(HandleObj* self)
{
    self->f18 = &BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction;
    self->f0c = 0;
    self->f10 = 0;
    self->f14 = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    self->f20 = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    self->f28 = 0;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSTScrapHashMap_IFunction

// @f4 0x1427a48f0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor {
void BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(void*);

void* BSTHashMapBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor

// @f4 0x1427a4910  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor_2 {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSScript_IFunction;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor_2(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSScript_IFunction;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor_2

// @f4 0x1427a4970  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_PropertyTypeInfo {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_PropertyTypeInfo;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_PropertyTypeInfo(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_PropertyTypeInfo;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_PropertyTypeInfo

// @f4 0x1427a49d0  bscore/bsthashmap.h:151
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_TypeInfo;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_TypeInfo(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_TypeInfo;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}

// @f4 0x1427a4a30  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_uchar {
struct MemoryManager;
struct ScrapHeap;
struct ScratchEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const ScratchEntry BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScrapHeap* heap;
    ScratchEntry* entries;

    explicit ScratchStorage(ScrapHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ScratchEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTScatterTableBase_ctor_BSFixedString_uchar();
};

ScratchScatterTable* ScratchScatterTable::BSTScatterTableBase_ctor_BSFixedString_uchar()
{
    chainEnd = &BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer));
    return this;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_uchar

// @f4 0x1427a4a90  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptLinkerProcessor {
extern const char BSTScatterTableKernel_deadbeef_ObjStruct[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptLinkerProcessor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_ObjStruct;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptLinkerProcessor

// @f4 0x1427a4af0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptLinkerProcessor {
extern const char BSTScatterTableKernel_deadbeef_Property[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptLinkerProcessor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_Property;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptLinkerProcessor

// @f4 0x1427a4b50  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptLinkerProcessor {
extern const char BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptLinkerProcessor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptLinkerProcessor

// @f4 0x1427a4bb0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSTScrapHashMap_IFunction {
extern const char BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSTScrapHashMap_IFunction(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSTScrapHashMap_IFunction

// @f4 0x1427a4c10  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor {
// Scatter-table layout from the game's debug information.
struct ScatterEntry
{
    unsigned char keyAndValue[0x10];
    ScatterEntry *pNext;
};

struct ScatterTable
{
    unsigned char reserved;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void *pTerminator;
    void *pThreadScrapHeap;
    ScatterEntry *pTable;

    ScatterTable *BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(unsigned int auiSize);
};

extern unsigned char BSTScatterTableKernel_deadbeef_BSScript_IFunction[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(const void *manager, const unsigned int *fence);
extern void *MemoryManager_GetThreadScrapHeap(const void *manager);
extern void *ScrapHeap_Allocate(void *heap, size_t byteCount, unsigned int alignment);

// Scatter-table constructor (BSTScatterTableBase)  // src: PDB 1.10.155
ScatterTable *ScatterTable::BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(unsigned int auiSize)
{
    ScatterTable *const result = this;
    unsigned int count;
    unsigned int capacity;
    if (auiSize != 0)
    {
        capacity = 1;
        for (int i = 31; capacity < auiSize; capacity *= 2)
        {
            if (i-- == 0)
                break;
        }
    }
    else
    {
        capacity = 0;
    }

    uiSize = capacity;
    uiFree = capacity;
    pTerminator = BSTScatterTableKernel_deadbeef_BSScript_IFunction;
    uiLastFree = capacity;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void *heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    pThreadScrapHeap = heap;

    ScatterEntry *entries;
    if (auiSize != 0)
        entries = (ScatterEntry *)ScrapHeap_Allocate(heap, (size_t)uiSize * 24, 0x10);
    else
        entries = nullptr;
    pTable = entries;

    if (auiSize != 0 && entries != nullptr)
    {
        count = uiSize;
        ScatterEntry **next = count != 0 ? &entries->pNext : nullptr;
        while (count--)
        {
            *next = nullptr;
            next += 3;
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor

// @f4 0x1427a4d00  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor_2 {
extern const char BSTScatterTableKernel_deadbeef_BSScript_IFunction[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor_2(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSScript_IFunction;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor_2

// @f4 0x1427a4d60  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_PropertyTypeInfo {
extern const char BSTScatterTableKernel_deadbeef_PropertyTypeInfo[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_PropertyTypeInfo(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_PropertyTypeInfo;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_PropertyTypeInfo

// @f4 0x1427a4dc0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_TypeInfo {
extern const char BSTScatterTableKernel_deadbeef_TypeInfo[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_TypeInfo(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_TypeInfo;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_TypeInfo

// @f4 0x1427a4e20  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSTScrapHashMap_IFunction {

struct EntryValue;
struct NamedEntry
{
    FixedString name;
    EntryValue* value;

    NamedEntry* BSTScatterTableDefaultKVStorage_ctor_BSTScrapHashMap_IFunction(const FixedString& sourceName, EntryValue* const& sourceValue);
};

void BSFixedString_ctor_2(FixedString* destination, const FixedString& source);

NamedEntry* NamedEntry::BSTScatterTableDefaultKVStorage_ctor_BSTScrapHashMap_IFunction(const FixedString& aKey, EntryValue* const& aValue)
{
    BSFixedString_ctor_2(&name, aKey);
    value = aValue;
    return this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSTScrapHashMap_IFunction

// @f4 0x1427a4e50  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScript_IFunction {

struct SmartPointer {
	RefCountedObject* pPtr;
};

struct KVStorage {
	BSFixedString Key;
	SmartPointer Value;
};

extern "C" void BSFixedString_ctor_2(BSFixedString* thisPtr, const BSFixedString* key);

// src: PDB 1.10.155  BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage
KVStorage* BSTScatterTableDefaultKVStorage_ctor_BSScript_IFunction(KVStorage* thisPtr, const BSFixedString* aKey, const SmartPointer* aValue)
{
	BSFixedString_ctor_2(&thisPtr->Key, aKey);
	thisPtr->Value.pPtr = aValue->pPtr;
	if (aValue->pPtr != nullptr)
		_InterlockedIncrement(&aValue->pPtr->refCount);
	return thisPtr;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScript_IFunction

// @f4 0x1427a4e90  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_PropertyTypeInfo {
struct Object {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor_2(Object* object);
void BSScript_PropertyTypeInfo_ctor_BSScriptObjectTypeInfo(void* value, void* source);

// Constructs the object (BSFixedString_ctor_2) with its value at +8 built from the source.
Object* BSTScatterTableDefaultKVStorage_ctor_PropertyTypeInfo(Object* object, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(object);
    BSScript_PropertyTypeInfo_ctor_BSScriptObjectTypeInfo(object->value, aValue);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_PropertyTypeInfo

// @f4 0x1427a4ec0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_TypeInfo_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_TypeInfo_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_TypeInfo_ctor

// @f4 0x1427a4ef0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSTScrapHashMap_IFunction {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSTScrapHashMap_IFunction(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSTScrapHashMap_IFunction(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSTScrapHashMap_IFunction

// @f4 0x1427a4f30  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_IFunction_BSTSmartPointerIntrusiveRefCount {
void BSFixedString_ctor_2(FixedString* string, const FixedString* source);


// Smart pointer holding one reference.
struct RefPtr
{
    RefCounted* object;

    void CopyFrom(const RefPtr& other)
    {
        object = other.object;
        if (other.object)
            _InterlockedIncrement(&other.object->refCount);
    }
};

// A named binding of an object to an owner.
struct NamedBinding
{
    FixedString name;  // 0x00
    RefPtr object;     // 0x08
    void* owner;       // 0x10

    NamedBinding* BSTScatterTableEntry_ctor_IFunction_BSTSmartPointerIntrusiveRefCount(void* owner, const FixedString& name, const RefPtr& object);
};

// Constructs the binding from its name, object and owner.
NamedBinding* NamedBinding::BSTScatterTableEntry_ctor_IFunction_BSTSmartPointerIntrusiveRefCount(void* apNext, const FixedString& aKey, const RefPtr& aValue)
{
    BSFixedString_ctor_2(&name, &aKey);
    object.CopyFrom(aValue);
    owner = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_IFunction_BSTSmartPointerIntrusiveRefCount

// @f4 0x1427a4f80  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_PropertyTypeInfo {
extern "C" void BSFixedString_ctor_2(void* self, void* a);
extern "C" void BSScript_PropertyTypeInfo_ctor_BSScriptObjectTypeInfo(void* self, const void* other);

struct Cls {
    uint8_t unk00[8];
    uint8_t record[0x40];
    void* field48;
};

extern "C" Cls* BSTScatterTableEntry_ctor_PropertyTypeInfo(Cls* self, void* apNext, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(self, aKey);
    BSScript_PropertyTypeInfo_ctor_BSScriptObjectTypeInfo(self->record, aValue);
    self->field48 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_PropertyTypeInfo

// @f4 0x1427a4fd0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_TypeInfo {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_TypeInfo(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_TypeInfo(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_TypeInfo

// @f4 0x1427a5160  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_uchar {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_uchar(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_uchar

// @f4 0x1427a51a0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSTScrapHashMap_IFunction {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSTScrapHashMap_IFunction(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSTScrapHashMap_IFunction

// @f4 0x1427a51e0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSTSmartPointer_IFunction {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSTSmartPointer_IFunction(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSTSmartPointer_IFunction

// @f4 0x1427a5220  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_PropertyTypeInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_PropertyTypeInfo(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_PropertyTypeInfo

// @f4 0x1427a5260  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_TypeInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_TypeInfo(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_TypeInfo

// @f4 0x1427a52a0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_unsigned_char_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_unsigned_char_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_unsigned_char_ctor

// @f4 0x1427a5300  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_ctor_BSScriptLinkerProcessor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ObjStruct;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_ctor_BSScriptLinkerProcessor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ObjStruct;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_ctor_BSScriptLinkerProcessor

// @f4 0x1427a5360  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Property_ctor_BSScriptLinkerProcessor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_Property;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Property_ctor_BSScriptLinkerProcessor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_Property;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Property_ctor_BSScriptLinkerProcessor

// @f4 0x1427a53c0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_ctor_BSFixedString_UnlinkedTypes_Function {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor_BSFixedString_UnlinkedTypes_Function(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_ctor_BSFixedString_UnlinkedTypes_Function

// @f4 0x1427a5420  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor

// @f4 0x1427a5480  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_ctor_IFunction_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(void*);

void* BSTScrapHashMap_ctor_IFunction_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_IFunction_uint

// @f4 0x1427a54a0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor_2 {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSScript_IFunction;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor_2(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSScript_IFunction;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor_2

// @f4 0x1427a5500  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_PropertyTypeInfo_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_PropertyTypeInfo;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_PropertyTypeInfo_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_PropertyTypeInfo;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_PropertyTypeInfo_ctor

// @f4 0x1427a5560  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_TypeInfo_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_TypeInfo;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_TypeInfo_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_TypeInfo;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_TypeInfo_ctor

// @f4 0x1427a5630  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_ctor

// @f4 0x1427a5670  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_ctor

// @f4 0x1427a56b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_ctor

// @f4 0x1427a56f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_ctor

// @f4 0x1427a5730  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_ctor

// @f4 0x1427a5770  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_ctor

// @f4 0x1427a57b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_ctor

// @f4 0x1427a57f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_ctor

// @f4 0x1427a5830  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_ctor

// @f4 0x1427a5870  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_ctor

// @f4 0x1427a58b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_ctor

// @f4 0x1427a58f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_ctor

// @f4 0x1427a5930  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_ctor

// @f4 0x1427a5970  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_ctor

// @f4 0x1427a59b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_ctor

// @f4 0x1427a59f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_ctor

// @f4 0x1427a5a30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_ctor

// @f4 0x1427a5a70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_ctor

// @f4 0x1427a5ab0  bsscript/BSScriptErrorLogger.h:159
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}

// @f4 0x1427a5af0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_ctor

// @f4 0x1427a5b30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_ctor

// @f4 0x1427a5b70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_ctor

// @f4 0x1427a5bb0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_ctor

// @f4 0x1427a5bf0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_ctor

// @f4 0x1427a5c30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_ctor

// @f4 0x1427a5c70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_ctor

// @f4 0x1427a5cb0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_ctor

// @f4 0x1427a5df0  bsscript/BSScriptUnlinkedTypes.h:500
namespace ns_BSScript_UnlinkedTypes_DebugInfo_ctor {
// Initialises one array base object.  src: reasoned name (BSTArrayBase
// constructor at 0x141b10d00)
extern "C" void BSTArrayBase_ctor(void* arrayBase);

// The first array holder of the object.  src: reasoned name
struct FirstHolder
{
    uint64_t field00;   // 0x00
    void* data;         // 0x08
    void* field10;      // 0x10
    uint32_t capacity;  // 0x18
};

// The other array holders: a base object and three fields after it.
// src: reasoned name
struct ArrayHolder
{
    uint32_t size;      // 0x00
    uint32_t pad04;     // 0x04
    void* data;         // 0x08
    void* field10;      // 0x10
    uint32_t capacity;  // 0x18
    uint32_t pad1c;     // 0x1c
};

// The object holding the four arrays.  src: reasoned name
struct DebugInfo
{
    FirstHolder first;    // 0x00
    ArrayHolder second;   // 0x20
    ArrayHolder third;    // 0x40
    ArrayHolder fourth;   // 0x60
};

// Builds the empty arrays.  src: reasoned name
DebugInfo* BSScript_UnlinkedTypes_DebugInfo_ctor(DebugInfo* self)
{
    self->first.field00 = 0;
    self->first.data = 0;
    self->first.field10 = 0;
    self->first.capacity = 0;

    BSTArrayBase_ctor(&self->second);
    self->second.data = 0;
    self->second.field10 = 0;
    self->second.capacity = 0;

    BSTArrayBase_ctor(&self->third);
    self->third.data = 0;
    self->third.field10 = 0;
    self->third.capacity = 0;

    BSTArrayBase_ctor(&self->fourth);

    return self;
}
}   // namespace ns_BSScript_UnlinkedTypes_DebugInfo_ctor

// @f4 0x1427a5e60  bsscript/BSScriptLinkerProcessor.h:60
namespace ns_BSScript_Internal_LinkedType_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase *);

struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
static ScrapHeap *currentHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap();
}
struct FixedString {
  const char *text;
  void BSFixedString_ctor();
  FixedString() { BSFixedString_ctor(); }
};
struct Storage {
  ScrapHeap *heap;
  void *entries;
  Storage() {}
  explicit Storage(ScrapHeap *h) : heap(h), entries(0) {}
};
struct ScrapTable {
  void *policyState;
  unsigned policy, capacity, available, lastFree;
  const unsigned *sentinel;
  Storage storage;
  ScrapTable(const unsigned &end)
      : capacity(0), available(0), lastFree(0), sentinel(&end) {
    storage = Storage(currentHeap());
  }
};
extern unsigned BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator, BSTScatterTableKernel_deadbeef_TypeInfo, BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator, BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator;
extern unsigned BSTScatterTableKernel_deadbeef_PropertyTypeInfo, BSTScatterTableKernel_deadbeef_BSScript_IFunction, BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction, BSTScatterTableKernel_deadbeef_Variable;
struct ArrayCount : BSTArrayBase {
  ArrayCount() { BSTArrayBase_ctor(this); }
};
struct ScriptLinkState {
  FixedString name;
  void *owner;
  ScrapTable nameTable;
  FixedString scope;
  ScrapTable scopeTable;
  ScrapTable types;
  ScrapTable variables;
  ScrapTable resolvedTypes;
  ScrapTable functions;
  ScrapTable expressions;
  ScrapTable statements;
  ScrapTable symbols;
  void *context;
  void *buffer;
  unsigned capacity;
  unsigned allocatorPadding;
  ArrayCount array;
  FixedString source;
  ScrapTable sourceTable;
  unsigned line;
  unsigned short flags;
  ScriptLinkState();
};
// src: reasoned from the script linker call chain and its scrap tables
ScriptLinkState::ScriptLinkState()
    : owner(0), nameTable(BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator), scopeTable(BSTScatterTableKernel_deadbeef_TypeInfo),
      types(BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator), variables(BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator),
      resolvedTypes(BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator), functions(BSTScatterTableKernel_deadbeef_PropertyTypeInfo),
      expressions(BSTScatterTableKernel_deadbeef_BSScript_IFunction), statements(BSTScatterTableKernel_deadbeef_BSScript_IFunction),
      symbols(BSTScatterTableKernel_deadbeef_BSTScrapHashMap_IFunction), context(0), buffer(0), capacity(0),
      sourceTable(BSTScatterTableKernel_deadbeef_Variable), line(0), flags(0) {}
}   // namespace ns_BSScript_Internal_LinkedType_ctor

// @f4 0x1427a61d0  bsscript/BSScriptUnlinkedTypes.h:520
namespace ns_BSScript_UnlinkedTypes_Object_ctor {
extern unsigned char BSTScatterTableKernel_deadbeef_ObjVariable[];
extern unsigned char BSTScatterTableKernel_deadbeef_ByteCode[];
extern unsigned char BSTScatterTableKernel_deadbeef_Property[];
extern unsigned char BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function[];
extern unsigned char BSTScatterTableKernel_deadbeef_ObjStruct[];
extern unsigned char BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function[];
extern unsigned char BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSFixedString_QEmptyString_empty[];
extern int BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
void atexit_BSFixedString_QEmptyString_empty(void);

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
void BSFixedString_ctor(void*);
void BSFixedString_ctor_char(void*, const char*);
void BSFixedString_ctor_2(void*, void*);

static inline void* GetScrapHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
}

struct ScrapArray
{
    uint64_t m0;
    uint64_t m8;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;

    void Init()
    {
        m0 = 0;
        m8 = 0;
        m10 = 0;
        BSTArrayBase_ctor(&m18);
    }
};

struct DebugInfo
{
    uint64_t m0;
    ScrapArray a1;
    ScrapArray a2;
    ScrapArray a3;

    void Init()
    {
        m0 = 0;
        a1.Init();
        a2.Init();
        a3.Init();
    }
};

struct ScrapHashMap
{
    uint32_t m0;
    uint32_t m4;
    uint32_t m8;
    uint32_t mc;
    uint32_t m10;
    uint32_t m14;
    void* m18;
    void* volatile m20;
    void* volatile m28;

    void Init(void* sentinel)
    {
        mc = 0;
        m10 = 0;
        m14 = 0;
        m18 = sentinel;
        m20 = GetScrapHeap();
        m28 = 0;
    }
};

struct Object
{
    void* sSourceFilename;
    uint64_t CompilationTime;
    void* sUsername;
    void* sComputerName;
    uint8_t bHasDebugInfo;
    uint8_t pad21[7];
    DebugInfo ObjDebugInfo;
    ScrapHashMap UserFlagInfo;
    void* sName;
    void* sParentClass;
    void* sDocString;
    uint8_t bConst;
    uint8_t pad_d9[3];
    uint32_t uiUserFlags;
    ScrapHashMap Variables;
    ScrapHashMap Properties;
    ScrapHashMap StaticFunctions;
    ScrapHashMap ChildStructs;
    ScrapHashMap EmptyState;
    ScrapHashMap States;
    uint32_t uiTotalStateFunctions;
    uint32_t pad204;
    ScrapHashMap InitialValues;
    void* sAutoState;
};

Object* BSScript_UnlinkedTypes_Object_ctor(Object* apArg1)
{
    BSFixedString_ctor(&apArg1->sSourceFilename);
    apArg1->CompilationTime = 0;
    BSFixedString_ctor(&apArg1->sUsername);
    BSFixedString_ctor(&apArg1->sComputerName);
    apArg1->bHasDebugInfo = 0;
    apArg1->ObjDebugInfo.Init();
    apArg1->UserFlagInfo.Init(BSTScatterTableKernel_deadbeef_uchar_BSTScatterTableScrapAllocator);
    BSFixedString_ctor(&apArg1->sName);
    BSFixedString_ctor(&apArg1->sParentClass);
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_ctor_2(&apArg1->sDocString, BSFixedString_QEmptyString_empty);
    apArg1->bConst = 0;
    apArg1->uiUserFlags = 0;
    apArg1->Variables.Init(BSTScatterTableKernel_deadbeef_ObjVariable);
    apArg1->Properties.Init(BSTScatterTableKernel_deadbeef_Property);
    apArg1->StaticFunctions.Init(BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function);
    apArg1->ChildStructs.Init(BSTScatterTableKernel_deadbeef_ObjStruct);
    apArg1->EmptyState.Init(BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function);
    apArg1->States.Init(BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function);
    apArg1->uiTotalStateFunctions = 0;
    apArg1->InitialValues.Init(BSTScatterTableKernel_deadbeef_ByteCode);
    BSFixedString_ctor(&apArg1->sAutoState);
    return apArg1;
}
}   // namespace ns_BSScript_UnlinkedTypes_Object_ctor

// @f4 0x1427a6560  bsscript/BSScriptPropertyTypeInfo.h:69
namespace ns_BSScript_PropertyTypeInfo_ctor_BSFixedString {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer<T, RefPolicy>& operator=(const BSTSmartPointer<T, RefPolicy>& rhs) {
        T* oldPtr = pPtr;
        T* newPtr = rhs.pPtr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
            }
            pPtr = newPtr;
            if (oldPtr && _InterlockedDecrement(reinterpret_cast<long*>(&oldPtr->refCount)) == 0) {
                delete oldPtr;
            }
        }
        return *this;
    }
};

namespace BSScript {

class IFunction {
public:
    virtual ~IFunction();
    uint32_t refCount;
};

class TypeInfo {
public:
    uint64_t uData;

    TypeInfo(const TypeInfo& other) : uData(other.uData) {}
};

class PropertyTypeInfo {
public:
    enum Permissions {
        kNone = 0,
        kReadOnly = 1,
        kWriteOnly = 2,
        kReadWrite = 3
    };

    BSFixedString sParentObjName;
    BSFixedString sPropertyName;
    TypeInfo kType;
    Permissions ePermissions;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
    uint32_t uiAutoVarIndex;
    uint32_t uiUserFlags;
    BSFixedString sDocString;

    PropertyTypeInfo(
        const BSFixedString& asParentObjName,
        const BSFixedString& asPropertyName,
        TypeInfo akType,
        Permissions aePermissions,
        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& akGetFunc,
        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& akSetFunc,
        unsigned int auiAutoVarIndex,
        unsigned int auiUserFlags,
        const BSFixedString& asDocString);
};

// src: PC_PDB_2019 0x1427a6560
PropertyTypeInfo::PropertyTypeInfo(
    const BSFixedString& asParentObjName,
    const BSFixedString& asPropertyName,
    TypeInfo akType,
    Permissions aePermissions,
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& akGetFunc,
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& akSetFunc,
    unsigned int auiAutoVarIndex,
    unsigned int auiUserFlags,
    const BSFixedString& asDocString)
    : sParentObjName(asParentObjName)
    , sPropertyName(asPropertyName)
    , kType(akType)
    , ePermissions(aePermissions)
    , kGetFunction()
    , kSetFunction()
    , uiAutoVarIndex(auiAutoVarIndex)
    , uiUserFlags(auiUserFlags)
    , sDocString(asDocString)
{
    if ((ePermissions == kReadOnly || ePermissions == kReadWrite) && uiAutoVarIndex == 0xFFFFFFFFu) {
        kGetFunction = akGetFunc;
    }
    if ((ePermissions == kWriteOnly || ePermissions == kReadWrite) && uiAutoVarIndex == 0xFFFFFFFFu) {
        kSetFunction = akSetFunc;
    }
}

} // namespace BSScript
}   // namespace ns_BSScript_PropertyTypeInfo_ctor_BSFixedString

// @f4 0x1427a6660  bsscript/BSScriptStructTypeInfo.h:171
namespace ns_BSScript_StructTypeInfo_ctor {
extern "C" const unsigned char BSScript_StructTypeInfo_vftable[];
extern "C" unsigned char BSTScatterTableKernel_deadbeef_BSFixedString_uint[];

void BSFixedString_ctor_2(void* self, const void* arSource);
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);

// Object type information the smart pointer may refer to; only the
// intrusive reference count is touched here.  src: PDB 1.10.155
struct ObjectTypeInfo
{
    const void* __vftable;  // 0x00
    long uiRefCount;        // 0x08
};

// Intrusive smart pointer: one raw pointer.  src: PDB 1.10.155
struct BSTSmartPointerObjectTypeInfo
{
    ObjectTypeInfo* pPtr;
};

// The element buffer of a struct's variable array.  src: PDB 1.10.155
struct BSScriptStructVarArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Variable-name to index scatter table.  src: PDB 1.10.155
struct BSTVarNameIndexMap
{
    unsigned char pad00[8];   // 0x00
    int32_t pad08;            // 0x08
    uint32_t uiSize;          // 0x0c
    uint32_t uiFree;          // 0x10
    uint32_t uiLastFree;      // 0x14
    const void* pTerminator;  // 0x18
    unsigned char pad20[8];   // 0x20
    void* pTable;             // 0x28
};

// Type information of a script struct.  src: PDB 1.10.155
struct StructTypeInfo
{
    const void* __vftable;                        // 0x00
    long uiRefCount;                              // 0x08
    BSFixedString sName;                          // 0x10
    BSTSmartPointerObjectTypeInfo pContainingObjTypeInfo;  // 0x18
    BSScriptStructVarArray VariablesA;            // 0x20
    BSTVarNameIndexMap VarNameIndexMap;           // 0x38
    int32_t eLinkedValid;                         // 0x68
};

// BSScript::StructTypeInfo::StructTypeInfo  src: PDB 1.10.155
StructTypeInfo* BSScript_StructTypeInfo_ctor(StructTypeInfo* self, const BSFixedString* asName, const BSTSmartPointerObjectTypeInfo* apContainingObjType)
{
    long* pRefCount = &self->uiRefCount;
    const void** ppVtbl = &self->__vftable;
    *pRefCount = 0;
    *ppVtbl = BSScript_StructTypeInfo_vftable;
    BSFixedString_ctor_2(&self->sName, asName);
    self->pContainingObjTypeInfo.pPtr = apContainingObjType->pPtr;
    if (apContainingObjType->pPtr != nullptr)
        _InterlockedIncrement(&apContainingObjType->pPtr->uiRefCount);
    BSTArrayHeapAllocator_ctor(&self->VariablesA.allocator);
    BSTArrayBase_ctor(&self->VariablesA.base);
    self->VarNameIndexMap.pTerminator = BSTScatterTableKernel_deadbeef_BSFixedString_uint;
    self->VarNameIndexMap.uiSize = 0;
    self->VarNameIndexMap.uiFree = 0;
    self->VarNameIndexMap.uiLastFree = 0;
    self->VarNameIndexMap.pTable = nullptr;
    self->eLinkedValid = 0;
    return self;
}
}   // namespace ns_BSScript_StructTypeInfo_ctor

// @f4 0x1427a66e0
namespace ns_BSScrapArray_dtor_PropertyGroupInfo {
void BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor_PropertyGroupInfo(void* apArg1)
{
    BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_dtor_PropertyGroupInfo

// @f4 0x1427a6700  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
struct ResourceArray
{
    void* dispatch;
    void* entries;
    uint64_t allocationState;
    ArrayCount count;

    void BSTArray_dtor_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator();
};

void BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(ResourceArray* array, bool releaseStorage);
void BSTArrayBase_dtor(ArrayCount* count);

void ResourceArray::BSTArray_dtor_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator()
{
    BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(this, true);
    return BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1427a67b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTScrapHashMap_IFunction {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_IFunction(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BSTScrapHashMap_IFunction(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_IFunction(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTScrapHashMap_IFunction

// @f4 0x1427a6850  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTSmartPointer_IFunction {
// A shared object released by reference count.  src: reasoned name
struct IFunction
{
    virtual ~IFunction();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry
{
    uint64_t Name_HeapTypeBits;                  // 0x00
    IFunction* value;   // 0x08
    MapEntry* next;        // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry* buckets;     // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry* entry);
void BSTScatterTableKernel_NoOpFunctor_BSScript_IFunction(MapEntry* entry, IFunction** value);

void BSTScatterTableBase_dtor_BSTSmartPointer_IFunction(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSScript_IFunction(entry, &entry->value);
                    IFunction* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTSmartPointer_IFunction

// @f4 0x1427a6920  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TypeInfo {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TypeInfo(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_TypeInfo(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_TypeInfo(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TypeInfo

// @f4 0x1427a69d0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_IFunction {
// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BSTScatterTableDefaultKVStorage_dtor_IFunction();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSTScatterTableDefaultKVStorage_dtor_IFunction()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_IFunction

// @f4 0x1427a6aa0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_IFunction {
struct IFunction
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableEntry_dtor_IFunction(void** apThis)
{
	apThis[2] = 0;
	IFunction* pObject = static_cast<IFunction*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableEntry_dtor_IFunction

// @f4 0x1427a6bd0  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_BSFixedString_cdecl_void_dtor {
void BSTThreadScrapFunction_BSFixedString_cdecl_void_dtor(std::function<void()>* callback)
{
    callback->~function();
}
}   // namespace ns_BSTThreadScrapFunction_BSFixedString_cdecl_void_dtor

// @f4 0x1427a6c50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_dtor

// @f4 0x1427a6c70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_dtor

// @f4 0x1427a6c90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_dtor

// @f4 0x1427a6cb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_dtor

// @f4 0x1427a6cd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_dtor

// @f4 0x1427a6cf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_dtor

// @f4 0x1427a6d10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_dtor

// @f4 0x1427a6d30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_dtor

// @f4 0x1427a6d50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_dtor

// @f4 0x1427a6d70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_dtor

// @f4 0x1427a6d90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_dtor

// @f4 0x1427a6db0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_dtor

// @f4 0x1427a6dd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_dtor

// @f4 0x1427a6df0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_dtor

// @f4 0x1427a6e10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_dtor

// @f4 0x1427a6e30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_dtor

// @f4 0x1427a6e50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_dtor

// @f4 0x1427a6e70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_dtor

// @f4 0x1427a6e90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_dtor

// @f4 0x1427a6eb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_dtor

// @f4 0x1427a6ed0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_dtor

// @f4 0x1427a6ef0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_dtor

// @f4 0x1427a6f10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_dtor

// @f4 0x1427a6f30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_dtor

// @f4 0x1427a6f50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_dtor

// @f4 0x1427a6f70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_dtor

// @f4 0x1427a6f90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_dtor

// @f4 0x1427a6fc0  VC/functional:514
namespace ns_std_Func_class_dtor_BSScriptLinkerProcessor {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSScriptLinkerProcessor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSScriptLinkerProcessor

// @f4 0x1427a7020  VC/functional:637
namespace ns_std_function_BSFixedString_cdecl_void_dtor {
typedef std::function<void()> Callback;

void std_function_BSFixedString_cdecl_void_dtor(Callback* callback)
{
    callback->~Callback();
}
}   // namespace ns_std_function_BSFixedString_cdecl_void_dtor

// @f4 0x1427a70a0  bscore/bstscraphashmap.h:75
namespace ns_BSTScrapHashMap_operator_new_IFunction {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSTScrapHashMap_operator_new_IFunction(void* auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)auiBytes + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSTScrapHashMap_operator_new_IFunction

// @f4 0x1427a7180
namespace ns_BSScript_UnlinkedTypes_ObjVariable_operator_assign {
void BSFixedString_operator_assign(void*, void*);

void* BSScript_UnlinkedTypes_ObjVariable_operator_assign(void* apArg1, void* apArg2)
{
    BSFixedString_operator_assign(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace ns_BSScript_UnlinkedTypes_ObjVariable_operator_assign

// @f4 0x1427a7300  bscore/bsthashmap.h:435
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2(void*);

int BSTHashMapBase_CopyKV_operator_call_uchar_BSTDefaultScrapScatterTable(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2(v1);
    return 1;
}

// @f4 0x1427a7320  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BSTScrapHashMap {
void BSTScatterTableBase_dtor_BSTSmartPointer_IFunction(void* member);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object (its member at +8) and frees its block (heap pointer 8 bytes before it); answers 1.
uint32_t BSContainer_HashMapDeleter_operator_call_BSTScrapHashMap(void* a, void* b, char* apItem)
{
    if (apItem) {
        BSTScatterTableBase_dtor_BSTSmartPointer_IFunction(apItem + 8);
        void** block = reinterpret_cast<void**>(apItem - 8);
        ScrapHeap_Deallocate(*block, block);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BSTScrapHashMap

// @f4 0x1427a7360  VC/functional:514
namespace ns_std_Func_class_operator_call_BSScriptLinkerProcessor {
struct CallResult {
    uint64_t first;
    uint64_t second;
};

// The callable stored by a std::function-style wrapper.
class CallableImpl {
public:
    virtual void _Copy();
    virtual void _Move();
    virtual CallResult DoCall();
};

// A std::function<CallResult()> layout stand-in: small-buffer space, then the callable.
class StoredFunction {
public:
    CallResult std_Func_class_operator_call_BSScriptLinkerProcessor() const;

    uint64_t space00;
    uint64_t space08;
    uint64_t space10;
    CallableImpl* impl;
};

// Calls the stored callable; throws bad_function_call when empty.
CallResult StoredFunction::std_Func_class_operator_call_BSScriptLinkerProcessor() const {
    if (!impl) {
        std::_Xbad_function_call();
    }
    return impl->DoCall();
}
}   // namespace ns_std_Func_class_operator_call_BSScriptLinkerProcessor

// @f4 0x1427a7390
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTScrapHashMap_IFunction {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTScrapHashMap_IFunction(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTScrapHashMap_IFunction

// @f4 0x1427a73f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScript_IFunction {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct IFunction {
    void** vtable;
    volatile long refCount;
};

struct BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo_Struct {
    void* unk00;
    IFunction* refCounted;
    uint64_t unk10;
};

extern "C" BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo_Struct* BSTScatterTableEntry_scalar_deleting_dtor_BSScript_IFunction(BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo_Struct* self, int flags)
{
    self->unk10 = 0;
    IFunction* ref = self->refCounted;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(void*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    BSFixedString_dtor(self);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScript_IFunction

// @f4 0x1427a7470
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PropertyTypeInfo {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
};
void BSTScatterTableDefaultKVStorage_dtor_PropertyTypeInfo(Object* apThis);

Object* BSTScatterTableEntry_scalar_deleting_dtor_PropertyTypeInfo(Object* apThis, unsigned int auiFlags)
{
	apThis->u48 = 0;
	BSTScatterTableDefaultKVStorage_dtor_PropertyTypeInfo(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PropertyTypeInfo

// @f4 0x1427a74d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TypeInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_TypeInfo(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TypeInfo

// @f4 0x1427a7530
namespace ns_BSTScrapHashMap_scalar_deleting_dtor_IFunction {
void BSTScatterTableBase_dtor_BSTSmartPointer_IFunction(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_scalar_deleting_dtor_IFunction(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BSTSmartPointer_IFunction((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_scalar_deleting_dtor_IFunction

// @f4 0x1427a7570
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1ab21519 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_1ab215191a5b2d792f6892cc57f2e7a6>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_1ab21519 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_1ab21519* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_1ab21519...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_1ab21519* CachedErrorMessageImpl_1ab21519::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_1ab21519::~CachedErrorMessageImpl_1ab21519();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1ab21519

// @f4 0x1427a75e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1b434c7e {
void BSFixedString_dtor(void* messageData);
void BSScript_ICachedErrorMessage_dtor(void* message);
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* memory, bool aligned);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

// src: RTTI CachedErrorMessageImpl; REASONED deleting-destructor behavior.
void* DeleteCachedErrorMessage(void* message, unsigned int flags) {
    BSFixedString_dtor(static_cast<unsigned char*>(message) + 0x10);
    BSScript_ICachedErrorMessage_dtor(message);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, message, false);
    }
    return message;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1b434c7e

// @f4 0x1427a7650
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_216c63ee {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_216c63ee : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_216c63ee* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_216c63ee...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_216c63ee* CachedErrorMessageImpl_216c63ee::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_216c63ee::~CachedErrorMessageImpl_216c63ee();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_216c63ee

// @f4 0x1427a76c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_22821478 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_2282147843dd6ff975050bb419e25637>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_22821478 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_22821478* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_22821478...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_22821478* CachedErrorMessageImpl_22821478::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_22821478::~CachedErrorMessageImpl_22821478();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_22821478

// @f4 0x1427a7730
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2d49c3f2 {

struct CachedErrorMessage
{
    const void* vtable;
    void* messageContext;
    FixedString message;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2d49c3f2(CachedErrorMessage* message, uint32_t deleteFlags)
{
    BSFixedString_dtor(&message->message);
    BSScript_ICachedErrorMessage_dtor(message);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, message, false);
    }
    return message;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2d49c3f2

// @f4 0x1427a77a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_45e5f2e4 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_45e5f2e4702e33dfe0df9c61190b85ba>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_45e5f2e4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_45e5f2e4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_45e5f2e4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_45e5f2e4* CachedErrorMessageImpl_45e5f2e4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_45e5f2e4::~CachedErrorMessageImpl_45e5f2e4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_45e5f2e4

// @f4 0x1427a7810
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4c8747d9 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_4c8747d988f348c15af1c28c3695be48>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_4c8747d9 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_4c8747d9* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_4c8747d9...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_4c8747d9* CachedErrorMessageImpl_4c8747d9::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_4c8747d9::~CachedErrorMessageImpl_4c8747d9();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4c8747d9

// @f4 0x1427a7880
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4d412be8 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_4d412be8a66137c852932ad039c81099>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_4d412be8 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_4d412be8* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_4d412be8...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_4d412be8* CachedErrorMessageImpl_4d412be8::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_4d412be8::~CachedErrorMessageImpl_4d412be8();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4d412be8

// @f4 0x1427a78f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5fc1c900 {
// Vector deleting destructor for CachedErrorMessageImpl<lambda>. // src: PDB 1.10.155


// src: PDB 1.10.155
struct CachedErrorMessageImpl
{
    void* vtable;
    __int64 baseReserved;
    BSFixedString sCachedValue;
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void BSFixedString_dtor(BSFixedString* p);                    // BSFixedString::~BSFixedString
extern void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl* p);           // ICachedErrorMessage::~ICachedErrorMessage
extern void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* fence); // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(unsigned char* cbuffer, void* p, bool freeMem); // MemoryManager::Deallocate

CachedErrorMessageImpl* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5fc1c900(CachedErrorMessageImpl* self, int flags)
{
    BSFixedString_dtor(&self->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5fc1c900

// @f4 0x1427a7960
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_681e88a3 {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// BSFixedString destructor.
void BSFixedString_dtor(FixedString* string);

// Stand-in for BSScript::Internal::CachedErrorMessageImpl<lambda>.
struct CachedErrorMessage {
    void* vftable;                 // 00
    char pad08[8];
    FixedString message;  // 10

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_681e88a3(uint32_t flags);
};
// ICachedErrorMessage destructor.
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);

// src: RTTI - BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual function slot 0: scalar deleting destructor.
CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_681e88a3(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_681e88a3

// @f4 0x1427a79d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_71dece70 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_71dece7077f4cb78d95bfd5d70b34a6d>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_71dece70 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_71dece70* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_71dece70...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_71dece70* CachedErrorMessageImpl_71dece70::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_71dece70::~CachedErrorMessageImpl_71dece70();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_71dece70

// @f4 0x1427a7a40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_75b59144 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_75b591447b162a3fe7151ea50e1b3f23>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_75b59144 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_75b59144* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_75b59144...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_75b59144* CachedErrorMessageImpl_75b59144::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_75b59144::~CachedErrorMessageImpl_75b59144();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_75b59144

// @f4 0x1427a7ab0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_86f5c463 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_86f5c463 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_86f5c463* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_86f5c463...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_86f5c463* CachedErrorMessageImpl_86f5c463::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_86f5c463::~CachedErrorMessageImpl_86f5c463();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_86f5c463

// @f4 0x1427a7b20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a2400bae {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a2400baec1235fdf245727167c1e5776>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a2400bae : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a2400bae* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a2400bae...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a2400bae* CachedErrorMessageImpl_a2400bae::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a2400bae::~CachedErrorMessageImpl_a2400bae();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a2400bae

// @f4 0x1427a7b90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a7eab265 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a7eab2658a19a22342af0331061b8163>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a7eab265 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a7eab265* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a7eab265...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a7eab265* CachedErrorMessageImpl_a7eab265::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a7eab265::~CachedErrorMessageImpl_a7eab265();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a7eab265

// @f4 0x1427a7c00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_af63e1f7 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_af63e1f76755fad3d19db80fe8ff61a5>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_af63e1f7 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_af63e1f7* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_af63e1f7...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_af63e1f7* CachedErrorMessageImpl_af63e1f7::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_af63e1f7::~CachedErrorMessageImpl_af63e1f7();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_af63e1f7

// @f4 0x1427a7c70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_aff48f6c {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_aff48f6caec89405f450186898b26347>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_aff48f6c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_aff48f6c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_aff48f6c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_aff48f6c* CachedErrorMessageImpl_aff48f6c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_aff48f6c::~CachedErrorMessageImpl_aff48f6c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_aff48f6c

// @f4 0x1427a7ce0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ca150dd4 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_ca150dd403904a82a6dbf37155ce2367>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_ca150dd4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_ca150dd4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_ca150dd4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_ca150dd4* CachedErrorMessageImpl_ca150dd4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_ca150dd4::~CachedErrorMessageImpl_ca150dd4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ca150dd4

// @f4 0x1427a7d50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ca49331d {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_ca49331d2cc52b9f965b03489a2f0e95>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_ca49331d : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_ca49331d* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_ca49331d...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_ca49331d* CachedErrorMessageImpl_ca49331d::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_ca49331d::~CachedErrorMessageImpl_ca49331d();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ca49331d

// @f4 0x1427a7dc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cd1bdde0 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_cd1bdde020ea07c36fdc2ff171544eb5>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_cd1bdde0 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_cd1bdde0* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_cd1bdde0...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_cd1bdde0* CachedErrorMessageImpl_cd1bdde0::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_cd1bdde0::~CachedErrorMessageImpl_cd1bdde0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cd1bdde0

// @f4 0x1427a7e30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d33580e7 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_d33580e7b03fb1257999455455c3c503>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_d33580e7 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_d33580e7* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_d33580e7...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_d33580e7* CachedErrorMessageImpl_d33580e7::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_d33580e7::~CachedErrorMessageImpl_d33580e7();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d33580e7

// @f4 0x1427a7ea0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d95749bd {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_d95749bda0293c08d3cc0b7b0e246d73>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_d95749bd : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_d95749bd* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_d95749bd...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_d95749bd* CachedErrorMessageImpl_d95749bd::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_d95749bd::~CachedErrorMessageImpl_d95749bd();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d95749bd

// @f4 0x1427a7f10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_dbe18e55 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_dbe18e55a6256ed6c7cd3a93774ec955>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_dbe18e55 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_dbe18e55* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_dbe18e55...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_dbe18e55* CachedErrorMessageImpl_dbe18e55::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_dbe18e55::~CachedErrorMessageImpl_dbe18e55();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_dbe18e55

// @f4 0x1427a7f80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e0106635 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e0106635372c160d3c8ac07fe697b203>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e0106635 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e0106635* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e0106635...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e0106635* CachedErrorMessageImpl_e0106635::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e0106635::~CachedErrorMessageImpl_e0106635();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e0106635

// @f4 0x1427a7ff0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e8d4e30e {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e8d4e30e0e52d536051cc32bac3eeaca>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e8d4e30e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e8d4e30e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e8d4e30e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e8d4e30e* CachedErrorMessageImpl_e8d4e30e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e8d4e30e::~CachedErrorMessageImpl_e8d4e30e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e8d4e30e

// @f4 0x1427a8060
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_edce4f99 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_edce4f9930ddee0aee4120368aa010f0>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_edce4f99 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_edce4f99* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_edce4f99...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_edce4f99* CachedErrorMessageImpl_edce4f99::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_edce4f99::~CachedErrorMessageImpl_edce4f99();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_edce4f99

// @f4 0x1427a80d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f5d7b5b7 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f5d7b5b7 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f5d7b5b7* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f5d7b5b7...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f5d7b5b7* CachedErrorMessageImpl_f5d7b5b7::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f5d7b5b7::~CachedErrorMessageImpl_f5d7b5b7();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f5d7b5b7

// @f4 0x1427a8140
namespace ns_std_Func_base_scalar_deleting_dtor_BSScriptLinkerProcessor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSFixedString_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSScriptLinkerProcessor(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSFixedString_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSScriptLinkerProcessor

// @f4 0x1427a8190
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_193429bc {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSFixedString_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_193429bc(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSFixedString_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_193429bc

// @f4 0x1427a81e0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_42508bb0 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSFixedString_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_42508bb0(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSFixedString_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_42508bb0

// @f4 0x1427a8230
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ba854661 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_TypeInfo[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_ba854661(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_TypeInfo;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ba854661

// @f4 0x1427a8280
namespace ns_BSScript_LinkerProcessor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_LinkerProcessor_dtor(void*, int);

void* BSScript_LinkerProcessor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_LinkerProcessor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_LinkerProcessor_scalar_deleting_dtor

// @f4 0x1427a82e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class PropertyGroupInfo : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> BSScript_PropertyGroupInfoPtr;

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSScript_PropertyGroupInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSScript_PropertyGroupInfoPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_PropertyGroupInfoPtrArrayScrap::Add(const BSScript_PropertyGroupInfoPtr& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_PropertyGroupInfoPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_PropertyGroupInfoPtr*>(data)[index]) BSScript_PropertyGroupInfoPtr(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1427a8350  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSScriptLinkerProcessor {
struct BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptLinkerProcessor

// @f4 0x1427a8390  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_StructTypeInfo {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_StructTypeInfo(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_StructTypeInfo

// @f4 0x1427a85a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct SharedBlock;
void BSScript_PropertyGroupInfo_dtor(SharedBlock* block);

struct SharedBlock {
    volatile long refCount;
};

struct BlockPtr {
    __forceinline ~BlockPtr() {
        SharedBlock* block = object;
        if (block && _InterlockedDecrement(&block->refCount) == 0) {
            BSScript_PropertyGroupInfo_dtor(block);
            GetMemoryManager()->Deallocate(block, false);
        }
    }

    SharedBlock* object;
};

struct ScrapAllocator;
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);

struct BlockArray {
    void BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(bool release);

    void* heap;
    BlockPtr* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;
};

// Releases every block, optionally frees the storage, and empties the array.
void BlockArray::BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(bool abFreeMemory) {
    BlockPtr* items = data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~BlockPtr();
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(reinterpret_cast<ScrapAllocator*>(this));
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1427a8660  bscore/BSTScatterTable.h:1176
namespace ns_BSTScatterTableBase_ClearImpl_uchar {
extern "C" void BSTScatterTableKernel_NoOpFunctor_uchar_BSTScatterTableScrapAllocator(void* self, void* ptr);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* unk18;
    void* unk20;
};

struct Elem {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" uint32_t BSTScatterTableBase_ClearImpl_uchar(Cls* self, uint8_t abFreeMemory)
{
    Elem* elem = static_cast<Elem*>(self->unk20);
    uint32_t result = 0;
    if (elem != nullptr) {
        uint32_t n = self->count;
        if (n != 0) {
            do {
                --n;
                if (elem->unk10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_uchar_BSTScatterTableScrapAllocator(elem, &elem->unk08);
                    elem->unk10 = nullptr;
                    BSFixedString_dtor(elem);
                }
                elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(elem) + 0x18);
            } while (n != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace ns_BSTScatterTableBase_ClearImpl_uchar

// @f4 0x1427a8700  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSTScrapHashMap_IFunction {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSTScrapHashMap_IFunction(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSTScrapHashMap_IFunction

// @f4 0x1427a8750  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_IFunction {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_IFunction(TargetObject* apEntry, void* apNext, void* aKey, RefCounted** aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement(&(*aValue)->refCount);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_IFunction

// @f4 0x1427a87a0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptLinkerProcessor {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BSScriptLinkerProcessor(TargetObject* apEntry, void* apNext, void* aKey, RefCounted** aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement(&(*aValue)->refCount);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptLinkerProcessor

// @f4 0x1427a87f0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_PropertyTypeInfo {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);
uint64_t BSScript_PropertyTypeInfo_ctor_BSScriptObjectTypeInfo(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_PropertyTypeInfo(uint64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    if (!(apEntry == 0)) {
        BSFixedString_ctor_2(apEntry, aKey);
        BSScript_PropertyTypeInfo_ctor_BSScriptObjectTypeInfo(apEntry + 0x8, aValue);
        *reinterpret_cast<uint64_t*>(apEntry + 0x48) = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PropertyTypeInfo

// @f4 0x1427a8840  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_TypeInfo {
struct Pair
{
    uint64_t first;
    uint64_t second;
};

void BSFixedString_ctor_2(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_TypeInfo(int64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t* aValue)
{
    if (apEntry != 0) {
        BSFixedString_ctor_2((uint64_t)(apEntry), (uint64_t)(aKey));
        Pair tmp;
        tmp.first = *aValue;
        tmp.second = apNext;
        *(Pair*)(apEntry + 8) = tmp;
    }
    return;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_TypeInfo

// @f4 0x1427a88e0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_IFunction {
struct IFunction
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry_IFunction(void** apEntry)
{
	apEntry[2] = 0;
	IFunction* pObject = static_cast<IFunction*>(apEntry[1]);
	if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apEntry)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_IFunction

// @f4 0x1427a8940  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

namespace BSScript {
class PropertyGroupInfo {
public:
    long refCount;
    void BSScript_PropertyGroupInfo_dtor() throw();
    ~PropertyGroupInfo() { BSScript_PropertyGroupInfo_dtor(); }
    static void operator delete(void* storage) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};

}

class ScrapHeap;

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> GroupPtr;

template<>
// src: PC_PDB_2019 0x1427a8940
void BSTArray<GroupPtr, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    GroupPtr* next = static_cast<GroupPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~GroupPtr();
}
}   // namespace ns_BSTArray_DestructItems_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1427a8ab0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_ObjVariable {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_ObjVariable(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_ObjVariable(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_ObjVariable(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_ObjVariable

// @f4 0x1427a8b10  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_IFunction {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_IFunction(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_IFunction

// @f4 0x1427a8be0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor_2

// @f4 0x1427a8c90  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSScript_PropertyTypeInfo {
// One slot of a scatter table with an 8-byte key and a 64-byte value.
struct Entry
{
    uint64_t         key;         // 0x00
    uint8_t          value[0x40]; // 0x08
    Entry* next;        // 0x48, NULL when the slot is free, the sentinel at the end of a chain
};

// Layout src: modding community (BSTScatterTable).
struct Table
{
    Entry* BSTScatterTableKernel_GetAt_BSScript_PropertyTypeInfo(Entry* entries, uint32_t hash, const uint64_t& key) const;

    uint32_t               pad00;
    uint32_t               capacity; // a power of two
    uint32_t               free;
    uint32_t               lastFree;
    const Entry* sentinel; // 0x10
};

// Finds the entry with the given key; null when there is none.
Entry* Table::BSTScatterTableKernel_GetAt_BSScript_PropertyTypeInfo(Entry* apTable, uint32_t aHashValue, const uint64_t& aKey) const
{
    Entry* found = NULL;
    if (apTable)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScript_PropertyTypeInfo

// @f4 0x1427a8cf0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2 {
struct BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2_Entry {
    uint64_t key;
    uint64_t value;
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2_Entry* next;
};

struct BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2_Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2(BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2_Table* table, BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2_Entry* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2_Entry* result = 0;
    if (apTable) {
        BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2_Entry* entry = &apTable[(table->capacity - 1) & aHashValue];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2

// @f4 0x1427a8d50  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ObjVariable {
// BSTScatterTableBase_GetAtImpl_ObjVariable: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_ObjVariable(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_ObjVariable(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_ObjVariable(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_ObjVariable(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ObjVariable

// @f4 0x1427a8db0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_IFunction {
struct ResourceKey;
struct ResourceEntry;
struct ResourcePointer;
struct ResourceAllocator;

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const ResourceEntry* chainEnd;
    ResourceAllocator* allocator;
    ResourceEntry* entries;

    bool BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor(ResourceEntry* buckets, uint32_t hash,
                       const ResourceKey* const& key, ResourcePointer& result);
    bool BSTScatterTableBase_GetAtImpl_BSScript_IFunction(const ResourceKey* const& key, ResourcePointer& result);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const ResourceKey* key, uint32_t seed);

bool ResourceTable::BSTScatterTableBase_GetAtImpl_BSScript_IFunction(const ResourceKey* const& aKey, ResourcePointer& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    return BSTScatterTableKernel_GetAt_BSScriptLinkerProcessor(entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_IFunction

// @f4 0x1427a8e10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ByteCode {
extern "C" void BSCRC32_GenerateCRC_uint64(void* out, void* data, uint32_t len);
extern "C" void BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(void* self, void* value);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x8];
    void* unk20;
};

struct Node {
    void* key;
    uint8_t unk08[0x10];
    Node* next;
};

extern "C" bool BSTScatterTableBase_GetAtImpl_ByteCode(Cls* self, void** aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    Node* found = nullptr;
    void* table = self->unk20;
    if (table != nullptr) {
        uint32_t mask = self->unk04 - 1;
        Node* node = reinterpret_cast<Node*>(
            reinterpret_cast<uint8_t*>(table) + (static_cast<uint64_t>(mask & hash) << 5));
        if (node != nullptr && node->next != nullptr) {
            void* key = *aKey;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
            } while (node != self->unk10);
        }
    }
    bool result = found != nullptr;
    if (result) {
        BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(aValue, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ByteCode

// @f4 0x1427a8eb0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_TypeInfo {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSScript_TypeInfo(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_TypeInfo

// @f4 0x1427a8f50  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_1ab21519_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_1ab21519_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_GetErrorMsg

// @f4 0x1427a8fd0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_1b434c7e_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_1b434c7e_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_GetErrorMsg

// @f4 0x1427a9050  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_216c63ee_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_216c63ee_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_GetErrorMsg

// @f4 0x1427a90d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_GetErrorMsg {
struct InternedText;


struct ErrorFormatter;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(BSFixedString* destination, const char* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source);
void BSScriptLinkerProcessor_lambda_22821478_operator_call(const ErrorFormatter* formatter, BSFixedString* output);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());

inline const BSFixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(BSFixedString_QEmptyString_local_static_guard & initialized))
    {
        BSFixedString_QEmptyString_local_static_guard |= initialized;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    const ErrorFormatter* formatter;
    BSFixedString message;

    BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_GetErrorMsg(BSFixedString* output);
};

BSFixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_GetErrorMsg(BSFixedString* arMessage)
{
    if (message.pData == EmptyMessage().pData)
        BSScriptLinkerProcessor_lambda_22821478_operator_call(formatter, &message);

    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_GetErrorMsg

// @f4 0x1427a9150  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_2d49c3f2_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_2d49c3f2_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_GetErrorMsg

// @f4 0x1427a91d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_45e5f2e4_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_45e5f2e4_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_GetErrorMsg

// @f4 0x1427a9250  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_4c8747d9_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_4c8747d9_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_GetErrorMsg

// @f4 0x1427a92d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_4d412be8_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_4d412be8_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_GetErrorMsg

// @f4 0x1427a9350  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_5fc1c900_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_5fc1c900_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_GetErrorMsg

// @f4 0x1427a93d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_681e88a3_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_681e88a3_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_GetErrorMsg

// @f4 0x1427a9450  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_71dece70_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_71dece70_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_GetErrorMsg

// @f4 0x1427a94d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_GetErrorMsg {
struct InternedText;


struct ErrorFormatter;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(BSFixedString* destination, const char* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source);
void BSScriptLinkerProcessor_lambda_75b59144_operator_call(const ErrorFormatter* formatter, BSFixedString* output);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());

inline const BSFixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(BSFixedString_QEmptyString_local_static_guard & initialized))
    {
        BSFixedString_QEmptyString_local_static_guard |= initialized;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    const ErrorFormatter* formatter;
    BSFixedString message;

    BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_GetErrorMsg(BSFixedString* output);
};

BSFixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_GetErrorMsg(BSFixedString* arMessage)
{
    if (message.pData == EmptyMessage().pData)
        BSScriptLinkerProcessor_lambda_75b59144_operator_call(formatter, &message);

    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_75b59144_GetErrorMsg

// @f4 0x1427a9550  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_86f5c463_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_86f5c463_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_GetErrorMsg

// @f4 0x1427a95d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_a2400bae_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_a2400bae_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2400bae_GetErrorMsg

// @f4 0x1427a9650  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_a7eab265_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_a7eab265_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_GetErrorMsg

// @f4 0x1427a96d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_GetErrorMsg {
// The error object this cache reads its message parts from. Only the members this function
// touches are named; the rest of its layout is unknown.
struct ErrorInfo {
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
};

// A lazily formatted script error message. src: RTTI
// (?$CachedErrorMessageImpl@V<lambda_...>@@@Internal@BSScript, virtual function slot 1).
struct CachedErrorMessageImpl {
    void* m_unk00;                 // +0x00
    ErrorInfo* m_errorInfo;        // +0x08 the error whose parts fill the message
    BSFixedString m_message;       // +0x10 cached message text
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;     // guard for the shared empty-string sentinel
extern BSFixedString BSFixedString_QEmptyString_empty;  // the empty string every fresh cache starts from
extern const char str_empty;   // ""
extern "C" void atexit_BSFixedString_QEmptyString_empty_address();   // release of the sentinel at exit

BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* text);
int atexit_atonexit(void (*fn)());
void BSScriptLinkerProcessor_lambda_af63e1f7_operator_call(ErrorInfo* info, BSFixedString* result);
BSFixedString* BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* source);

// Returns the cached warning text, formatting it on first use, and copies it to the caller's string.
BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_GetErrorMsg(CachedErrorMessageImpl* self, BSFixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->m_message.pData == BSFixedString_QEmptyString_empty.pData)
        BSScriptLinkerProcessor_lambda_af63e1f7_operator_call(self->m_errorInfo, &self->m_message);
    return BSFixedString_operator_assign(arMessage, &self->m_message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_af63e1f7_GetErrorMsg

// @f4 0x1427a9750  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_aff48f6c_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_aff48f6c_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_GetErrorMsg

// @f4 0x1427a97d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_ca150dd4_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_ca150dd4_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_GetErrorMsg

// @f4 0x1427a9850  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_ca49331d_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_ca49331d_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_GetErrorMsg

// @f4 0x1427a98d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_cd1bdde0_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_cd1bdde0_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_GetErrorMsg

// @f4 0x1427a9950  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_GetErrorMsg {
// BSScript error-message plumbing.  src: RTTI
// ICachedErrorMessage@BSScript is the abstract base every cached error message derives from.

struct BSFixedString
{
    void* entry;

    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
};

// Context the error text is formatted from.  src: RTTI (class key)
struct CachedErrorSource;

class ICachedErrorMessage
{
public:
    virtual BSFixedString& GetErrorMessage(BSFixedString& out) = 0;
};

// Holds a formatter's context and the message it produced the first time it ran.
// src: RTTI (?$CachedErrorMessageImpl@V<lambda_...>@@@Internal@BSScript)
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    virtual BSFixedString& GetErrorMessage(BSFixedString& out);

    CachedErrorSource* source;   // +0x08
    BSFixedString message;       // +0x10
};

extern BSFixedString BSFixedString_QEmptyString_empty;   // the interned empty string every message is compared against
extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // set once BSFixedString_QEmptyString_empty has been built

void atexit_BSFixedString_QEmptyString_empty_address();                 // releases the interned empty string at shutdown
void BSFixedString_ctor_char(BSFixedString* text, const char* chars);
int atexit_atonexit(void (*release)());
void BSScriptLinkerProcessor_lambda_d33580e7_operator_call(CachedErrorSource* source, BSFixedString& out);
BSFixedString& BSFixedString_operator_assign(BSFixedString& dst, const BSFixedString& src);

// Builds the error text once, then hands back the cached copy.  src: symbol CachedErrorMessageImpl_GetErrorMessage
BSFixedString& CachedErrorMessageImpl::GetErrorMessage(BSFixedString& arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (message == BSFixedString_QEmptyString_empty)
        BSScriptLinkerProcessor_lambda_d33580e7_operator_call(source, message);

    return BSFixedString_operator_assign(arMessage, message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_GetErrorMsg

// @f4 0x1427a99d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_d95749bd_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_d95749bd_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_GetErrorMsg

// @f4 0x1427a9a50  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_dbe18e55_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_dbe18e55_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dbe18e55_GetErrorMsg

// @f4 0x1427a9ad0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_e0106635_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_e0106635_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_GetErrorMsg

// @f4 0x1427a9b50  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_e8d4e30e_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_e8d4e30e_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_GetErrorMsg

// @f4 0x1427a9bd0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_edce4f99_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_edce4f99_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_GetErrorMsg

// @f4 0x1427a9c50  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptLinkerProcessor_lambda_f5d7b5b7_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptLinkerProcessor_lambda_f5d7b5b7_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f5d7b5b7_GetErrorMsg

// @f4 0x1427a9ce0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_IFunction {
// BSTScatterTableEntry<BSFixedString, BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>>*>: one slot of the hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>>*: the counts of a hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_IFunction

// @f4 0x1427a9d40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_IFunction {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_IFunction

// @f4 0x1427a9da0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount

// @f4 0x1427a9e00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PropertyTypeInfo {
namespace BSStringPool { class Entry; }


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefPolicy> class BSTSmartPointer {
    T* ptr;
};

namespace BSScript {
class IFunction;
class TypeInfo {
    uintptr_t typeAndFlags;
};

class PropertyTypeInfo {
    enum Permissions : int;
    BSFixedString parentObjectName;
    BSFixedString propertyName;
    TypeInfo type;
    Permissions permissions;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> getFunction;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> setFunction;
    unsigned autoVarIndex;
    unsigned userFlags;
    BSFixedString docString;
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BSScript::PropertyTypeInfo,
                             BSTScatterTableDefaultKVStorage> PropertyEntry;
typedef BSTScatterTableTraits<BSFixedString, BSScript::PropertyTypeInfo,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<PropertyEntry>, 8> PropertyTraits;

// src: PC_PDB_2019 0x1427a9e00
template <> PropertyEntry* BSTScatterTableKernel<PropertyTraits>::GetNewEntry(PropertyEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PropertyTypeInfo

// @f4 0x1427a9e60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TypeInfo {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_TypeInfo(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_TypeInfo(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TypeInfo

// @f4 0x1427a9f20  bscore/bstbtree.h:800
namespace ns_BSTBTreePolicy_HandleUnderflow_BSFixedString_BSTScrapSet {
struct ScriptStringEntry;
struct ScriptStringKey { ScriptStringEntry *entry; };

struct ScriptStringTreeNode {
    ScriptStringKey entries[6];
    ScriptStringTreeNode *branches[7];
    unsigned count;

    void copy(unsigned dest, const ScriptStringTreeNode *source, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(ScriptStringKey) * amount;
            memcpy_s(entries + dest, bytes,
                     source->entries + first, bytes);
            bytes = sizeof(ScriptStringTreeNode *) * amount;
            memcpy_s(branches + 1 + dest, bytes,
                     source->branches + 1 + first, bytes);
        }
    }
    void move(unsigned dest, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(ScriptStringKey) * amount;
            memmove_s(entries + dest, bytes,
                     entries + first, bytes);
            bytes = sizeof(ScriptStringTreeNode *) * amount;
            memmove_s(branches + 1 + dest, bytes,
                     branches + 1 + first, bytes);
        }
    }
};
struct ScriptStringTree {
    void *storage;
    unsigned size;
    ScriptStringTreeNode *root;
    ScriptStringTreeNode *freeNodes;

    // src: REASONED, repairs an underfull child in the script string search tree.
    void BSTBTreePolicy_HandleUnderflow_BSFixedString_BSTScrapSet(ScriptStringTreeNode *parent, ScriptStringTreeNode *node, unsigned &underflow, unsigned index);
};

void ScriptStringTree::BSTBTreePolicy_HandleUnderflow_BSFixedString_BSTScrapSet(ScriptStringTreeNode *apParent, ScriptStringTreeNode *apUnderflow,
                                  unsigned &aruiHeightModified, unsigned auiIndex) {
    if (auiIndex < apParent->count) {
        ScriptStringTreeNode *right = apParent->branches[auiIndex + 1];
        unsigned transfer = (right->count - 2) / 2;
        apUnderflow->copy(2, apParent, auiIndex, 1);
        apUnderflow->branches[3] = right->branches[0];
        if (transfer) {
            unsigned remain = right->count - transfer;
            if (transfer - 1) {
                memcpy_s(apUnderflow->entries + 3, (transfer - 1) * sizeof(ScriptStringKey),
                         right->entries, (transfer - 1) * sizeof(ScriptStringKey));
                memcpy_s(apUnderflow->branches + 4, (transfer - 1) * sizeof(ScriptStringTreeNode *),
                         right->branches + 1, (transfer - 1) * sizeof(ScriptStringTreeNode *));
            }
            apParent->copy(auiIndex, right, transfer - 1, 1);
            right->branches[0] = apParent->branches[auiIndex + 1];
            apParent->branches[auiIndex + 1] = right;
            if (remain) {
                memmove_s(right->entries, remain * sizeof(ScriptStringKey),
                         right->entries + transfer, remain * sizeof(ScriptStringKey));
                memmove_s(right->branches + 1, remain * sizeof(ScriptStringTreeNode *),
                         right->branches + 1 + transfer, remain * sizeof(ScriptStringTreeNode *));
            }
            right->count = remain;
            apUnderflow->count = transfer + 2;
            aruiHeightModified = 0;
        } else {
            unsigned count = apParent->count - 1;
            apUnderflow->copy(3, right, 0, 3);
            right->branches[0] = freeNodes;
            right->count = 0;
            freeNodes = right;
            if (count - auiIndex) {
                memmove_s(apParent->entries + auiIndex, (count - auiIndex) * sizeof(ScriptStringKey),
                         apParent->entries + auiIndex + 1, (count - auiIndex) * sizeof(ScriptStringKey));
                memmove_s(apParent->branches + 1 + auiIndex, (count - auiIndex) * sizeof(ScriptStringTreeNode *),
                         apParent->branches + 2 + auiIndex, (count - auiIndex) * sizeof(ScriptStringTreeNode *));
            }
            apParent->count = count;
            apUnderflow->count = 6;
            aruiHeightModified = count < 3;
        }
    } else {
        --auiIndex;
        ScriptStringTreeNode *left = apParent->branches[auiIndex];
        unsigned count = left->count;
        unsigned transfer = (count - 2) / 2;
        if (transfer) {
            unsigned remain = count - transfer;
            apUnderflow->move(transfer, 0, 2);
            apUnderflow->copy(transfer - 1, apParent, auiIndex, 1);
            apUnderflow->branches[transfer] = apUnderflow->branches[0];
            unsigned firstMoved = remain + 1;
            if (transfer - 1) {
                memcpy_s(apUnderflow->entries, (transfer - 1) * sizeof(ScriptStringKey),
                         left->entries + firstMoved, (transfer - 1) * sizeof(ScriptStringKey));
                memcpy_s(apUnderflow->branches + 1, (transfer - 1) * sizeof(ScriptStringTreeNode *),
                         left->branches + 1 + firstMoved, (transfer - 1) * sizeof(ScriptStringTreeNode *));
            }
            apParent->copy(auiIndex, left, remain, 1);
            apUnderflow->branches[0] = apParent->branches[auiIndex + 1];
            apParent->branches[auiIndex + 1] = apUnderflow;
            apUnderflow->count = transfer + 2;
            left->count = remain;
            aruiHeightModified = 0;
        } else {
            apParent->branches[auiIndex + 1] = apUnderflow->branches[0];
            left->copy(3, apParent, auiIndex, 1);
            left->copy(4, apUnderflow, 0, 2);
            apUnderflow->branches[0] = freeNodes;
            apUnderflow->count = 0;
            freeNodes = apUnderflow;
            left->count = 6;
            unsigned parentCount = apParent->count - 1;
            apParent->count = parentCount;
            aruiHeightModified = parentCount < 3;
        }
    }
}
}   // namespace ns_BSTBTreePolicy_HandleUnderflow_BSFixedString_BSTScrapSet

// @f4 0x1427aa550  bscore/bstbtree.h:934
namespace ns_BSTBTreePolicy_MoveLeft_BSFixedString_BSTScrapSet {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSTBTreePolicy_MoveLeft_BSFixedString(void* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount)
{
    if (auiStart == auiDest) {
        return;
    }
    if (auiCount == 0) {
        return;
    }
    uint64_t byteCount = static_cast<uint64_t>(auiCount) * 8;
    memmove_s(static_cast<uint8_t*>(apNode) + static_cast<uint64_t>(auiDest) * 8, byteCount,
              static_cast<uint8_t*>(apNode) + static_cast<uint64_t>(auiStart) * 8, byteCount);
    memmove_s(static_cast<uint8_t*>(apNode) + (static_cast<uint64_t>(auiDest) + 7) * 8, byteCount,
              static_cast<uint8_t*>(apNode) + (static_cast<uint64_t>(auiStart) + 7) * 8, byteCount);
}
}   // namespace ns_BSTBTreePolicy_MoveLeft_BSFixedString_BSTScrapSet

// @f4 0x1427aa5d0  bscore/bstbtree.h:916
// BSTBTreePolicy_MoveRight_BSFixedString: moves a_count entries from a_from to a_to in both parallel arrays of a tree
// node (keys and values).

struct TreeNodeArrays
{
    void BSTBTreePolicy_MoveRight_BSFixedString(unsigned int a_from, unsigned int a_to, unsigned int a_count);

    void* keys[7];
    void* values[7];
};

void TreeNodeArrays::BSTBTreePolicy_MoveRight_BSFixedString(unsigned int a_from, unsigned int a_to, unsigned int a_count)
{
    if (a_to != a_from && a_count) {
        size_t bytes = static_cast<size_t>(a_count) * 8;
        memmove_s(&keys[a_to], bytes, &keys[a_from], bytes);
        memmove_s(&values[a_to], bytes, &values[a_from], bytes);
    }
}

// @f4 0x1427aa650  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_IFunction {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_IFunction()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_IFunction

// @f4 0x1427aa660  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScript_IFunction()
{
}

// @f4 0x1427aa670  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_PropertyTypeInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PropertyTypeInfo()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_PropertyTypeInfo

// @f4 0x1427aa680  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TypeInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TypeInfo()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TypeInfo

// @f4 0x1427aa690  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_PropertyTypeInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_PropertyTypeInfo(void*);

void BSTHashMapBase_QContainsKey_PropertyTypeInfo(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_PropertyTypeInfo(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_PropertyTypeInfo

// @f4 0x1427aa6a0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_PropertyTypeInfo {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Entry
{
    const char* key;
    uintptr_t valueStorage[8];
    Entry* next;
};

struct EntryTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    Entry* entries;
    Entry* chainEnd;

    Entry* Find(Entry* buckets, uint32_t hash, const char* const& key) const
    {
        Entry* found = 0;
        if (buckets)
        {
            Entry* entry = buckets + (size_t(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr in the 2019 PC symbols; placeholder name kept (template: BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVS)
bool BSTScatterTableKernel_QContainsKey_PropertyTypeInfo(const EntryTable* table, Entry* apTable, uint32_t auiHashValue, const char* const& aKey)
{
    return table->Find(apTable, auiHashValue, aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_PropertyTypeInfo

// @f4 0x1427aa710  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_PropertyTypeInfo {
struct HashEntry
{
    uint64_t key;                     // 0x00
    char pad08[0x40];
    HashEntry* next;        // 0x48: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry* entries;     // 0x20

    bool BSTScatterTableBase_QContainsKeyImpl_PropertyTypeInfo(const uint64_t* key);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool HashTable::BSTScatterTableBase_QContainsKeyImpl_PropertyTypeInfo(const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* entry = Find(this, entries, hash, aKey);
    return entry ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_PropertyTypeInfo

// @f4 0x1427aa870  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTScrapHashMap_IFunction {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_4(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSTScrapHashMap_IFunction(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_4(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTScrapHashMap_IFunction

// @f4 0x1427aa940  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScript_IFunction {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_5(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSScript_IFunction(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_5(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_IFunction

// @f4 0x1427aaa10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_6(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount

// @f4 0x1427aab20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PropertyTypeInfo {
struct Entry {
    uint64_t key;
    uint8_t pad_key[64];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_3(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_3(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PropertyTypeInfo

// @f4 0x1427aabf0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TypeInfo {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_4(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_TypeInfo(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_4(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TypeInfo

// @f4 0x1427aace0  bscore/bstbtree.h:767
namespace ns_BSTBTreePolicy_RemoveEntryFromNonLeaf_BSFixedString_BSTScrapSet {
struct SearchTree;

struct TreeEntry
{
    uint32_t key;
    uint32_t value;
};

struct TreeNode
{
    TreeEntry entries[6];
    TreeNode* children[7];
    uint32_t count;
};

void BSTBTreePolicy_HandleUnderflow_BSFixedString_BSTScrapSet(SearchTree* tree, TreeNode* parent, TreeNode* child,
                    uint32_t* underflow, uint32_t index);

// src: PC_PDB_2019 0x1427aace0
void BSTBTreePolicy_RemoveEntryFromNonLeaf_BSFixedString_BSTScrapSet(SearchTree* tree, TreeNode* apNode, TreeNode* apNextNode,
                    uint32_t* aruiHeightModified, uint32_t auiRight)
{
    const uint32_t newCount = apNextNode->count - 1;
    TreeNode* child = apNextNode->children[newCount + 1];
    if (child)
    {
        BSTBTreePolicy_RemoveEntryFromNonLeaf_BSFixedString_BSTScrapSet(tree, apNode, child, aruiHeightModified, auiRight);
        if (*aruiHeightModified)
            return BSTBTreePolicy_HandleUnderflow_BSFixedString_BSTScrapSet(tree, apNextNode, child, aruiHeightModified, apNextNode->count);
    }
    else
    {
        apNextNode->children[newCount + 1] = apNode->children[auiRight + 1];
        memcpy_s(&apNode->entries[auiRight], sizeof(TreeEntry), &apNextNode->entries[newCount], sizeof(TreeEntry));
        memcpy_s(&apNode->children[1] + auiRight, sizeof(TreeNode*), &apNextNode->children[1] + newCount, sizeof(TreeNode*));
        apNextNode->count = newCount;
        *aruiHeightModified = newCount < 3;
    }
}
}   // namespace ns_BSTBTreePolicy_RemoveEntryFromNonLeaf_BSFixedString_BSTScrapSet

// @f4 0x1427aadd0  bscore/bstbtree.h:326
namespace ns_BSTBTreePolicy_RemoveImpl_BSFixedString_BSTScrapSet {
namespace BSStringPool { struct Entry; }

template <class T> class BSTScrapSet { public: struct Entry; };


struct BSTBTreePolicyScrapNode {
    char pad00[0x30];
    BSTBTreePolicyScrapNode* pChild;
    char pad38[0x30];
    uint32_t uiCount;
};

struct BSTBTreePolicyNoOpFunctor {
    char unused;
};

extern "C" bool BSTBTreePolicy_RemoveEntry_BSFixedString_BSTScrapSet(void* self, BSTBTreePolicyScrapNode* apNode, uint32_t& arCollapse, BSFixedString const& arKey, BSTBTreePolicyNoOpFunctor* apFunctor);

template <class Key, class Value, class Entry, class Alloc, int N, int M>
class BSTBTreePolicy : public Alloc {
public:
    typedef BSTBTreePolicyScrapNode Node;
    typedef BSTBTreePolicyNoOpFunctor NoOpFunctor;

    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    bool RemoveImpl(Key const& arKey);
};

// src: PC_PDB_2019 0x1427aadd0
bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::RemoveImpl(BSFixedString const& arKey)
{
    Node* pNode = pRoot;
    if (pNode) {
        NoOpFunctor functor;
        uint32_t uiCollapse = 0;
        bool result = BSTBTreePolicy_RemoveEntry_BSFixedString_BSTScrapSet(this, pNode, uiCollapse, arKey, &functor);

        if (uiCollapse != 0 && pNode->uiCount == 0) {
            Node* pChild = pNode->pChild;
            if (pChild) {
                pRoot = pChild;
                (&pNode->pChild)[0] = pAvailNodes;
                pNode->uiCount = 0;
                pAvailNodes = pNode;
            }
        }

        uiActiveEntry -= static_cast<uint32_t>(result);
        return result;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_RemoveImpl_BSFixedString_BSTScrapSet

// @f4 0x1427aae60  bscore/BSTArray.inl:1173
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveLast {
uint64_t BSFixedString_dtor(uint64_t, uint32_t);

void BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveLast(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    BSFixedString_dtor(value2 + (static_cast<uint64_t>((value1 - 1)) * 8), (value1 - 1));
    *reinterpret_cast<uint32_t*>(self + 0x18) = (*reinterpret_cast<const uint32_t*>(self + 0x18) - 1);
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveLast

// @f4 0x1427aaee0  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_BSTScrapHashMap {
// BSTScatterTableBase_ReserveImpl_BSTScrapHashMap: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void BSTScatterTableBase_ReserveImpl_BSTScrapHashMap(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ReserveImpl_BSTScrapHashMap(uint32_t auiSize)
{
    if (auiSize && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < auiSize && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BSTScrapHashMap

// @f4 0x1427aaf80  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_IFunction_BSTScatterTableScrapAllocator {
// BSTScatterTableBase_ReserveImpl_IFunction_BSTScatterTableScrapAllocator: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void BSTScatterTableBase_ReserveImpl_IFunction_BSTScatterTableScrapAllocator(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ReserveImpl_IFunction_BSTScatterTableScrapAllocator(uint32_t auiSize)
{
    if (auiSize && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < auiSize && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_IFunction_BSTScatterTableScrapAllocator

// @f4 0x1427ab020  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_PropertyTypeInfo {
extern "C" void* ScrapHeap_Allocate(void* self, uint64_t size, uint32_t align);

struct Cls {
    uint8_t unk00[4];
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

extern "C" void BSTScatterTableBase_ReserveImpl_PropertyTypeInfo(Cls* self, uint32_t auiSize)
{
    if (auiSize == 0) {
        return;
    }
    if (self->unk20 != nullptr) {
        return;
    }
    if (self->unk04 != 0) {
        return;
    }
    uint32_t ebx = 1;
    uint32_t edx = ebx + 0x1e;
    if (auiSize > ebx) {
        do {
            uint32_t eax = edx;
            --edx;
            if (eax == 0) {
                break;
            }
            ebx += ebx;
        } while (ebx < auiSize);
    }
    void* rax = ScrapHeap_Allocate(self->unk18, static_cast<uint64_t>(ebx) * 0x50ULL, 0x10);
    self->unk20 = rax;
    if (rax != nullptr) {
        self->unk04 = ebx;
        self->unk08 = ebx;
        self->unk0c = ebx;
        if (ebx != 0) {
            uint8_t* p = static_cast<uint8_t*>(rax) + 0x48;
            uint32_t n = ebx;
            do {
                *reinterpret_cast<void**>(p) = nullptr;
                p += 0x50;
                --n;
            } while (n != 0);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_PropertyTypeInfo

// @f4 0x1427ab0c0  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_TypeInfo {
// BSTScatterTableBase_ReserveImpl_TypeInfo: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void BSTScatterTableBase_ReserveImpl_TypeInfo(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ReserveImpl_TypeInfo(uint32_t auiSize)
{
    if (auiSize && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < auiSize && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_TypeInfo

// @f4 0x1427ab160  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_Variable {
// Element held by the managed array: 0x20 bytes, with a link pointer at 0x18.
// src: reasoned name from the 0x20 stride and the pointer cleared at +0x18.
struct ManagedElement {
    uint64_t slot0;
    uint64_t slot8;
    uint64_t slot10;
    void*    link;          // +0x18
};

// The owning container.  src: reasoned name from the fields read/written here.
struct ManagedArray {
    uint32_t field0;
    uint32_t capacity;      // +4
    uint32_t size;          // +8
    uint32_t reserved;      // +0xc
    uint64_t field10;
    void*    allocator;     // +0x18
    void*    data;          // +0x20
};

extern "C" void* ScrapHeap_Allocate(void* allocator, size_t bytes, uint32_t alignment);

// src: modding community (BSTArray-family growth): allocate backing storage for a
// 32-byte-element array, sized to the next power of two, and clear each link.
void ReserveArrayStorage(ManagedArray* self, uint32_t auiSize)
{
    if (auiSize == 0)
        return;
    if (self->data != nullptr)
        return;
    if (self->capacity != 0)
        return;

    uint32_t cap = 1;
    uint32_t guard = cap + 30;
    if (auiSize > cap) {
        do {
            uint32_t prev = guard;
            --guard;
            if (prev == 0)
                break;
            cap += cap;
        } while (cap < auiSize);
    }

    void* block = ScrapHeap_Allocate(self->allocator, cap * sizeof(ManagedElement), 16);
    self->data = block;
    if (block == nullptr)
        return;

    self->capacity = cap;
    self->size = cap;
    self->reserved = cap;

    ManagedElement* elem = static_cast<ManagedElement*>(block);
    for (uint32_t i = cap; i != 0; --i) {
        elem->link = nullptr;
        ++elem;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_Variable

// @f4 0x1427ab2b0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class ScrapHeap;

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTSmartPointer_BSScript_PropertyGroupInfo_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1427ab340  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_4 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_IFunction(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_4(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_IFunction(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_4

// @f4 0x1427ab490  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_5 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_IFunction(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_5(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_IFunction(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_5

// @f4 0x1427ab5e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_6 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_6(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_6

// @f4 0x1427ab730  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_3 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t key;
    uint8_t data[0x40];
    Entry* next;
};


class Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(Entry* entries, uint32_t hash, const Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool Table::InsertEntry(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    if (entries) {
        uint32_t mask = cap - 1;
        Entry* slot = entries + (auiHashValue & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC_uint64(&bh, slot->key, 0);
        Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), apEntry, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_3

// @f4 0x1427ab8d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_4 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TypeInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_4(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TypeInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_4

// @f4 0x1427aba20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_4 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTScrapHashMap_IFunction(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_4(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSTScrapHashMap_IFunction(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_4

// @f4 0x1427abab0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_5 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSScript_IFunction(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_5(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSScript_IFunction(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_5

// @f4 0x1427abb40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_6 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_6(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_3(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_6

// @f4 0x1427abbd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_3 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PropertyTypeInfo(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_3(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_PropertyTypeInfo(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_3

// @f4 0x1427abc60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_4 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TypeInfo(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_4(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TypeInfo(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor_4

// @f4 0x1427abea0  bscore/bstbtree.h:898
namespace ns_BSTBTreePolicy_ShiftLeft_BSFixedString_BSTScrapSet {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, uint64_t destinationSize, const void* source, uint64_t count);

void BSTBTreePolicy_ShiftLeft_BSFixedString_BSTScrapSet(uint64_t* apNode, uint32_t auiEnd, uint32_t auiStart)
{
    uint32_t remaining = auiStart - auiEnd;
    if (remaining == 0)
        return;
    uint64_t size = (uint64_t)remaining * 8;
    memmove_s(apNode + auiEnd, size, apNode + auiEnd + 1, size);
    memmove_s(apNode + auiEnd + 7, size, apNode + auiEnd + 8, size);
}
}   // namespace ns_BSTBTreePolicy_ShiftLeft_BSFixedString_BSTScrapSet

// @f4 0x1427abf10  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_193429bc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_193429bc;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_193429bc9a476f2b0613b82566cacb70>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_193429bc_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_193429bc;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_193429bc

// @f4 0x1427abf90  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_42508bb0 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_42508bb0;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_42508bb0ea655875a10b84da51e7510d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_42508bb0_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_42508bb0;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_42508bb0

// @f4 0x1427ac010  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ba854661 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ba854661;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba8546611bc871ec2a1ca3d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ba854661_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ba854661;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ba854661

// @f4 0x1427ac090  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_193429bc {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_193429bc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda193429bcFuncImpl
{
    virtual Lambda193429bcFuncImpl* _Copy(void* where) = 0;
    virtual Lambda193429bcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda193429bcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda193429bcFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_193429bc

// @f4 0x1427ac0f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_42508bb0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_42508bb0...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda42508bb0FuncImpl
{
    virtual Lambda42508bb0FuncImpl* _Copy(void* where) = 0;
    virtual Lambda42508bb0FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda42508bb0FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda42508bb0FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_42508bb0

// @f4 0x1427ac150  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ba854661 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ba854661...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaba854661FuncImpl
{
    virtual Lambdaba854661FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaba854661FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaba854661FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaba854661FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ba854661

// @f4 0x1427ac1b0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_193429bc {
void BSScriptLinkerProcessor_lambda_193429bc_operator_call(void*, void*);

void* std_Func_impl_Do_call_lambda_193429bc(void* apArg1, void* apArg2)
{
    BSScriptLinkerProcessor_lambda_193429bc_operator_call(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_193429bc

// @f4 0x1427ac1d0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_42508bb0 {
void BSScriptLinkerProcessor_lambda_42508bb0_operator_call(void*, void*);

void* std_Func_impl_Do_call_lambda_42508bb0(void* apArg1, void* apArg2)
{
    BSScriptLinkerProcessor_lambda_42508bb0_operator_call(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_42508bb0

// @f4 0x1427ac1f0  VC/functional:239
class PinnedArrayAllocator;
void BSScript_LinkerProcessor_ConvertVariableType(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void std_Func_impl_Do_call_lambda_ba854661();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::std_Func_impl_Do_call_lambda_ba854661()
{
    BSScript_LinkerProcessor_ConvertVariableType(allocator);
}

// @f4 0x1427ac200  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_193429bc_0_Get_BSScriptLinkerProcessor {
struct Holder;

Holder* std_Callable_base_lambda_193429bc_0_Get_BSScriptLinkerProcessor(Holder* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_193429bc_0_Get_BSScriptLinkerProcessor

// @f4 0x1427ac210  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_193429bc_0_Get_BSScriptLinkerProcessor_2 {
// std_Callable_base_lambda_193429bc_0_Get_BSScriptLinkerProcessor_2: hands its argument back unchanged.
void* std_Callable_base_lambda_193429bc_0_Get_BSScriptLinkerProcessor_2(void* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_193429bc_0_Get_BSScriptLinkerProcessor_2

// @f4 0x1427ac220  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_42508bb0_0_Get_BSScriptLinkerProcessor {
void* std_Callable_base_lambda_42508bb0_0_Get_BSScriptLinkerProcessor(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_42508bb0_0_Get_BSScriptLinkerProcessor

// @f4 0x1427ac230  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_42508bb0_0_Get_BSScriptLinkerProcessor_2 {
void* std_Callable_base_lambda_42508bb0_0_Get_BSScriptLinkerProcessor_2(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_42508bb0_0_Get_BSScriptLinkerProcessor_2

// @f4 0x1427ac240  VC/xrefwrap:326
// std_Callable_base_lambda_ba854661_0_Get_BSScriptLinkerProcessor: hands its argument back unchanged.
void* std_Callable_base_lambda_ba854661_0_Get_BSScriptLinkerProcessor(void* self)
{
    return self;
}
