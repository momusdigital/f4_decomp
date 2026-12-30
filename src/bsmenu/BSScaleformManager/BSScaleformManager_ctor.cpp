#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTEventSink.h"
#include "types/BSFixedStringWCS.h"

// src: PC_PDB_2019 0x142110430 (function name and the locals translationFile, spfileOpenerBase and parser)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types)

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class BSScaleformManager;
namespace
{
    class BSScaleformAllocatorPaged;
}

// Function-local statics the shared map does not name (src: PDB 1.10.155 for their names)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;   // QInstancePtr's pinstanceS, BSScaleformManager's singleton
extern BSScaleformAllocatorPaged* BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged;   // QInstancePtr's pinstanceS, BSScaleformAllocatorPaged's singleton
extern char BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer[];                // QBuffer's cBuffer, BSScaleformAllocatorPaged's singleton storage
extern unsigned char BSTScatterTableKernel_deadbeef_BSFixedStringWCS[];       // BSTScatterTableKernel<...>::QTerminatorAddr's deadbeef

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer: the singleton's static storage, QBuffer and Create)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static void* QBuffer() { return BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer; }   // BSScaleformAllocatorPaged's cBuffer (no map name)
    static T* Create() { return new (QBuffer()) T; }
};

// src: PDB 1.10.155 (struct template BSTSDMTraits: the singleton's type and its storage operations; both typedef names
// are ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base, its private storage-operations base, the
// constructor and QInstance). QInstancePtr's function-local static pinstanceS has no map name for either instance this
// text uses: each member below reads the one instance's static through its address (the human form's failed test is
// kept).
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    // BSScaleformManager's pinstanceS
    BSTSingletonSDMBase() { BSTSingletonSDMBase_pinstanceS_BSScaleformManager = static_cast<ObjectType*>(this); }

    // BSScaleformAllocatorPaged's pinstanceS: the instance is created when the pointer is empty
    static void InitSDM()
    {
        if (!BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged)
            BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged = TTraits::OperationsType::Create();
    }

    // BSScaleformAllocatorPaged's pinstanceS: the instance is only read
    static ObjectType& QInstance() { return *BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged; }
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
    template <class TOwner>
    struct ListNode
    {
        unsigned char unknown000[0x10];
    };

    // src: PDB 1.10.155 (class MemoryHeap: base, its slots up to Free, HeapDesc with its constructor and the root heap's
    // description)
    class MemoryHeap : public ListNode<MemoryHeap>
    {
    public:
        struct HeapDesc
        {
            HeapDesc(unsigned int auiFlags = 0, unsigned __int64 auiMinAlign = 16, unsigned __int64 auiGranularity = 0x2000,
                     unsigned __int64 auiReserve = 0x2000, unsigned __int64 auiThreshold = ~0ui64, unsigned __int64 auiLimit = 0,
                     unsigned __int64 auiHeapId = 0, unsigned __int64 auiArena = 0)
                : Flags(auiFlags), MinAlign(auiMinAlign), Granularity(auiGranularity), Reserve(auiReserve),
                  Threshold(auiThreshold), Limit(auiLimit), HeapId(auiHeapId), Arena(auiArena)
            {
            }

            unsigned int Flags;
            unsigned __int64 MinAlign;
            unsigned __int64 Granularity;
            unsigned __int64 Reserve;
            unsigned __int64 Threshold;
            unsigned __int64 Limit;
            unsigned __int64 HeapId;
            unsigned __int64 Arena;
        };

        // the root heap: 16-byte alignment, 16 KB granularity and reserve, a 256 KB threshold, no limit, the global
        // heap's id 1
        struct RootHeapDesc : public HeapDesc
        {
            RootHeapDesc() : HeapDesc(0, 16, 0x4000, 0x4000, 0x40000, 0, 1) {}
        };

        struct LimitHandler;

    protected:
        virtual ~MemoryHeap();

    public:
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo* = 0) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo* = 0) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

    // src: PDB 1.10.155 (Alloc and Free in the global heap)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 auiSize) { return Scaleform_Memory_pGlobalHeap->Alloc(auiSize); }
        static void Free(void* apBlock) { Scaleform_Memory_pGlobalHeap->Free(apBlock); }
    };

    // src: PDB 1.10.155 (class SysAllocBase: the system allocator interface)
    class SysAllocBase
    {
    protected:
        virtual ~SysAllocBase();
    };

    // src: PDB 1.10.155 (class SysAllocPaged: base)
    class SysAllocPaged : public SysAllocBase
    {
    };

    // src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor; the constructor starts at
    // one and is force-inlined because the library marks it so)
    class RefCountImplCore
    {
    public:
        __forceinline RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base, the new and delete operators in the global heap)
    template <class TParent, int STAT>
    class RefCountBaseStatImpl : public TParent
    {
    public:
        static void* operator new(size_t auiSize) { return Memory::Alloc(auiSize); }
        static void operator delete(void* apBlock) { Memory::Free(apBlock); }
    };

    // src: PDB 1.10.155 (class template, bases)
    template <class TCounted, int STAT>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, STAT>
    {
    };

    // src: PDB 1.10.155 (class RefCountNTSImplCore: the count and the virtual destructor)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountNTSImpl: base, Release out of line)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void Release() const;
    };

    // src: PDB 1.10.155 (class template RefCountBaseNTS: bases)
    template <class TCounted, int STAT>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, STAT>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the member, the constructors, the destructor and the conversion); the
    // library declares these members forced inline
    template <class TObject>
    class Ptr
    {
    public:
        __forceinline Ptr() : pObject(0) {}
        __forceinline Ptr(TObject& arObject) : pObject(&arObject) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        __forceinline TObject* operator->() const { return pObject; }
        __forceinline operator TObject*() const { return pObject; }

    protected:
        TObject* pObject;
    };

    class LogMessageId;

    // src: PDB 1.10.155 (class Log: base, the destructor and the message slot)
    class Log : public RefCountBase<Log, 2>
    {
    public:
        virtual ~Log();
        virtual void LogMessageVarg(LogMessageId, const char*, char*);
    };

    // src: PDB 1.10.155 (class System)
    class System
    {
    };

    class File;

    namespace GFx
    {
        class Stream;

        // src: PDB 1.10.155 (class System: base, the static Init with the root heap's description)
        class System : public Scaleform::System
        {
        public:
            static void Init(const MemoryHeap::HeapDesc&, SysAllocBase*);
            static void Init(SysAllocBase* apAllocator) { Init(MemoryHeap::RootHeapDesc(), apAllocator); }
        };

        // src: PDB 1.10.155 (class State: base, the state types the code sets, the constructor and SType)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_None = 0,
                State_Translator = 1,
                State_FontLib = 0x14,
                State_FontMap = 0x17,
                State_ZlibSupport = 0x1d,
                State_AS3Support = 0x27
            };

        protected:
            StateType SType;

        public:
            State(StateType aeType = State_None) : SType(aeType) {}
            virtual ~State() {}
        };

        // src: PDB 1.10.155 (class Translator: base, the virtual members, WWMode and the default constructor)
        class Translator : public State
        {
        public:
            struct TranslateInfo;
            struct LineFormatDesc;

            Translator() : State(State_Translator), WWMode(0) {}   // the default word wrapping, 0

            virtual unsigned int GetCaps() const;
            virtual void Translate(TranslateInfo*);
            virtual bool OnWordWrapping(LineFormatDesc*);
            virtual bool OnBidirectionalText(const wchar_t*, unsigned __int64, wchar_t*, unsigned int*, bool*);

            unsigned int WWMode;
        };

        // src: PDB 1.10.155 (class FileOpenerBase: base)
        class FileOpenerBase : public State
        {
        };

        // src: PDB 1.10.155 (class FileOpener: base)
        class FileOpener : public FileOpenerBase
        {
        };

        // src: PDB 1.10.155 (class ZlibSupportBase: base and its constructor)
        class ZlibSupportBase : public State
        {
        public:
            ZlibSupportBase() : State(State_ZlibSupport) {}

            virtual File* CreateZlibFile(File*) = 0;
            virtual void InflateWrapper(Stream*, void*, int) = 0;
        };

        // src: PDB 1.10.155 (class ZlibSupport: base, the virtual members)
        class ZlibSupport : public ZlibSupportBase
        {
        public:
            virtual File* CreateZlibFile(File*);
            virtual void InflateWrapper(Stream*, void*, int);
        };

        // src: PDB 1.10.155 (class ASSupport: base)
        class ASSupport : public State
        {
        };

        // src: PC_PDB_2019 (class AS3Support: the constructor 0x1422ed8f0); src: PDB 1.10.155 (base)
        class AS3Support : public ASSupport
        {
        public:
            AS3Support();
        };

        // src: PC_PDB_2019 (class FontLib: the constructor 0x1422e8540); src: PDB 1.10.155 (base, member)
        class FontLib : public State
        {
            class FontLibImpl* pImpl;

        public:
            FontLib();
        };

        // src: PC_PDB_2019 (class FontMap: the constructor 0x1422e4910); src: PDB 1.10.155 (base, member)
        class FontMap : public State
        {
            class FontMapImpl* pImpl;

        public:
            FontMap();
        };

        // src: PDB 1.10.155 (class FileTypeConstants)
        class FileTypeConstants
        {
        };

        // src: PC_PDB_2019 (class StateBag: SetLog 0x14212a0e0); src: PDB 1.10.155 (base, the virtual members and the
        // inline setters the code uses)
        class StateBag : public FileTypeConstants
        {
        protected:
            virtual StateBag* GetStateBagImpl() const;

        public:
            virtual ~StateBag();
            virtual void SetState(State::StateType, State*);
            virtual State* GetStateAddRef(State::StateType) const;
            virtual void GetStatesAddRef(State**, const State::StateType*, unsigned int) const;

            void SetTranslator(Translator* apTranslator) { SetState(State::State_Translator, apTranslator); }
            void SetLog(Log*);
            inline void SetFontLib(FontLib* apFontLib);
            void SetFontMap(FontMap* apFontMap) { SetState(State::State_FontMap, apFontMap); }
            void SetAS3Support(ASSupport* apSupport) { SetState(State::State_AS3Support, apSupport); }
        };

        // src: PDB 1.10.155 (StateBag::SetFontLib, defined after the font library's class)
        inline void StateBag::SetFontLib(FontLib* apFontLib)
        {
            SetState(State::State_FontLib, apFontLib);
        }

        // src: PDB 1.10.155 (class DrawTextManager: bases)
        class DrawTextManager : public RefCountBaseNTS<DrawTextManager, 2>, public StateBag
        {
        };

        // src: PDB 1.10.155 (class ImageCreator: base)
        class ImageCreator : public State
        {
        };

        // src: PC_PDB_2019 (class Loader: the constructor 0x142040b00); src: PDB 1.10.155 (base, the members and the
        // constructor's default zlib support)
        class Loader : public StateBag
        {
            class LoaderImpl* pImpl;
            class ResourceLib* pStrongResourceLib;
            unsigned int DefLoadFlags;

        public:
            Loader(const Ptr<FileOpenerBase>&, const Ptr<ZlibSupportBase>& = *new ZlibSupport);
        };
    }
}

