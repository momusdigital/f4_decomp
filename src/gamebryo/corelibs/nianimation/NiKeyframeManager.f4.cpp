// Functions of gamebryo/corelibs/nianimation/NiKeyframeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include "shared/NiTMapItem.h"
#include "BSFixedString.h"
#include "shared/BSStreamHeader.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "types/NiObjectGroup.h"
#include "types/NiSearchPath.h"
#include "types/NiSequence.h"

// @f4 0x141c3b1f0  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:70
namespace ns_NiKeyframeManager_LoadBinary {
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
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes);

    void BinaryRead(void* pvBuffer, unsigned int uiBytes) { m_uiAbsoluteCurrentPos += DoRead(pvBuffer, uiBytes); }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};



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
        bool bSaveURL;
        NiStreamLoadBinary(kStream, bSaveURL);
        if (bSaveURL) {
            char* pcName = 0;
            kStream.LoadCString(pcName);
            char* pcFileName = 0;
            kStream.LoadCString(pcFileName);
            unsigned int uiFileNum;
            NiStreamLoadBinary(kStream, uiFileNum);
            Add(pcName, pcFileName, uiFileNum);
            NiFree(pcName);
            NiFree(pcFileName);
        } else {
            kStream.ReadLinkID();
            uiNumLinkIDs++;
        }
    }
    kStream.SetNumberOfLinkIDs(uiNumLinkIDs);
}
}   // namespace ns_NiKeyframeManager_LoadBinary

// @f4 0x141c3b450  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:67
namespace ns_NiKeyframeManager_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiKeyframeManager : public NiObject {
public:
    // NiKeyframeManager::NiKeyframeManager  // src: modding community (Buffout 4 PDB)
    NiKeyframeManager* NiKeyframeManager_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiKeyframeManager::CreateObject()
{
    MemoryContextScope context(116);
    void* memory = GetMemoryManager().Allocate(0x70, 0, false);  // sizeof(NiKeyframeManager)
    if (memory) {
        return static_cast<NiKeyframeManager*>(memory)->NiKeyframeManager_ctor();
    }
    return 0;
}
}   // namespace ns_NiKeyframeManager_CreateObject

// @f4 0x141c3b5a0  gamebryo/corelibs/nianimation/NiKeyframeManager.cpp:39
namespace ns_NiKeyframeManager_Add_char {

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
}   // namespace ns_NiKeyframeManager_Add_char

// @f4 0x141c3be70  gamebryo/corelibs/nimain/nitstringmap.inl:145
namespace ns_NiTStringTemplateMap_SetAt_NiPointer {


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
}   // namespace ns_NiTStringTemplateMap_SetAt_NiPointer

// @f4 0x141c3c050  gamebryo/corelibs/nimain/nitstringmap.inl:88
namespace ns_NiTStringTemplateMap_SetValue_NiPointer {
// NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiSequence>>, NiPointer<NiSequence>>::SetValue
// src: PC_PDB_2019 0x141c3c050
// src: New Vegas twin NiTStringTemplateMap::SetValue (fnv_decomp staging/blk_00e80000_o2.cpp), CC0

void* NiMalloc(size_t stSizeInBytes);



template <class T>
class NiTPointerAllocator
{
};

template <class TheAllocator, class TKEY, class TVAL>
class NiTMapBase
{
public:
	class AntiBloatAllocator : public TheAllocator
	{
	public:
		unsigned int m_uiCount;
	};

	virtual ~NiTMapBase();

protected:
	virtual unsigned int KeyToHashIndex(TKEY key) const;
	virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;
	virtual void SetValue(NiTMapItem<TKEY, TVAL>* pkItem, TKEY key, TVAL val);
	virtual void ClearValue(NiTMapItem<TKEY, TVAL>* pkItem);
	virtual NiTMapItem<TKEY, TVAL>* NewItem() = 0;
	virtual void DeleteItem(NiTMapItem<TKEY, TVAL>* pkItem) = 0;

	unsigned int m_uiHashSize;
	NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
	AntiBloatAllocator m_kAllocator;
};

template <class TKEY, class TVAL>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, TKEY, TVAL>
{
};

template <class TPARENT, class TVAL>
class NiTStringTemplateMap : public TPARENT
{
protected:
	virtual void SetValue(NiTMapItem<const char*, TVAL>* pkItem, const char* pcKey, TVAL val);

	bool m_bCopy;
};

template <class TPARENT, class TVAL>
void NiTStringTemplateMap<TPARENT, TVAL>::SetValue(NiTMapItem<const char*, TVAL>* pkItem, const char* pcKey, TVAL val)
{
	if (m_bCopy)
	{
		size_t stLen = strlen(pcKey) + 1;
		pkItem->m_key = (char*)NiMalloc(stLen);
		strcpy_s((char*)pkItem->m_key, stLen, pcKey);
	}
	else
	{
		pkItem->m_key = pcKey;
	}
	pkItem->m_val = val;
}

template void NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiSequence> >, NiPointer<NiSequence> >::SetValue(NiTMapItem<const char*, NiPointer<NiSequence> >*, const char*, NiPointer<NiSequence>);
}   // namespace ns_NiTStringTemplateMap_SetValue_NiPointer
