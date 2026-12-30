#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define CACHEDERRORMESSAGE_CHARPTR_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSScript_ICachedErrorMessage.h"
#include "MemoryManager.h"

#include <intrin.h>
#include <new>

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiLength);
}

enum MEM_CONTEXT
{
    MC_VM_TYPES = 0x15
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext()
    {
        Leave();
    }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave()
    {
        etMemContextS = iOldMemContext;
    }

private:
    MEM_CONTEXT iOldMemContext;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

namespace BSScript { class PropertyGroupInfo; }
template <>
struct BSTSmartPointerIntrusiveRefCount<BSScript::PropertyGroupInfo>
{
    static void Acquire(BSScript::PropertyGroupInfo* apPtr);
    static void Release(BSScript::PropertyGroupInfo* apPtr);
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefCount<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            RefCount<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefCount<T>::Release(pOld);
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld)
        {
            if (apPtr)
                RefCount<T>::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld)
                RefCount<T>::Release(pOld);
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        return operator=(arOther.pPtr);
    }

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiInitialSize)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        InitialReserve(kFunctor, auiInitialSize, sizeof(T));
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(this->QBuffer()) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i, ++pItems)
            pItems->~T();
    }

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex)
    {
        return static_cast<T*>(this->QBuffer())[auiIndex];
    }

    unsigned int Add()
    {
        unsigned int uiIdx = AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this),
            this->QAllocSize(),
            sizeof(T));
        if (uiIdx != 0xffffffff)
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + uiIdx;
            if (pItem)
                new (pItem) T();
        }
        return uiIdx;
    }

    template <class U, class DestAllocator>
    bool CopyTo(BSTArray<U, DestAllocator>& arDest) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned int auiInitialSize)
        : BSTArray<T, BSScrapArrayAllocator>(auiInitialSize)
    {
    }
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    struct ConstIterator
    {
        Entry* pCurr;
        const Entry* pEnd;

        ConstIterator(Entry* apCurr, const Entry* apEnd)
            : pCurr(apCurr), pEnd(apEnd)
        {
        }
        ~ConstIterator() {}

        bool operator!=(const ConstIterator& arOther) const
        {
            return pCurr != arOther.pCurr;
        }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }
    };

    unsigned __int64 pad00;
    unsigned int pad08;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const Entry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    Entry* pTable;

    unsigned int QSize() const { return uiSize - uiFree; }

    static Entry* GetOccupied(Entry* apStart, const Entry* apEnd)
    {
        bool bFound = false;
        while (!bFound && apStart < apEnd)
        {
            if (apStart->pNext)
                bFound = true;
            else
                ++apStart;
        }
        return apStart;
    }

    ConstIterator Begin() const
    {
        Entry* pCurr = 0;
        const Entry* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + uiSize;
            pCurr = GetOccupied(pTable, pEnd);
        }
        return ConstIterator(pCurr, pEnd);
    }

    ConstIterator End() const
    {
        Entry* pEnd = pTable ? (pTable + uiSize) : 0;
        return ConstIterator(pEnd, pEnd);
    }

    void GetKey(const ConstIterator& arIter, Key& arOut) const
    {
        if (arIter.pCurr)
            arOut = arIter.pCurr->key;
    }

    void GetValue(const ConstIterator& arIter, Value& arOut) const
    {
        if (arIter.pCurr)
            arOut = arIter.pCurr->value;
    }

    void GetAt(const ConstIterator& arIter, Key& arKeyOut, Value& arValOut) const
    {
        if (arIter.pCurr)
        {
            arKeyOut = arIter.pCurr->key;
            arValOut = arIter.pCurr->value;
        }
    }

    const Entry* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* pResult = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[uiCRC & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arKey.pData)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    bool GetAt(const BSFixedString& arKey, Value& arOut) const
    {
        const Entry* pEntry = FindEntry(arKey);
        if (pEntry)
        {
            arOut = pEntry->value;
            return true;
        }
        return false;
    }
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