namespace
{
    // src: PC_PDB_2019 (class BSScaleformAllocatorPaged: the constructor 0x1421120c0); src: PDB 1.10.155 (the bases, the
    // two members as one gap)
    class BSScaleformAllocatorPaged : public Scaleform::SysAllocPaged, public BSTSingletonSDM<BSScaleformAllocatorPaged, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        BSScaleformAllocatorPaged();

        unsigned char unknown010[0x10];
    };

    // src: PDB 1.10.155 (class LoggingDisabler: base, the message slot)
    class LoggingDisabler : public Scaleform::Log
    {
    public:
        virtual void LogMessageVarg(Scaleform::LogMessageId, const char*, char*);
    };
}

// src: PC_PDB_2019 (class BSScaleformFileOpener: the constructor 0x142114650); src: PDB 1.10.155 (base)
class BSScaleformFileOpener : public Scaleform::GFx::FileOpener
{
public:
    BSScaleformFileOpener();
};

namespace BSResource
{
    class Location;
    class Stream;

    // src: PDB 1.10.155 (enum ErrorCode: the resource error)
    enum ErrorCode
    {
        EC_NONE = 0
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template BSTSmartPointer: the member)
template <class T, class TRefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (class NiBinaryStream: the virtual members, the member and the buffer description)
class NiBinaryStream
{
public:
    struct BufferInfo
    {
        BufferInfo() : pvBuffer(0), uiTotalSize(0), uiBufferAllocSize(0), uiBufferReadSize(0), uiBufferPos(0), uiStreamPos(0) {}
        ~BufferInfo() {}

