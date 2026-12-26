// src/f4staging/f4blk_141c30000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141c3b1f0
namespace f4m_141c3b1f0 {
void* NiMalloc(size_t stSizeInBytes);
void NiFree(void* pvMem);

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& kPtr) : m_pObject(kPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes);

    void BinaryRead(void* pvBuffer, unsigned int uiBytes) { m_uiAbsoluteCurrentPos += DoRead(pvBuffer, uiBytes); }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class BSStreamHeader {
public:
    unsigned int m_uiVersion;
    char m_acAuthor[64];
    char m_acProcessScript[64];
    char m_acExportScript[64];
    char m_acMaxFilePath[260];
};

class NiObjectGroup;
class NiSearchPath;

// stand-in for BSTSmallArray<NiObjectGroup*, 4>
class NiObjectGroupSmallArray {
public:
    unsigned int m_uiCapacityAndLocal;
    NiObjectGroup* m_apLocal[4];
    unsigned int m_uiSize;
};

template <class T>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class NiStream {
public:
    virtual ~NiStream();

    void LoadCString(char*& pcString);
    void ReadLinkID();
    void SetNumberOfLinkIDs(unsigned int uiLinks);
    NiBinaryStream& Istr() { return *m_pkIstr; }

    BSStreamHeader m_BSStreamHeader;
    NiObjectGroupSmallArray m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiPointer<NiObject> > m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& kStream, T& kValue)
{
    kStream.Istr().BinaryRead(&kValue, sizeof(T));
}

class NiSequence : public NiObject {
public:
    static void CreateFromKFFile(const char* pcFilename, unsigned int uiFileIndex, NiPointer<NiSequence>& spSequence, const char* pcName);

    const char* GetName() const { return m_pcName; }
    void SetName(const char* pcName)
    {
        if (pcName) {
            NiFree(m_pcName);
            m_pcName = 0;
            size_t stLen = strlen(pcName) + 1;
            m_pcName = (char*)NiMalloc(stLen);
            strcpy_s(m_pcName, stLen, pcName);
        }
    }

    char* m_pcName;
};

class NiObjectNET;

class NiTimeController : public NiObject {
public:
    virtual void LoadBinary(NiStream& kStream);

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
    NiPointer<NiTimeController> m_spNext;
};

template <class TKEY, class TVAL>
class NiTPointerMap {
public:
    virtual ~NiTPointerMap();

    unsigned int m_uiHashSize;
    void* m_ppkHashTable;
    unsigned int m_uiCount;
};

template <class TPARENT, class TVAL>
class NiTStringTemplateMap : public TPARENT {
public:
    void SetAt(const char* pcKey, TVAL val);

    bool m_bCopy;
};

class NiKeyframeManager : public NiTimeController {
public:
    virtual void LoadBinary(NiStream& kStream);

    void Add(NiSequence* pkSequence)
    {
        const char* pcKey = pkSequence->GetName();
        m_kSequences.SetAt(pcKey, pkSequence);
    }
    void Add(const char* pcName, const char* pcFilename, unsigned int uiFileIndex)
    {
        NiPointer<NiSequence> spSequence;
        NiSequence::CreateFromKFFile(pcFilename, uiFileIndex, spSequence, pcName);
        if (spSequence) {
            spSequence->SetName(pcName);
            Add(spSequence);
        }
    }

    NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiSequence> >, NiPointer<NiSequence> > m_kSequences;
};

// src: PC_PDB_2019 0x141c3b1f0
void NiKeyframeManager::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    unsigned int uiNumLinkIDs = 0;
    unsigned int uiNumSequences;
    NiStreamLoadBinary(kStream, uiNumSequences);
    while (uiNumSequences--) {
        bool bExternal;
        NiStreamLoadBinary(kStream, bExternal);
        if (bExternal) {
            char* pcName = 0;
            kStream.LoadCString(pcName);
            char* pcFilename = 0;
            kStream.LoadCString(pcFilename);
            unsigned int uiFileIndex;
            NiStreamLoadBinary(kStream, uiFileIndex);
            Add(pcName, pcFilename, uiFileIndex);
            NiFree(pcName);
            NiFree(pcFilename);
        } else {
            kStream.ReadLinkID();
            uiNumLinkIDs++;
        }
    }
    kStream.SetNumberOfLinkIDs(uiNumLinkIDs);
}
}   // namespace f4m_141c3b1f0

// @f4 0x141c3b450
namespace f4m_141c3b450 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiKeyframeManager : public NiObject {
public:
    // NiKeyframeManager::NiKeyframeManager  // src: modding community (Buffout 4 PDB)
    NiKeyframeManager* FUN_141c3b4e0();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiKeyframeManager::CreateObject()
{
    MemoryContextScope context(116);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x70, 0, false);  // sizeof(NiKeyframeManager)
    if (memory) {
        return static_cast<NiKeyframeManager*>(memory)->FUN_141c3b4e0();
    }
    return 0;
}
}   // namespace f4m_141c3b450

