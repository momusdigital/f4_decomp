// Functions of game/ai/animation/ActorEventSystem in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new.h>
#include <string.h>
#include "Actor.h"
#include "shared/IBSTCreator.h"
#include "shared/NoOpPreviousValueFunctor.h"

// @f4 0x140f64c80  game/ai/animation/ActorEventSystem.cpp:27
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_LoadResponseDefinition_ActorAnimationResponseDictionaryLookup {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class DoNothingUnhandledPolicy
{
};

extern const char str_empty[];   // str_empty

bool operator==(const BSFixedString& string, const char* text);

class FixedLengthMemoryManagementPol
{
public:
    char unknown000[260];
};

template <class CharType, int BufferSize, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const char* text) : pString(0), sLen(0), sMaxLen(0) { Set(text, 0); }
    bool Set(const char* text, unsigned __int64 length);
    BSStringT& operator+=(const char* text);
    operator const char*() const { return pString ? pString : str_empty; }

    char* pString;              // 0x108
    unsigned short sLen;        // 0x110
    unsigned short sMaxLen;     // 0x112
};

template <int BufferSize>
class BSStaticStringT : public BSStringT<char, BufferSize, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
    BSStaticStringT(const char* text) : BSStringT<char, BufferSize, FixedLengthMemoryManagementPol>(text) {}
};

namespace FilePathUtilities
{
    bool Join(const char* directory, const char* name, BSStaticStringT<260>& result);
}

namespace BSStringUtilities
{
    char* Rstrip(char* text);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int seed);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0)
    {
    }
    BSTSmartPointer(T* ptr) : pPtr(ptr)
    {
        if (pPtr)
            pPtr->AddRef();
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            pPtr->AddRef();
    }
    ~BSTSmartPointer()
    {
        T* ptr = pPtr;
        if (ptr && ptr->ReleaseRef())
            delete ptr;
    }
    BSTSmartPointer& operator=(T* ptr)
    {
        if (ptr != pPtr)
        {
            T* pOld = pPtr;
            if (ptr)
                ptr->AddRef();
            pPtr = ptr;
            if (pOld && pOld->ReleaseRef())
                delete pOld;
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) { return *this = other.pPtr; }
    T* GetPtr() const { return pPtr; }
    void SetPtr(T* ptr)
    {
        if (ptr)
            ptr->AddRef();
        pPtr = ptr;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;   // 0x0
};

namespace BSResource
{
    enum ErrorCode
    {
        ErrorCode_Success = 0
    };
    class Location;

    class Stream
    {
    public:
        virtual ~Stream();
        virtual void unknown008();
        virtual void unknown010();

        void AddRef()
        {
            long current = static_cast<long>(uiFlags);
            long next;
            do
            {
                next = current + 0x1000;
                long observed = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, current);
                if (observed == current)
                    break;
                current = observed;
            } while (true);
        }
        bool ReleaseRef()
        {
            long current = static_cast<long>(uiFlags);
            long expected;
            long next;
            do
            {
                expected = current;
                next = expected - 0x1000;
                current = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, expected);
            } while (current != expected);
            return (next & 0xfffff000) == 0;
        }
        void Close()
        {
            long current;
            long next;
            do
            {
                current = static_cast<long>(uiFlags);
                next = current & 0xfffffff1;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, current) != current);
            unknown010();
        }

        unsigned int uiTotalSize;   // 0x8
        unsigned int uiFlags;       // 0xc
    };

    ErrorCode GetOrCreateStream(const char* path, BSTSmartPointer<Stream>& stream, bool create, Location* location);
}

class NiBinaryStreamBufferInfo
{
};

class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream>& stream, bool open, bool buffer);
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 position);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStreamBufferInfo& bufferInfo);
    virtual unsigned __int64 DoRead(void* buffer, unsigned __int64 size);
    virtual unsigned __int64 DoWrite(const void* buffer, unsigned __int64 size);

    unsigned int GetSize() const;
    unsigned int GetLine(char* buffer, unsigned int size, int terminator);

