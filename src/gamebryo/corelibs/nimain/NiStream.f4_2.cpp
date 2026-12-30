// Functions of gamebryo/corelibs/nimain/NiStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <memory>
#include "NiObject.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/NiBinaryStream.h"
#include "types/NiSearchPath.h"

// @f4 0x141bb8f90  gamebryo/corelibs/nimain/NiStream.cpp:305
namespace ns_NiStream_ctor {
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union { void* heap; uint8_t local[Bytes]; };
    BSTSmallArrayHeapAllocator() : capacity(0x80000000u) {}
};
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
struct ObjectGroups : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    ObjectGroups() {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, 0, 8);
    }
};

template<class T> class LargeArray {
public:
    T* items;
    uint32_t capacity, end, size, growBy;
    LargeArray(uint32_t grow) {
        capacity = 0;
        end = 0;
        growBy = grow;
        size = 0;
        items = 0;
    }
    virtual ~LargeArray();
};
template<class T> class NiTLargeObjectArray : public LargeArray<T> {
public:
    explicit NiTLargeObjectArray(uint32_t grow) : LargeArray<T>(grow) {}
    virtual ~NiTLargeObjectArray();
};
template<class T> class NiTLargePrimitiveArray : public LargeArray<T> {
public:
    explicit NiTLargePrimitiveArray(uint32_t grow) : LargeArray<T>(grow) {}
    virtual ~NiTLargePrimitiveArray();
};

void* NiMalloc_uint64(size_t bytes);
template<class T> class NiTPointerAllocator {};
template<class Allocator, class Key, class Value> class NiTMapBase {
public:
    uint32_t bucketCount;
    void** buckets;
    uint32_t size;
    virtual ~NiTMapBase();
    explicit NiTMapBase(uint32_t count) : bucketCount(count), size(0) {
        buckets = static_cast<void**>(NiMalloc_uint64(count * sizeof(void*)));
        memset(buckets, 0, bucketCount * sizeof(void*));
    }
};
template<class Key, class Value> class NiTPointerMap :
    public NiTMapBase<NiTPointerAllocator<size_t>, Key, Value> {
public:
    NiTPointerMap() : NiTMapBase<NiTPointerAllocator<size_t>, Key, Value>(37) {}
    virtual ~NiTPointerMap();
};

struct BSStreamHeader {
    uint32_t version;
    char author[64], processScript[64], exportScript[64], maxFilePath[260];
    BSStreamHeader() : version(130) {
        author[0] = 0;
        processScript[0] = 0;
        exportScript[0] = 0;
    }
};
extern uint32_t NiStream_ms_uiNifMaxVersion, NiStream_ms_uiNifMaxUserDefinedVersion;
extern bool NiStream_bUseDefaultPath;

class NiStream {
public:
    virtual ~NiStream();
    NiStream();
    BSStreamHeader header;
    ObjectGroups groups;
    uint32_t maxVersion, maxUserVersion;
    char inputFilePath[260];
    bool littleEndian, swapAllowed;
    NiSearchPath* loadData;
    NiTLargeObjectArray<NiPointer<NiObject> > objects;
    NiTLargePrimitiveArray<uint32_t> objectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > topObjects;
    NiTLargeObjectArray<BSFixedString> fixedStrings;
    NiBinaryStream *input, *output;
    uint32_t linkIndex, linkBlockIndex;
    NiTPointerMap<const NiObject*, uint32_t> registerMap;
    uint16_t avObjectFlags, timeControllerFlags, propertyFlags, streamFlags;
    uint32_t loadIndex, linkObjectIndex, postLinkIndex;
    char lastLoadedRTTI[260];
    uint32_t lastError;
    char lastErrorMessage[260], filePath[260];
};