// @f4 0x141c3b5a0
namespace f4m_141c3b5a0 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject);
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Private stand-ins with the members this function uses.
// src: PDB 1.10.155 (class names, member names, layouts)
class NiKeyframeManager;

class NiSequence : public NiObject
{
public:
    // src: PC_PDB_2019 0x141c45150
    static void CreateFromKFFile(const char* pcFilename, unsigned int uiIndex, NiPointer<NiSequence>& spSequence,
                                 const char* pcName);
    const char* GetName() const { return m_pcName; }

protected:
    // src: PC_PDB_2019 0x141c3bf80
    void SetName(const char* pcName);

public:
    char* m_pcName;

    friend class NiKeyframeManager;
};

template <class TKEY, class TVAL>
class NiTPointerMap
{
};

template <class TPARENT, class TVAL>
class NiTStringTemplateMap
{
public:
    // src: PC_PDB_2019 0x141c3be70
    void SetAt(const char* pcKey, TVAL val);
};

template <class TVAL>
class NiTStringPointerMap : public NiTStringTemplateMap<NiTPointerMap<const char*, TVAL>, TVAL>
{
};

class NiKeyframeManager
{
protected:
    bool Add(const char* pcSequenceFile, const char* pcSequenceName, unsigned int uiIndex);

public:
    uint8_t unknown000[0x48];
    NiTStringPointerMap<NiPointer<NiSequence> > m_kMap;
};

// src: PC_PDB_2019 0x141c3b5a0
bool NiKeyframeManager::Add(const char* pcSequenceFile, const char* pcSequenceName, unsigned int uiIndex)
{
    NiPointer<NiSequence> spSequence;
    NiSequence::CreateFromKFFile(pcSequenceFile, uiIndex, spSequence, pcSequenceName);
    if (!spSequence)
    {
        return false;
    }
    if (pcSequenceName)
    {
        spSequence->SetName(pcSequenceName);
    }
    const char* pcName = spSequence->GetName();
    m_kMap.SetAt(pcName, spSequence);
    return true;
}
}   // namespace f4m_141c3b5a0

// @f4 0x141c3be70
namespace f4m_141c3be70 {
// src: Gamebryo (NiPointer: an intrusive smart pointer)
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pObject = arPointer.m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: Gamebryo (NiSequence)
class NiSequence : public NiRefObject
{
};

// src: Gamebryo (NiTMapItem)
template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

// src: PC_PDB_2019 (BSPointerAllocator: the item allocator of the pointer maps, its count first)
class BSPointerAllocator
{
public:
    void* Allocate();

    unsigned int m_uiCount;
};

// src: Gamebryo (NiTPointerMap: hashing, key comparison and value setting are virtual)
template <class TKEY, class TVAL>
class NiTPointerMap
{
public:
    virtual ~NiTPointerMap();
    virtual unsigned int KeyToHashCode(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;
    virtual void SetValue(NiTMapItem<TKEY, TVAL>* pkItem, TKEY key, TVAL val);

    unsigned int m_uiHashSize;                      // 0x08
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;        // 0x10
    BSPointerAllocator m_kAllocator;                // 0x18
};

// src: Gamebryo (NiTStringTemplateMap: string keys, copied by the map or not)
template <class TPARENT, class TVAL>
class NiTStringTemplateMap : public TPARENT
{
public:
    void SetAt(const char* pcKey, TVAL val);

    bool m_bCopy;                                   // 0x20
};

// Sets the value of a key, adding the key at the front of its bucket when it is new.
// src: PC_PDB_2019 0x141c3be70
template <class TPARENT, class TVAL>
void NiTStringTemplateMap<TPARENT, TVAL>::SetAt(const char* pcKey, TVAL val)
{
    const unsigned int uiIndex = KeyToHashCode(pcKey);
    NiTMapItem<const char*, TVAL>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(pcKey, pkItem->m_key))
        {
            if (!m_bCopy)
                pkItem->m_key = pcKey;
            pkItem->m_val = val;
            return;
        }
        pkItem = pkItem->m_pkNext;
    }

    pkItem = static_cast<NiTMapItem<const char*, TVAL>*>(m_kAllocator.Allocate());
    SetValue(pkItem, pcKey, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    m_kAllocator.m_uiCount++;
}

template void NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiSequence> >, NiPointer<NiSequence> >::SetAt(
    const char* pcKey, NiPointer<NiSequence> val);
}   // namespace f4m_141c3be70