private:
    unsigned char unknown008[8];
    BSTSmartPointer<BSResource::Stream> spStream;   // 0x10
    void* pBuffer;                                  // 0x18
    unsigned __int64 uiStreamPos;                   // 0x20
    unsigned int eLastError;                        // 0x28
    unsigned int unknown02C;
};

template <class TargetType, class StringType>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();

    void AddRef() { _InterlockedIncrement(&iRefCount); }
    bool ReleaseRef() { return _InterlockedDecrement(&iRefCount) == 0; }

    long iRefCount;   // 0x8
};


typedef BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>> HandlerFunctorPointer;

struct HandlerEntry
{
    BSFixedString key;
    HandlerFunctorPointer value;
    HandlerEntry* pNext;
};


extern HandlerEntry BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor;   // BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor

// Q14: stand-in declarations for same-unit BSTScatterTable bodies; noalias reflects that they only access memory through their arguments.
__declspec(noalias) bool BSTScatterTableKernel_SetAt_ActorEventSystem(void* table, HandlerEntry* entries, unsigned int hash, const BSFixedString* key, const HandlerFunctorPointer* value, const NoOpPreviousValueFunctor* previousValueFunctor);
__declspec(noalias) void BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(void* table);
void BSTScatterTableBase_ctor_IHandlerFunctor(void* table, unsigned int reserve);
__declspec(noalias) void BSTScatterTableBase_ForEachImpl_IHandlerFunctor(void* table, void** destination);
void BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor(const BSFixedString& key, const HandlerFunctorPointer& value);
__declspec(noalias) void BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(void* table, void (*entryDestroy)(const BSFixedString&, const HandlerFunctorPointer&), bool clear);

struct HandlerScatterTable
{
    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    HandlerEntry* pTerminator;
    unsigned __int64 unknown018;
    HandlerEntry* pTable;