extern "C"
{
    void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*, const void*, unsigned int);
}

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

namespace BSScript
{
    class ErrorLogger;
    class PropertyGroupInfo;   // not defined: whatever really releases one cannot be linked (see below)

    class TypeInfo
    {
    public:
        enum RawType : int
        {
            kNone = 0
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = kNone;
        }

        union
        {
            RawType eRawType;
            class IComplexType* pComplexTypeInfo;
        } uData;
    };

    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
    };

    class Variable
    {
    public:
        Variable() : uValue(0) {}

    private:
        void Assign(const Variable& arOther);
    public:
        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }

        TypeInfo varType;
        unsigned __int64 uValue;
    };

    class PropertyTypeInfo
    {
    public:
        enum Permissions : int
        {
            kReadOnly = 0
        };

        PropertyTypeInfo()
            : sParentObjName()
            , sPropertyName()
            , kType()
            , ePermissions(kReadOnly)
            , kGetFunction()
            , kSetFunction()
            , uiAutoVarIndex(0xffffffff)
            , uiUserFlags(0)
            , sDocString(BSShaderDataEmptyPath())
        {
        }

        PropertyTypeInfo& operator=(const PropertyTypeInfo& arOther);

        BSFixedString sParentObjName;
        BSFixedString sPropertyName;
        TypeInfo kType;
        Permissions ePermissions;
        BSTSmartPointer<IFunction> kGetFunction;
        BSTSmartPointer<IFunction> kSetFunction;
        unsigned int uiAutoVarIndex;
        unsigned int uiUserFlags;
        BSFixedString sDocString;
    };

    class ObjectTypeInfo;

    namespace Internal
    {
        struct LinkedType
        {
            BSFixedString sName;
            BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
            BSTScrapHashMap<BSFixedString, unsigned char> UserFlagCrossRef;
            BSFixedString sDocString;
            BSTScrapHashMap<BSFixedString, TypeInfo> VariablesTypes;
            BSTScrapHashMap<BSFixedString, unsigned int> VariablesFlags;
            BSTScrapHashMap<BSFixedString, bool> VariableConst;
            BSTScrapHashMap<BSFixedString, unsigned int> VariableOrder;
            BSTScrapHashMap<BSFixedString, PropertyTypeInfo> Properties;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction> > StaticFunctions;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction> > EmptyState;
            BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction> >*> States;
            BSScrapArray<BSTSmartPointer<PropertyGroupInfo> > PropertyGroupsA;
            BSFixedString sInitialState;
            BSTScrapHashMap<BSFixedString, Variable> InitialValues;
            unsigned int uiUserFlags;
            bool bValid;
            bool bConst;
        };
    }

    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum LinkValidState : int
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        class UserFlagInfo
        {
        public:
            UserFlagInfo(const BSFixedString& arName, bool abSetOnObject)
            {
                new (&uiData) BSFixedString(arName);
                uiData |= static_cast<unsigned __int64>(abSetOnObject);
            }

            unsigned __int64 uiData;
        };

        struct VariableInfo
        {
            BSFixedString name;
            TypeInfo type;
            bool isConst;
        };

        struct InitialValueInfo
        {
            explicit InitialValueInfo(unsigned int auiVarIndex)
                : uiVariableIndex(auiVarIndex)
                , initialValue()
            {
            }
            unsigned int uiVariableIndex;
            Variable initialValue;
        };

        struct PropertyInfo
        {
            BSFixedString name;
            PropertyTypeInfo info;
        };

        struct NamedStateInfo
        {
            BSFixedString name;
            unsigned int uiMemberFunctionCount : 9;
            unsigned int uiMemberFunctionOffset : 23;
        };

        struct UnlinkedNativeFunction
        {
            UnlinkedNativeFunction* pNext;
            BSTSmartPointer<IFunction> spFunc;
        };

        bool QLinked() const { return eLinkedValid == LINKED_INVALID || eLinkedValid == LINKED_VALID; }
        UserFlagInfo* QUserFlags()
        {
            return static_cast<UserFlagInfo*>(pData);
        }
        VariableInfo* QVariables()
        {
            return reinterpret_cast<VariableInfo*>(QUserFlags() + uiUserFlagCount);
        }
        InitialValueInfo* QInitialValues()
        {
            return reinterpret_cast<InitialValueInfo*>(QVariables() + uiVariableCount);
        }
        PropertyInfo* QProperties()
        {
            return reinterpret_cast<PropertyInfo*>(QInitialValues() + uiInitialValueCount);
        }
        BSTSmartPointer<IFunction>* QStaticFunctions()
        {
            return reinterpret_cast<BSTSmartPointer<IFunction>*>(QProperties() + uiPropertyCount);
        }
        BSTSmartPointer<IFunction>* QEmptyStateMemberFunctions()
        {
            return QStaticFunctions() + uiStaticFunctionCount;
        }
        NamedStateInfo* QNamedStates()
        {
            return reinterpret_cast<NamedStateInfo*>(QEmptyStateMemberFunctions() + uiEmptyStateMemberFunctionCount);
        }
        void* QVariableUserFlags()
        {
            return (QNamedStates() + uiNamedStateCount);
        }

    private:
        template <class T>
        T* BinarySearch(T* apArray, unsigned int auiCount, const char* apName) const
        {
            T* pResult = nullptr;
            if (auiCount)
            {
                unsigned int uiMax = auiCount;
                unsigned int uiMin = 0;
                do
                {
                    unsigned int uiMid = (uiMin + uiMax) >> 1;
                    T* pCandidate = apArray + uiMid;
                    int iCmp = _stricmp(apName, pCandidate->name.QString());
                    if (iCmp < 0)
                        uiMax = uiMid;
                    else if (iCmp > 0)
                        uiMin = uiMid + 1;
                    else
                        pResult = pCandidate;
                } while (uiMin < uiMax && !pResult);
            }
            return pResult;
        }

        NamedStateInfo* FindLinkedState(const char* apName)
        {
            return BinarySearch(QNamedStates(), uiNamedStateCount, apName);
        }

        template <class T>
        void QuickSortRecursive(T* apArray, unsigned int auiCount);

        bool BindNativeFunction(IFunction* apFunction, ErrorLogger& arErrorLogger);

        bool CopyFromLinkedData(const Internal::LinkedType& arLinkedData, ErrorLogger& arErrorLogger);
    public:

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator> kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };
}

