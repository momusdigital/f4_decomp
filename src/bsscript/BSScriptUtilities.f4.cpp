// Functions of bsscript/BSScriptUtilities in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSStorage.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x14270e450  bsscript/BSScriptUtilities.cpp:242
namespace ns_BSScript_Internal_ReadableStringTable_StringTableScrapPage_ReadStringIntoBuffer {

extern unsigned int BSFixedString_QEmptyString_local_static_guard;   // the first-use flags of the empty string below
extern BSFixedString BSFixedString_QEmptyString_empty;  // "empty"; src: PC_PDB_2019 data names
extern const char str_empty[];   // ""
void __cdecl atexit_BSFixedString_QEmptyString_empty();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };
}

// src: PC_PDB_2019 (BSStorage); slot 4 reads raw bytes (name assumed)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual BSStorageDefs::ErrorCode Read(unsigned long long auiNumBytes, void* apBuffer) const;
};

namespace BSScript
{
    namespace Internal
    {
        class ReadableStringTable
        {
        public:
            // src: PC_PDB_2019 (ReadableStringTable::StringEntry)
            class StringEntry
            {
            public:
                const char* pOriginalData;      // 0x00
                BSFixedString ConvertedString;   // 0x08
            };

            // src: PC_PDB_2019 (ReadableStringTable::StringTableScrapPage)
            class StringTableScrapPage
            {
            public:
                bool ReadStringIntoBuffer(const BSStorage& aInput, unsigned int aLength, StringEntry& arNewString);

                char Buffer[0x1000];
                char* pCurr;      // 0x1000
                const char* pEnd; // 0x1008
            };
        };

        // Reads a string of the given length into the page; the entry points at it (or at nothing when the read fails).
        // src: PC_PDB_2019 0x14270e450
        bool ReadableStringTable::StringTableScrapPage::ReadStringIntoBuffer(const BSStorage& aInput, unsigned int aLength, StringEntry& arNewString)
        {
            const bool bRead = aInput.Read(aLength, pCurr) == BSStorageDefs::kSuccess;
            if (bRead)
            {
                pCurr[aLength] = 0;
                arNewString.pOriginalData = pCurr;
                arNewString.ConvertedString = QEmptyString();
                pCurr += aLength + 1;
            }
            else
            {
                arNewString.pOriginalData = 0;
                arNewString.ConvertedString = QEmptyString();
            }
            return bRead;
        }
    }
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_StringTableScrapPage_ReadStringIntoBuffer

// @f4 0x14270eee0  bsscript/BSScriptUtilities.cpp:609
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_ReadableTypeTable_GetTypeIndexArray {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(RefCountPolicy<T>::Acquire(arPtr.pPtr)) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = arRhs.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
            RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t QSize() const { return this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


template <class T, class TAllocator, unsigned int uiPageSize>
class BSTObjectArena : public TAllocator
{
public:
    struct Page
    {
        T aData[uiPageSize];
        Page* pNext;
    };

    void RemoveHeadPage(bool abFree)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurrPage)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurrPage = 0;
        }
        else
        {
            pCurrHeadPos = pNext->aData;
        }
        if (abFree)
        {
            this->Deallocate(pHead);
            pHead = pNext;
        }
        else
        {
            pHead->pNext = pFreePages;
            pFreePages = pHead;
            pHead = pNext;
        }
    }

    void Clear(bool abFree)
    {
        while (uiSize)
        {
            ++pCurrHeadPos;
            if (pCurrHeadPos >= pHead->aData + uiPageSize)
            {
                RemoveHeadPage(abFree);
            }
            --uiSize;
        }
        while (pHead)
        {
            RemoveHeadPage(abFree);
        }
        ppTail = &pHead;
        pCurrPage = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFree)
        {
            while (pFreePages)
            {
                Page* pNext = pFreePages->pNext;
                this->Deallocate(pFreePages);
                pFreePages = pNext;
            }
        }
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurrPage;
    Page* pFreePages;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int uiSize;
};

template <class TKey, class TValue>
struct BSTScrapHashMap
{
    struct Entry
    {
        TKey Key;
        TValue Value;
        Entry* pNext;
    };

    const Entry* GetAtImpl(const Entry* apTable, unsigned int auiHash, const TKey& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = apTable + (auiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* pEntry = GetAtImpl(pTable, uiCRC, arKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    uint8_t pad00[0x0c];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    ScrapHeap* pScrapHeap;
    Entry* pTable;
};

namespace BSScript
{
namespace Internal
{

class ReadableTypeTable
{
public:
    struct SaveTypeInfo : public BSIntrusiveRefCounted
    {
        static void operator delete(void* apMemory)
        {
            if (apMemory)
            {
                ScrapHeap** ppHeap = static_cast<ScrapHeap**>(apMemory) - 1;
                (*ppHeap)->Deallocate(ppHeap);
            }
        }

        BSFixedString sParentType;
        BSScrapArray<unsigned int> kVariables;
    };

    bool GetTypeIndexArray(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const;

private:
    bool BuildTypeIndexArrayRecursive(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const;

public:
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pSaveTypeInfo;
};

bool ReadableTypeTable::GetTypeIndexArray(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const
{
    bool bSuccess = false;
    BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> pInfo;
    if (pSaveTypeInfo)
    {
        bSuccess = pSaveTypeInfo->GetAt(asType, pInfo) && pInfo;
        bool bDone = false;
        unsigned int uiTotalCount = 0;

        while (bSuccess && !bDone)
        {
            bDone = (pInfo->sParentType.pData == BSShaderDataEmptyPath().pData);
            uiTotalCount += pInfo->kVariables.QSize();
            if (!bDone)
            {
                bSuccess = pSaveTypeInfo->GetAt(pInfo->sParentType, pInfo) && pInfo;
            }
        }

        if (bSuccess)
        {
            if (uiTotalCount > 0)
            {
                arIndexArray.Clear(false);
                if (BuildTypeIndexArrayRecursive(asType, arIndexArray)) bSuccess = true; else bSuccess = false;
            }
            else
            {
                arIndexArray.Clear(true);
            }
        }
    }

    return bSuccess;
}

} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_ReadableTypeTable_GetTypeIndexArray
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14270f8b0  bsscript/BSScriptUtilities.cpp:759
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_ReadableTypeTable_BuildTypeIndexArrayRecursive {
// src: PC_PDB_2019 0x14270f8b0
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};


namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
void atexit_BSFixedString_QEmptyString_empty();


template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    void* unk00;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }
    template <class U, class A, unsigned int N>
    bool AppendTo(BSTObjectArena<U, A, N>& arArena) const;
};

struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }
    uint32_t uiRefCount;
};

template <class T, class RefMgr>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p && p->DecRef() == 0) delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o) {
        T* pOld = pObject;
        if (pOld != o.pObject) {
            pObject = o.pObject;
            if (pObject) pObject->IncRef();
            if (pOld && pOld->DecRef() == 0) delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
    T* pObject;
};

template <class K, class V>
class BSTScrapHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    bool GetAt(const K& akKey, V& arValue) const {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)akKey.pData, 0);
        Entry* pFound = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound) arValue = pFound->value;
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    ScrapHeap* pHeap;
    Entry* pEntries;
};