    HandlerScatterTable()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor), pTable(0)
    {
    }
    explicit HandlerScatterTable(unsigned int reserve) { BSTScatterTableBase_ctor_IHandlerFunctor(this, reserve); }

    HandlerEntry* FindEntry(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        HandlerEntry* result = 0;
        if (pTable)
        {
            HandlerEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    bool GetAt(const BSFixedString& key, HandlerFunctorPointer& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        HandlerEntry* result = 0;
        if (pTable)
        {
            HandlerEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        bool bFound = result != 0;
        if (bFound)
        {
            IHandlerFunctor<Actor, BSFixedString>* pVal = result->value.GetPtr();
            if (pVal)
            {
                pVal->AddRef();
                value.pPtr = pVal;
            }
        }
        return bFound;
    }

    void InsertValue(unsigned int hash, const BSFixedString& key, const HandlerFunctorPointer& value)
    {
        NoOpPreviousValueFunctor previousValueFunctor;
        while (!BSTScatterTableKernel_SetAt_ActorEventSystem(this, pTable, hash, &key, &value, &previousValueFunctor))
            BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(this);
    }
};

struct BSTDefaultScatterTable
{
};

template <class KeyType, class ValueType, class TablePolicyType>
class BSTHashMap
{
public:
    BSTHashMap() {}
    explicit BSTHashMap(unsigned int reserve) : table(reserve) {}
    BSTHashMap(const BSTHashMap& src) : table(src.QCount())
    {
        BSTHashMap* p = this;
        BSTScatterTableBase_ForEachImpl_IHandlerFunctor(const_cast<HandlerScatterTable*>(&src.table), reinterpret_cast<void**>(&p));
    }
    ~BSTHashMap() { BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(&table, BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor, true); }

    unsigned int QCount() const { return table.uiSize - table.uiFree; }

    unsigned char unknown000[8];
    HandlerScatterTable table;
};

typedef BSTHashMap<BSFixedString, HandlerFunctorPointer, BSTDefaultScatterTable> HandlerMap;

extern const char str_empty_40[];   // str_empty_40
extern const char str_empty_12[];   // str_empty_12
extern const char str_BackupResponse[];   // str_BackupResponse
extern const char str_txt[];   // str_txt

struct ResponseRefCount
{
    ResponseRefCount() : iRefCount(0) {}
    long iRefCount;
};

template <class KeyType, class TargetType, class ResponseKeyType, class UnhandledPolicyType>
class BSResponse : public ResponseRefCount
{
public:
    explicit BSResponse(const HandlerMap& src) : mHandlerMap(src) {}
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    virtual ~BSResponse();

    void AddRef() { _InterlockedIncrement(&iRefCount); }
    bool ReleaseRef() { return _InterlockedDecrement(&iRefCount) == 0; }

    BSTHashMap<BSFixedString, HandlerFunctorPointer, BSTDefaultScatterTable> mHandlerMap;               // 0x10
    BSResponse<KeyType, TargetType, ResponseKeyType, UnhandledPolicyType>* pBackupResponse;   // 0x40
};

struct FactoryEntry
{
    BSFixedString key;
    BSTSmartPointer<IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>> value;
    FactoryEntry* pNext;
};

struct HandlerFactoryTable
{
    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    FactoryEntry* pTerminator;
    unsigned char unknown018[0x1800];
    FactoryEntry* pTable;

    // Q14: forced inline to match the inlined factory-table lookup at this call site.
    __forceinline FactoryEntry* FindEntry(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        FactoryEntry* result = 0;
        if (pTable)
        {
            FactoryEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
};

struct HandlerFactoryManager
{
    unsigned char unknown000[8];
    HandlerFactoryTable table;
};

HandlerFactoryManager* BSTSingletonImplicit_QInstance_IHandlerFunctor();

struct HandlerDictionary
{
    unsigned char unknown000[0x20];
    HandlerScatterTable table;
    BSSpinLock lock;
};

extern BSFixedString ResponseDefinitionRootDirSC;          // ResponseDefinitionRootDirSC
extern HandlerDictionary* BSTSingletonSDMBase_pinstanceS_IHandlerFunctor;     // BSTSingletonSDMBase_pinstanceS_IHandlerFunctor
extern void* BSTSingletonSDMBase_pinstanceS_BSResponse;                  // BSTSingletonSDMBase_pinstanceS_BSResponse

typedef BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> ResponseObject;
typedef BSTSmartPointer<ResponseObject> ResponsePointer;

bool BSTObjectDictionary_getObjectDefinition_BSResponse(void* dictionary, const BSFixedString* key, ResponsePointer* returnedObject);

namespace
{

struct ActorAnimationResponseDictionaryLookup
{
    void operator()(const BSFixedString& key, ResponsePointer& spBackup) const { BSTObjectDictionary_getObjectDefinition_BSResponse(BSTSingletonSDMBase_pinstanceS_BSResponse, &key, &spBackup); }
};

template <class T>
bool LoadResponseDefinition(const BSFixedString& arsIdentifier, const T& arFunctor, ResponsePointer& arspReturnedObject);

// src: PC_PDB_2019 0x140f64c80
template <>
bool LoadResponseDefinition<ActorAnimationResponseDictionaryLookup>(const BSFixedString& arsIdentifier, const ActorAnimationResponseDictionaryLookup& arFunctor, ResponsePointer& arspReturnedObject)
{
    BSStaticStringT<260> smyPath(ResponseDefinitionRootDirSC.QString());
    const char* pIdentifier = arsIdentifier.QString();
    FilePathUtilities::Join(smyPath.pString ? smyPath.pString : str_empty, pIdentifier, smyPath);
    smyPath += str_txt;

    bool bResult = false;
    BSTSmartPointer<BSResource::Stream> spstream;

    if (BSResource::GetOrCreateStream(smyPath, spstream, false, 0) == 0)
    {
        BSResourceNiBinaryStream responseDataFile(spstream, true, false);
        if (responseDataFile)
        {
            char cmyBufferA[1024];
            HandlerMap mtempMap;
            ResponsePointer spbackupResponse;
            char* pcontext = 0;
            unsigned __int64 uiPosition;
            unsigned int uiFileSize = responseDataFile.GetSize();
            int iLen;

            do
            {
                uiPosition = responseDataFile.GetPosition();
                responseDataFile.GetLine(cmyBufferA, 0x400, '\n');
                iLen = static_cast<int>(strlen(cmyBufferA));
                if (iLen != 0 && cmyBufferA[0] != '\r')
                {
                    char* pKeyToken = strtok_s(cmyBufferA, str_empty_40, &pcontext);
                    if (pKeyToken != 0)
                    {
                        char* pValueToken = strtok_s(0, str_empty_12, &pcontext);
                        BSFixedString skey(pKeyToken);
                        BSFixedString svalue(BSStringUtilities::Rstrip(pValueToken + 2));
                        if (skey == str_BackupResponse)
                        {
                            arFunctor(svalue, spbackupResponse);
                        }
                        else
                        {
                            HandlerDictionary* pDictionary = BSTSingletonSDMBase_pinstanceS_IHandlerFunctor;
                            HandlerFunctorPointer sphandlerFunctor;
                            bool bValidHandler = true;
                            {
                                BSAutoLock<BSSpinLock> autoLock(pDictionary->lock);
                                if (!pDictionary->table.GetAt(svalue, sphandlerFunctor))
                                {
                                    HandlerFactoryManager* pFactoryManager = BSTSingletonImplicit_QInstance_IHandlerFunctor();
                                    FactoryEntry* pFactoryEntry = pFactoryManager->table.FindEntry(svalue);
                                    IHandlerFunctor<Actor, BSFixedString>* pNewHandler = 0;
                                    if (pFactoryEntry == 0 || pFactoryEntry->value.pPtr == 0 || (pNewHandler = pFactoryEntry->value.pPtr->Create()) == 0)
                                    {
                                        bValidHandler = false;
                                    }
                                    else
                                    {
                                        sphandlerFunctor.SetPtr(pNewHandler);
                                        unsigned int uiHash;
                                        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(svalue.pData), 0);
                                        pDictionary->table.InsertValue(uiHash, svalue, sphandlerFunctor);
                                    }
                                }
                            }
                            if (bValidHandler)
                            {
                                HandlerFunctorPointer spPreviousHandler;   // Q14: retains any overwritten entry's handler until after InsertValue completes.
                                HandlerEntry* pPreviousEntry = mtempMap.table.FindEntry(skey);
                                if (pPreviousEntry != 0)
                                {
                                    IHandlerFunctor<Actor, BSFixedString>* pPrev = pPreviousEntry->value.GetPtr();
                                    if (pPrev)
                                    {
                                        spPreviousHandler.pPtr = pPrev;
                                        pPrev->AddRef();
                                    }
                                }
                                unsigned int uiHash;
                                BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(skey.pData), 0);
                                mtempMap.table.InsertValue(uiHash, skey, sphandlerFunctor);
                            }
                        }
                    }
                }
            } while (static_cast<unsigned int>(uiPosition) + static_cast<unsigned int>(iLen) < uiFileSize);

            ResponseObject* pNewResponse = new ResponseObject(mtempMap);
            if (pNewResponse != 0)
            {
                pNewResponse->pBackupResponse = spbackupResponse.GetPtr();
                if (pNewResponse->pBackupResponse)
                    pNewResponse->pBackupResponse->AddRef();
            }
            arspReturnedObject = pNewResponse;
            bResult = true;
        }
        spstream->Close();
    }
    return bResult;
}

} // namespace
}   // namespace ns_LoadResponseDefinition_ActorAnimationResponseDictionaryLookup
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140f65360  game/ai/animation/ActorEventSystem.cpp:27
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_LoadResponseDefinition_MapResponseLookup {
// LoadResponseDefinition<MapResponseLookup>: reads an actor animation response definition file line by line,
// resolves or creates handler functors through the shared dictionary and factory manager, tracks any backup
// response via the map lookup functor, and constructs the resulting BSResponse object.
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class DoNothingUnhandledPolicy
{
};

extern const char str_empty[];   // str_empty

bool operator==(const BSFixedString& string, const char* text);

class FixedLengthMemoryManagementPol
{
public:
    char unknown000[260];
};

template <class CharType, int BufferSize, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const char* text) : pString(0), sLen(0), sMaxLen(0) { Set(text, 0); }
    bool Set(const char* text, unsigned __int64 length);
    BSStringT& operator+=(const char* text);
    operator const char*() const { return pString ? pString : str_empty; }

    char* pString;              // 0x108
    unsigned short sLen;        // 0x110
    unsigned short sMaxLen;     // 0x112
};

