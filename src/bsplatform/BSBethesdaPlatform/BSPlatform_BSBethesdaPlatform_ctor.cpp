#include "f4_common.h"
#include "MemoryManager.h"
#include <map>
#include <utility>
#include <windows.h>
#include <new>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStaticStringT.h"

// src: PC_PDB_2019 0x1400030d0 (the engine's global allocation over its memory manager)
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110 (the engine's global release over its memory manager)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x142571f40 (function name)
// src: PDB 1.10.155 (class, member, method, enumeration and layout names of the stand-in types; template parameter names are ours)

// src: PDB 1.10.155 (struct _RTL_CRITICAL_SECTION is the Windows type)

// src: PDB 1.10.155 (class BSCriticalSection: the member, the constructor, the destructor, Lock and Unlock, the size, 0x28)
class BSCriticalSection
{
public:
    BSCriticalSection(bool) { InitializeCriticalSection(&CriticalSection); }
    ~BSCriticalSection();

    void Lock(const char* = 0) { EnterCriticalSection(&CriticalSection); }
    void Unlock() { LeaveCriticalSection(&CriticalSection); }

    _RTL_CRITICAL_SECTION CriticalSection;
};

// src: PDB 1.10.155 (class template DynamicMemoryManagementPol over its character type and length)
template <class TChar, int IMaxLen>
class DynamicMemoryManagementPol
{
};


// src: PDB 1.10.155 (class template BSStringT: the policy base, the members, Init, the constructors, the destructor, Set)
template <class TChar, int IMaxLen, template <class, int> class TMgmt>
class BSStringT : private TMgmt<TChar, IMaxLen>
{
public:
    BSStringT() { Init(); }
    BSStringT(const TChar* apString) { Init(); Set(apString, 0); }
    ~BSStringT();

    void Init()
    {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
    }

    bool Set(const TChar* apString, unsigned __int64 auiLength);

    TChar* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};


namespace bnet
{
// src: PDB 1.10.155 (enumeration bnet::BNetError: the enumerator the code initializes from)
enum BNetError : unsigned __int64
{
    Success = 0
};

template <class T> class UniquePtr;
class BaseCallback;

namespace _impl
{
// src: PDB 1.10.155 (class template bnet::_impl::StdAllocator over std::allocator)
template <class T>
class StdAllocator : public std::allocator<T>
{
};

namespace _detail
{
// src: PDB 1.10.155 (class template bnet::_impl::_detail::FixedString: the nested FakeVector, the members, the default constructor)
template <class ZElem, size_t ZBufferSize, int B1, int B2, class Alloc>
class FixedString
{
public:
    struct FakeVector
    {
        unsigned char unknown000[0x8];
    };

    FixedString() : m_length(0) { m_buffer[0] = 0; }

    FakeVector m_dynamicBuffer;
    unsigned __int64 m_length;
    ZElem m_buffer[ZBufferSize];
};
}

// src: PDB 1.10.155 (class template bnet::_impl::FixedString over its detail base)
template <size_t ZBufferSize, int B1, int B2, class Alloc>
class FixedString : public _detail::FixedString<char, ZBufferSize, B1, B2, Alloc>
{
};
}

// src: PDB 1.10.155 (class bnet::HttpResponseInfo: the members and the default constructor)
class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char> > m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char> > m_additionalInformation;
};

// src: PDB 1.10.155 (class bnet::BaseCallback: the virtual destructor, Call, BaseClone and GetError)
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;
    virtual BNetError GetError() const;
};

// src: PDB 1.10.155 (class template bnet::Callback: the base, the members, the default constructor, the virtual destructor, BaseClone, GetError, Clone and MakePtr)
template <class ZData, class ZStatus>
class Callback : public BaseCallback
{
public:
    Callback() : m_operationId(-1), m_dataSet(false), m_error(Success) {}
    virtual ~Callback();
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual ZData GetError() const;
    virtual UniquePtr<Callback<ZData, ZStatus> > Clone() const = 0;
    virtual UniquePtr<Callback<ZData, ZStatus> > MakePtr();

    unsigned __int64 m_operationId;
    bool m_dataSet;
    ZData m_data;
    ZData m_error;
    ZStatus m_status;
};
}