namespace BSScript {
namespace Internal {
class ReadableTypeTable {
public:
    class SaveTypeInfo : public BSIntrusiveRefCounted {
    public:
        static void operator delete(void* p) {
            void** pBlock = (void**)p - 1;
            ((ScrapHeap*)*pBlock)->Deallocate(pBlock);
        }
        BSFixedString sParentType;
        BSTArray<unsigned int, BSScrapArrayAllocator> kIndices;
    };

private:
    bool BuildTypeIndexArrayRecursive(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const;

    BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pSaveTypeInfo;
};

// src: PC_PDB_2019 0x14270f8b0
bool ReadableTypeTable::BuildTypeIndexArrayRecursive(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const
{
    BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> spInfo;
    if (!pSaveTypeInfo || !pSaveTypeInfo->GetAt(asType, spInfo) || !spInfo)
        return false;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    const BSFixedString& sParent = spInfo->sParentType;
    if (sParent != BSFixedString_QEmptyString_empty && !BuildTypeIndexArrayRecursive(sParent, arIndexArray))
        return false;
    if (!spInfo->kIndices.AppendTo(arIndexArray))
        return false;
    return true;
}
}
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_BuildTypeIndexArrayRecursive
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14270ffd0  bsscript/BSScriptUtilities.cpp:886
namespace ns_BSScript_Internal_WritableTypeTable_GetStructMap {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern unsigned int MemoryManager_Instance_uiinitFence;   // its initialisation state (2 = ready)


class MemoryManager
{
public:
	__forceinline static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer;
	}
	ScrapHeap* GetThreadScrapHeap();

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript
{
	class StructTypeInfo;
	class ObjectTypeInfo;
}

template <class T, class R> class BSTSmartPointer
{
public:
	T* pPtr;
};

template <class K, class V> class BSTScrapHashMap
{
public:
	BSTScrapHashMap();

	__forceinline static void* operator new(size_t auiSize)
	{
		ScrapHeap* pHeap = MemoryManager::GetSingleton().GetThreadScrapHeap();
		ScrapHeap** pBlock = (ScrapHeap**)pHeap->Allocate(auiSize + 8, 8);
		if (pBlock)
		{
			*pBlock = pHeap;
			++pBlock;
		}
		return pBlock;
	}
	static void operator delete(void*) {}

	char pad[0x30];
};

namespace BSScript
{
	namespace Internal
	{
		class WritableTypeTable
		{
		public:
			BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >& GetStructMap();

			BSTScrapHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pObjTypeMap;
			BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pStructTypeMap;
		};

		// src: PC_PDB_2019 0x14270ffd0
		BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >& WritableTypeTable::GetStructMap()
		{
			if (!pStructTypeMap)
				pStructTypeMap = new BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >;
			return *pStructTypeMap;
		}
	}
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_GetStructMap

// @f4 0x142710470  bsscript/BSScriptUtilities.cpp:1076
namespace ns_BSScript_Internal_NativeFunctionStub_GetVarNameForStackIndex {
extern "C" int __cdecl atexit(void (__cdecl* func)(void));


namespace BSScript {

struct VDescEntry_
{
    BSFixedString kName;
    uint64_t kType;
};

}

extern "C" uint32_t BSScript_Internal_VDescTable_QEmpty_local_static_guard;
extern "C" BSScript::VDescEntry_ BSScript_Internal_VDescTable_QEmpty_instance;
extern "C" void __cdecl atexit_BSScript_Internal_VDescTable_QEmpty_instance(void);
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" const char str_empty[];
extern "C" void __cdecl atexit_BSFixedString_QEmptyString_empty(void);

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();
    volatile long uiRefCount;
};

namespace Internal {

class NativeFunctionStub : public IFunction
{
public:
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const;
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    uint64_t kRetType;
    struct VDescTable_
    {
        const VDescEntry_& GetEntry(unsigned int idx) const;
        VDescEntry_* pEntries;
        uint16_t uiParamCount;
        uint16_t uiTotalEntries;
    } kDescTable;
};

inline const VDescEntry_& NativeFunctionStub::VDescTable_::GetEntry(unsigned int idx) const
{
    if (idx < uiTotalEntries)
        return pEntries[idx];
    if (!(BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1))
    {
        BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
        new (&BSScript_Internal_VDescTable_QEmpty_instance.kName) BSFixedString();
        BSScript_Internal_VDescTable_QEmpty_instance.kType = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Internal_VDescTable_QEmpty_instance.kType) = 0;
        atexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
    }
    return BSScript_Internal_VDescTable_QEmpty_instance;
}

// src: PC_PDB_2019 0x142710470
bool NativeFunctionStub::GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& arsVariableName) const
{
    const bool bValid = auiIndex < kDescTable.uiTotalEntries;
    if (bValid)
    {
        arsVariableName = kDescTable.GetEntry(auiIndex).kName;
    }
    else
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        arsVariableName = BSFixedString_QEmptyString_empty;
    }
    return bValid;
}

} }
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetVarNameForStackIndex

// @f4 0x1427107c0  bsscript/BSScriptUtilities.cpp:1226
namespace ns_BSScript_StringAsType {
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *QString() const;
  bool operator==(const BSFixedString &rhs) const { return entry == rhs.entry; }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *held = ptr;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
};
namespace BSScript {
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  long refCount;
  char metadata[0x5c];
  unsigned linkState;
};
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo();
  long refCount;
  char metadata[0x34];
  unsigned linkState : 2;
};
class TypeInfo {
public:
  enum RawType {
    None,
    Object,
    String,
    Integer,
    Float,
    Bool,
    Var,
    Struct,
    ObjectArray = 11,
    StringArray,
    IntegerArray,
    FloatArray,
    BoolArray,
    VarArray
  };
  union Data {
    unsigned __int64 bits;
    RawType raw;
    Data() : bits(0) {}
  };
  Data data;
  TypeInfo(RawType type = None) { data.raw = type; }

  TypeInfo(const BSTSmartPointer<ObjectTypeInfo> &, bool);
  TypeInfo(const BSTSmartPointer<StructTypeInfo> &, bool);
};
class IVirtualMachine {
public:
  struct Dispatch {
    void *first[8];
    bool (*objectType)(IVirtualMachine *, const BSFixedString &,
                       BSTSmartPointer<ObjectTypeInfo> &);
    void *beforeStruct[10];
    bool (*structType)(IVirtualMachine *, const BSFixedString &,
                       BSTSmartPointer<StructTypeInfo> &);
  } *vtable;
};
bool StringIsArrayType(const char *, BSFixedString &);
bool StringIsStructType(const char *, BSFixedString &);
bool StringAsType(const BSFixedString &, IVirtualMachine &, TypeInfo &);
} // namespace BSScript
extern BSFixedString sNoneTypeC_BSScriptUtilities, sStringTypeC_BSScriptUtilities, sIntTypeC_BSScriptUtilities, sFloatTypeC_BSScriptUtilities,
    sBoolTypeC_BSScriptUtilities, sVarTypeC_BSScriptUtilities;