template <int BufferSize>
class BSStaticStringT : public BSStringT<char, BufferSize, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
    BSStaticStringT(const char* text) : BSStringT<char, BufferSize, FixedLengthMemoryManagementPol>(text) {}
};

namespace FilePathUtilities
{
    bool Join(const char* directory, const char* name, BSStaticStringT<260>& result);
}

namespace BSStringUtilities
{
    char* Rstrip(char* text);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int seed);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0)
    {
    }
    BSTSmartPointer(T* ptr) : pPtr(ptr)
    {
        if (pPtr)
            pPtr->AddRef();
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            pPtr->AddRef();
    }
    ~BSTSmartPointer()
    {
        T* ptr = pPtr;
        if (ptr && ptr->ReleaseRef())
            delete ptr;
    }
    BSTSmartPointer& operator=(T* ptr)
    {
        if (ptr != pPtr)
        {
            T* pOld = pPtr;
            if (ptr)
                ptr->AddRef();
            pPtr = ptr;
            if (pOld && pOld->ReleaseRef())
                delete pOld;
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (other.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = other.pPtr;
            if (pPtr)
                pPtr->AddRef();
            if (pOld && pOld->ReleaseRef())
                delete pOld;
        }
        return *this;
    }
    T* GetPtr() const { return pPtr; }
    void SetPtr(T* ptr)
    {
        if (ptr)
            ptr->AddRef();
        pPtr = ptr;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;   // 0x0
};

namespace BSResource
{
    enum ErrorCode
    {
        ErrorCode_Success = 0
    };
    class Location;

    class Stream
    {
    public:
        virtual ~Stream();
        virtual void unknown008();
        virtual void unknown010();

        void AddRef()
        {
            long current = static_cast<long>(uiFlags);
            long next;
            do
            {
                next = current + 0x1000;
                long observed = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, current);
                if (observed == current)
                    break;
                current = observed;
            } while (true);
        }
        bool ReleaseRef()
        {
            long current = static_cast<long>(uiFlags);
            long expected;
            long next;
            do
            {
                expected = current;
                next = expected - 0x1000;
                current = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, expected);
            } while (current != expected);
            return (next & 0xfffff000) == 0;
        }
        void Close()
        {
            long current;
            long next;
            do
            {
                current = static_cast<long>(uiFlags);
                next = current & 0xfffffff1;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, current) != current);
            unknown010();
        }

        unsigned int uiTotalSize;   // 0x8
        unsigned int uiFlags;       // 0xc
    };

    ErrorCode GetOrCreateStream(const char* path, BSTSmartPointer<Stream>& stream, bool create, Location* location);
}