        void* pvBuffer;
        unsigned __int64 uiTotalSize;
        unsigned __int64 uiBufferAllocSize;
        unsigned __int64 uiBufferReadSize;
        unsigned __int64 uiBufferPos;
        unsigned __int64 uiStreamPos;
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo&);

protected:
    virtual unsigned __int64 DoRead(void*, unsigned __int64) = 0;
    virtual unsigned __int64 DoWrite(const void*, unsigned __int64) = 0;

public:
    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 (class BSResourceNiBinaryStream: the constructor 0x141b93740 and the virtual members); src: PDB 1.10.155
// (the members)
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    struct BufferType;

    BSResourceNiBinaryStream(const char*, bool, BSResource::Location*, bool);
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo&);

private:
    virtual unsigned __int64 DoRead(void*, unsigned __int64);
    virtual unsigned __int64 DoWrite(const void*, unsigned __int64);

public:
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BufferType* pBuffer;
    unsigned __int64 uiStreamPos;
    BSResource::ErrorCode eLastError;
};

// src: PDB 1.10.155 (class BSStreamParserData: the parser's data source)
class BSStreamParserData
{
public:
    virtual ~BSStreamParserData();
    virtual bool Begin() = 0;
    virtual void End() = 0;
    virtual NiBinaryStream* GetStream() const = 0;
};