// src: PC_PDB_2019 0x1427107c0
bool BSScript::StringAsType(const BSFixedString &asType, IVirtualMachine &arVM,
                            TypeInfo &arTypeInfo) {
  bool success = true;
  BSFixedString selementType(asType);
  bool array = StringIsArrayType(asType.QString(), selementType);
  if (selementType == sNoneTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo();
  else if (selementType == sStringTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::StringArray : TypeInfo::String);
  else if (selementType == sIntTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::IntegerArray : TypeInfo::Integer);
  else if (selementType == sFloatTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::FloatArray : TypeInfo::Float);
  else if (selementType == sBoolTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::BoolArray : TypeInfo::Bool);
  else if (selementType == sVarTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::VarArray : TypeInfo::Var);
  else {
    BSFixedString sobjType(selementType);
    if (StringIsStructType(selementType.QString(), sobjType)) {
      BSTSmartPointer<StructTypeInfo> structType;
      if (arVM.vtable->structType(&arVM, selementType, structType) &&
          structType.ptr && structType.ptr->linkState == 3)
        arTypeInfo = TypeInfo(structType, array);
      else {
        arTypeInfo = TypeInfo();
        success = false;
      }
    } else {
      BSTSmartPointer<ObjectTypeInfo> objType;
      if (arVM.vtable->objectType(&arVM, sobjType, objType) && objType.ptr &&
          objType.ptr->linkState == 3)
        arTypeInfo = TypeInfo(objType, array);
      else {
        arTypeInfo = TypeInfo();
        success = false;
      }
    }
  }
  return success;
}
}   // namespace ns_BSScript_StringAsType

// @f4 0x1427114f0  bsscript/BSScriptUtilities.cpp:903
namespace ns_BSScriptUtilities_lambda_7a04f86c_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kNone = 0
    };

    struct StreamBuffer
    {
        size_t Capacity;
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned char* pHead;
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual int Seek(unsigned __int64, int) const = 0;
    virtual int Read(unsigned __int64, unsigned char*) const = 0;
    virtual int Write(unsigned __int64, const unsigned char*) = 0;

    unsigned int uiRefCount;                      // 0x08
    BSStorageDefs::StreamBuffer* upStreamBuffer;  // 0x10
    bool UseStreamBuffer;                         // 0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
    template <class T> BSStorageDefs::ErrorCode Write(T akValue);

    template <class T> __forceinline int WriteData(T akValue)
    {
        int eError;
        if (UseStreamBuffer && upStreamBuffer) {
            eError = PrepareStreamBuffer(sizeof(T));
            if (!eError) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pHead) = akValue;
                pBuffer->pHead += sizeof(T);
            }
        } else {
            eError = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&akValue));
        }
        return eError;
    }
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(0)
    {
        Attach(arOther.pPtr);
    }

    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0) {
            delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

private:
    void Attach(T* const& pOther)
    {
        if (pPtr != pOther) {
            if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0) {
                delete pPtr;
            }
            pPtr = pOther;
            if (pPtr) {
                _InterlockedIncrement(&pPtr->iRefCount);
            }
        }
    }

    T* pPtr;
};

template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage, class Hash, class Alloc, int N>
struct BSTScatterTableTraits;

extern char BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator[];   // scatter table sentinel

template <class Traits>
class BSTScatterTableBase
{
public:
    BSTScatterTableBase() :
        uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator),
        pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0)
    {}

    unsigned int uiPad;      // 0x00
    unsigned int uiCapacity; // 0x04
    unsigned int uiFree;     // 0x08
    unsigned int uiGood;     // 0x0C
    const void* pSentinel;   // 0x10
    ScrapHeap* pScrapHeap;   // 0x18
    void* pEntries;          // 0x20

protected:
    ~BSTScatterTableBase();
};

struct BSTScrapHashMapPad
{
    unsigned __int64 uiPad;
};

template <class Key, class Value>
class BSTScrapHashMap :
    public BSTScrapHashMapPad,
    public BSTScatterTableBase<BSTScatterTableTraits<
        Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int>& arOutMemberVariableHash,
                             bool abIncludeParents) const;
        unsigned int GetVariableCount() const;
        bool IsLinked() const { return eLinkedValid == 3; }
        unsigned int GetOwnVariableCount() const { return uiVariableCount; }

        volatile long iRefCount;                         // 0x08
        BSFixedString sName;                             // 0x10
        BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo; // 0x18
        char pad20[0x20];                                // 0x20
        unsigned int eLinkedValid : 2;                   // 0x40
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
    };

    namespace Internal
    {
        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;
        };
    }
}

struct VariableTypeClosure
{
    VariableTypeClosure(const BSTSmartPointer<BSScript::ObjectTypeInfo>& arType) : apObjTypeInfo(arType) {}
    const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjTypeInfo;
};

// The fifth argument points to the variable type visitor captured on the stack.
extern bool BSScript_Internal_SortAndWriteVarEntries_lambda_70ad86ec(BSStorage& arOutput, const BSScript::Internal::WritableStringTable& arStrings,
                          const BSTScrapHashMap<BSFixedString, unsigned int>& arVariableHash,
                          unsigned int auiParentCount, const VariableTypeClosure& arGetType);

struct WriteTypeClosure
{
    bool& bSuccess;
    const BSScript::Internal::WritableStringTable& rStringTable;
    BSStorage& rStorage;
};

// The visitor receives its captures in the first argument, followed by the name and type.
// src: PC_PDB_2019 0x1427114f0
BSContainer::ForEachResult BSScriptUtilities_lambda_7a04f86c_operator_call(WriteTypeClosure* apClosure, const BSFixedString& asTypeName,
                                         const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjTypeInfo)
{
    apClosure->bSuccess = apClosure->bSuccess &&
        apClosure->rStringTable.WriteString(apClosure->rStorage, asTypeName);

    BSTSmartPointer<BSScript::ObjectTypeInfo> pParent = apObjTypeInfo->pParentTypeInfo;
    if (pParent.get()) {
        apClosure->bSuccess = apClosure->bSuccess &&
            apClosure->rStringTable.WriteString(apClosure->rStorage, pParent->sName);
    } else {
        apClosure->bSuccess = apClosure->bSuccess &&
            apClosure->rStringTable.WriteString(apClosure->rStorage, BSFixedString::QEmptyString());
    }

    if (apObjTypeInfo->IsLinked()) {
        apClosure->bSuccess = apClosure->bSuccess &&
            apClosure->rStorage.Write<unsigned int>(apObjTypeInfo->GetOwnVariableCount()) == BSStorageDefs::kNone;
        if (apClosure->bSuccess) {
            BSTScrapHashMap<BSFixedString, unsigned int> variableHash;
            apObjTypeInfo->GetVariableHash(variableHash, false);
            apClosure->bSuccess = BSScript_Internal_SortAndWriteVarEntries_lambda_70ad86ec(apClosure->rStorage, apClosure->rStringTable, variableHash,
                                                pParent.get() ? pParent->GetVariableCount() : 0,
                                                VariableTypeClosure(apObjTypeInfo));
        }
    } else {
        apClosure->bSuccess = apClosure->bSuccess && apClosure->rStorage.WriteData<unsigned int>(0) == 0;
    }
    return apClosure->bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BSScriptUtilities_lambda_7a04f86c_operator_call

// @f4 0x142711780  bsscript/BSScriptUtilities.cpp:946
namespace ns_BSScriptUtilities_lambda_0a851708_operator_call {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
struct StreamBuffer {
  size_t Capacity;
  MemoryManager::AutoScrapBuffer Buffer;
  unsigned char *pHead;
};
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64, const unsigned char *) = 0;

  unsigned int uiRefCount;                     // 0x08
  BSStorageDefs::StreamBuffer *upStreamBuffer; // 0x10
  bool UseStreamBuffer;                        // 0x18

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  // header template (Write<unsigned int> kept out of line at 0x1404447e0; MSVC inlines it at one call here)
  template <class T> BSStorageDefs::ErrorCode Write(T akValue) {
    BSStorageDefs::ErrorCode eError;
    if (UseStreamBuffer && upStreamBuffer) {
      eError = PrepareStreamBuffer(sizeof(T));
      if (!eError) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<T *>(pBuffer->pHead) = akValue;
        pBuffer->pHead += sizeof(T);
      }
    } else {
      eError = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&akValue));
    }
    return eError;
  }
};

