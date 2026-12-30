// Functions of gamebryo/corelibs/nianimation/NiControllerManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include <string.h>
#include "NiObject.h"
#include "shared/NiTNewInterface.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableEntry.h"
#include "types/NiControllerSequence.h"
#include "types/NiAVObjectPalette.h"
#include "types/NiTimeController.h"
#include "types/NiTextKeyExtraData.h"
#include "types/NiStream.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSAnimNoteListener.h"
#include "types/BSTriShape.h"

// @f4 0x141c0c660  gamebryo/corelibs/nianimation/NiControllerManager.cpp:1059
namespace ns_NiControllerManager_IsEqual {
// src: PC_PDB_2019 0x141c0c660

namespace BSCRC32
{
    // Hash of one key: the seed is mixed with auiData and written back to aruHash.
    void GenerateCRC(unsigned int& aruHash, unsigned __int64 auiData, unsigned int auiSeed);
}

// Interned name. Construction, assignment and release live in the engine, so the unit only
// declares them; every copy shares one interned entry, which is why a name is one pointer.
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arRHS);

    const char* m_pData;    // +0x00
};



// A dynamic array of pointers: the block, the slot count and the used count, which is the
// short the loops below walk.
template <class T>
class NiTObjectArray
{
public:
    void* m_pUnused00;              // +0x00
    T* m_pBase;                     // +0x08
    unsigned short m_usMaxSize;     // +0x10
    unsigned short m_usSize;        // +0x12
    unsigned short m_usGrowBy;      // +0x14

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
};

// One slot of the scatter table: the key, the value, and the link of the probe chain. A
// free slot has a null link.
template <class T_Key, class T_Value>
struct BSTScatterTableEntry
{
    T_Key   m_kKey;     // +0x00
    T_Value m_pValue;   // +0x08
    BSTScatterTableEntry<T_Key, T_Value>* m_pNext;   // +0x10
};

// Storage of a hash map: a flat array of slots, chained per probe start.
template <class T_Key, class T_Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<T_Key, T_Value> Entry;

    // Walks the slot array, stopping on the first occupied slot.
    class const_iterator
    {
    public:
        const_iterator& operator++()
        {
            do
            {
                ++m_pCur;
            } while (m_pCur < m_pEnd && !m_pCur->m_pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arRhs) const { return m_pCur != arRhs.m_pCur; }

        const Entry* operator->() const { return m_pCur; }

        const Entry* m_pCur;    // +0x00
        const Entry* m_pEnd;    // +0x08
    };

    // First occupied slot of the array, or the end of it when every slot is free: an empty
    // slot is one whose chain link is null.
    const_iterator begin() const
    {
        const Entry* pCur = 0;
        const Entry* pEnd = 0;
        if (m_pEntries)
        {
            pEnd = m_pEntries + m_uiCapacity;
            pCur = m_pEntries;
            bool bStop = false;
            while (!bStop)
            {
                if (pCur < pEnd && !pCur->m_pNext)
                    ++pCur;
                else
                    bStop = true;
            }
        }
        const_iterator kIt = { pCur, pEnd };
        return kIt;
    }

    const_iterator end() const
    {
        const Entry* pEnd = m_pEntries ? m_pEntries + m_uiCapacity : 0;
        const_iterator kIt = { pEnd, pEnd };
        return kIt;
    }

    // The slot a hash starts at, walked along its chain until the key matches, the chain runs
    // out, or the table's end node is reached; null when the key is absent.
    Entry* Find(unsigned int auiHash, const char* apuiKey) const
    {
        Entry* pFound = 0;
        if (m_pEntries)
        {
            Entry* pEntry = &m_pEntries[auiHash & (m_uiCapacity - 1)];
            if (pEntry && pEntry->m_pNext)
            {
                do
                {
                    if (pEntry->m_kKey.m_pData == apuiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->m_pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != m_pSentinel);
            }
        }
        return pFound;
    }

    unsigned int m_uiUnused00;      // +0x00
    unsigned int m_uiUnused04;      // +0x04
    unsigned int m_uiUnused08;      // +0x08
    unsigned int m_uiCapacity;      // +0x0C
    unsigned int m_uiFreeCount;     // +0x10
    unsigned int m_uiUnused14;      // +0x14
    Entry*       m_pSentinel;       // +0x18
    unsigned __int64 m_ullUnused20; // +0x20
    Entry*       m_pEntries;        // +0x28
};

class NiTimeController : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);   // slot 31

    unsigned char m_aucUnused[0x38];            // +0x10 .. +0x48
};


class NiControllerManager : public NiTimeController
{
public:
    typedef NiTObjectArray<NiControllerSequence*> SequenceArray;
    typedef BSTHashMap<BSFixedString, NiControllerSequence*> StringMap;
    typedef StringMap::Entry Entry;

    virtual bool IsEqual(NiObject* pkObject);   // slot 31

    SequenceArray m_kSequenceArray;             // +0x48
    unsigned char m_aucUnused60[0x10];          // +0x60
    StringMap     m_kStringMap;                 // +0x70
    unsigned char m_aucUnusedA0[0x28];          // +0xA0 .. +0xC8
};