class NiBinaryStreamBufferInfo
{
};

class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream>& stream, bool open, bool buffer);
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 position);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStreamBufferInfo& bufferInfo);
    virtual unsigned __int64 DoRead(void* buffer, unsigned __int64 size);
    virtual unsigned __int64 DoWrite(const void* buffer, unsigned __int64 size);

    unsigned int GetSize() const;
    unsigned int GetLine(char* buffer, unsigned int size, int terminator);

private:
    unsigned char unknown008[8];
    BSTSmartPointer<BSResource::Stream> spStream;   // 0x10
    void* pBuffer;                                  // 0x18
    unsigned __int64 uiStreamPos;                   // 0x20
    unsigned int eLastError;                        // 0x28
    unsigned int unknown02C;
};

template <class TargetType, class StringType>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();

    void AddRef() { _InterlockedIncrement(&iRefCount); }
    bool ReleaseRef() { return _InterlockedDecrement(&iRefCount) == 0; }

    long iRefCount;   // 0x8
};


typedef BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>> HandlerFunctorPointer;

struct HandlerEntry
{
    BSFixedString key;
    HandlerFunctorPointer value;
    HandlerEntry* pNext;
};


extern HandlerEntry BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor;   // BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor

// Q14: stand-in declarations for same-unit BSTScatterTable bodies; noalias reflects that they only access memory through their arguments.
__declspec(noalias) bool BSTScatterTableKernel_SetAt_ActorEventSystem(void* table, HandlerEntry* entries, unsigned int hash, const BSFixedString* key, const HandlerFunctorPointer* value, const NoOpPreviousValueFunctor* previousValueFunctor);
__declspec(noalias) void BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(void* table);
void BSTScatterTableBase_ctor_IHandlerFunctor(void* table, unsigned int reserve);
__declspec(noalias) void BSTScatterTableBase_ForEachImpl_IHandlerFunctor(void* table, void** destination);
void BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor(const BSFixedString& key, const HandlerFunctorPointer& value);
__declspec(noalias) void BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(void* table, void (*entryDestroy)(const BSFixedString&, const HandlerFunctorPointer&), bool clear);