// src: PC_PDB_2019 (class BSResourceStreamParser: the vtables); src: PDB 1.10.155 (the bases, the constructor and the
// virtual members)
class BSResourceStreamParser : protected BSResourceNiBinaryStream, public BSStreamParserData
{
public:
    BSResourceStreamParser(const char* apFileName) : BSResourceNiBinaryStream(apFileName, false, 0, false) {}
    virtual ~BSResourceStreamParser();
    virtual bool Begin();
    virtual void End();
    virtual NiBinaryStream* GetStream() const;
};

// src: PDB 1.10.155 (class template BSStreamParser: the members, the constructor and the destructor)
template <class T>
class BSStreamParser
{
public:
    BSStreamParser(BSStreamParserData* apParserData) : pReadPosition(0), pData(apParserData), StreamSizeInBytes(0)
    {
        pReadBufferA[0] = 0;
        NiBinaryStream* pStream = pData->GetStream();
        if (pStream)
        {
            NiBinaryStream::BufferInfo info;
            pStream->GetBufferInfo(info);
            StreamSizeInBytes = info.uiTotalSize;
        }
    }

    ~BSStreamParser()
    {
        delete pData;
        pData = 0;
    }

    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned __int64 StreamSizeInBytes;
};

// src: PDB 1.10.155 (class template DynamicMemoryManagementPol: the string's memory policy)
template <class T, int CAPACITY>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template BSStringT: base, the members, the constructor and Init)
template <class T, int CAPACITY, template <class, int> class TMemoryPolicy>
class BSStringT : private TMemoryPolicy<T, CAPACITY>
{
public:
    BSStringT() { Init(); }

protected:
    void Init()
    {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
    }

public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

struct BSTScatterTableDefaultKVStorage;

// src: PDB 1.10.155 (struct template BSTScatterTableEntry)
template <class TLookup, class TStored, class TStorage>
struct BSTScatterTableEntry;

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the constructor and QTerminatorAddr)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminatorAddr()) {}

    static EntryType* QTerminatorAddr()
    {
        // the function-local static deadbeef (0xde 0xad 0xbe 0xef) has no map name: read through its address
        return reinterpret_cast<EntryType*>(BSTScatterTableKernel_deadbeef_BSFixedStringWCS);
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and the constructor)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base and the constructor)
template <class TLookup, class TStored, class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
public:
    BSTScatterTable() {}
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base and the constructor)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
    BSTDefaultScatterTable() {}
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and the constructor)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    BSTHashMapBase() {}
};

// src: PDB 1.10.155 (class template BSTHashMap: base and the constructor)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
public:
    BSTHashMap() {}
};

// src: PDB 1.10.155 (class BSTranslator: the member)
class BSTranslator
{
public:
    BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable> TranslationMap;
};

// src: PC_PDB_2019 (class BSScaleformTranslator: AddTranslations 0x1422e7340); src: PDB 1.10.155 (base, the virtual
// members and the member)
class BSScaleformTranslator : public Scaleform::GFx::Translator
{
public:
    virtual ~BSScaleformTranslator();
    virtual void Translate(TranslateInfo*);

