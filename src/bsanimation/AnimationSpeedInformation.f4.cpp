// Functions of bsanimation/AnimationSpeedInformation in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>
#include "shared/NiBinaryStream.h"

// @f4 0x1416eb8a0  bsanimation/AnimationSpeedInformation.cpp:63
namespace ns_AnimationSpeedContour_LoadBinary {
// src: PC_PDB_2019 (BSFixedString: the pooled string entry, 8 bytes)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;   // 0x00
};

// src: PC_PDB_2019 (BSCRC32 is a namespace)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (NiBinaryStream, 0x10: vtable, m_uiAbsoluteCurrentPos)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);   // slot 5 (+0x28)

    // src: reasoned name (the read that advances the stream position)
    // Q14: the byte count is an unsigned int widened for DoRead (an unsigned __int64 count, or DoRead called directly,
    // puts the vtable in rax where the game uses r9 in the name read)
    void Read(void* apBuffer, unsigned int auiBytes) { m_uiAbsoluteCurrentPos += DoRead(apBuffer, auiBytes); }

    unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: pPtr)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (apObject != pOld)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;   // 0x00
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the reference count)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (AnimationSpeedInformationTypes::RequestedSpeed)
namespace AnimationSpeedInformationTypes
{
    enum RequestedSpeed
    {
    };
}


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> DirectionalSpeedArray;

// src: PC_PDB_2019 (AnimationSpeedContour, 0x58: BSIntrusiveRefCounted at 8, virtual)
class AnimationSpeedContour : public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationSpeedContour();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void CreateDirectionalMinAndMaxArraysImpl(DirectionalSpeedArray& arDirectionMinA, DirectionalSpeedArray& arDirectionMaxA);   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();
    virtual void LoadBinaryImpl(NiBinaryStream& arStream, unsigned int auiStreamVersionC);   // slot 5 (+0x28)

    static bool LoadBinary(NiBinaryStream& arStream, unsigned int auiStreamVersionC,
        BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>& aspContourLoaded);

    DirectionalSpeedArray DirectionMinA;   // 0x10
    DirectionalSpeedArray DirectionMaxA;   // 0x28
    BSFixedString EventToReachNode;        // 0x40
    BSFixedString StateVariableToSet;      // 0x48
    int iStateToSet;                       // 0x50
    float fMoveStopDistanceSpeedFactor;    // 0x54
};

// src: PC_PDB_2019 (IBSTCreator<T>: the factory interface)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* CreateImpl() const;   // slot 1 (+0x8)
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;                       // 0x00
    Value value;                   // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

// src: PC_PDB_2019 BSTFactoryManager<BSFixedString,IBSTCreator<AnimationSpeedContour>,32,BSTSingletonImplicit>
// (a static hash map of 32 entries from the name to its creator)
template <class Key, class Creator, unsigned int N>
class BSTFactoryManager
{
public:
    typedef BSTScatterTableEntry<Key, const Creator*> Entry;

    virtual ~BSTFactoryManager();   // src: reasoned (8 bytes before the hash map, which starts at +0x08)

    // The entry holding the key, or null (one exit, as the table's kernel lookup).
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    const Entry* Find(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return FindEntry(pEntries, uiHash, aKey);
    }