template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage, class Hash, class Alloc, int N> struct BSTScatterTableTraits;

extern char BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator[]; // scatter table sentinel

template <class Traits> class BSTScatterTableBase {
public:
  BSTScatterTableBase()
      : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator),
        pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}
  unsigned int uiPad;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  const void *pSentinel;
  ScrapHeap *pScrapHeap;
  void *pEntries;

protected:
  ~BSTScatterTableBase();
};
struct BSTScrapHashMapPad {
  unsigned __int64 uiPad;
};
template <class Key, class Value>
class BSTScrapHashMap
    : public BSTScrapHashMapPad,
      public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

namespace BSScript {
// PDB: bsscript/bsscriptstructtypeinfo.h, 0x70 bytes (fields this function touches)
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int> &arOutMemberVariableHash) const;
  unsigned int iRefCount;                                    // BSIntrusiveRefCounted (IComplexType)
  BSFixedString sName;                                       // 0x10
  void *pContainingObjTypeInfo;                              // 0x18: BSTSmartPointer<ObjectTypeInfo>
  struct : BSTArrayHeapAllocator, BSTArrayBase {} Variables; // 0x20: BSTArray<StructVar> (nested type: layout only)
  char VarNameIndexMap[0x30];                                // 0x38: BSTHashMap<BSFixedString, unsigned int>
  int eLinkedValid;                                          // 0x68: LinkValidState (3 = linked)
};
namespace Internal {
class WritableStringTable {
public:
  bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
};
}
}

template <class T> class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

// the inner lambda of SortAndWriteVarEntries<lambda_3074a605> captures the struct type by reference
struct VariableTypeClosure {
  const BSTSmartPointer<BSScript::StructTypeInfo> &apStructTypeInfo;
};
// BSScript::Internal::`anonymous namespace'::SortAndWriteVarEntries<lambda_3074a605>
extern bool BSScript_Internal_SortAndWriteVarEntries_lambda_3074a605(BSStorage &arOutput, const BSScript::Internal::WritableStringTable &arStrings,
                          const BSTScrapHashMap<BSFixedString, unsigned int> &arVariableHash, unsigned int auiParentCount,
                          const VariableTypeClosure &arGetType);

// captures of lambda_0a851708 (BSScriptUtilities.cpp), in capture order
struct WriteTypeClosure {
  bool &bSuccess;
  const BSScript::Internal::WritableStringTable &rStringTable;
  BSStorage &rStorage;
};

// <lambda_0a85170852a15ac57c5d1fca0283d6a4>::operator(), written as a plain function over its closure
// src: PC_PDB_2019 0x142711780
BSContainer::ForEachResult BSScriptUtilities_lambda_0a851708_operator_call(WriteTypeClosure *apClosure, const BSFixedString &asTypeName,
                                         const BSTSmartPointer<BSScript::StructTypeInfo> &apStructTypeInfo) {
  apClosure->bSuccess = apClosure->bSuccess && apClosure->rStringTable.WriteString(apClosure->rStorage, asTypeName);
  if (apStructTypeInfo->eLinkedValid == 3) {
    apClosure->bSuccess = apClosure->bSuccess &&
                          apClosure->rStorage.Write<unsigned int>(apStructTypeInfo->Variables.size) == BSStorageDefs::kNone;
    if (apClosure->bSuccess) {
      BSTScrapHashMap<BSFixedString, unsigned int> variableHash;
      apStructTypeInfo->GetVariableHash(variableHash);
      VariableTypeClosure getType = {apStructTypeInfo};
      apClosure->bSuccess = BSScript_Internal_SortAndWriteVarEntries_lambda_3074a605(apClosure->rStorage, apClosure->rStringTable, variableHash, 0, getType);
    }
  } else {
    apClosure->bSuccess = apClosure->bSuccess && apClosure->rStorage.Write<unsigned int>(0) == BSStorageDefs::kNone;
  }
  return apClosure->bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BSScriptUtilities_lambda_0a851708_operator_call

// @f4 0x142711ef0  bsscript/BSScriptUtilities.cpp:85
namespace ns_BSScriptUtilities_lambda_f85adb58_operator_call {
// <lambda_f85adb581cccb68194607cd78f76c131>::operator()
// src: PC_PDB_2019 0x142711ef0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }



namespace BSScript {

class TypeInfo
{
public:
    TypeInfo() : uiRawType(0) {}
    unsigned __int64 uiRawType;
};

bool TypeAsString(const TypeInfo& arType, BSFixedString& arString);

class ObjectTypeInfo
{
public:
    TypeInfo GetVariable(const BSFixedString& arName, bool abIncludeParents) const;
};

namespace Internal {
class WritableStringTable
{
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& arString) const;
};
}

}

template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct TypeHolder
{
    BSTSmartPointer<BSScript::ObjectTypeInfo> spType;
};

struct Lambda
{
    bool& rbSuccess;
    BSStorage& rStorage;
    TypeHolder* const& rpHolder;
    const BSScript::Internal::WritableStringTable& rStringTable;
    BSContainer::ForEachResult operator()(const BSFixedString& arName) const;
};

BSContainer::ForEachResult Lambda::operator()(const BSFixedString& arName) const
{
    BSScript::TypeInfo kType = rpHolder->spType->GetVariable(arName, true);
    const BSScript::Internal::WritableStringTable& kTable = rStringTable;
    BSStorage& kStorage = rStorage;
    bool bResult = kTable.WriteString(kStorage, arName);
    {
        BSFixedString kTypeName;
        BSScript::TypeAsString(kType, kTypeName);
        bResult = bResult && kTable.WriteString(kStorage, kTypeName);
    }
    rbSuccess = bResult;
    return rbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BSScriptUtilities_lambda_f85adb58_operator_call

// @f4 0x142712a80  bscore/BSTScatterTable.h:962
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_KillTable_ReadableTypeTable {
#define BSTARRAY_SPECIAL_MEMBERS




struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    ~ScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct SaveTypeInfo
{
    volatile long refCount;
    uint32_t pad04;
    BSFixedString name;
    ScrapArray entries;
};

struct SaveTypeInfoBlock
{
    ScrapHeap* heap;
    SaveTypeInfo info;
};

struct ScatterEntry
{
    BSFixedString key;
    SaveTypeInfo* value;
    ScatterEntry* next;
};

typedef void (*KillFunctor)(const BSFixedString&, SaveTypeInfo* const&);

struct ScatterTable
{
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    uint64_t pad10;
    ScrapHeap* heap;
    ScatterEntry* table;

    void BSTScatterTableBase_KillTable_ReadableTypeTable(KillFunctor functor, bool freeMemory);
};

void ScatterTable::BSTScatterTableBase_KillTable_ReadableTypeTable(KillFunctor aFunctor, bool abFreeMemory)
{
    ScatterEntry* entry = table;
    if (entry)
    {
        uint32_t remaining = size;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    aFunctor(entry->key, entry->value);
                    SaveTypeInfo* value = entry->value;
                    entry->next = 0;
                    if (value && _InterlockedDecrement(&value->refCount) == 0)
                    {
                        value->~SaveTypeInfo();
                        SaveTypeInfoBlock* block = (SaveTypeInfoBlock*)((char*)value - 8);
                        block->heap->Deallocate(block);
                    }
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory)
        {
            heap->Deallocate(table);
            size = 0;
            table = 0;
        }
    }
    else
    {
        size = 0;
    }
    freeCount = size;
    lastFree = size;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ReadableTypeTable
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142713040  bsscript/BSScriptUtilities.cpp:109
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_ReadAndParseVars_lambda_32c3ff86_lambda_c8deec35 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS



namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_vftable;
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_vftable;
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_vftable;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline explicit BSScrapArray(unsigned int auiReserve) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    size = 0;
    InitialReserve(functor, Max(auiReserve, 0), sizeof(T));
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  static unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }
  __forceinline void push_back(const T &arValue) {
    unsigned int uiIndex = AddUninitialized(
        static_cast<const IAllocatorFunctor &>(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this)),
        capacity, sizeof(T));
    if (uiIndex != 0xffffffff)
      new (static_cast<T *>(data) + uiIndex) T(arValue);
  }
};

