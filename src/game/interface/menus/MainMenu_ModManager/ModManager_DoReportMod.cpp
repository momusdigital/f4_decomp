#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include <stdlib.h>

// src: PC_PDB_2019 0x140b69670 (function name, parameters and the local contentIdVal)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types)

// src: PC_PDB_2019 0x1400030d0, 0x140003110: the engine's global allocation and release over its memory manager.
inline void* operator new(size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace BSStringPool
{
    class Entry;
}

class BSFixedString;

extern unsigned int BSFixedString_QEmptyString_local_static_guard;    // QEmptyString's guard bit
extern BSFixedString BSFixedString_QEmptyString_empty;   // QEmptyString's empty (src: PDB 1.10.155)
void atexit_BSFixedString_QEmptyString_empty();                 // empty's destructor, run at exit

// src: PC_PDB_2019 (class BSFixedString: its constructor from a string 0x141b41d40, destructor 0x141b41e60, QString
// 0x141b41fe0 and QEmptyString 0x140158810); src: PDB 1.10.155 (the member and the static empty)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

    // The function-local static of BSFixedString::QEmptyString, which the game inlines here, written out as the
    // compiler generates it (guard bit, construction, registration), because the checker binds only placeholders.
    static const BSFixedString& QEmptyString()
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool GetMember(void*, const char*, Value*, bool) const;
                bool SetMember(void*, const char*, const Value&, bool);
                bool Invoke(void*, Value*, const char*, const Value*, unsigned __int64, bool);
                void ObjectRelease(Value*, void*);
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Boolean = 2,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            __forceinline const char* GetString() const
            {
                return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
            }

            __forceinline bool GetMember(const char* apName, Value* apValue) const
            {
                return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
            }

            __forceinline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 uiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, uiArgCount, IsDisplayObject());
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

namespace BSPlatform
{
    // src: PDB 1.10.155 (enum BSPlatform::BNetResult: the enumerator the code uses)
    enum BNetResult
    {
        BNET_NONE = 0x145
    };

    namespace BSUserContent
    {
        // src: PC_PDB_2019 (enum BSPlatform::BSUserContent::AbuseType, in the function's decorated name)
        enum AbuseType
        {
        };
    }

    class BSBethesdaPlatform;
}

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;   // the BSBethesdaPlatform singleton's instance pointer

// src: PDB 1.10.155 (the singleton traits and base: the instance accessor and its static)
template <class T, class TOperation>
struct BSTSDMTraits
{
    typedef T Type;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class TTraits>
struct BSTSingletonSDMBase
{
    static typename TTraits::Type& QInstance() { return *QInstancePtr(); }

private:
    // The function-local static instance pointer of QInstancePtr (zero-initialised, no guard), read through its
    // placeholder because the checker binds only placeholders; this text uses the one instance below.
    static typename TTraits::Type*& QInstancePtr()
    {
        return BSTSingletonSDMBase_pinstanceS_BSPlatform;
    }
};

template <class T>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T> > >
{
};

namespace BSPlatform
{
    // src: PC_PDB_2019 0x142574860 (FlagContentAsync); src: PDB 1.10.155 (class BSBethesdaPlatform and its singleton base)
    class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform>
    {
    public:
        unsigned __int64 FlagContentAsync(const char* apContentID, BSUserContent::AbuseType aeType, const char* apReason,
                                          std::function<void (BNetResult, unsigned __int64)> aCallback);
    };
}

namespace ModManager
{
    // src: PDB 1.10.155 (enum ModManager::ASYNC_REQUEST_TYPE: the enumerator the code uses)
    enum ASYNC_REQUEST_TYPE
    {
        ART_REPORT = 10
    };

    // src: PC_PDB_2019 (struct ModManager::AsyncModRequest, its vtable 0x142d204a8); src: PDB 1.10.155 (its constructor,
    // virtual destructor and members)
    struct AsyncModRequest
    {
        AsyncModRequest(ASYNC_REQUEST_TYPE aeType, unsigned __int64 auiID, const char* apContentID)
            : _ID(auiID), _Type(aeType), _Result(BSPlatform::BNET_NONE), _AffectedContentID(apContentID)
        {
        }

        virtual ~AsyncModRequest() {}

        unsigned __int64 _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    void AddAsyncRequest_NoCreate(AsyncModRequest* apRequest);
    void StandardBnetCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestID);
    void DoReportMod(Scaleform::GFx::Value& arModEntry, BSPlatform::BSUserContent::AbuseType aAbuseType);
}

extern Scaleform::GFx::Value ModManager_ManagerObj;   // ModManager::ManagerObj (src: PDB 1.10.155), a .data script value

// src: PC_PDB_2019 0x140b69670
void ModManager::DoReportMod(Scaleform::GFx::Value& arModEntry, BSPlatform::BSUserContent::AbuseType aAbuseType)
{
    Scaleform::GFx::Value contentIdVal;
    arModEntry.GetMember("contentId", &contentIdVal);
    arModEntry.SetMember("reportSyncing", true);

    const char* pContentID = contentIdVal.GetString();
    unsigned __int64 uiRequestID = BSPlatform::BSBethesdaPlatform::QInstance().FlagContentAsync(
        contentIdVal.GetString(), aAbuseType, BSFixedString::QEmptyString().QString(), StandardBnetCallbackFn);
    if (uiRequestID != static_cast<unsigned __int64>(-1))
        AddAsyncRequest_NoCreate(new AsyncModRequest(ART_REPORT, uiRequestID, pContentID));

    ModManager_ManagerObj.Invoke("onDataObjectChange", 0, &arModEntry, 1);
}
