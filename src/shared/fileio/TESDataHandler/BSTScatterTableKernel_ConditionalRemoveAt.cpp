// BSTScatterTableKernel<BSFixedString -> BSTSmartPointer<BSResource::Stream>>::ConditionalRemoveAt<AlwaysMatchExtractValueFunctor>
// src: PC_PDB_2019 0x14011fa60 (params apTable, auiHashValue, arKey, arFunctor; unit TESDataHandler.obj)
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "shared/BSTScatterTableHeapAllocator.h"

namespace BSResource {
    // src: PC_PDB_2019 BSResource::StreamBase (16 bytes: vtable, uiTotalSize 0x8, uiFlags 0xC)
    class StreamBase {
    public:
        virtual ~StreamBase();   // src: reasoned (vtable slot 0 is called with 1 when the count reaches zero)
        // src: PC_PDB_2019 0x1401293a0 BSResource::StreamBase::IncRef (unsigned int, no params); body from its disassembly
        unsigned int IncRef() {
            unsigned int uiOld = uiFlags;
            unsigned int uiExpected;
            unsigned int uiNew;
            do {
                uiExpected = uiOld;
                uiNew = uiExpected + 0x1000;
                uiOld = static_cast<unsigned int>(_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags),
                    static_cast<long>(uiNew), static_cast<long>(uiExpected)));
            } while (uiOld != uiExpected);
            return uiNew & 0xFFFFF000;
        }
        // src: PC_PDB_2019 0x140003ee0 BSResource::StreamBase::DecRef (unsigned int, no params); body from its disassembly
        unsigned int DecRef() {
            unsigned int uiOld = uiFlags;
            unsigned int uiExpected;
            unsigned int uiNew;
            do {
                uiExpected = uiOld;
                uiNew = uiExpected - 0x1000;
                uiOld = static_cast<unsigned int>(_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags),
                    static_cast<long>(uiNew), static_cast<long>(uiExpected)));
            } while (uiOld != uiExpected);
            return uiNew & 0xFFFFF000;
        }
        unsigned int uiTotalSize;   // 0x8
        unsigned int uiFlags;       // 0xC
    };
    // src: PC_PDB_2019 BSResource::Stream (16 bytes, base StreamBase)
    class Stream : public StreamBase {
    };
}

// src: reasoned (the smart pointer's reference policy: Acquire / Release use the object's own count)
template<class T0> struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T0* apObject) {
        apObject->IncRef();
    }
    static void Release(T0* apObject) {
        if (apObject->DecRef() == 0) {
            delete apObject;
        }
    }
};
template<class T0, template<class> class T1> class BSTSmartPointer;

// src: PC_PDB_2019 BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> (8 bytes: pPtr)
template<> class BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    // src: PC_PDB_2019 0x140125260 operator=(const BSTSmartPointer& aRhs); body from its disassembly
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) {
        BSResource::Stream* pNew = aRhs.pPtr;
        BSResource::Stream* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew) {
                ::BSTSmartPointerIntrusiveRefCount<BSResource::Stream>::Acquire(pNew);
            }
            pPtr = pNew;
            if (pOld) {
                ::BSTSmartPointerIntrusiveRefCount<BSResource::Stream>::Release(pOld);
            }
        }
        return *this;
    }
    BSResource::Stream* pPtr;   // 0x0
};

// src: PC_PDB_2019 BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<...>> (Key 0x0, Value 0x8)
template<class K, class V> struct BSTScatterTableDefaultKVStorage {
    K Key;
    V Value;
};

// src: PC_PDB_2019 BSTScatterTableEntry<...> (24 bytes, base KV storage, pNext 0x10)
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 0x14011fa60 (decorated name; empty policy, the kernel base at 0x1)
template<class K> struct BSTScatterTableDefaultHashPolicy {
};


// src: PC_PDB_2019 0x14011fa60 (decorated name; empty traits, the kernel base at 0x0)
template<class K, class V, template<class, class> class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {
    typedef K KeyType;
    typedef V ValueType;
    typedef BSTScatterTableEntry<K, V, S> EntryType;
    typedef H HashPolicy;
};

// src: PC_PDB_2019 BSTScatterTableKernel<...> (24 bytes: bases Traits 0x0, HashPolicy 0x1; uiSize 0x4, uiFree 0x8,
// uiLastFree 0xC, pTerminator 0x10)
template<class T> class BSTScatterTableKernel : public T, public T::HashPolicy {
public:
    typedef typename T::KeyType KeyType;
    typedef typename T::ValueType ValueType;
    typedef typename T::EntryType EntryType;

    struct AlwaysMatchExtractValueFunctor {
        // src: PC_PDB_2019 0x1400354f0 (operator()(const Key&, const Value& arValue) const, on the twin table)
        bool operator()(const KeyType&, const ValueType& arValue) const {
            *pValue = arValue;
            return true;
        }
        ValueType* pValue;   // src: reasoned (the functor writes the removed value through this pointer)
    };

    static void DestructEntry(EntryType* apEntry);   // src: exe call target (static DestructEntry of this kernel)

    template<class F> bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, F& arFunctor);

    unsigned int uiSize;        // 0x4
    unsigned int uiFree;        // 0x8
    unsigned int uiLastFree;    // 0xC
    EntryType* pTerminator;     // 0x10
};

template<class T>
template<class F>
bool BSTScatterTableKernel<T>::ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, F& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext) {
            EntryType* pPrev = 0;
            do {
                if (pEntry->Key.pData == arKey.pData) {   // src: reasoned (string handles compare by pointer; the shared header has no operator==)
                    bRemoved = arFunctor(pEntry->Key, pEntry->Value);
                    if (bRemoved) {
                        EntryType* pNext = pEntry->pNext;
                        if (pNext == pTerminator) {
                            if (pPrev) {
                                pPrev->pNext = pTerminator;
                            }
                            DestructEntry(pEntry);
                        } else {
                            DestructEntry(pEntry);
                            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                    }
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage> >, 8> > StreamTableKernel;   // src: reasoned (short local name for the long type)

template bool StreamTableKernel::ConditionalRemoveAt<StreamTableKernel::AlwaysMatchExtractValueFunctor>(
    StreamTableKernel::EntryType*, unsigned int, const BSFixedString&, StreamTableKernel::AlwaysMatchExtractValueFunctor&);