struct HandlerScatterTable
{
    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    HandlerEntry* pTerminator;
    unsigned __int64 unknown018;
    HandlerEntry* pTable;

    HandlerScatterTable()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor), pTable(0)
    {
    }
    explicit HandlerScatterTable(unsigned int reserve) { BSTScatterTableBase_ctor_IHandlerFunctor(this, reserve); }

    HandlerEntry* FindEntry(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        HandlerEntry* result = 0;
        if (pTable)
        {
            HandlerEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    bool GetAt(const BSFixedString& key, HandlerFunctorPointer& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        HandlerEntry* result = 0;
        if (pTable)
        {
            HandlerEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        bool bFound = result != 0;
        if (bFound)
        {
            IHandlerFunctor<Actor, BSFixedString>* pVal = result->value.GetPtr();
            if (pVal)
            {
                pVal->AddRef();
                value.pPtr = pVal;
            }
        }
        return bFound;
    }

    void InsertValue(unsigned int hash, const BSFixedString& key, const HandlerFunctorPointer& value)
    {
        NoOpPreviousValueFunctor previousValueFunctor;
        while (!BSTScatterTableKernel_SetAt_ActorEventSystem(this, pTable, hash, &key, &value, &previousValueFunctor))
            BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(this);
    }
};

struct BSTDefaultScatterTable
{
};

template <class KeyType, class ValueType, class TablePolicyType>
class BSTHashMap
{
public:
    BSTHashMap() {}
    explicit BSTHashMap(unsigned int reserve) : table(reserve) {}
    BSTHashMap(unsigned int reserve, const BSTHashMap& src) : table(reserve)
    {
        BSTHashMap* p = this;
        BSTScatterTableBase_ForEachImpl_IHandlerFunctor(const_cast<HandlerScatterTable*>(&src.table), reinterpret_cast<void**>(&p));
    }
    ~BSTHashMap() { BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(&table, BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor, true); }

    unsigned int QCount() const { return table.uiSize - table.uiFree; }

    unsigned char unknown000[8];
    HandlerScatterTable table;
};

typedef BSTHashMap<BSFixedString, HandlerFunctorPointer, BSTDefaultScatterTable> HandlerMap;

extern const char str_empty_40[];   // str_empty_40
extern const char str_empty_12[];   // str_empty_12
extern const char str_BackupResponse[];   // str_BackupResponse
extern const char str_txt[];   // str_txt

struct ResponseRefCount
{
    ResponseRefCount() : iRefCount(0) {}
    long iRefCount;
};

template <class KeyType, class TargetType, class ResponseKeyType, class UnhandledPolicyType>
class BSResponse : public ResponseRefCount
{
public:
    BSResponse(unsigned int reserve, const HandlerMap& src) : mHandlerMap(reserve, src) {}
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    virtual ~BSResponse();

    void AddRef() { _InterlockedIncrement(&iRefCount); }
    bool ReleaseRef() { return _InterlockedDecrement(&iRefCount) == 0; }

    BSTHashMap<BSFixedString, HandlerFunctorPointer, BSTDefaultScatterTable> mHandlerMap;     // 0x10
    BSResponse<KeyType, TargetType, ResponseKeyType, UnhandledPolicyType>* pBackupResponse;   // 0x40
};

struct FactoryEntry
{
    BSFixedString key;
    BSTSmartPointer<IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>> value;
    FactoryEntry* pNext;
};

struct HandlerFactoryTable
{
    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    FactoryEntry* pTerminator;
    unsigned char unknown018[0x1800];
    FactoryEntry* pTable;

    // Q14: forced inline to match the inlined factory-table lookup at this call site.
    __forceinline FactoryEntry* FindEntry(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        FactoryEntry* result = 0;
        if (pTable)
        {
            FactoryEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
};

struct HandlerFactoryManager
{
    unsigned char unknown000[8];
    HandlerFactoryTable table;
};

HandlerFactoryManager* BSTSingletonImplicit_QInstance_IHandlerFunctor();

struct HandlerDictionary
{
    unsigned char unknown000[0x20];
    HandlerScatterTable table;
    BSSpinLock lock;
};

extern BSFixedString ResponseDefinitionRootDirSC;          // ResponseDefinitionRootDirSC
extern HandlerDictionary* BSTSingletonSDMBase_pinstanceS_IHandlerFunctor;     // BSTSingletonSDMBase_pinstanceS_IHandlerFunctor

typedef BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> ResponseObject;
typedef BSTSmartPointer<ResponseObject> ResponsePointer;

struct ResponseEntry
{
    BSFixedString key;
    ResponsePointer value;
    ResponseEntry* pNext;
};

struct ResponseScatterTable
{
    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ResponseEntry* pTerminator;
    unsigned __int64 unknown018;
    ResponseEntry* pTable;

    ResponseEntry* FindEntry(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        ResponseEntry* result = 0;
        if (pTable)
        {
            ResponseEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
};

struct ResponseMap
{
    unsigned __int64 unknown000;
    ResponseScatterTable table;
};

namespace
{

struct MapResponseLookup
{
    void operator()(const BSFixedString& key, ResponsePointer& spBackup) const
    {
        ResponseEntry* pEntry = pMapToInitialize->table.FindEntry(key);
        if (pEntry != 0)
            spBackup = pEntry->value;
    }

    const ResponseMap* pMapToInitialize;
};

template <class T>
bool LoadResponseDefinition(const BSFixedString& arsIdentifier, const T& arFunctor, ResponsePointer& arspReturnedObject);

// src: PC_PDB_2019 0x140f65360
template <>
bool LoadResponseDefinition<MapResponseLookup>(const BSFixedString& arsIdentifier, const MapResponseLookup& arFunctor, ResponsePointer& arspReturnedObject)
{
    BSStaticStringT<260> smyPath(ResponseDefinitionRootDirSC.QString());
    const char* pIdentifier = arsIdentifier.QString();
    FilePathUtilities::Join(smyPath.pString ? smyPath.pString : str_empty, pIdentifier, smyPath);
    smyPath += str_txt;

    bool bResult = false;
    BSTSmartPointer<BSResource::Stream> spstream;

    if (BSResource::GetOrCreateStream(smyPath, spstream, false, 0) == 0)
    {
        BSResourceNiBinaryStream responseDataFile(spstream, true, false);
        if (responseDataFile)
        {
            char cmyBufferA[1024];
            HandlerMap mtempMap;
            ResponsePointer spbackupResponse;
            char* pcontext = 0;
            unsigned int uiPosition;
            unsigned int uiFileSize = responseDataFile.GetSize();
            int iLen;

            do
            {
                uiPosition = static_cast<unsigned int>(responseDataFile.GetPosition());
                responseDataFile.GetLine(cmyBufferA, 0x400, '\n');
                iLen = static_cast<int>(strlen(cmyBufferA));
                if (iLen != 0 && cmyBufferA[0] != '\r')
                {
                    char* pKeyToken = strtok_s(cmyBufferA, str_empty_40, &pcontext);
                    if (pKeyToken != 0)
                    {
                        char* pValueToken = strtok_s(0, str_empty_12, &pcontext);
                        BSFixedString skey(pKeyToken);
                        BSFixedString svalue(BSStringUtilities::Rstrip(pValueToken + 2));
                        if (skey == str_BackupResponse)
                        {
                            arFunctor(svalue, spbackupResponse);
                        }
                        else
                        {
                            HandlerDictionary* pDictionary = BSTSingletonSDMBase_pinstanceS_IHandlerFunctor;
                            HandlerFunctorPointer sphandlerFunctor;
                            bool bValidHandler = true;
                            {
                                BSAutoLock<BSSpinLock> autoLock(pDictionary->lock);
                                if (!pDictionary->table.GetAt(svalue, sphandlerFunctor))
                                {
                                    HandlerFactoryManager* pFactoryManager = BSTSingletonImplicit_QInstance_IHandlerFunctor();
                                    FactoryEntry* pFactoryEntry = pFactoryManager->table.FindEntry(svalue);
                                    IHandlerFunctor<Actor, BSFixedString>* pNewHandler = 0;
                                    if (pFactoryEntry == 0 || pFactoryEntry->value.pPtr == 0 || (pNewHandler = pFactoryEntry->value.pPtr->Create()) == 0)
                                    {
                                        bValidHandler = false;
                                    }
                                    else
                                    {
                                        sphandlerFunctor.SetPtr(pNewHandler);
                                        unsigned int uiHash;
                                        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(svalue.pData), 0);
                                        pDictionary->table.InsertValue(uiHash, svalue, sphandlerFunctor);
                                    }
                                }
                            }
                            if (bValidHandler)
                            {
                                HandlerFunctorPointer spPreviousHandler;   // Q14: retains any overwritten entry's handler until after InsertValue completes.
                                HandlerEntry* pPreviousEntry = mtempMap.table.FindEntry(skey);
                                if (pPreviousEntry != 0)
                                {
                                    IHandlerFunctor<Actor, BSFixedString>* pPrev = pPreviousEntry->value.GetPtr();
                                    if (pPrev)
                                    {
                                        spPreviousHandler.pPtr = pPrev;
                                        pPrev->AddRef();
                                    }
                                }
                                unsigned int uiHash;
                                BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(skey.pData), 0);
                                mtempMap.table.InsertValue(uiHash, skey, sphandlerFunctor);
                            }
                        }
                    }
                }
            } while (uiPosition + iLen < uiFileSize);

            ResponseObject* pNewResponse = new ResponseObject(mtempMap.QCount(), mtempMap);
            if (pNewResponse != 0)
            {
                pNewResponse->pBackupResponse = spbackupResponse.GetPtr();
                if (pNewResponse->pBackupResponse)
                    pNewResponse->pBackupResponse->AddRef();
            }
            arspReturnedObject = pNewResponse;
            bResult = true;
        }
        spstream->Close();
    }
    return bResult;
}

} // namespace
}   // namespace ns_LoadResponseDefinition_MapResponseLookup
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