template <class K, class V>
struct BSTScatterTableEntry {
  K first;
  V second;
  BSTScatterTableEntry *pNext;
};

template <class K, class V>
class BSTScrapHashMap {
public:
  typedef BSTScatterTableEntry<K, V> Entry;

  static unsigned int Hash(const K &arKey) {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64 *>(&arKey), 0);
    return uiHash;
  }
  __forceinline const Entry *Find(const K &arKey) const {
    unsigned int uiHash = Hash(arKey);
    const Entry *pResult = 0;
    if (pEntries) {
      const Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->first.pData == arKey.pData) {
            pResult = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    return pResult;
  }
  __forceinline bool GetAt(const K &arKey, V &arValue) const {
    const Entry *pEntry = Find(arKey);
    bool bFound = pEntry != 0;
    if (bFound)
      arValue = pEntry->second;
    return bFound;
  }

  unsigned __int64 uiPad0;
  unsigned int uiPad;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  const Entry *pSentinel;
  void *pAllocator;
  const Entry *pEntries;
};

template <class T>
class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

namespace BSScript {
class TypeInfo {
public:
  union Data {
    unsigned __int64 uiBits;
    int iRaw;
    Data() : uiBits(0) {}
  };
  TypeInfo() { data.iRaw = 0; }
  bool operator==(const TypeInfo &arRhs) const { return data.uiBits == arRhs.data.uiBits; }
  Data data;
};

class StructTypeInfo {
public:
  TypeInfo GetVariable(const BSFixedString &asName, bool abCheckValid) const;
};

class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

// Q14: only the slot used is real; 61 slots precede PostCachedError.
class IVirtualMachine {
public:
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
  virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
  virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
  virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
  virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
  virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
  virtual void v60();
  virtual void PostCachedError(const ICachedErrorMessage &aMessage, int aeSeverity);
};

bool StringAsType(const BSFixedString &asType, IVirtualMachine &arVM, TypeInfo &arTypeInfo);

namespace Internal {
class ReadableStringTable {
public:
  bool ReadString(const BSStorage &aInput, BSFixedString &arString) const;
};

// Q14: stand-in for the CachedErrorMessageImpl<lambda> classes: the lambdas'
// generated functions cannot be built, so the vptr is stored by address.
class __declspec(novtable) CachedLambdaErrorMessageBase : public ICachedErrorMessage {
public:
  explicit CachedLambdaErrorMessageBase(const char *apVtable) {
    *reinterpret_cast<const void **>(this) = apVtable;
  }
};

class __declspec(novtable) CachedLambdaErrorMessage : public CachedLambdaErrorMessageBase {
  const void *pFunctor;
  BSFixedString sCache;

public:
  CachedLambdaErrorMessage(const char *apVtable, const void *apFunctor)
      : CachedLambdaErrorMessageBase(apVtable), pFunctor(apFunctor) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

// Q14: the lambdas' captures ([&] in the game's source).
struct ValidateClosure {
  const BSTSmartPointer<BSScript::StructTypeInfo> &arStructType;
  bool operator()(const BSFixedString &asName, const BSScript::TypeInfo &arType) const {
    return arType == arStructType->GetVariable(asName, true);
  }
};
struct AddClosure;
extern void BSScriptUtilities_lambda_c8deec35_operator_call(const AddClosure *self, BSScrapArray<unsigned int> &arIndices);

struct TypeErrorCaptures {
  const BSFixedString *psVarName;
  const bool *pbIsStruct;
  const BSFixedString *psObjTypeName;
  const BSFixedString *psVarTypeName;
};
struct NameErrorCaptures {
  const BSFixedString *psVarName;
  const bool *pbIsStruct;
  const BSFixedString *psObjTypeName;
};

// src: PC_PDB_2019 0x142713040
bool BSScript_Internal_ReadAndParseVars_lambda_32c3ff86_lambda_c8deec35(const BSStorage &aInput, const BSScript::Internal::ReadableStringTable &aStringTable,
                   BSScript::IVirtualMachine &arVM, unsigned int auiCount,
                   const BSFixedString &asObjTypeName, bool abIsStruct, bool abParseVars,
                   const BSTScrapHashMap<BSFixedString, unsigned int> &aVarLookup,
                   const ValidateClosure &aValidateTypeFunctor, const AddClosure &aAddTypeFunctor) {
  using BSScript::Internal::CachedLambdaErrorMessage;
  bool bSuccess = true;
  BSScrapArray<unsigned int> varIndiciesA(auiCount);
  for (unsigned int i = 0; bSuccess && i < auiCount; ++i) {
    BSFixedString svarName;
    BSFixedString svarTypeName;
    bSuccess = aStringTable.ReadString(aInput, svarName) &&
               aStringTable.ReadString(aInput, svarTypeName);
    if (bSuccess && abParseVars) {
      unsigned int uiIndex;
      bool bFailed = true;
      if (aVarLookup.GetAt(svarName, uiIndex)) {
        BSScript::TypeInfo kvarType;
        if (BSScript::StringAsType(svarTypeName, arVM, kvarType)) {
          // Q14: the result is bound to a reference.
          const bool &bValid = aValidateTypeFunctor(svarName, kvarType);
          if (!bValid) {
            TypeErrorCaptures captures = {&svarName, &abIsStruct, &asObjTypeName, &svarTypeName};
            CachedLambdaErrorMessage error(&BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_vftable, &captures);
            arVM.PostCachedError(error, 1);
          } else {
            varIndiciesA.push_back(uiIndex);
            bFailed = false;
          }
        } else {
          TypeErrorCaptures captures = {&svarName, &abIsStruct, &asObjTypeName, &svarTypeName};
          CachedLambdaErrorMessage error(&BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_vftable, &captures);
          arVM.PostCachedError(error, 1);
        }
      } else {
        NameErrorCaptures captures = {&svarName, &abIsStruct, &asObjTypeName};
        CachedLambdaErrorMessage error(&BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_vftable, &captures);
        arVM.PostCachedError(error, 1);
      }
      if (bFailed)
        varIndiciesA.push_back(0xffffffff);
    }
  }
  if (bSuccess && abParseVars)
    BSScriptUtilities_lambda_c8deec35_operator_call(&aAddTypeFunctor, varIndiciesA);
  return bSuccess;
}
}   // namespace ns_BSScript_Internal_ReadAndParseVars_lambda_32c3ff86_lambda_c8deec35
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142713400  bsscript/BSScriptUtilities.cpp:109
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_ReadAndParseVars_lambda_4b21981f_lambda_3175fb01 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  bool operator==(const BSFixedString &aRhs) const {
    return pData == aRhs.pData;
  }

