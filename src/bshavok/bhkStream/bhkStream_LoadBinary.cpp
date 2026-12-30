// src: PC_PDB_2019 0x141dbaa10
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/NiTLargeObjectArray.h"
#include "shared/NiTNewInterface.h"
#include "shared/NiTLargeArray.h"
#include "shared/NiTMallocInterface.h"
#include "shared/NiTMapItem.h"
#include "shared/BSStreamHeader.h"
#include "shared/NiBinaryStream.h"
#include "NiObject.h"
#include "shared/hkTypeInfo.h"
#include "types/BSPointerAllocator.h"
#include "types/NiObjectGroup.h"
#include "types/NiSearchPath.h"
#include "types/hkClass.h"
#include "types/hkClassEnum.h"
#include "types/hkCustomAttributes.h"
#include "types/hkRootLevelContainer.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkResource.h"

template<class T0, int V1> class BSTSmallArray;
template<class T0> class NiTLargePrimitiveArray;
template<class T0, class T1> class NiTPointerMap;
template<class T0> class NiTPointerAllocator;
template<class T0, class T1, class T2> class NiTMapBase;
class NiStream;
class hkObjectResource;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;


template<> class BSTSmallArrayHeapAllocator<32>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x28];
};

template<> class BSTSmallArray<NiObjectGroup*, 4> : public BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32> >
{
public:
};

template<> class NiPointer<NiObject>
{
public:
    NiObject* m_pObject;
};

template<> class NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >
{
public:
    virtual ~NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >();
    BSFixedString* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<> class NiTNewInterface<BSFixedString>
{
public:
};

template<> class NiTLargeObjectArray<BSFixedString> : public NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >
{
public:
};

template<> class NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > >
{
public:
    virtual ~NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > >();
    NiPointer<NiObject>* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<> class NiTNewInterface<NiPointer<NiObject> >
{
public:
};

template<> class NiTLargeObjectArray<NiPointer<NiObject> > : public NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > >
{
public:
};

template<> class NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int> >
{
public:
    virtual ~NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int> >();
    unsigned int* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<> class NiTMallocInterface<unsigned int>
{
public:
};

template<> class NiTLargePrimitiveArray<unsigned int> : public NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int> >
{
public:
};


template<> class NiTPointerAllocator<unsigned __int64> : public BSPointerAllocator
{
public:
};

template<> class NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const*, unsigned int>
{
public:
    struct AntiBloatAllocator : public NiTPointerAllocator<unsigned __int64>
    {
        unsigned int m_uiCount;
    };
    virtual ~NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const*, unsigned int>();
    unsigned int m_uiHashSize;
    NiTMapItem<NiObject const*, unsigned int>** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

template<> class NiTPointerMap<NiObject const*, unsigned int> : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const*, unsigned int>
{
public:
};


class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* pkIstr);
    virtual bool Load(char* apcBuffer, unsigned __int64 auiBufferSize);
    virtual bool Load(char const* pcFileName);
    virtual bool Save(NiBinaryStream* pkOstr);
    virtual bool Save(char*& apcBuffer, unsigned __int64& auiBufferSize);
    virtual bool Save(char const* pcFileName);
    virtual bool RegisterFixedString(BSFixedString const& kString);
    virtual bool RegisterSaveObject(NiObject* pkObject);
    virtual void ChangeObject(NiObject* pkNewObject);
    virtual unsigned int GetLinkIDFromObject(NiObject const* pkObject) const;
    virtual void SaveLinkID(NiObject const* pkObject);
protected:
    virtual bool LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();
    virtual bool SaveStream();
    virtual void RegisterObjects();
    virtual void LoadTopLevelObjects();
    virtual void SaveTopLevelObjects();
    virtual bool LoadObject();
    virtual unsigned __int64 PreSaveObjectSizeTable();
    virtual bool SaveObjectSizeTable(unsigned __int64 auiStartOffset);
    virtual bool LoadObjectSizeTable();
public:
    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned int m_uiLinkIndex;
    unsigned int m_uiLinkBlockIndex;
    NiTPointerMap<NiObject const*, unsigned int> m_kRegisterMap;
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

// src: hk2014_1_0_r1 Common/Base/Container/LocalArray/hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
public:
    __forceinline T* begin() { return m_data.val(); }
protected:
    __forceinline hkFixedArray() {}
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int capacity, const char* what = 0)
    {
        this->m_data = hkAllocateStack<T>(capacity, what);
        this->m_size = capacity;
    }
    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack(this->m_data.val(), this->m_size.val());
    }
};


// src: hk2014_1_0_r1 Common/Serialize/Resource/hkObjectResource.h
class hkObjectResource : public hkResource
{
public:
    virtual ~hkObjectResource();
    template<typename T> T* stealContents();
    virtual void* stealContentsPointer(const char* typeName, const hkTypeInfoRegistry* typeRegistry);
};

// src: hk2014_1_0_r1 Common/Serialize/Util/hkSerializeUtil.h
namespace hkSerializeUtil
{
    struct ErrorDetails
    {
        ErrorDetails() : id(ERRORID_NONE) {}
        enum ErrorID
        {
            ERRORID_NONE,
            ERRORID_READ_FAILED,
            ERRORID_UNSUPPORTED_FORMAT,
            ERRORID_PACKFILE_PLATFORM,
            ERRORID_VERSIONING_FAILED,
            ERRORID_NONHEAP_OBJECT,
            ERRORID_LOAD_FAILED,
            ERRORID_DEPRECATED_NOT_INITIALIZED,
            ERRORID_MAX_ID
        };
        hkEnum<ErrorID, int> id;
        hkStringPtr defaultMessage;
    };

    enum LoadOptionBits
    {
        LOAD_DEFAULT = 0x00,
        LOAD_FAIL_IF_VERSIONING = 0x01,
        LOAD_FORCED = 0x02
    };

    struct LoadOptions : public hkFlags<LoadOptionBits, int>
    {
        LoadOptions(LoadOptionBits b = LOAD_DEFAULT)
            : hkFlags<LoadOptionBits, int>(b), m_classNameReg(0), m_typeInfoReg(0) {}
        const hkClassNameRegistry* m_classNameReg;
        const hkTypeInfoRegistry* m_typeInfoReg;
    };

    hkObjectResource* loadOnHeap(const void* buf, int buflen, ErrorDetails* errorOut = 0, LoadOptions options = LOAD_DEFAULT);
}

extern __declspec(thread) int etMemContextS;

struct AllocationTagScope
{
    int previous;
    AllocationTagScope(int tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

namespace bhkStream
{
    unsigned int LoadBinary(NiStream& arStream, hkRootLevelContainer*& arpRootContainer)
    {
        AllocationTagScope tagScope(0x32);
        unsigned int uisizeOfPackfile = 0;
        arStream.m_pkIstr->Read(&uisizeOfPackfile, 4);
        unsigned int uiResult;
        if (uisizeOfPackfile != 0)
        {
            hkLocalBuffer<char> buf(uisizeOfPackfile);
            arStream.m_pkIstr->Read(buf.begin(), uisizeOfPackfile);
            hkSerializeUtil::ErrorDetails err;
            hkRefPtr<hkObjectResource> res;
            res.setAndDontIncrementRefCount(hkSerializeUtil::loadOnHeap(buf.begin(), uisizeOfPackfile, &err));
            if (res)
            {
                arpRootContainer = res->stealContents<hkRootLevelContainer>();
            }
            uiResult = uisizeOfPackfile + 4;
        }
        else
        {
            uiResult = 4;
        }
        return uiResult;
    }
}