    unsigned int uiPad08;        // 0x08
    unsigned int uiCapacity;     // 0x0c
    unsigned int uiFree;         // 0x10
    unsigned int uiGood;         // 0x14
    const Entry* pSentinel;      // 0x18
    Entry StaticEntries[N];      // 0x20
    Entry* pEntries;             // 0x320
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32> AnimationSpeedContourFactory;

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance (no bound name in the symbol map)
AnimationSpeedContourFactory& BSTSingletonImplicit_QInstance_AnimationSpeedContour();

// `anonymous namespace'::LoadStringHelper<BSFixedString> (its name is not bound in the symbol map, so it keeps the
// placeholder). Defined inline here: VS2012 inlines the first of its three calls, as the game does, and calls the
// kept copy for the other two.
inline void LoadStringHelper_BSFixedString(NiBinaryStream& arStream, BSFixedString& arString)
{
    unsigned char ucLength = 0;
    arStream.Read(&ucLength, 1);
    if (ucLength == 0)
    {
        arString = "";
    }
    else
    {
        MemoryManager::AutoScrapBuffer kBuffer(ucLength, 8);
        char* pName = static_cast<char*>(kBuffer.pPtr);
        arStream.Read(pName, ucLength);
        arString = pName;
    }
}

// src: PC_PDB_2019 0x1416eb8a0
bool AnimationSpeedContour::LoadBinary(NiBinaryStream& arStream, unsigned int auiStreamVersionC,
    BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>& aspContourLoaded)
{
    BSFixedString readClassName;

    LoadStringHelper_BSFixedString(arStream, readClassName);

    AnimationSpeedContour* pContour = 0;
    const AnimationSpeedContourFactory& rFactory = BSTSingletonImplicit_QInstance_AnimationSpeedContour();
    const AnimationSpeedContourFactory::Entry* pEntry = rFactory.Find(readClassName);
    if (pEntry)
    {
        const IBSTCreator<AnimationSpeedContour>* pCreator = pEntry->value;
        if (pCreator)
            pContour = pCreator->CreateImpl();
    }
    aspContourLoaded = pContour;

    if (aspContourLoaded)
    {
        aspContourLoaded->LoadBinaryImpl(arStream, auiStreamVersionC);
        if (auiStreamVersionC >= 4)
        {
            LoadStringHelper_BSFixedString(arStream, aspContourLoaded->EventToReachNode);
            LoadStringHelper_BSFixedString(arStream, aspContourLoaded->StateVariableToSet);
            arStream.Read(&aspContourLoaded->iStateToSet, 4);
        }
        if (auiStreamVersionC >= 5)
            arStream.Read(&aspContourLoaded->fMoveStopDistanceSpeedFactor, 4);
        aspContourLoaded->CreateDirectionalMinAndMaxArraysImpl(aspContourLoaded->DirectionMinA, aspContourLoaded->DirectionMaxA);
    }

    return aspContourLoaded;
}
}   // namespace ns_AnimationSpeedContour_LoadBinary

// @f4 0x1416ebb00  bsanimation/AnimationSpeedInformation.cpp:315
namespace ns_AnimationSpeedInformation_LoadBinary {
// src: PC_PDB_2019 0x1416ebb00

namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aulValue, unsigned int auiSeed);
}


extern const char str_empty[];

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);

    unsigned __int64 Read(void* apBuffer, unsigned int auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class AnimationSpeedContour {
public:
    virtual void DeleteThis(unsigned int auiFlags);

    unsigned int uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
            pPtr->DeleteThis(1);
    }

    T* pPtr;
};

bool AnimationSpeedContour_LoadBinary(NiBinaryStream& arStream, unsigned int auiVersion, BSTSmartPointer<AnimationSpeedContour>& arspContour);

struct SpeedEntry {
    BSFixedString kKey;                              // 0x0
    BSTSmartPointer<AnimationSpeedContour> spValue;  // 0x8
    SpeedEntry* pNext;                               // 0x10
};

void BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(BSFixedString& arKey, BSTSmartPointer<AnimationSpeedContour>& arValue);

class SpeedTableHeader {
public:
    unsigned __int64 uiPad;
};

class SpeedKernel {
public:
    struct NoOpPreviousValueFunctor {
    };

