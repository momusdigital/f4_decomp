// Functions of bsmain/BSStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/NiTNewInterface.h"
#include "shared/NiTMapItem.h"
#include "NiAVObject.h"
#include "shared/NiBinaryStream.h"
#include "NiObjectNET.h"
#include "shared/BSStreamHeader.h"
#include "types/NiObjectGroup.h"
#include "types/NiSearchPath.h"

// @f4 0x141cdff60  bsmain/BSStream.cpp:325
namespace ns_BSStream_RegisterSaveObject {
// src: PC_PDB_2019 0x141cdff60

struct NiRTTI
{
    const char* pcName;
    const NiRTTI* pkBaseRTTI;
};

extern "C" NiRTTI NiObjectNET_ms_RTTI;   // NiObjectNET RTTI


class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    bool IsKindOf(const NiRTTI& arRTTI) const
    {
        for (const NiRTTI* p = GetRTTI(); p; p = p->pkBaseRTTI) {
            if (p == &arRTTI)
                return true;
        }
        return false;
    }
};

inline bool NiIsKindOf(const NiRTTI* apRTTI, const NiObject* apObject)
{
    return apObject && apObject->IsKindOf(*apRTTI);
}

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // +10
};


class BSStream;

class BSReference : public NiObject
{
protected:
    friend class BSStream;
    BSReference(const char* apName);
    char pad10[0x18 - 0x10];
};

class BSNodeReferences : public NiObject
{
protected:
    friend class BSStream;
    bool AddParentRef(BSStream& arStream, NiObject* apObject);
};


template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();
    void SetSize(unsigned int uiMaxSize);
    unsigned int GetSize() const { return m_uiSize; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiSize) {
            m_uiSize = uiIndex + 1;
            if (element != T(0))
                m_uiESize++;
        }
        else {
            if (element != T(0)) {
                if (m_pBase[uiIndex] == T(0))
                    m_uiESize++;
            }
            else {
                if (m_pBase[uiIndex] != T(0))
                    m_uiESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
    unsigned int SetAtGrow(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiMaxSize)
            SetSize(uiIndex + m_uiGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }
    unsigned int Add(const T& element) { return SetAtGrow(m_uiSize, element); }

    T* m_pBase;               // +08
    unsigned int m_uiMaxSize; // +10
    unsigned int m_uiSize;    // +14
    unsigned int m_uiESize;   // +18
    unsigned int m_uiGrowBy;  // +1C
};

template <class T>
class NiTPointerAllocator;


template <class TAlloc, class TKEY, class TVAL>
class NiTMapBase
{
public:
    typedef NiTMapItem<TKEY, TVAL> Item;
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const
    {
        unsigned int uiIndex = KeyToHashIndex(key);
        Item* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem) {
            if (IsKeysEqual(key, pkItem->m_key)) {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }
    void SetAt(TKEY key, TVAL val);

    unsigned int m_uiHashSize;   // +08
    Item** m_ppkHashTable;       // +10
    unsigned int m_uiCount;      // +18
};

class NiStream
{
public:
    virtual ~NiStream();
    virtual bool RegisterSaveObject(NiObject* apObject);

    char pad008[0x318 - 0x8];
    NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > > m_kObjects;   // +318
    char pad338[0x3b0 - 0x338];
    NiTMapBase<NiTPointerAllocator<unsigned __int64>, const NiObject*, unsigned int> m_kRegisterMap;   // +3B0
};

class BSStream : public NiStream
{
public:
    virtual bool RegisterSaveObject(NiObject* apObject);
    NiObjectNET* GetObjectReference(const char* apName);

    char pad3d0[0x6f8 - 0x3d0];
    void* pObjectRefMap;                         // +6F8
    NiPointer<BSNodeReferences> spNodeReferences; // +700
};

bool BSStream::RegisterSaveObject(NiObject* apObject)
{
    if (pObjectRefMap) {
        NiObject* pSaveObject = apObject;
        unsigned int uiLinkID;
        if (m_kRegisterMap.GetAt(apObject, uiLinkID))
            return false;

        NiPointer<BSReference> spReference;
        NiObjectNET* pObjectNET = apObject ? (apObject->IsKindOf(NiObjectNET_ms_RTTI) ? static_cast<NiObjectNET*>(apObject) : 0) : 0;
        if (pObjectNET && GetObjectReference(pObjectNET->m_kName.QString())) {
            spReference = new BSReference(pObjectNET->m_kName.QString());
            pSaveObject = spReference;
        }
        else {
            spNodeReferences->AddParentRef(*this, apObject);
        }
        m_kRegisterMap.SetAt(apObject, m_kObjects.GetSize());
        m_kObjects.Add(NiPointer<NiObject>(pSaveObject));
        return true;
    }
    return NiStream::RegisterSaveObject(apObject);
}
}   // namespace ns_BSStream_RegisterSaveObject

// @f4 0x141ce0980  bsmain/BSStream.cpp:375
namespace ns_BSStream_SaveStream {


class NiObject : public NiRefObject
{
protected:
    NiObject();
};

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    NiTArray(uint16_t ausInitialSize = 0, uint16_t ausGrowBy = 1)
    {
        m_usMaxSize = ausInitialSize;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = ausGrowBy;
        m_pBase = 0;
    }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T>
{
public:
    virtual ~NiTPrimitiveArray();

    NiTPrimitiveArray(uint16_t ausInitialSize = 0, uint16_t ausGrowBy = 1)
        : NiTArray<T>(ausInitialSize, ausGrowBy)
    {
    }
};

class BSNodeReferences : public NiObject
{
public:
    virtual ~BSNodeReferences();

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    BSNodeReferences() : RefNodeA(0, 1) {}

    NiTPrimitiveArray<NiAVObject*> RefNodeA;
};


template <class T, unsigned int N>
class BSTSmallArray
{
public:
    uint32_t capacity;
    union
    {
        T* pData;
        T local[N];
    };
    uint32_t size;
};

template <class T>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

template <class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
    uint32_t m_uiCount;
};

class NiStream
{
public:
    virtual ~NiStream();
    void InsertObject(NiObject* apkObject);

protected:
    virtual bool SaveStream();

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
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
    NiBinaryStream* m_pkOstr;
    unsigned int m_uiLinkIndex;
    unsigned int m_uiLinkBlockIndex;
    NiTMapBase<const NiObject*, unsigned int> m_kRegisterMap;
    unsigned short m_usNiAVObjectFlags;
    unsigned short m_usNiTimeControllerFlags;
    unsigned short m_usNiPropertyFlags;
    unsigned short StreamFlags;
    unsigned int m_uiLoad;
    unsigned int m_uiLink;
    unsigned int m_uiPostLink;
    char m_acLastLoadedRTTI[260];
    unsigned int m_uiLastError;
    char m_acLastErrorMessage[260];
    char m_acFilePath[260];
};

class BSStream : public NiStream
{
protected:
    virtual bool SaveStream();

    void* pObjectRefMap;
    NiPointer<BSNodeReferences> spNodeReferences;
};

// src: PC_PDB_2019 0x141ce0980
bool BSStream::SaveStream()
{
    if (pObjectRefMap)
    {
        spNodeReferences = new BSNodeReferences();
        InsertObject(spNodeReferences);
    }

    bool bResult = NiStream::SaveStream();
    if (spNodeReferences)
    {
        spNodeReferences = 0;
    }
    return bResult;
}
}   // namespace ns_BSStream_SaveStream