bool NiControllerManager::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
        return false;

    NiControllerManager* pkManager = (NiControllerManager*)pkObject;

    if (m_kSequenceArray.GetSize() != pkManager->m_kSequenceArray.GetSize())
        return false;

    // Every sequence this manager names has to be named by the other manager too, and the two
    // sequences have to be equal. The name is copied out of the slot and looked up by its hash.
    StringMap::const_iterator it = m_kStringMap.begin();
    for (; it != m_kStringMap.end(); ++it)
    {
        BSFixedString sname;
        NiControllerSequence* pkSeq = 0;
        if (it.m_pCur)
        {
            sname = it.m_pCur->m_kKey;
            pkSeq = it.m_pCur->m_pValue;
        }

        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)sname.m_pData, 0);

        Entry* pFound = pkManager->m_kStringMap.Find(uiHash, sname.m_pData);
        bool bEqual = pFound != 0;
        if (bEqual)
            bEqual = pkSeq->IsEqual(pFound->m_pValue);
        if (!bEqual)
            return false;
    }

    // The stored sequences are compared slot by slot against the other manager's.
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSeq = m_kSequenceArray.GetAt(ui);
        NiControllerSequence* pkOther = pkManager->m_kSequenceArray.GetAt(ui);

        if (pkSeq && pkOther)
        {
            if (!pkSeq->IsEqual(pkOther))
                return false;
        }
        else if (pkSeq != pkOther)
        {
            return false;
        }
    }

    return true;
}
}   // namespace ns_NiControllerManager_IsEqual

// @f4 0x141c0c8f0  gamebryo/corelibs/nianimation/NiControllerManager.cpp:50
namespace ns_NiControllerManager_ctor_NiAVObject {

class NiObject : public NiRefObject {
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }

protected:
    NiObject();
    virtual ~NiObject();
};




class NiTimeController : public NiObject {
public:
    NiTimeController();
    virtual ~NiTimeController();
    virtual void SetTarget(NiObjectNET* pkTarget);

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T>
class NiTMallocInterface {
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray {
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = static_cast<unsigned short>(uiMaxSize);
        m_usGrowBy = static_cast<unsigned short>(uiGrowBy);
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) : NiTArray<T, NiTNewInterface<T> >(uiMaxSize, uiGrowBy) {}
};

template <class T, class TAlloc>
class NiTSet {
public:
    NiTSet(unsigned int uiInitialSize = 0)
    {
        if (uiInitialSize > 0)
            m_pBase = TAlloc::Allocate(uiInitialSize);
        else
            m_pBase = 0;
        m_uiAlloced = uiInitialSize;
        m_uiUsed = 0;
    }

    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

template <class T>
class NiTPrimitiveSet : public NiTSet<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveSet(unsigned int uiInitialSize = 0) : NiTSet<T, NiTMallocInterface<T> >(uiInitialSize) {}
};

template <class T>
class NiTObjectSet : public NiTSet<T, NiTNewInterface<T> > {
public:
    NiTObjectSet(unsigned int uiInitialSize = 0) : NiTSet<T, NiTNewInterface<T> >(uiInitialSize) {}
};

// The end-of-chain markers of the two hash tables this function builds (one per table type)
extern uint32_t BSTScatterTableKernel_deadbeef_NiControllerSequence;
extern uint32_t BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;

template <class K, class V>
struct BSTScatterTableEntry {
    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};

// Q14: stand-in for BSTHashMap with its two constructors; the end-of-chain marker is a template argument because
// the game has one marker per table type
template <class K, class V, uint32_t* SENTINEL>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    BSTHashMap() : uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(SENTINEL)), pEntries(0) {}
    // Q14: __forceinline is shaping: the game has this constructor inline in NiControllerManager's constructor
    __forceinline explicit BSTHashMap(uint32_t auiSize)
    {
        uint32_t uiNewSize = 1;
        uint32_t uiBits = 31;
        while (uiNewSize < auiSize && uiBits--)
            uiNewSize <<= 1;
        uiSize = uiNewSize;
        uiFree = uiNewSize;
        uiGood = uiNewSize;
        pSentinel = reinterpret_cast<const entry_type*>(SENTINEL);
        entry_type* pNew = static_cast<entry_type*>(MemoryManager::Instance().Allocate(sizeof(entry_type) * uiNewSize, 0, false));
        pEntries = pNew;
        if (pNew) {
            uint32_t uiCount = uiSize;
            while (uiCount--) {
                pNew->pNext = 0;
                ++pNew;
            }
        }
    }

    void* unk00;
    uint32_t ReceiverA_m_pBase;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
    void* unk20;
    entry_type* pEntries;
};

class NiAVObjectPalette : public NiObject {
public:
    NiAVObjectPalette() {}
    virtual ~NiAVObjectPalette();
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette {
public:
    // Q14: __forceinline is shaping, as on the table's constructor
    __forceinline NiDefaultAVObjectPalette(NiAVObject* pkScene) : m_kHash(79), m_pkScene(pkScene) { NiDefaultAVObjectPalette::ResetAndFillFromScenegraph(); }
    virtual ~NiDefaultAVObjectPalette();
    virtual void ResetAndFillFromScenegraph();

    BSTHashMap<BSFixedString, NiAVObject*, &BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject> m_kHash;
    NiAVObject* m_pkScene;
};

class BSAnimNoteListener {
public:
    BSAnimNoteListener();
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }

    void* unk00;
    void* ReceiverA_m_pBase;
    void* unk10;
};

class NiControllerManager : public NiTimeController {
public:
    NiControllerManager(NiAVObject* pkTarget, bool bCumulativeAnimations);
    virtual ~NiControllerManager();

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence*, &BSTScatterTableKernel_deadbeef_NiControllerSequence> m_kStringMap;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

// src: PC_PDB_2019 0x141c0c8f0
NiControllerManager::NiControllerManager(NiAVObject* pkTarget, bool bCumulativeAnimations)
    : m_kSequenceArray(0, 10), m_bCumulative(bCumulativeAnimations)
{
    NiTimeController::SetTarget(pkTarget);
    m_spObjectPalette = new NiDefaultAVObjectPalette(pkTarget);
    pListener = new BSAnimNoteListener;
}
}   // namespace ns_NiControllerManager_ctor_NiAVObject