namespace BSPlatform
{
class BSBethesdaPlatform;
class BSTerminatedCallback;
class BSAsyncRequestBase;

// src: PDB 1.10.155 (enumeration BSPlatform::BSBizIntEventManager::TrackedMenuType)
class BSBizIntEventManager
{
public:
    enum TrackedMenuType : unsigned int
    {
        Unknown = 0
    };

    BSBizIntEventManager() : eMenuTypeOn(Unknown), bDidInitialDauEvent(false) {}
    ~BSBizIntEventManager();

    BSStaticStringT<40> sSessionUuid;
    BSStaticStringT<40> sPersistentUuid;
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountId;
    TrackedMenuType eMenuTypeOn;
    bool bDidInitialDauEvent;
};

// src: PDB 1.10.155 (class BSPlatform::BSBNetEnvironment: the members, the constructor and the destructor, the size, 0x70)
class BSBNetEnvironment
{
public:
    BSBNetEnvironment();
    ~BSBNetEnvironment();

    int eEnvironment;
    unsigned int unknown004;
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    unsigned char unknown045[3];
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    unsigned char unknown04e[2];
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;
};

class BSBNetAccountManager;
class BSModsManager;
class BSCreationClubManager;
class BSCoreServicesManager;

// src: PDB 1.10.155 (class BSPlatform::BSTerminatedCallback: the base, the constructor, Clone, Call, the member, the destructor, the size, 0x458)
class BSTerminatedCallback : public bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>
{
public:
    BSTerminatedCallback(BSBethesdaPlatform* apBethesdaPlatform) : pBethesdaPlatform(apBethesdaPlatform) {}
    virtual ~BSTerminatedCallback();
    virtual bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> > Clone() const;
    virtual void Call();

    BSBethesdaPlatform* pBethesdaPlatform;
};
}

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer: the default constructor, the size, 0x1)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    unsigned char unknown000[0x1];
};

// src: PDB 1.10.155 (struct template BSTSDMTraits: the object and operations types)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: the traits base, the operations base)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    BSTSingletonSDMBase() { QInstancePtr() = static_cast<ObjectType*>(static_cast<TTraits::OperationsType*>(this)); }
    ~BSTSingletonSDMBase();

    static ObjectType*& QInstancePtr();
};

namespace BSPlatform
{
// the function-local static pinstance of BSTSingletonSDMBase<...>::QInstancePtr (src: PDB 1.10.155); the shared map names no symbol there
extern BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
}

// src: PDB 1.10.155 (the explicit specialization of QInstancePtr for this instance: its function-local static pinstance is read through the placeholder above)
template <>
inline BSPlatform::BSBethesdaPlatform*& BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform> > >::QInstancePtr()
{
    return BSPlatform::BSTSingletonSDMBase_pinstanceS_BSPlatform;
}

// src: PDB 1.10.155 (struct template BSTSingletonSDM over its base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
protected:
    ~BSTSingletonSDM();
};

namespace BSPlatform
{
// src: PDB 1.10.155 (class BSPlatform::BSBethesdaPlatform: the base, the members, the constructor, the virtual destructor, the size, 0x188)
class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSBethesdaPlatform();
    virtual ~BSBethesdaPlatform();

    bool bEnablePlatform; // 09
    bool bInitialized;    // 0a
    bool bEditor;         // 0b
    unsigned char unknown00c[0x4];
    BSBNetEnvironment Environment; // 10
    BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;  // 80
    BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode; // 90
    BSBNetAccountManager* pAccountManager;                         // a0
    BSModsManager* pModsManager;                                   // a8
    BSCreationClubManager* pCreationClubManager;                   // b0
    BSCoreServicesManager* pCoreServicesManager;                   // b8
    BSBizIntEventManager BizIntEventManager;                       // c0
    std::map<unsigned __int64, BSAsyncRequestBase*, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, BSAsyncRequestBase*> > > AsyncRequests; // 148
    BSCriticalSection AsyncRequestsCS; // 158
    BSTerminatedCallback* pTerminatedCallback; // 180
};
}

// src: PC_PDB_2019 0x142571f40
BSPlatform::BSBethesdaPlatform::BSBethesdaPlatform()
    : bEnablePlatform(false), bInitialized(false), bEditor(false), sCountryCode(""), sLanguageCode(""),
      pAccountManager(0), pModsManager(0), pCreationClubManager(0), pCoreServicesManager(0), AsyncRequestsCS(false),
      pTerminatedCallback(0)
{
    pTerminatedCallback = new BSTerminatedCallback(this);
}