  BSStringPool::Entry *pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                 unsigned int aInitialValue);
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(uint32_t auiReserve) {
    size = 0;
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                   Max(auiReserve, 0), sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  static uint32_t Max(uint32_t a, uint32_t b) { return a > b ? a : b; }
  uint32_t AddSlot() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, capacity, sizeof(T));
  }
  __forceinline void push_back(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    if (uiIndex != 0xffffffff)
      new (static_cast<T *>(data) + uiIndex) T(arItem);
  }
};

template <class K, class V> struct BSTScatterTableEntry {
  K first;
  V second;
  BSTScatterTableEntry *pNext;
};

template <class K, class V> class BSTScrapHashMap {
public:
  typedef BSTScatterTableEntry<K, V> Entry;

  __forceinline const Entry *Find(const K &arKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(
        uiHash, *reinterpret_cast<const unsigned __int64 *>(&arKey), 0);
    const Entry *pResult = 0;
    if (pEntries) {
      const Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->first == arKey) {
            pResult = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    return pResult;
  }
  __forceinline bool GetAt(const K &arKey, V &arValue) const {
    const Entry *pEntry = Find(arKey);
    bool bFound = pEntry != 0;
    if (bFound)
      arValue = pEntry->second;
    return bFound;
  }

  unsigned __int64 uiPad00;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  const Entry *pSentinel;
  void *pAllocator;
  const Entry *pEntries;
};

template <class T> class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

namespace BSScript {
class TypeInfo {
public:
  union {
    unsigned int uiRawType;
    void *pComplexTypeInfo;
  } data;
  TypeInfo() {
    data.pComplexTypeInfo = 0;
    data.uiRawType = 0;
  }
  bool operator==(const TypeInfo &arRhs) const {
    return data.pComplexTypeInfo == arRhs.data.pComplexTypeInfo;
  }
};

class ObjectTypeInfo {
public:
  TypeInfo GetVariable(const BSFixedString &asName, bool abCheckValid) const;
};

class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
};

class IVirtualMachine {
public:
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot60();
  virtual void PostCachedErrorToLogger(const ICachedErrorMessage &arMessage,
                                       int aeSeverity);
};

bool StringAsType(const BSFixedString &asType, IVirtualMachine &arVM,
                  TypeInfo &arTypeInfo);
} // namespace BSScript

extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_vftable;
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_vftable;
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_vftable;

namespace BSScript {
namespace Internal {
class ReadableStringTable {
public:
  bool ReadString(const BSStorage &arInput, BSFixedString &arsString) const;
};

// Q14: the game's three error messages are instances for lambda types, whose
// vtable symbol names source cannot reproduce. The base stores the game's
// vtable by its address.
template <const char *Table>
class __declspec(novtable) StoredErrorMessage : public ICachedErrorMessage {
public:
  __forceinline StoredErrorMessage() {
    *reinterpret_cast<const char **>(this) = Table;
  }
};

template <class T, const char *Table>
class __declspec(novtable) CachedErrorMessageImpl
    : public StoredErrorMessage<Table> {
public:
  explicit CachedErrorMessageImpl(const T &arText) : rMessage(arText) {}

  const T &rMessage;
  BSFixedString sCache;
};
} // namespace Internal
} // namespace BSScript

struct ValidateTypeClosure {
  const BSTSmartPointer<BSScript::ObjectTypeInfo> &spObjTypeInfo;
  bool operator()(const BSFixedString &asName,
                  const BSScript::TypeInfo &arType) const {
    return arType == spObjTypeInfo->GetVariable(asName, true);
  }
};

// The second lambda's body is kept out of line at 0x142710f30.
struct AddTypeClosure {
  void BSScriptUtilities_lambda_3175fb01_operator_call(BSScrapArray<uint32_t> &arIndicies) const;
};

struct MissingVariableText {
  const BSFixedString &sName;
  const bool &bIsStruct;
  const BSFixedString &sObjTypeName;
};

struct VariableTypeText {
  const BSFixedString &sName;
  const bool &bIsStruct;
  const BSFixedString &sObjTypeName;
  const BSFixedString &sTypeName;
};

using BSScript::IVirtualMachine;
using BSScript::TypeInfo;
using BSScript::Internal::CachedErrorMessageImpl;
using BSScript::Internal::ReadableStringTable;

// BSScript::Internal::`anonymous namespace'::ReadAndParseVars. Its template
// arguments are two lambdas, so the target keeps its FUN_ name.
// src: PC_PDB_2019 0x142713400
bool BSScript_Internal_ReadAndParseVars_lambda_4b21981f_lambda_3175fb01(
    const BSStorage &aInput, const ReadableStringTable &aStringTable,
    IVirtualMachine &arVM, unsigned int auiCount,
    const BSFixedString &asObjTypeName, bool abIsStruct, bool abParseVars,
    const BSTScrapHashMap<BSFixedString, unsigned int> &aVarLookup,
    const ValidateTypeClosure &aValidateTypeFunctor,
    const AddTypeClosure &aAddTypeFunctor) {
  bool bResult = true;
  BSScrapArray<uint32_t> varIndiciesA(auiCount);
  for (unsigned int i = 0; bResult && i < auiCount; ++i) {
    BSFixedString svarName;
    BSFixedString svarTypeName;
    bResult = aStringTable.ReadString(aInput, svarName) &&
              aStringTable.ReadString(aInput, svarTypeName);
    if (bResult && abParseVars) {
      uint32_t uiIndex;
      bool bValid = false;
      if (aVarLookup.GetAt(svarName, uiIndex)) {
        TypeInfo kvarType;
        if (StringAsType(svarTypeName, arVM, kvarType)) {
          bValid = aValidateTypeFunctor(svarName, kvarType);
          if (!bValid) {
            VariableTypeText text = {svarName, abIsStruct, asObjTypeName,
                                     svarTypeName};
            CachedErrorMessageImpl<VariableTypeText, &BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_vftable> message(
                text);
            arVM.PostCachedErrorToLogger(message, 1);
          }
        } else {
          VariableTypeText text = {svarName, abIsStruct, asObjTypeName,
                                   svarTypeName};
          CachedErrorMessageImpl<VariableTypeText, &BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_vftable> message(
              text);
          arVM.PostCachedErrorToLogger(message, 1);
        }
      } else {
        MissingVariableText text = {svarName, abIsStruct, asObjTypeName};
        CachedErrorMessageImpl<MissingVariableText, &BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_vftable> message(
            text);
        arVM.PostCachedErrorToLogger(message, 1);
      }
      if (bValid)
        varIndiciesA.push_back(uiIndex);
      else
        varIndiciesA.push_back(0xffffffff);
    }
  }
  if (bResult && abParseVars)
    aAddTypeFunctor.BSScriptUtilities_lambda_3175fb01_operator_call(varIndiciesA);
  return bResult;
}
}   // namespace ns_BSScript_Internal_ReadAndParseVars_lambda_4b21981f_lambda_3175fb01
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142713df0  bsscript/BSScriptUtilities.cpp:63
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_SortAndWriteVarEntries_lambda_3074a605 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);
    bool operator==(const BSFixedString& aRhs) const { return pData == aRhs.pData; }

    static __forceinline const BSFixedString& QEmptyStringInline();

    BSStringPool::Entry* pData;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();