// @f4 0x141c0cb20  gamebryo/corelibs/nianimation/NiControllerManager.cpp:61
namespace ns_NiControllerManager_dtor {



template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    void Release()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            old->DecRefCount();
        }
    }

    T* ptr;
};

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class BSAnimNoteListener
{
public:
    ~BSAnimNoteListener();

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
    }
};

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);
void BSTScatterTableBase_dtor_NiControllerSequence(void* table);
void NiFree_NiMemoryDefines(void* data);


template <class T>
class NiTNewInterface
{
public:
    static void Deallocate(T* data);
};

template <class T, class Interface>
class NiTArray
{
public:
    virtual ~NiTArray() { Interface::Deallocate(m_pBase); }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    virtual ~NiTObjectArray() {}

    inline void RemoveAll();
};

template <class T>
inline void NiTObjectArray<T>::RemoveAll()
{
    for (uint16_t i = 0; i < this->m_usSize; ++i)
        this->m_pBase[i].Release();
    this->m_usSize = 0;
    this->m_usESize = 0;
}


struct StringTable
{
    ~StringTable() { BSTScatterTableBase_dtor_NiControllerSequence(this); }
    char data[0x28];
};

struct StringMap
{
    void* header;
    StringTable table;
};

template <class T>
struct NiTObjectSet
{
    ~NiTObjectSet() { NiTNewInterface<T>::Deallocate(m_pBase); }
    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
};

template <class T>
struct NiTPrimitiveSet
{
    ~NiTPrimitiveSet() { NiFree_NiMemoryDefines(m_pBase); }
    T* m_pBase;
    uint32_t m_uiSize;
    uint32_t m_uiAllocated;
};

class NiControllerManager : public NiTimeController
{
public:
    virtual ~NiControllerManager();

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    StringMap m_kStringMap;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

// src: PC_PDB_2019 0x141c0cb20
NiControllerManager::~NiControllerManager()
{
    m_kSequenceArray.RemoveAll();
    BSAnimNoteListener* listener = pListener;
    m_kTempBlendSeqs.m_uiSize = 0;
    delete listener;
}
}   // namespace ns_NiControllerManager_dtor

// @f4 0x141c0cce0  gamebryo/corelibs/nianimation/NiControllerManager.cpp:96
namespace ns_NiControllerManager_AddSequenceFromFile_char {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator!() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}



class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
};

class NiControllerManager;

class NiControllerSequence : public NiObject {
public:
    static void CreateSequenceFromFile(const char* pcFilename, unsigned int uiIndex, NiPointer<NiControllerSequence>& spSequence);
    bool StoreTargets(NiAVObject* pkRoot);

    const BSFixedString& GetName() const { return m_kName; }
    void SetName(const BSFixedString& kName) { m_kName = kName; }
    bool SetOwner(NiControllerManager* pkOwner)
    {
        if (pkOwner && m_pkOwner)
            return false;
        m_pkOwner = pkOwner;
        return true;
    }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    NiTextKeyExtraData* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
};

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int AddLastEmpty(const T& element);
    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// The game's compiler saw the bodies of AddLastEmpty and SetAt (templates in a header) and so knew that they only read
// the element they are given: AddSequence keeps pkSequence in a register across the call and does not read the
// temporary NiPointer back. The two bodies are carried for that reason; each compiles to the same instructions as
// its original.
// @f4-second-body 0x141c109b0
template <class T, class TAlloc>
unsigned int NiTArray<T, TAlloc>::AddLastEmpty(const T& element)
{
    if (element == T(0))
        return 0xffffffff;
    if (m_usESize < m_usSize) {
        unsigned short usFound = m_usSize;
        for (short i = m_usSize - 1; i >= 0; --i) {
            if (m_pBase[i] == T(0))
                usFound = i;
            else if ((short)usFound != m_usSize)
                break;
        }
        int iIndex = (short)usFound;
        if (iIndex != m_usSize) {
            m_pBase[(short)usFound] = element;
            ++m_usESize;
            return iIndex;
        }
    }
    unsigned int uiIndex = m_usSize;
    if (uiIndex >= m_usMaxSize)
        SetSize(m_usGrowBy + uiIndex);
    SetAt(uiIndex, element);
    return uiIndex;
}