    void AddTranslations(BSStreamParser<wchar_t>&);

    BSTranslator Translator;
};

enum BSEventNotifyControl : int;
template <class TEvent>
class BSTEventSource;

// src: PDB 1.10.155 (struct)
struct SFRendererInitializedEvent
{
};


// src: PC_PDB_2019 (class template BSTEventSource: RegisterSink 0x142113680); src: PDB 1.10.155 (the lock, the three
// sink arrays named by offset, and the notifying flag)
template <class TEvent>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<TEvent>*);

    BSSpinLock mLock;
    unsigned char unknown008[0x48];
    unsigned char cNotifying;
};

namespace Scaleform
{
    namespace Render
    {
        class Renderer2D;
        class HAL;
        class TextureManager;
        class RenderTarget;
    }
}

// src: PC_PDB_2019 (class BSScaleformRenderer: the constructor 0x14204d440); src: PDB 1.10.155 (base, the members)
class BSScaleformRenderer : public BSTEventSource<SFRendererInitializedEvent>
{
public:
    BSScaleformRenderer();

    Scaleform::Ptr<Scaleform::Render::Renderer2D> spRenderer;
    Scaleform::Ptr<Scaleform::Render::HAL> spRenderConfig;
    Scaleform::Ptr<Scaleform::Render::TextureManager> spTextureManager;
    Scaleform::Render::RenderTarget* pRenderTargets[100];
    bool bInitialized;
};

// src: PDB 1.10.155 (class BSScaleformImageLoader: base)
class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator
{
};

// The INI setting naming the game's language (the shared map's name).
extern SettingT<INISettingCollection> sLanguage;

// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char*, unsigned __int64, const char*, ...);

// src: PDB 1.10.155 (class BSScaleformManager: the bases, the members, the constructor and the destructor)
class BSScaleformManager : public BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<SFRendererInitializedEvent>
{
public:
    BSScaleformManager();
    virtual ~BSScaleformManager();
    virtual BSEventNotifyControl ProcessEvent(const SFRendererInitializedEvent&, BSTEventSource<SFRendererInitializedEvent>*);

protected:
    void ParseFontConfig();

public:
    Scaleform::GFx::Loader* pLoader;
    BSScaleformRenderer* pRenderer;
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> spTextManager;
    Scaleform::Ptr<BSScaleformImageLoader> spImageLoader;
    BSStringT<char, -1, DynamicMemoryManagementPol> ValidNameChars;
};

// src: PC_PDB_2019 0x142110430
BSScaleformManager::BSScaleformManager()
{
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);

    BSScaleformAllocatorPaged::InitSDM();
    Scaleform::GFx::System::Init(&BSScaleformAllocatorPaged::QInstance());

    Scaleform::Ptr<Scaleform::GFx::FileOpenerBase> spfileOpenerBase = *new BSScaleformFileOpener;
    pLoader = new Scaleform::GFx::Loader(spfileOpenerBase);

    pRenderer = new BSScaleformRenderer;
    pRenderer->RegisterSink(this);

    Scaleform::Ptr<Scaleform::GFx::ASSupport> spAS3Support = *new Scaleform::GFx::AS3Support;
    pLoader->SetAS3Support(spAS3Support);

    Scaleform::Ptr<LoggingDisabler> spLog = *new LoggingDisabler;
    pLoader->SetLog(spLog);

    Scaleform::Ptr<Scaleform::GFx::FontLib> spFontLib = *new Scaleform::GFx::FontLib;
    Scaleform::Ptr<Scaleform::GFx::FontMap> spFontMap = *new Scaleform::GFx::FontMap;
    pLoader->SetFontLib(spFontLib);
    pLoader->SetFontMap(spFontMap);
    ParseFontConfig();

    Scaleform::Ptr<BSScaleformTranslator> spTranslator = *new BSScaleformTranslator;
    char translationFile[64];
    BSsprintf(translationFile, sizeof(translationFile), "Interface\\Translate_%s.txt", sLanguage.uValue.str);
    BSStreamParser<wchar_t> parser(new BSResourceStreamParser(translationFile));
    spTranslator->AddTranslations(parser);
    pLoader->SetTranslator(spTranslator);
}