    bool BSTScatterTableKernel_SetAt_AnimationSpeedInformation(SpeedEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, const BSTSmartPointer<AnimationSpeedContour>& arValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount();

    __forceinline void Clear()
    {
        if (pEntries) {
            SpeedEntry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(pEntry->kKey, pEntry->spValue);
                    AnimationSpeedContour* pValue = pEntry->spValue.pPtr;
                    pEntry->pNext = 0;
                    if (pValue && _InterlockedDecrement(reinterpret_cast<long*>(&pValue->uiRefCount)) == 0)
                        pValue->DeleteThis(1);
                    pEntry->kKey.~BSFixedString();
                }
                ++pEntry;
            }
        } else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    __forceinline void Insert(const BSFixedString& arKey, const BSTSmartPointer<AnimationSpeedContour>& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        NoOpPreviousValueFunctor kFunctor;
        const unsigned int uiKeyHash = uiHash;
        while (!BSTScatterTableKernel_SetAt_AnimationSpeedInformation(pEntries, uiKeyHash, arKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount();
    }

    unsigned int uiPad0;        // 0x0
    unsigned int uiCapacity;    // 0x4
    unsigned int uiFree;        // 0x8
    unsigned int uiLastFree;    // 0xc
    void* pSentinel;            // 0x10
    void* pAllocator;           // 0x18
    SpeedEntry* pEntries;       // 0x20
};

class SpeedTable : public SpeedTableHeader, public SpeedKernel {
};

class AnimationSpeedInformation {
public:
    bool LoadBinary(NiBinaryStream& arStream);

    SpeedTable SpeedCountours;
};

static inline void LoadString(NiBinaryStream& arStream, BSFixedString& arString)
{
    unsigned char uiLength = 0;
    arStream.Read(&uiLength, 1);
    if (!uiLength) {
        arString = str_empty;
    } else {
        MemoryManager::AutoScrapBuffer kBuffer(uiLength, 8);
        char* pBuffer = static_cast<char*>(kBuffer.pPtr);
        arStream.Read(pBuffer, uiLength);
        arString = pBuffer;
    }
}

bool AnimationSpeedInformation::LoadBinary(NiBinaryStream& arStream)
{
    bool bResult = false;
    unsigned int uiloadVersion = 1;
    arStream.Read(&uiloadVersion, 4);
    SpeedCountours.Clear();
    unsigned int uinumElements = 0;
    arStream.Read(&uinumElements, 4);
    for (unsigned int i = 0; i < uinumElements; ++i) {
        BSFixedString contourStateName;
        LoadString(arStream, contourStateName);
        if (contourStateName.QLength()) {
            BSTSmartPointer<AnimationSpeedContour> spcontour;
            if (AnimationSpeedContour_LoadBinary(arStream, uiloadVersion, spcontour)) {
                SpeedCountours.Insert(contourStateName, spcontour);
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_AnimationSpeedInformation_LoadBinary

// @f4 0x1416ebe00  bsanimation/AnimationSpeedInformation.cpp:474
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_SaveLoadBinaryHelpers_LoadContourArray {
#define BSFIXEDSTRING_SPECIAL_MEMBERS


// src: PC_PDB_2019 (NiBinaryStreamLoad<T>, kept copy 0x141614360)
template <class T>
inline void NiBinaryStreamLoad(NiBinaryStream& binstream, T* value, unsigned int uiNumEls)
{
    binstream.Read(value, uiNumEls * sizeof(T));
}

// src: PC_PDB_2019 (NiStreamLoadBinary<T>)
template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& binstream, T& value)
{
    NiBinaryStreamLoad(binstream, &value, 1);
}

class AnimationSpeedContour;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther)
    {
        T* pObject = arOther.pPtr;
        pPtr = pObject;
        if (pObject)
            RefManager<T>::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (pOld != apObject)
        {
            if (apObject)
                RefManager<T>::Acquire(apObject);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

struct AnimationSpeedBin;

// src: PC_PDB_2019 (AnimationSpeedContour: vtable, the intrusive count at 0x08, then its data)
class AnimationSpeedContour
{
public:
    virtual ~AnimationSpeedContour();
    virtual void unresolved_vfunc_1() = 0;
    virtual void unresolved_vfunc_2() = 0;
    virtual void FinishLoading(BSTArray<AnimationSpeedBin, BSTArrayHeapAllocator>* apMinA, BSTArray<AnimationSpeedBin, BSTArrayHeapAllocator>* apMaxA);   // slot 3
    virtual void unresolved_vfunc_4();
    virtual void LoadData(NiBinaryStream& arStream, unsigned int auiStreamVersionC);   // slot 5

    static bool LoadBinary(NiBinaryStream& arStream, unsigned int auiStreamVersionC, BSTSmartPointer<AnimationSpeedContour>& arspContour);

    unsigned int uiRefCount;                                           // 0x08
    BSTArray<AnimationSpeedBin, BSTArrayHeapAllocator> DirectionMinA;  // 0x10
    BSTArray<AnimationSpeedBin, BSTArrayHeapAllocator> DirectionMaxA;  // 0x28
    BSFixedString EventToReachNode;                                    // 0x40
    BSFixedString StateVariableToSet;                                  // 0x48
    int iStateToSet;                                                   // 0x50
    float fMoveStopDistanceSpeedFactor;                                // 0x54
};

// src: PC_PDB_2019 (IBSTCreator<AnimationSpeedContour>)
struct IBSTCreator_AnimationSpeedContour
{
    virtual ~IBSTCreator_AnimationSpeedContour();
    virtual AnimationSpeedContour* Create() const;   // slot 1
};

// The factory manager's creator table: one entry per registered contour type.
struct ContourCreatorEntry
{
    BSFixedString Key;                                        // 0x00
    const IBSTCreator_AnimationSpeedContour* pCreator;        // 0x08
    ContourCreatorEntry* pNext;                               // 0x10
};

// src: PC_PDB_2019 (BSTFactoryManager<BSFixedString,IBSTCreator<AnimationSpeedContour>,32,BSTSingletonImplicit>, the creator table)
struct ContourFactoryManager
{
    unsigned int uiUnknown00;                 // 0x000
    unsigned int uiUnknown04;                 // 0x004
    unsigned int uiUnknown08;                 // 0x008
    unsigned int uiCapacity;                  // 0x00c
    unsigned int uiUnknown10;                 // 0x010
    unsigned int uiUnknown14;                 // 0x014
    ContourCreatorEntry* pSentinel;           // 0x018
    char cUnknown020[0x300];                  // 0x020
    ContourCreatorEntry* pEntries;            // 0x320
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance
ContourFactoryManager& BSTSingletonImplicit_QInstance_AnimationSpeedContour();

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiStart);
}

// LoadStringHelper<BSFixedString> (anonymous namespace, same source file)
void LoadStringHelper_BSFixedString(NiBinaryStream& arStream, BSFixedString& arString);

typedef BSTArray<BSTSmartPointer<AnimationSpeedContour>, BSTArrayHeapAllocator> ContourArray;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArray::Clear: destroys the items and keeps the buffer.
inline void ClearContours(ContourArray& arArray)
{
    if (arArray.data)
    {
        BSTSmartPointer<AnimationSpeedContour>* pItems = static_cast<BSTSmartPointer<AnimationSpeedContour>*>(arArray.data);
        uint32_t uiSize = arArray.size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pItems[i].~BSTSmartPointer();
        arArray.size = 0;
    }
}

// BSTArray::SetAllocSize through the array's own functor.
inline bool ReserveContours(ContourArray& arArray, uint32_t auiCount)
{
    HeapAllocatorFunctor kFunctor;
    kFunctor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    kFunctor.allocator = &arArray;
    return arArray.SetAllocSize(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), arArray.capacity, auiCount, sizeof(BSTSmartPointer<AnimationSpeedContour>));
}

// BSTArray::Add.
inline uint32_t AddContour(ContourArray& arArray, const BSTSmartPointer<AnimationSpeedContour>& arItem)
{
    HeapAllocatorFunctor kFunctor;
    kFunctor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    kFunctor.allocator = &arArray;
    uint32_t uiCapacity = arArray.capacity;
    uint32_t uiIndex = arArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), uiCapacity, sizeof(BSTSmartPointer<AnimationSpeedContour>));
    kFunctor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (uiIndex != 0xffffffff)
        ::new (&static_cast<BSTSmartPointer<AnimationSpeedContour>*>(arArray.data)[uiIndex]) BSTSmartPointer<AnimationSpeedContour>(arItem);
    return uiIndex;
}

namespace SaveLoadBinaryHelpers
{
bool LoadContourArray(NiBinaryStream& arStream, unsigned int auiStreamVersionC, ContourArray& arContourA);
}

// src: PC_PDB_2019 0x1416eb8a0 (AnimationSpeedContour::LoadBinary, same source file)
bool AnimationSpeedContour::LoadBinary(NiBinaryStream& arStream, unsigned int auiStreamVersionC, BSTSmartPointer<AnimationSpeedContour>& arspContour)
{
    BSFixedString kTypeName;
    unsigned char cLength = 0;
    NiStreamLoadBinary(arStream, cLength);
    if (!cLength)
    {
        kTypeName = "";
    }
    else
    {
        MemoryManager::AutoScrapBuffer kBuffer(cLength, 8);
        char* pName = static_cast<char*>(kBuffer.pPtr);
        NiBinaryStreamLoad(arStream, pName, cLength);
        kTypeName = pName;
    }

    AnimationSpeedContour* pContour = 0;
    ContourFactoryManager& kManager = BSTSingletonImplicit_QInstance_AnimationSpeedContour();
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(kTypeName.pData), 0);
    if (kManager.pEntries)
    {
        ContourCreatorEntry* pEntry = &kManager.pEntries[uiCRC & (kManager.uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            while (pEntry->Key.pData != kTypeName.pData)
            {
                pEntry = pEntry->pNext;
                if (!pEntry || pEntry == kManager.pSentinel)
                {
                    pEntry = 0;
                    break;
                }
            }
            if (pEntry && pEntry->pCreator)
                pContour = pEntry->pCreator->Create();
        }
    }
    arspContour = pContour;

    if (arspContour.pPtr)
    {
        arspContour.pPtr->LoadData(arStream, auiStreamVersionC);
        if (auiStreamVersionC >= 4)
        {
            LoadStringHelper_BSFixedString(arStream, arspContour.pPtr->EventToReachNode);
            LoadStringHelper_BSFixedString(arStream, arspContour.pPtr->StateVariableToSet);
            NiStreamLoadBinary(arStream, arspContour.pPtr->iStateToSet);
        }
        if (auiStreamVersionC >= 5)
            NiStreamLoadBinary(arStream, arspContour.pPtr->fMoveStopDistanceSpeedFactor);
        arspContour.pPtr->FinishLoading(&arspContour.pPtr->DirectionMinA, &arspContour.pPtr->DirectionMaxA);
    }
    return arspContour.pPtr != 0;
}

// src: PC_PDB_2019 0x1416ebe00
bool SaveLoadBinaryHelpers::LoadContourArray(NiBinaryStream& arStream, unsigned int auiStreamVersionC, ContourArray& arContourA)
{
    bool bResult = false;
    unsigned int uinumContours = 0;
    NiStreamLoadBinary(arStream, uinumContours);
    ClearContours(arContourA);
    ReserveContours(arContourA, uinumContours);
    for (unsigned int i = 0; i < uinumContours; ++i)
    {
        BSTSmartPointer<AnimationSpeedContour> spchild;
        if (AnimationSpeedContour::LoadBinary(arStream, auiStreamVersionC, spchild))
        {
            bResult = true;
            AddContour(arContourA, spchild);
        }
    }
    return bResult;
}
}   // namespace ns_SaveLoadBinaryHelpers_LoadContourArray
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1416ec6d0  bscore/BSTObjectArena.h:195

struct NamedStateEntry {
  explicit NamedStateEntry(const BSFixedString &value)
      : name(value), state(0), enabled(false), pending(false) {}
  BSFixedString name;
  uint32_t state;
  bool enabled;
  bool pending;
};
extern void *BSTObjectArena_Reserve_AnimationSpeedInformationTypes(void *owner);

// src: reasoned append of a named state entry, returning its new index.
uint32_t AppendNamedStateEntry(void *owner, const BSFixedString &name) {
  void *storage = BSTObjectArena_Reserve_AnimationSpeedInformationTypes(owner);
  if (storage)
    new (storage) NamedStateEntry(name);
  return *reinterpret_cast<const uint32_t *>(
             static_cast<const uint8_t *>(owner) + 0x38) -
         1;
}

// @f4 0x1416eced0  bsanimation/AnimationSpeedInformation.cpp:410
namespace ns_LoadStringHelper_BSFixedString {
namespace MemoryManager
{
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t uiSize, size_t uiAlignment);
        ~AutoScrapBuffer();

        char* pData;

    private:
        AutoScrapBuffer(const AutoScrapBuffer&);
        AutoScrapBuffer& operator=(const AutoScrapBuffer&);
    };
}

namespace BSStringPool
{
    struct Entry;
}


class NiBinaryStream
{
public:
    virtual void Unused00() = 0;
    virtual void Unused01() = 0;
    virtual void Unused02() = 0;
    virtual void Unused03() = 0;
    virtual void Unused04() = 0;
    virtual unsigned __int64 ReadBuffer(void* pvBuffer, size_t uiBytes) = 0;

    inline unsigned __int64 Read(void* pvBuffer, unsigned int uiBytes)
    {
        unsigned __int64 uiBytesRead = ReadBuffer(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 0x1416eced0
void LoadStringHelper_BSFixedString(NiBinaryStream& arStream, BSFixedString& arString)
{
    unsigned char ucsize = 0;
    arStream.Read(&ucsize, 1);
    if (!ucsize)
    {
        arString = "";
        return;
    }

    MemoryManager::AutoScrapBuffer stringBuffer(ucsize, 8);
    char* pchBuffer = stringBuffer.pData;
    arStream.Read(pchBuffer, ucsize);
    arString = pchBuffer;
}
}   // namespace ns_LoadStringHelper_BSFixedString