// src: NiStream RTTI and member order, earlier SaveHeader reconstruction,
// CommonLibSSE-NG NiStream public member names.
NiStream::NiStream() : objects(1024), objectSizes(1), topObjects(1), fixedStrings(128),
    streamFlags(1), lastError(0)
{
    lastErrorMessage[0] = 0;
    input = 0;
    output = 0;
    maxVersion = NiStream_ms_uiNifMaxVersion;
    maxUserVersion = NiStream_ms_uiNifMaxUserDefinedVersion;
    littleEndian = true;
    swapAllowed = true;
    inputFilePath[0] = 0;
    linkIndex = linkBlockIndex = 0;
    NiStream_bUseDefaultPath = true;
    lastError = 0;
    lastErrorMessage[0] = 0;
    loadData = 0;
    avObjectFlags = 0;
    timeControllerFlags = 0;
    propertyFlags = 0;
    loadIndex = 0;
    linkObjectIndex = 0;
    postLinkIndex = 0;
    memset(lastLoadedRTTI, 0, sizeof(lastLoadedRTTI));
    memset(filePath, 0, sizeof(filePath));
}

}   // namespace ns_NiStream_ctor

// @f4 0x141bb91c0  gamebryo/corelibs/nimain/NiStream.cpp:352
namespace ns_NiStream_dtor {

void NiFree(void* ptr);
void ClearResourceBucketChains(void* map);
void BSTArrayBase_dtor(BSTArrayBase* arrayBase);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void NiTNewInterface_NiPointer_NiObject_Deallocate(void* array);
void NiTNewInterface_BSFixedString_Deallocate(void* array);



template <class T>
class NiTNewInterface {
public:
    static void Deallocate(T* array);
};

template <>
inline void NiTNewInterface<BSFixedString>::Deallocate(BSFixedString* array) {
    NiTNewInterface_BSFixedString_Deallocate(array);
}

template <>
inline void NiTNewInterface<NiPointer<NiObject> >::Deallocate(NiPointer<NiObject>* array) {
    NiTNewInterface_NiPointer_NiObject_Deallocate(array);
}

template <class T>
class NiTMallocInterface {
public:
    static void Deallocate(T* array) {
        NiFree(array);
    }
};

template <class T, class TAlloc>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray() {
        TAlloc::Deallocate(m_pBase);
    }

    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiESize;
    uint32_t m_uiSize;
    uint32_t m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> > {
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> > {
};

template <class T>
class NiTPointerAllocator {
};

template <class TAllocator, class TKey, class TVal>
class NiTMapBase {
public:
    virtual ~NiTMapBase() {
        RemoveAll();
        NiFree(m_ppkHashTable);
    }

    void RemoveAll() {
        ClearResourceBucketChains(this);
    }

    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
    uint32_t m_uiCount;
};

template <class TKey, class TVal>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, TKey, TVal> {
public:
    virtual ~NiTPointerMap() {
        this->RemoveAll();
    }
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (capacity & 0x80000000) ? localBuffer : data;
    }

    void Deallocate() {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
    }

    uint32_t capacity;
    union {
        void* data;
        uint8_t localBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray {
public:
    ~BSTArray() {
        if (allocator.GetData()) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

class NiStream {
public:
    virtual ~NiStream();
    void RemoveAllObjects();

    uint32_t m_uiSaveFlags;
    char m_acHeaderAuthor[64];
    char m_acHeaderProcessScript[64];
    char m_acHeaderExportScript[64];
    char m_acHeaderExtra[260];
    BSTArray<void*, BSTSmallArrayHeapAllocator<32> > m_kSmallArray;
    uint32_t m_uiLoadVersion;
    uint32_t m_uiLoadUserVersion;
    char m_acFileName[260];
    uint16_t unk30C;
    uint16_t unk30E;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<uint32_t> m_kTopObjects;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kLinkIDs;
    NiTLargeObjectArray<BSFixedString> m_kStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    void* unk3A8;
    NiTPointerMap<const NiObject*, uint32_t> m_kRegisterMap;
};

// src: RTTI
NiStream::~NiStream() {
    delete m_pkIstr;
    delete m_pkOstr;
    RemoveAllObjects();
}
}   // namespace ns_NiStream_dtor