__forceinline const BSFixedString& BSFixedString::QEmptyStringInline()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline BSScrapArray(unsigned int auiReserve, unsigned int auiSize)
    {
        ScrapArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        size = 0;
        bool bReserved = InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                        Max(auiSize, auiReserve), sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (bReserved && auiSize) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0; i < auiSize; ++i, ++pItem) {
                new (pItem) T;
            }
            size = auiSize;
        }
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0, uiCount = size; i < uiCount; ++i, ++pItem) {
                pItem->~T();
            }
            Deallocate();
            size = 0;
        }
    }
    static unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }
    bool empty() const { return size == 0; }
    T* begin() { T* p = static_cast<T*>(data); if (empty()) p = 0; return p; }
    T* end() { return empty() ? 0 : static_cast<T*>(data) + size; }
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    struct const_iterator {
        const_iterator(const Entry* apEntry, const Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        bool AtEmpty() const { return pEntry < pEnd && !pEntry->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        const Entry& operator*() const { return *pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pEntries) {
            it.pEntry = pEntries;
            it.pEnd = pEntries + uiCapacity;
            while (it.AtEmpty()) {
                ++it.pEntry;
            }
        }
        return it;
    }
    const_iterator end() const
    {
        const Entry* pEnd = 0;
        if (pEntries) {
            pEnd = pEntries + uiCapacity;
        }
        return const_iterator(pEnd, pEnd);
    }
    unsigned int size() const { return uiCapacity - uiFree; }

    template <class F>
    __forceinline void ForEach(F aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        for (BSContainer::ForEachResult eResult = BSContainer::kContinue; it != itEnd && eResult == BSContainer::kContinue; ++it) {
            eResult = aFunctor(*it);
        }
    }

    static unsigned int Hash(const K& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        return uiHash;
    }
    __forceinline bool GetAt(const K& arKey, V& arValue) const
    {
        const Entry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->second;
        }
        return bFound;
    }

    __forceinline const Entry* Find(const K& arKey) const
    {
        unsigned int uiHash = Hash(arKey);
        const Entry* pResult = 0;
        if (pEntries) {
            const Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->first == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    unsigned int uiPad;        // 0x00
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    unsigned int uiGood;       // 0x0C
    const Entry* pSentinel;    // 0x10
    void* pAllocator;          // 0x18
    const Entry* pEntries;     // 0x20
};

struct BSTHashMapPad {
    unsigned __int64 uiPad;
};

template <class K, class V>
class BSTHashMap : public BSTHashMapPad, public BSTScatterTableBase<K, V> {};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapPad, public BSTScatterTableBase<K, V> {};

namespace BSScript {
class TypeInfo {
public:
    unsigned __int64 uiData;
};
bool TypeAsString(const TypeInfo& akTypeInfo, BSFixedString& arsTypeAsString);

class StructTypeInfo {
public:
    TypeInfo GetVariable(const BSFixedString& asName, bool abCheckValid) const;
};

namespace Internal {
class WritableStringTable {
public:
    bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;

    __forceinline bool WriteStringInline(BSStorage& arOutput, const BSFixedString& aString) const
    {
        unsigned int uiIndex;
        return pStringMap->GetAt(aString, uiIndex) && WriteSizedInt(uiIndex, arOutput);
    }

    void* pStrings;                                    // 0x00
    BSTHashMap<BSFixedString, unsigned int>* pStringMap;   // 0x08

private:
    bool WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const;
};
}
}

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct OrderNamesClosure {
    __forceinline BSContainer::ForEachResult operator()(const BSTScatterTableEntry<BSFixedString, unsigned int>& aEntry) const
    {
        bSuccess = aEntry.second >= auiOffset;
        if (bSuccess) {
            unsigned int uiIndex = aEntry.second - auiOffset;
            bSuccess = uiIndex < arNames.size && arNames[uiIndex] == BSFixedString::QEmptyStringInline();
            if (bSuccess) {
                arNames[uiIndex] = aEntry.first;
            }
        }
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& bSuccess;
    BSScrapArray<BSFixedString>& arNames;
    const unsigned int& auiOffset;
};

struct VariableTypeClosure {
    const BSTSmartPointer<BSScript::StructTypeInfo>& apObjTypeInfo;
};

struct BSTArrayIterator {
    BSTArrayIterator(BSFixedString* apItem) : pItem(apItem) {}
    BSFixedString* pItem;
};

static __forceinline bool WriteVarEntry(BSStorage& arOutput,
                                        const BSScript::Internal::WritableStringTable& arStringTable,
                                        const VariableTypeClosure& aGetType, const BSFixedString& asName)
{
    BSScript::TypeInfo type = aGetType.apObjTypeInfo->GetVariable(asName, true);
    bool bWritten = arStringTable.WriteString(arOutput, asName);
    BSFixedString sType;
    BSScript::TypeAsString(type, sType);
    return bWritten && arStringTable.WriteStringInline(arOutput, sType);
}

// BSScript::Internal::`anonymous namespace'::SortAndWriteVarEntries<lambda> (BSScriptUtilities.cpp). The template
// argument is the aGetType lambda, so the target keeps its FUN_ name; the lambda and the ForEach visitor are inlined.
// src: PC_PDB_2019 0x142713df0
bool BSScript_Internal_SortAndWriteVarEntries_lambda_3074a605(BSStorage& arOutput, const BSScript::Internal::WritableStringTable& arStringTable,
                   const BSTScrapHashMap<BSFixedString, unsigned int>& arVariableHash, unsigned int auiOffset,
                   const VariableTypeClosure& aGetType)
{
    BSScrapArray<BSFixedString> orderedNamesA(arVariableHash.size(), arVariableHash.size());
    bool bSuccess = true;
    OrderNamesClosure orderNames = {bSuccess, orderedNamesA, auiOffset};
    arVariableHash.ForEach(orderNames);

    if (bSuccess) {
        for (BSTArrayIterator itName = orderedNamesA.begin(), itEnd = orderedNamesA.end(); itName.pItem != itEnd.pItem; ++itName.pItem) {
            bSuccess = WriteVarEntry(arOutput, arStringTable, aGetType, *itName.pItem);
            if (!bSuccess) {
                break;
            }
        }
    }
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_SortAndWriteVarEntries_lambda_3074a605
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142714140  bsscript/BSScriptUtilities.cpp:63
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_SortAndWriteVarEntries_lambda_70ad86ec {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);
    bool operator==(const BSFixedString& aRhs) const { return pData == aRhs.pData; }

    static __forceinline const BSFixedString& QEmptyStringInline();

    BSStringPool::Entry* pData;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();

__forceinline const BSFixedString& BSFixedString::QEmptyStringInline()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline BSScrapArray(unsigned int auiReserve, unsigned int auiSize)
    {
        ScrapArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        size = 0;
        bool bReserved = InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                        Max(auiSize, auiReserve), sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (bReserved && auiSize) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0; i < auiSize; ++i, ++pItem) {
                new (pItem) T;
            }
            size = auiSize;
        }
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0, uiCount = size; i < uiCount; ++i, ++pItem) {
                pItem->~T();
            }
            Deallocate();
            size = 0;
        }
    }
    static unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }
    bool empty() const { return size == 0; }
    T* begin() { T* p = static_cast<T*>(data); if (empty()) p = 0; return p; }
    T* end() { return empty() ? 0 : static_cast<T*>(data) + size; }
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    struct const_iterator {
        const_iterator(const Entry* apEntry, const Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        bool AtEmpty() const { return pEntry < pEnd && !pEntry->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        const Entry& operator*() const { return *pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pEntries) {
            it.pEntry = pEntries;
            it.pEnd = pEntries + uiCapacity;
            while (it.AtEmpty()) {
                ++it.pEntry;
            }
        }
        return it;
    }
    const_iterator end() const
    {
        const Entry* pEnd = 0;
        if (pEntries) {
            pEnd = pEntries + uiCapacity;
        }
        return const_iterator(pEnd, pEnd);
    }
    unsigned int size() const { return uiCapacity - uiFree; }

    template <class F>
    __forceinline void ForEach(F aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        for (BSContainer::ForEachResult eResult = BSContainer::kContinue; it != itEnd && eResult == BSContainer::kContinue; ++it) {
            eResult = aFunctor(*it);
        }
    }

    static unsigned int Hash(const K& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        return uiHash;
    }
    __forceinline bool GetAt(const K& arKey, V& arValue) const
    {
        const Entry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->second;
        }
        return bFound;
    }

    __forceinline const Entry* Find(const K& arKey) const
    {
        unsigned int uiHash = Hash(arKey);
        const Entry* pResult = 0;
        if (pEntries) {
            const Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->first == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    unsigned int uiPad;        // 0x00
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    unsigned int uiGood;       // 0x0C
    const Entry* pSentinel;    // 0x10
    void* pAllocator;          // 0x18
    const Entry* pEntries;     // 0x20
};

struct BSTHashMapPad {
    unsigned __int64 uiPad;
};

template <class K, class V>
class BSTHashMap : public BSTHashMapPad, public BSTScatterTableBase<K, V> {};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapPad, public BSTScatterTableBase<K, V> {};

namespace BSScript {
class TypeInfo {
public:
    unsigned __int64 uiData;
};
bool TypeAsString(const TypeInfo& akTypeInfo, BSFixedString& arsTypeAsString);

class ObjectTypeInfo {
public:
    TypeInfo GetVariable(const BSFixedString& asName, bool abCheckValid) const;
};

namespace Internal {
class WritableStringTable {
public:
    bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;

    __forceinline bool WriteStringInline(BSStorage& arOutput, const BSFixedString& aString) const
    {
        unsigned int uiIndex;
        return pStringMap->GetAt(aString, uiIndex) && WriteSizedInt(uiIndex, arOutput);
    }

    void* pStrings;                                    // 0x00
    BSTHashMap<BSFixedString, unsigned int>* pStringMap;   // 0x08

private:
    bool WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const;
};
}
}

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct OrderNamesClosure {
    __forceinline BSContainer::ForEachResult operator()(const BSTScatterTableEntry<BSFixedString, unsigned int>& aEntry) const
    {
        bSuccess = aEntry.second >= auiOffset;
        if (bSuccess) {
            unsigned int uiIndex = aEntry.second - auiOffset;
            bSuccess = uiIndex < arNames.size && arNames[uiIndex] == BSFixedString::QEmptyStringInline();
            if (bSuccess) {
                arNames[uiIndex] = aEntry.first;
            }
        }
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& bSuccess;
    BSScrapArray<BSFixedString>& arNames;
    const unsigned int& auiOffset;
};

struct VariableTypeClosure {
    const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjTypeInfo;
};

struct BSTArrayIterator {
    BSTArrayIterator(BSFixedString* apItem) : pItem(apItem) {}
    BSFixedString* pItem;
};

static __forceinline bool WriteVarEntry(BSStorage& arOutput,
                                        const BSScript::Internal::WritableStringTable& arStringTable,
                                        const VariableTypeClosure& aGetType, const BSFixedString& asName)
{
    BSScript::TypeInfo type = aGetType.apObjTypeInfo->GetVariable(asName, true);
    bool bWritten = arStringTable.WriteString(arOutput, asName);
    BSFixedString sType;
    BSScript::TypeAsString(type, sType);
    return bWritten && arStringTable.WriteStringInline(arOutput, sType);
}

// BSScript::Internal::`anonymous namespace'::SortAndWriteVarEntries<lambda> (BSScriptUtilities.cpp). The template
// argument is the aGetType lambda, so the target keeps its FUN_ name; the lambda and the ForEach visitor are inlined.
// src: PC_PDB_2019 0x142714140
bool BSScript_Internal_SortAndWriteVarEntries_lambda_70ad86ec(BSStorage& arOutput, const BSScript::Internal::WritableStringTable& arStringTable,
                   const BSTScrapHashMap<BSFixedString, unsigned int>& arVariableHash, unsigned int auiOffset,
                   const VariableTypeClosure& aGetType)
{
    BSScrapArray<BSFixedString> orderedNamesA(arVariableHash.size(), arVariableHash.size());
    bool bSuccess = true;
    OrderNamesClosure orderNames = {bSuccess, orderedNamesA, auiOffset};
    arVariableHash.ForEach(orderNames);

    if (bSuccess) {
        for (BSTArrayIterator itName = orderedNamesA.begin(), itEnd = orderedNamesA.end(); itName.pItem != itEnd.pItem; ++itName.pItem) {
            bSuccess = WriteVarEntry(arOutput, arStringTable, aGetType, *itName.pItem);
            if (!bSuccess) {
                break;
            }
        }
    }
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_SortAndWriteVarEntries_lambda_70ad86ec
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1427169a0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to BSFixedString_operator_assign with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_Unable_to_get_type_s_referenced_by_the_s_2[];   // the message format
const char* BSFixedString_QString(Owner* owner);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), str_Unable_to_get_type_s_referenced_by_the_s_2, BSFixedString_QString(owner));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_GetErrorMsg

// @f4 0x142716cd0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to BSFixedString_operator_assign with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_Unable_to_get_type_s_referenced_by_the_s[];   // the message format
const char* BSFixedString_QString(Owner* owner);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), str_Unable_to_get_type_s_referenced_by_the_s, BSFixedString_QString(owner));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_GetErrorMsg