// @f4-second-body 0x141c118e0
template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
    static T kNull(0);
    if (uiIndex >= m_usSize) {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    } else {
        if (element != kNull) {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[uiIndex] != kNull)
                m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
    return uiCRC;
}

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Carried for the same reason (the kernel only reads arValue, so taking pkSequence's address for it does not force
// reloads after every call). It equals the original 0x141c0fcc0 except that the hash and mask temporaries of the
// rehome step are in ecx/edx where the original has eax/ecx.
// @f4-second-body 0x141c0fcc0
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
{
    if (apEntries) {
        entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (!pEntry->pNext) {
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            --uiFree;
            return true;
        }
        entry_type* pFound = pEntry;
        do {
            if (pFound->kKey == arKey) {
                arFunctor(pFound->kValue);
                pFound->kValue = arValue;
                return true;
            }
            pFound = pFound->pNext;
        } while (pFound != pSentinel);
        entry_type* pNew = GetNewEntry(apEntries);
        if (pNew) {
            entry_type* pHome = &apEntries[HashKey(pEntry->kKey) & (uiSize - 1)];
            if (pEntry == pHome) {
                ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
                pEntry->pNext = pNew;
            } else {
                while (pHome->pNext != pEntry)
                    pHome = pHome->pNext;
                memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
                pHome->pNext = pNew;
                ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    // Q14: __forceinline is shaping: the game has SetAtImpl inline here (it also exists out of line at 0x141c11a00)
    __forceinline bool SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        uint32_t uiHash = HashKey(arKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pEntries, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    void* unk18;
    entry_type* pEntries;

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the call this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    // Q14: __forceinline is shaping, as on SetAtImpl
    __forceinline bool SetAt(const K& arKey, const V& arValue) { return kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    NiControllerSequence* AddSequenceFromFile(const char* pcFilename, unsigned int uiIndex, const BSFixedString& kName);
    bool AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets = true);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// AddSequence is inlined into AddSequenceFromFile by the game, so its body is carried here
// @f4-second-body 0x141c0d3e0
bool NiControllerManager::AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets)
{
    if (!pkSequence->SetOwner(this))
        return false;
    if (!pkSequence->m_kAccumRootName)
        pkSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (bStoreTargets) {
        if (!pkSequence->StoreTargets(reinterpret_cast<NiAVObject*>(m_pkTarget))) {
            pkSequence->SetOwner(0);
            return false;
        }
    }
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names for
    // it or its guard yet
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (kName != BSFixedString_QEmptyString_empty)
        pkSequence->SetName(kName);
    m_kSequenceArray.AddLastEmpty(pkSequence);
    m_kStringMap.SetAt(pkSequence->GetName(), pkSequence);
    return true;
}

// src: PC_PDB_2019 0x141c0cce0
NiControllerSequence* NiControllerManager::AddSequenceFromFile(const char* pcFilename, unsigned int uiIndex, const BSFixedString& kName)
{
    NiPointer<NiControllerSequence> spSequence;
    NiControllerSequence::CreateSequenceFromFile(pcFilename, uiIndex, spSequence);
    if (!spSequence)
        return 0;
    if (!spSequence->m_kAccumRootName)
        spSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (AddSequence(spSequence, kName))
        return spSequence;
    return 0;
}
}   // namespace ns_NiControllerManager_AddSequenceFromFile_char

// @f4 0x141c0cf00  gamebryo/corelibs/nianimation/NiControllerManager.cpp:122
namespace ns_NiControllerManager_AddSequenceFromFile_NiStream {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator!() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}



class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
};

class NiControllerManager;

class NiControllerSequence : public NiObject {
public:
    static void CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex, NiPointer<NiControllerSequence>& spSequence);
    bool StoreTargets(NiAVObject* pkRoot);

    const BSFixedString& GetName() const { return m_kName; }
    void SetName(const BSFixedString& kName) { m_kName = kName; }
    bool SetOwner(NiControllerManager* pkOwner)
    {
        if (pkOwner && m_pkOwner)
            return false;
        m_pkOwner = pkOwner;
        return true;
    }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    NiTextKeyExtraData* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
};

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int AddLastEmpty(const T& element);
    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// The game's compiler saw the bodies of AddLastEmpty and SetAt (templates in a header) and so knew that they only read
// the element they are given: AddSequence keeps pkSequence in a register across the call and does not read the
// temporary NiPointer back. The two bodies are carried for that reason; each compiles to the same instructions as
// its original.
// @f4-second-body 0x141c109b0
template <class T, class TAlloc>
unsigned int NiTArray<T, TAlloc>::AddLastEmpty(const T& element)
{
    if (element == T(0))
        return 0xffffffff;
    if (m_usESize < m_usSize) {
        unsigned short usFound = m_usSize;
        for (short i = m_usSize - 1; i >= 0; --i) {
            if (m_pBase[i] == T(0))
                usFound = i;
            else if ((short)usFound != m_usSize)
                break;
        }
        int iIndex = (short)usFound;
        if (iIndex != m_usSize) {
            m_pBase[(short)usFound] = element;
            ++m_usESize;
            return iIndex;
        }
    }
    unsigned int uiIndex = m_usSize;
    if (uiIndex >= m_usMaxSize)
        SetSize(m_usGrowBy + uiIndex);
    SetAt(uiIndex, element);
    return uiIndex;
}

// @f4-second-body 0x141c118e0
template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
    static T kNull(0);
    if (uiIndex >= m_usSize) {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    } else {
        if (element != kNull) {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[uiIndex] != kNull)
                m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
    return uiCRC;
}

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Carried for the same reason (the kernel only reads arValue, so taking pkSequence's address for it does not force
// reloads after every call). It equals the original 0x141c0fcc0 except that the hash and mask temporaries of the
// rehome step are in ecx/edx where the original has eax/ecx.
// @f4-second-body 0x141c0fcc0
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
{
    if (apEntries) {
        entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (!pEntry->pNext) {
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            --uiFree;
            return true;
        }
        entry_type* pFound = pEntry;
        do {
            if (pFound->kKey == arKey) {
                arFunctor(pFound->kValue);
                pFound->kValue = arValue;
                return true;
            }
            pFound = pFound->pNext;
        } while (pFound != pSentinel);
        entry_type* pNew = GetNewEntry(apEntries);
        if (pNew) {
            entry_type* pHome = &apEntries[HashKey(pEntry->kKey) & (uiSize - 1)];
            if (pEntry == pHome) {
                ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
                pEntry->pNext = pNew;
            } else {
                while (pHome->pNext != pEntry)
                    pHome = pHome->pNext;
                memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
                pHome->pNext = pNew;
                ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    // Q14: __forceinline is shaping: the game has SetAtImpl inline here (it also exists out of line at 0x141c11a00)
    __forceinline bool SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        uint32_t uiHash = HashKey(arKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pEntries, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    void* unk18;
    entry_type* pEntries;

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the call this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    // Q14: __forceinline is shaping, as on SetAtImpl
    __forceinline bool SetAt(const K& arKey, const V& arValue) { return kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    NiControllerSequence* AddSequenceFromFile(const NiStream& kStream, unsigned int uiIndex, const BSFixedString& kName);
    bool AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets = true);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// AddSequence is inlined into AddSequenceFromFile by the game, so its body is carried here
// @f4-second-body 0x141c0d3e0
bool NiControllerManager::AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets)
{
    if (!pkSequence->SetOwner(this))
        return false;
    if (!pkSequence->m_kAccumRootName)
        pkSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (bStoreTargets) {
        if (!pkSequence->StoreTargets(reinterpret_cast<NiAVObject*>(m_pkTarget))) {
            pkSequence->SetOwner(0);
            return false;
        }
    }
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names for
    // it or its guard yet
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (kName != BSFixedString_QEmptyString_empty)
        pkSequence->SetName(kName);
    m_kSequenceArray.AddLastEmpty(pkSequence);
    m_kStringMap.SetAt(pkSequence->GetName(), pkSequence);
    return true;
}

// src: PC_PDB_2019 0x141c0cf00
NiControllerSequence* NiControllerManager::AddSequenceFromFile(const NiStream& kStream, unsigned int uiIndex, const BSFixedString& kName)
{
    NiPointer<NiControllerSequence> spSequence;
    NiControllerSequence::CreateSequenceFromFile(kStream, uiIndex, spSequence);
    if (!spSequence)
        return 0;
    if (!spSequence->m_kAccumRootName)
        spSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (AddSequence(spSequence, kName))
        return spSequence;
    return 0;
}
}   // namespace ns_NiControllerManager_AddSequenceFromFile_NiStream

// @f4 0x141c0d120  gamebryo/corelibs/nianimation/NiControllerManager.cpp:147
namespace ns_NiControllerManager_AddAllSequencesFromFile {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator!() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}


class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
};

class NiControllerManager;
template <class T>
class NiTObjectArray;

class NiControllerSequence : public NiObject {
public:
    static bool CreateAllSequencesFromFile(const char* pcFilename, NiTObjectArray<NiPointer<NiControllerSequence> >& kSequences);
    bool StoreTargets(NiAVObject* pkRoot);

    const BSFixedString& GetName() const { return m_kName; }
    void SetName(const BSFixedString& kName) { m_kName = kName; }
    bool SetOwner(NiControllerManager* pkOwner)
    {
        if (pkOwner && m_pkOwner)
            return false;
        m_pkOwner = pkOwner;
        return true;
    }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    NiTextKeyExtraData* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
};

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray {
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = static_cast<unsigned short>(uiMaxSize);
        m_usGrowBy = static_cast<unsigned short>(uiGrowBy);
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray() { TAlloc::Deallocate(m_pBase); }

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAll()
    {
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = T(0);
        m_usSize = 0;
        m_usESize = 0;
    }
    unsigned int AddLastEmpty(const T& element);
    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// The game's compiler saw the bodies of AddLastEmpty and SetAt (templates in a header) and so knew that they only read
// the element they are given: AddSequence keeps pkSequence in a register across the call and does not read the
// temporary NiPointer back. The two bodies are carried for that reason; each compiles to the same instructions as
// its original.
// @f4-second-body 0x141c109b0
template <class T, class TAlloc>
unsigned int NiTArray<T, TAlloc>::AddLastEmpty(const T& element)
{
    if (element == T(0))
        return 0xffffffff;
    if (m_usESize < m_usSize) {
        unsigned short usFound = m_usSize;
        for (short i = m_usSize - 1; i >= 0; --i) {
            if (m_pBase[i] == T(0))
                usFound = i;
            else if ((short)usFound != m_usSize)
                break;
        }
        int iIndex = (short)usFound;
        if (iIndex != m_usSize) {
            m_pBase[(short)usFound] = element;
            ++m_usESize;
            return iIndex;
        }
    }
    unsigned int uiIndex = m_usSize;
    if (uiIndex >= m_usMaxSize)
        SetSize(m_usGrowBy + uiIndex);
    SetAt(uiIndex, element);
    return uiIndex;
}

// @f4-second-body 0x141c118e0
template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
    static T kNull(0);
    if (uiIndex >= m_usSize) {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    } else {
        if (element != kNull) {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[uiIndex] != kNull)
                m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) : NiTArray<T, NiTNewInterface<T> >(uiMaxSize, uiGrowBy) {}
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
    return uiCRC;
}

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Carried for the same reason (the kernel only reads arValue, so taking pkSequence's address for it does not force
// reloads after every call). It equals the original 0x141c0fcc0 except that the hash and mask temporaries of the
// rehome step are in ecx/edx where the original has eax/ecx.
// @f4-second-body 0x141c0fcc0
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
{
    if (apEntries) {
        entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (!pEntry->pNext) {
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            --uiFree;
            return true;
        }
        entry_type* pFound = pEntry;
        do {
            if (pFound->kKey == arKey) {
                arFunctor(pFound->kValue);
                pFound->kValue = arValue;
                return true;
            }
            pFound = pFound->pNext;
        } while (pFound != pSentinel);
        entry_type* pNew = GetNewEntry(apEntries);
        if (pNew) {
            entry_type* pHome = &apEntries[HashKey(pEntry->kKey) & (uiSize - 1)];
            if (pEntry == pHome) {
                ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
                pEntry->pNext = pNew;
            } else {
                while (pHome->pNext != pEntry)
                    pHome = pHome->pNext;
                memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
                pHome->pNext = pNew;
                ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    // Q14: __forceinline is shaping: the game has SetAtImpl inline here (it also exists out of line at 0x141c11a00)
    __forceinline bool SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        uint32_t uiHash = HashKey(arKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pEntries, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    void* unk18;
    entry_type* pEntries;

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the call this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    // Q14: __forceinline is shaping, as on SetAtImpl
    __forceinline bool SetAt(const K& arKey, const V& arValue) { return kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    bool AddAllSequencesFromFile(const char* pcFilename);
    bool AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets = true);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names for it or
// its guard yet
inline const BSFixedString& GetEmptyName()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

// AddSequence is inlined into AddAllSequencesFromFile by the game, so its body is carried here
// @f4-second-body 0x141c0d3e0
bool NiControllerManager::AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets)
{
    if (!pkSequence->SetOwner(this))
        return false;
    if (!pkSequence->m_kAccumRootName)
        pkSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (bStoreTargets) {
        if (!pkSequence->StoreTargets(reinterpret_cast<NiAVObject*>(m_pkTarget))) {
            pkSequence->SetOwner(0);
            return false;
        }
    }
    if (kName != GetEmptyName())
        pkSequence->SetName(kName);
    m_kSequenceArray.AddLastEmpty(pkSequence);
    m_kStringMap.SetAt(pkSequence->GetName(), pkSequence);
    return true;
}


// src: PC_PDB_2019 0x141c0d120
bool NiControllerManager::AddAllSequencesFromFile(const char* pcFilename)
{
    NiTObjectArray<NiPointer<NiControllerSequence> > kSequences;
    if (!NiControllerSequence::CreateAllSequencesFromFile(pcFilename, kSequences))
        return false;
    bool bSuccess = true;
    m_kSequenceArray.SetSize(m_kSequenceArray.GetSize() + kSequences.GetSize());
    for (unsigned int ui = 0; ui < kSequences.GetSize(); ui++) {
        NiControllerSequence* pkSequence = kSequences.GetAt(ui);
        if (pkSequence) {
            if (!pkSequence->m_kAccumRootName)
                pkSequence->m_kAccumRootName = m_pkTarget->GetName();
            bSuccess = bSuccess && AddSequence(pkSequence, GetEmptyName());
        }
    }
    kSequences.RemoveAll();
    return bSuccess;
}
}   // namespace ns_NiControllerManager_AddAllSequencesFromFile

// @f4 0x141c0d3e0  gamebryo/corelibs/nianimation/NiControllerManager.cpp:183
namespace ns_NiControllerManager_AddSequence {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator!() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}


class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
};

class NiControllerManager;

class NiControllerSequence : public NiObject {
public:
    bool StoreTargets(NiAVObject* pkRoot);

    const BSFixedString& GetName() const { return m_kName; }
    void SetName(const BSFixedString& kName) { m_kName = kName; }
    bool SetOwner(NiControllerManager* pkOwner)
    {
        if (pkOwner && m_pkOwner)
            return false;
        m_pkOwner = pkOwner;
        return true;
    }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    NiTextKeyExtraData* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
};

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int AddLastEmpty(const T& element);
    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// The game's compiler saw the bodies of AddLastEmpty and SetAt (templates in a header) and so knew that they only read
// the element they are given: AddSequence keeps pkSequence in a register across the call and does not read the
// temporary NiPointer back. The two bodies are carried for that reason; each compiles to the same instructions as
// its original.
// @f4-second-body 0x141c109b0
template <class T, class TAlloc>
unsigned int NiTArray<T, TAlloc>::AddLastEmpty(const T& element)
{
    if (element == T(0))
        return 0xffffffff;
    if (m_usESize < m_usSize) {
        unsigned short usFound = m_usSize;
        for (short i = m_usSize - 1; i >= 0; --i) {
            if (m_pBase[i] == T(0))
                usFound = i;
            else if ((short)usFound != m_usSize)
                break;
        }
        int iIndex = (short)usFound;
        if (iIndex != m_usSize) {
            m_pBase[(short)usFound] = element;
            ++m_usESize;
            return iIndex;
        }
    }
    unsigned int uiIndex = m_usSize;
    if (uiIndex >= m_usMaxSize)
        SetSize(m_usGrowBy + uiIndex);
    SetAt(uiIndex, element);
    return uiIndex;
}

// @f4-second-body 0x141c118e0
template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
    static T kNull(0);
    if (uiIndex >= m_usSize) {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    } else {
        if (element != kNull) {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[uiIndex] != kNull)
                m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
    return uiCRC;
}

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Carried for the same reason (the kernel only reads arValue, so taking pkSequence's address for it does not force
// reloads after every call). It equals the original 0x141c0fcc0 except that the hash and mask temporaries of the
// rehome step are in ecx/edx where the original has eax/ecx.
// @f4-second-body 0x141c0fcc0
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
{
    if (apEntries) {
        entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (!pEntry->pNext) {
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            --uiFree;
            return true;
        }
        entry_type* pFound = pEntry;
        do {
            if (pFound->kKey == arKey) {
                arFunctor(pFound->kValue);
                pFound->kValue = arValue;
                return true;
            }
            pFound = pFound->pNext;
        } while (pFound != pSentinel);
        entry_type* pNew = GetNewEntry(apEntries);
        if (pNew) {
            entry_type* pHome = &apEntries[HashKey(pEntry->kKey) & (uiSize - 1)];
            if (pEntry == pHome) {
                ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
                pEntry->pNext = pNew;
            } else {
                while (pHome->pNext != pEntry)
                    pHome = pHome->pNext;
                memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
                pHome->pNext = pNew;
                ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    // Q14: __forceinline is shaping: the game has SetAtImpl inline here (it also exists out of line at 0x141c11a00)
    __forceinline bool SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        uint32_t uiHash = HashKey(arKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pEntries, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    void* unk18;
    entry_type* pEntries;

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the call this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    // Q14: __forceinline is shaping, as on SetAtImpl
    __forceinline bool SetAt(const K& arKey, const V& arValue) { return kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    bool AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets = true);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// src: PC_PDB_2019 0x141c0d3e0
bool NiControllerManager::AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets)
{
    if (!pkSequence->SetOwner(this))
        return false;
    if (!pkSequence->m_kAccumRootName)
        pkSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (bStoreTargets) {
        if (!pkSequence->StoreTargets(reinterpret_cast<NiAVObject*>(m_pkTarget))) {
            pkSequence->SetOwner(0);
            return false;
        }
    }
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names for
    // it or its guard yet
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (kName != BSFixedString_QEmptyString_empty)
        pkSequence->SetName(kName);
    m_kSequenceArray.AddLastEmpty(pkSequence);
    m_kStringMap.SetAt(pkSequence->GetName(), pkSequence);
    return true;
}
}   // namespace ns_NiControllerManager_AddSequence

// @f4 0x141c0d690  gamebryo/corelibs/nianimation/NiControllerManager.cpp:247
namespace ns_NiControllerManager_RemoveSequence_NiPointer {
class BSFixedString {
public:
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    // Q14: the copy constructor stores the pointer again after the count is raised. The game's own copy of
    // NiTArray::RemoveAt (0x141c114c0) has that second store when it builds its return value
    NiPointer(const NiPointer& kPtr) : m_pObject(kPtr.m_pObject)
    {
        T* pObject = kPtr.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        T* pObject = kPtr.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(T* pObject) const { return m_pObject == pObject; }
    bool operator!=(const NiPointer& kPtr) const { return m_pObject != kPtr.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiControllerManager;

class NiControllerSequence : public NiObject {
public:
    void ClearTargets();
    void SetOwner(NiControllerManager* pkOwner) { m_pkOwner = pkOwner; }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    NiTextKeyExtraData* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T RemoveAt(unsigned int uiIndex);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// The game's compiler saw the body of RemoveAt (a template in a header) and did not inline it. Because the body
// hands its return slot back, the caller reads the returned NiPointer from the stack a second time when it
// releases it. The body is carried for that reason; it compiles to the same instructions as its original.
// @f4-second-body 0x141c114c0
template <class T, class TAlloc>
T NiTArray<T, TAlloc>::RemoveAt(unsigned int uiIndex)
{
    if (uiIndex >= m_usSize)
        return T(0);
    T element = m_pBase[uiIndex];
    m_pBase[uiIndex] = T(0);
    if (element != T(0))
        m_usESize--;
    if (uiIndex == static_cast<unsigned short>(m_usSize - 1))
        m_usSize--;
    return element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

template <class T>
class NiTPrimitiveSet {
public:
    unsigned int GetSize() const { return m_uiUsed; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAt(unsigned int uiIndex)
    {
        m_uiUsed--;
        T* pBase = m_pBase;
        pBase[uiIndex] = pBase[m_uiUsed];
    }

    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};



template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy; it reads the key object itself as a 64-bit value
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiCRC;
}

// Q14: stand-in for the table's iterator
template <class Entry>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() {}
    BSTScatterTableIterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
    ~BSTScatterTableIterator() {}
    BSTScatterTableIterator& operator=(const BSTScatterTableIterator& arOther)
    {
        pEntry = arOther.pEntry;
        pEnd = arOther.pEnd;
        return *this;
    }
    bool AtFree() const { return pEntry < pEnd && !pEntry->pNext; }
    void SkipFree()
    {
        while (AtFree())
            ++pEntry;
    }
    bool operator!=(const BSTScatterTableIterator& arOther) const { return pEntry != arOther.pEntry; }
    BSTScatterTableIterator& operator++()
    {
        do {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }
    // Q14: the entry is read through the address of the member; the game keeps the iterator's entry pointer in
    // its stack slot as well as in a register, which only happens when that member's address is taken
    template <class V>
    void GetValue(V& arValue) const
    {
        Entry* const* ppEntry = &pEntry;
        if (*ppEntry)
            arValue = (*ppEntry)->kValue;
    }

    Entry* pEntry;
    Entry* pEnd;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef BSTScatterTableIterator<entry_type> iterator;

    iterator begin()
    {
        iterator kBegin(0, 0);
        if (pEntries) {
            kBegin.pEntry = pEntries;
            kBegin.pEnd = pEntries + this->uiSize;
            kBegin.SkipFree();
        }
        return kBegin;
    }
    iterator end()
    {
        entry_type* pEnd = pEntries ? pEntries + this->uiSize : 0;
        return iterator(pEnd, pEnd);
    }
    // Q14: __forceinline is shaping: the game has the removal inline in this function
    __forceinline iterator erase(iterator& arIt)
    {
        entry_type* pEntry = arIt.pEntry;
        iterator kNext(pEntry, arIt.pEnd);
        if (pEntry) {
            entry_type* pRemove = pEntry->pNext;
            if (pRemove) {
                if (pRemove == this->pSentinel) {
                    entry_type* pPrev = &pEntries[HashKey(pEntry->kKey) & (this->uiSize - 1)];
                    if (pPrev != pEntry) {
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = const_cast<entry_type*>(this->pSentinel);
                    }
                    pRemove = pEntry;
                    kNext.pEntry = pEntry + 1;
                } else {
                    pEntry->kKey = pRemove->kKey;
                    pEntry->kValue = pRemove->kValue;
                    pEntry->pNext = pRemove->pNext;
                    if (pRemove < pEntry)
                        kNext.pEntry = pEntry + 1;
                }
                pRemove->pNext = 0;
                pRemove->kKey.~key_type();
                ++this->uiFree;
            }
            kNext.SkipFree();
        }
        return kNext;
    }

    void* unk18;
    entry_type* pEntries;
};

// Q14: stand-in for BSTHashMap, with only the calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;
    typedef typename table_type::iterator iterator;

    iterator begin() { return kTable.begin(); }
    iterator end() { return kTable.end(); }
    // Q14: __forceinline is shaping, as on the table's erase
    __forceinline iterator erase(iterator& arIt) { return kTable.erase(arIt); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    void RemoveSequence(NiControllerSequence* pkSequence, NiPointer<NiControllerSequence>& aspControllerSequence);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// src: PC_PDB_2019 0x141c0d690
void NiControllerManager::RemoveSequence(NiControllerSequence* pkSequence, NiPointer<NiControllerSequence>& aspControllerSequence)
{
    BSTHashMap<BSFixedString, NiControllerSequence*>::iterator kIter;
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++) {
        NiPointer<NiControllerSequence> spSequence = m_kSequenceArray.GetAt(ui);
        if (spSequence == pkSequence) {
            m_kSequenceArray.RemoveAt(ui);
            NiControllerSequence* pkFound = 0;
            for (kIter = m_kStringMap.begin(); kIter != m_kStringMap.end() && pkFound != pkSequence; ++kIter) {
                kIter.GetValue(pkFound);
                if (pkFound == pkSequence)
                    m_kStringMap.erase(kIter);
            }
            for (unsigned int uj = 0; uj < m_kActiveSequences.GetSize(); uj++) {
                if (m_kActiveSequences.GetAt(uj) == pkSequence)
                    m_kActiveSequences.RemoveAt(uj);
            }
            spSequence->ClearTargets();
            spSequence->SetOwner(0);
            aspControllerSequence = spSequence;
            return;
        }
    }
    aspControllerSequence = 0;
}
}   // namespace ns_NiControllerManager_RemoveSequence_NiPointer

// @f4 0x141c0f370  gamebryo/corelibs/nianimation/NiControllerManager.cpp:911
namespace ns_NiControllerManager_ProcessClone {
class NiCloningProcess;
class NiObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct NiRTTI;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  long DecRefCount() {
    const long count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
    return count;
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *value) : ptr(value) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *value = other.ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiControllerSequence : public NiObject {
public:
  bool NiControllerSequence_StoreTargets(NiAVObject *);
};
class NiAVObjectPalette : public NiObject {};
void BSCRC32_GenerateCRC_uint64(unsigned *, unsigned __int64, unsigned);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
template <class T> struct NiTObjectArray {
  void *methods;
  T *data;
  unsigned short capacity, size, effectiveSize, growBy;
};
template <class T> struct NiTObjectSet {
  T *data;
  unsigned capacity, size;
  void NiTSet_Realloc_NiPointer(unsigned);
  void Add(const T &value) {
    if (size == capacity)
      NiTSet_Realloc_NiPointer(capacity ? 2 * capacity : 1);
    data[size++] = value;
  }
};
class NiTimeController : public NiObject {
public:
  unsigned short flags;
  float frequency, phase, loKeyTime, hiKeyTime, startTime, lastTime,
      weightedLastTime, scaledTime;
  NiAVObject *target;
  NiTimeController *next;
  void NiTimeController_ProcessClone(NiCloningProcess &);
};
class NiControllerManager : public NiTimeController {
public:
  NiTObjectArray<NiPointer<NiControllerSequence>> m_kSequenceArray;
  NiTObjectSet<NiControllerSequence *> m_kActiveSequences;
  char m_kStringMap[48];
  BSAnimNoteListener* pListener;
  bool m_bCumulative;
  NiTObjectSet<NiPointer<NiControllerSequence>> m_kTempBlendSeqs;
  NiPointer<NiAVObjectPalette> m_spObjectPalette;
  void ProcessClone(NiCloningProcess &);
};

// src: PC_PDB_2019 0x141c0f370
void NiControllerManager::ProcessClone(NiCloningProcess &kCloning) {
  NiTimeController_ProcessClone(kCloning);
  const NiTObjectArray<NiPointer<NiControllerSequence>> &sequences =
      m_kSequenceArray;
  for (unsigned i = 0; i < sequences.size; ++i) {
    NiControllerSequence *sequence = sequences.data[i].ptr;
    if (sequence) {
      sequence->ProcessClone(kCloning);
      sequence->NiControllerSequence_StoreTargets(target);
    }
  }
  NiObject *clone = 0;
  kCloning.Lookup(this, clone);
  NiControllerManager *manager = static_cast<NiControllerManager *>(clone);
  for (unsigned i = 0; i < m_kTempBlendSeqs.size; ++i) {
    NiObject *seqClone;
    if (kCloning.Lookup(m_kTempBlendSeqs.data[i].ptr, seqClone))
      manager->m_kTempBlendSeqs.Add(
          static_cast<NiControllerSequence *>(seqClone));
    else
      manager->m_kTempBlendSeqs.Add(m_kTempBlendSeqs.data[i]);
  }
  if (m_spObjectPalette.ptr)
    m_spObjectPalette.ptr->ProcessClone(kCloning);
}
}   // namespace ns_NiControllerManager_ProcessClone

// @f4 0x141c11b10  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_SetSize_NiControllerSequence {



// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x141c11b10
template <>
void NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >::SetSize(unsigned int uiMaxSize)
{
    uint16_t newMax = static_cast<uint16_t>(uiMaxSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<NiControllerSequence>(0)) {
                base[i] = NiPointer<NiControllerSequence>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<NiControllerSequence>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<NiControllerSequence> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<NiControllerSequence>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<NiControllerSequence> >::Deallocate(saved);
}
}   // namespace ns_NiTArray_SetSize_NiControllerSequence