// src: PC_PDB_2019 0x1426f51d0
bool BSScript::ObjectTypeInfo::CopyFromLinkedData(
    const Internal::LinkedType& arLinkedData,
    ErrorLogger& arErrorLogger)
{
    bool isValid = true;
    if (QLinked())
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "error: Trying to link class %s that's already linked. Ignoring second attempt. Use Clear(true) if you really want to replace the data.", sName.QString());
        {
            Internal::CachedErrorMessageImpl<char*> errorMessage(serrorText);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arErrorLogger, &errorMessage, 2);
        }
        isValid = false;
    }
    else
    {
        AutoMemContext autoMemContext(MC_VM_TYPES, false, __FILE__, __LINE__);

        UnlinkedNativeFunction* previousData = static_cast<UnlinkedNativeFunction*>(pData);
        pData = nullptr;

        pParentTypeInfo = arLinkedData.pParentTypeInfo;

        BSScrapArray<BSFixedString> userFlags(arLinkedData.UserFlagCrossRef.QSize());
        for (auto it = arLinkedData.UserFlagCrossRef.Begin();
             it != arLinkedData.UserFlagCrossRef.End(); ++it)
        {
            unsigned char ucIndex = 0;
            arLinkedData.UserFlagCrossRef.GetValue(it, ucIndex);
            while (userFlags.QSize() <= ucIndex)
                userFlags.Add();
            arLinkedData.UserFlagCrossRef.GetKey(it, userFlags[ucIndex]);
    }

    bConst = arLinkedData.bConst ? 1 : 0;
    sDocString = arLinkedData.sDocString;

    uiUserFlagCount = userFlags.QSize();
    uiVariableCount = arLinkedData.VariablesTypes.QSize();
    uiPropertyCount = arLinkedData.Properties.QSize();
    uiStaticFunctionCount = arLinkedData.StaticFunctions.QSize();
    uiEmptyStateMemberFunctionCount = arLinkedData.EmptyState.QSize();
    uiNamedStateCount = arLinkedData.States.QSize();
    uiInitialValueCount = arLinkedData.InitialValues.QSize();
    uiInitialState = uiNamedStateCount;

    if (uiUserFlagCount != userFlags.QSize())
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "error: Class %s overflowed the user flag count field while linking. The class is marked as invalid. A programmer must adjust the bit field sizes", sName.QString());
        {
            Internal::CachedErrorMessageImpl<char*> errorMessage(serrorText);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arErrorLogger, &errorMessage, 2);
        }
        isValid = false;
    }

    if (uiVariableCount != arLinkedData.VariablesTypes.QSize())
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "error: Class %s overflowed the variable count field while linking. The class is marked as invalid. A programmer must adjust the bit field sizes", sName.QString());
        {
            Internal::CachedErrorMessageImpl<char*> errorMessage(serrorText);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arErrorLogger, &errorMessage, 2);
        }
        isValid = false;
    }

    if (uiPropertyCount != (arLinkedData.Properties.uiSize - arLinkedData.Properties.uiFree))
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "error: Class %s overflowed the property count field while linking. The class is marked as invalid. A programmer must adjust the bit field sizes", sName.QString());
        {
            Internal::CachedErrorMessageImpl<char*> errorMessage(serrorText);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arErrorLogger, &errorMessage, 2);
        }
        isValid = false;
    }

    if (uiStaticFunctionCount != (arLinkedData.StaticFunctions.uiSize - arLinkedData.StaticFunctions.uiFree))
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "error: Class %s overflowed the static count field while linking. The class is marked as invalid. A programmer must adjust the bit field sizes", sName.QString());
        {
            Internal::CachedErrorMessageImpl<char*> errorMessage(serrorText);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arErrorLogger, &errorMessage, 2);
        }
        isValid = false;
    }

    if (uiEmptyStateMemberFunctionCount != arLinkedData.EmptyState.QSize())
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "error: Class %s overflowed the empty state function count field while linking. The class is marked as invalid. A programmer must adjust the bit field sizes", sName.QString());
        {
            Internal::CachedErrorMessageImpl<char*> errorMessage(serrorText);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arErrorLogger, &errorMessage, 2);
        }
        isValid = false;
    }

    if (uiNamedStateCount != arLinkedData.States.QSize() || uiInitialState != uiNamedStateCount)
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "error: Class %s overflowed the named state count field(s) while linking. The class is marked as invalid. A programmer must adjust the bit field sizes", sName.QString());
        {
            Internal::CachedErrorMessageImpl<char*> errorMessage(serrorText);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arErrorLogger, &errorMessage, 2);
        }
        isValid = false;
    }

    if (uiInitialValueCount != arLinkedData.InitialValues.QSize())
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "error: Class %s overflowed the initial value count field while linking. The class is marked as invalid. A programmer must adjust the bit field sizes", sName.QString());
        {
            Internal::CachedErrorMessageImpl<char*> errorMessage(serrorText);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arErrorLogger, &errorMessage, 2);
        }
        isValid = false;
    }

    unsigned int dataSize =
        uiUserFlagCount * static_cast<unsigned int>(sizeof(UserFlagInfo)) +
        uiVariableCount * static_cast<unsigned int>(sizeof(VariableInfo)) +
        uiInitialValueCount * static_cast<unsigned int>(sizeof(InitialValueInfo)) +
        uiPropertyCount * static_cast<unsigned int>(sizeof(PropertyInfo)) +
        uiStaticFunctionCount * static_cast<unsigned int>(sizeof(BSTSmartPointer<IFunction>)) +
        uiEmptyStateMemberFunctionCount * static_cast<unsigned int>(sizeof(BSTSmartPointer<IFunction>)) +
        uiNamedStateCount * static_cast<unsigned int>(sizeof(NamedStateInfo));

    unsigned int variableUserFlagMask = 0;
    for (auto it = arLinkedData.VariablesFlags.Begin();
         it != arLinkedData.VariablesFlags.End(); ++it)
    {
        unsigned int uiFlags = 0;
        arLinkedData.VariablesFlags.GetValue(it, uiFlags);
        variableUserFlagMask |= uiFlags;
    }
    uiVariableUserFlagCount = 0;
    while (variableUserFlagMask)
    {
        ++uiVariableUserFlagCount;
        variableUserFlagMask >>= 1;
    }

    dataSize += ((uiVariableCount * uiVariableUserFlagCount + 31) >> 3) & 0x1ffffffc;
    const unsigned int memberFunctionOffset = dataSize;

    for (auto it = arLinkedData.States.Begin();
         it != arLinkedData.States.End(); ++it)
    {
        BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction> >* stateFunctions = nullptr;
        arLinkedData.States.GetValue(it, stateFunctions);
        NamedStateInfo state;
        state.uiMemberFunctionCount = stateFunctions->QSize();
        if (state.uiMemberFunctionCount != stateFunctions->QSize())
        {
            BSFixedString sstateName;
            arLinkedData.States.GetKey(it, sstateName);
            char serrorText[1024];
            FormatTextBuffer(serrorText, sizeof(serrorText), "error: Class %s overflowed the function count field of state '%s' while linking. The class is marked as invalid. A programmer must adjust the bit field sizes",
                             sName.QString(), sstateName.QString());
            {
                Internal::CachedErrorMessageImpl<char*> errorMessage(serrorText);
                BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arErrorLogger, &errorMessage, 2);
            }
            isValid = false;
        }
        dataSize += stateFunctions->QSize() * sizeof(BSTSmartPointer<IFunction>);
    }

    if (!isValid)
    {
        uiUserFlagCount = 0;
        uiVariableCount = 0;
        uiVariableUserFlagCount = 0;
        uiInitialValueCount = 0;
        uiPropertyCount = 0;
        uiStaticFunctionCount = 0;
        uiEmptyStateMemberFunctionCount = 0;
        uiNamedStateCount = 0;
        uiInitialState = 0;
    }
    else
    {
            pData = MemoryManager::Instance().Allocate(dataSize, 0, false);

            UserFlagInfo* destUserFlags = QUserFlags();
            VariableInfo* destVariables = QVariables();
            InitialValueInfo* destInitialValues = QInitialValues();
            PropertyInfo* destProperties = QProperties();
            BSTSmartPointer<IFunction>* destStaticFunctions = QStaticFunctions();
            BSTSmartPointer<IFunction>* destEmptyFunctions = QEmptyStateMemberFunctions();
            NamedStateInfo* destNamedStates = QNamedStates();
            unsigned char* destVariableUserFlags = static_cast<unsigned char*>(QVariableUserFlags());

            for (unsigned int i = 0; i < uiUserFlagCount; ++i)
            {
                new (&destUserFlags[i]) UserFlagInfo(userFlags[i], ((arLinkedData.uiUserFlags >> i) & 1) != 0);
            }

            {
                VariableInfo* dest = destVariables;
                for (auto it = arLinkedData.VariablesTypes.Begin(), itEnd = arLinkedData.VariablesTypes.End();
                     it != itEnd; ++it, ++dest)
                {
                    new (dest) VariableInfo();
                    arLinkedData.VariablesTypes.GetAt(it, dest->name, dest->type);
                    arLinkedData.VariableConst.GetAt(dest->name, dest->isConst);
                }
                if (uiVariableCount > 1)
                    QuickSortRecursive(destVariables, uiVariableCount);
            }

            {
                InitialValueInfo* dest = destInitialValues;
                for (auto it = arLinkedData.InitialValues.Begin(), itEnd = arLinkedData.InitialValues.End();
                     it != itEnd; ++it, ++dest)
                {
                    BSFixedString sname;
                    arLinkedData.InitialValues.GetKey(it, sname);
                    unsigned int uiIndex = 0;
                    arLinkedData.VariableOrder.GetAt(sname, uiIndex);
                    InitialValueInfo* pInitVal = new (dest) InitialValueInfo(uiIndex);
                    arLinkedData.InitialValues.GetValue(it, pInitVal->initialValue);
                }
            }

            {
                PropertyInfo* dest = destProperties;
                for (auto it = arLinkedData.Properties.Begin(), itEnd = arLinkedData.Properties.End();
                     it != itEnd; ++it, ++dest)
                {
                    new (dest) PropertyInfo();
                    arLinkedData.Properties.GetAt(it, dest->name, dest->info);
                }
                if (uiPropertyCount > 1)
                    QuickSortRecursive(destProperties, uiPropertyCount);
            }

            {
                BSTSmartPointer<IFunction>* dest = destStaticFunctions;
                for (auto it = arLinkedData.StaticFunctions.Begin(), itEnd = arLinkedData.StaticFunctions.End();
                     it != itEnd; ++it, ++dest)
                {
                    new (dest) BSTSmartPointer<IFunction>();
                    arLinkedData.StaticFunctions.GetValue(it, *dest);
                }
                if (uiStaticFunctionCount > 1)
                    QuickSortRecursive(destStaticFunctions, uiStaticFunctionCount);
            }

            {
                BSTSmartPointer<IFunction>* dest = destEmptyFunctions;
                for (auto it = arLinkedData.EmptyState.Begin(), itEnd = arLinkedData.EmptyState.End();
                     it != itEnd; ++it, ++dest)
                {
                    new (dest) BSTSmartPointer<IFunction>();
                    arLinkedData.EmptyState.GetValue(it, *dest);
                }
                if (uiEmptyStateMemberFunctionCount > 1)
                    QuickSortRecursive(destEmptyFunctions, uiEmptyStateMemberFunctionCount);
            }

            if (uiVariableUserFlagCount)
            {
                unsigned __int64* pCurWord = reinterpret_cast<unsigned __int64*>(destVariableUserFlags);
                unsigned __int64 uiBitPos = 0;
                VariableInfo* pVarEnd = destVariables + uiVariableCount;
                for (VariableInfo* pVar = destVariables; pVar != pVarEnd; ++pVar)
                {
                    unsigned int uiFlags = 0;
                    arLinkedData.VariablesFlags.GetAt(pVar->name, uiFlags);
                    if (uiVariableUserFlagCount == 32)
                    {
                        unsigned __int64 uiMask = 0xffffffffull;
                        unsigned __int64 uiVal = static_cast<unsigned __int64>(uiFlags) & uiMask;
                        unsigned __int64 uiNextPos = uiBitPos + 32;
                        *pCurWord = (*pCurWord & ~(uiMask << uiBitPos)) | (uiVal << uiBitPos);
                        if (uiNextPos > 64)
                        {
                            unsigned __int64 uiShift = 64 - uiBitPos;
                            pCurWord[1] = (pCurWord[1] & ~(uiMask >> uiShift)) | (uiVal >> uiShift);
                        }
                        uiBitPos = uiNextPos & 63;
                        pCurWord += uiNextPos >> 6;
                    }
                    else
                    {
                        unsigned __int64 uiBits = uiVariableUserFlagCount;
                        unsigned __int64 uiMask = (1ull << uiBits) - 1ull;
                        unsigned __int64 uiVal = uiFlags & uiMask;
                        unsigned __int64 uiNextPos = uiBits + uiBitPos;
                        *pCurWord = (*pCurWord & ~(uiMask << uiBitPos)) | (uiVal << uiBitPos);
                        if (uiNextPos > 64)
                        {
                            unsigned __int64 uiShift = 64 - uiBitPos;
                            pCurWord[1] = (pCurWord[1] & ~(uiMask >> uiShift)) | (uiVal >> uiShift);
                        }
                        uiBitPos = uiNextPos & 63;
                        pCurWord += uiNextPos >> 6;
                    }
                }
                unsigned __int64 uiMod = uiBitPos & 31;
                if (uiMod)
                {
                    unsigned __int64 uiRem = 32 - uiMod;
                    unsigned __int64 uiMask = (1ull << uiRem) - 1ull;
                    unsigned __int64 uiVal = 0;
                    *pCurWord = (*pCurWord & ~(uiMask << uiBitPos)) | (uiVal << uiBitPos);
                    unsigned __int64 uiNextPos = uiBitPos + uiRem;
                    if (uiNextPos > 64)
                    {
                        unsigned __int64 uiShift = 64 - uiBitPos;
                        pCurWord[1] = (pCurWord[1] & ~(uiMask >> uiShift)) | (uiVal >> uiShift);
                    }
                }
            }

            {
                NamedStateInfo* dest = destNamedStates;
                for (auto it = arLinkedData.States.Begin(), itEnd = arLinkedData.States.End();
                     it != itEnd; ++it, ++dest)
                {
                    new (dest) NamedStateInfo();
                    arLinkedData.States.GetKey(it, dest->name);
                }
                if (uiNamedStateCount > 1)
                    QuickSortRecursive(destNamedStates, uiNamedStateCount);
            }

            BSTSmartPointer<IFunction>* memberCursor =
                reinterpret_cast<BSTSmartPointer<IFunction>*>(
                    static_cast<char*>(pData) + memberFunctionOffset);
            NamedStateInfo* destEnd = destNamedStates + uiNamedStateCount;
            for (NamedStateInfo* dest = destNamedStates; dest != destEnd; ++dest)
            {
                BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction> >* stateFunctions = nullptr;
                arLinkedData.States.GetAt(dest->name, stateFunctions);
                dest->uiMemberFunctionCount = stateFunctions->QSize();
                dest->uiMemberFunctionOffset =
                    static_cast<unsigned int>(
                        reinterpret_cast<char*>(memberCursor) - reinterpret_cast<char*>(dest));
                BSTSmartPointer<IFunction>* destFunctions = memberCursor;
                for (auto it = stateFunctions->Begin(), itEnd = stateFunctions->End();
                     it != itEnd; ++it, ++destFunctions)
                {
                    new (destFunctions) BSTSmartPointer<IFunction>();
                    stateFunctions->GetValue(it, *destFunctions);
                }
                if (stateFunctions->QSize() > 1)
                    QuickSortRecursive(memberCursor, stateFunctions->QSize());
                memberCursor = destFunctions;
            }

            if (arLinkedData.sInitialState.pData != BSShaderDataEmptyPath().pData)
            {
                NamedStateInfo* foundState = FindLinkedState(arLinkedData.sInitialState.QString());
                if (foundState)
                    uiInitialState = static_cast<unsigned int>(foundState - destNamedStates);
            }

            if (arLinkedData.PropertyGroupsA.QSize() > 0)
                arLinkedData.PropertyGroupsA.CopyTo(kPropertyGroups);
    }

    eLinkedValid = (isValid && arLinkedData.bValid) ? LINKED_VALID : LINKED_INVALID;

    for (UnlinkedNativeFunction* node = previousData; node; )
    {
        if (isValid)
            BindNativeFunction(node->spFunc.pPtr, arErrorLogger);
        UnlinkedNativeFunction* next = node->pNext;
        delete node;
        node = next;
    }
    }

    return isValid;
}
