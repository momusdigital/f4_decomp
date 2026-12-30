// Functions of bsscript/BSScriptStructTypeInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/FixedStr.h"
#include "shared/HashMap.h"
#include "shared/MapEntry.h"
#include "shared/ScatterTable.h"
#include "BSFixedString.h"
#include "shared/HashEntry.h"
#include "shared/ScatterEntry.h"
#include "BSTArray_inst.h"
#include "shared/StringHandle.h"
#include "enums/BSContainer.h"

// @f4 0x142719c50  bsscript/BSScriptStructTypeInfo.cpp:17
namespace ns_BSScript_StructTypeInfo_dtor {
extern "C" void* BSScript_StructTypeInfo_vftable;
extern "C" void BSTScatterTableBase_dtor_BSFixedString_uint(void* self);
extern "C" void BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScript_IComplexType_dtor(void* self);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct StructTypeInfo {
    void* vtable;
    uint64_t unk08;
    RefCounted* ref18;
    uint64_t unk20[4];
    uint64_t unk40;
};

extern "C" void BSScript_StructTypeInfo_dtor(StructTypeInfo* self)
{
    self->vtable = &BSScript_StructTypeInfo_vftable;
    BSTScatterTableBase_dtor_BSFixedString_uint(reinterpret_cast<uint8_t*>(self) + 0x40);
    BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    RefCounted* ref = *reinterpret_cast<RefCounted**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(RefCounted*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSScript_IComplexType_dtor(self);
}
}   // namespace ns_BSScript_StructTypeInfo_dtor

// @f4 0x142719cb0  bsscript/BSScriptStructTypeInfo.cpp:24
namespace ns_BSScript_StructTypeInfo_GetRawType {
namespace BSScript {
class StructTypeInfo;
class TypeInfo {
public:
    enum class RawType : uint32_t { kObject = 1, kStruct = 7 };
};

// src: RTTI and the modding community script type interface.
TypeInfo::RawType GetRawType(const StructTypeInfo*)
{
    return TypeInfo::RawType::kStruct;
}
}
}   // namespace ns_BSScript_StructTypeInfo_GetRawType

// @f4 0x142719cc0  bsscript/BSScriptStructTypeInfo.cpp:34
namespace ns_BSScript_StructTypeInfo_GetUserFlagValue {
struct StructTypeInfo {
    char pad00[0x18];
    void* child;       // 18
    char pad20[0x48];
    int32_t state;     // 68
    uint64_t BSScript_StructTypeInfo_GetUserFlagValue(void* unused, bool force);
};

uint64_t BSScript_ObjectTypeInfo_GetUserFlagValue(void* child);

uint64_t StructTypeInfo::BSScript_StructTypeInfo_GetUserFlagValue(void* asFlagName, bool abCheckValid)
{
    if (state == 3 || !abCheckValid) {
        void* c = child;
        if (c)
            return BSScript_ObjectTypeInfo_GetUserFlagValue(c);
    }
    return 0;
}
}   // namespace ns_BSScript_StructTypeInfo_GetUserFlagValue

// @f4 0x142719cf0  bsscript/BSScriptStructTypeInfo.cpp:46
namespace ns_BSScript_StructTypeInfo_HasVariable {
struct StructTypeInfo {
    char pad00[0x40];
    char member[0x28];  // 40
    int32_t state;      // 68
    bool HasVariable(void* key, bool flag);
};
bool BSTScatterTableBase_QContainsKeyImpl_BSFixedString_uint(void* member, void* key, bool flag);

// False when not in state 3 and the flag is set; otherwise asks BSTScatterTableBase_QContainsKeyImpl_BSFixedString_uint for the member at +0x40.
bool StructTypeInfo::HasVariable(void* asName, bool abCheckValid)
{
    if (state != 3 && abCheckValid) {
        return false;
    }
    return BSTScatterTableBase_QContainsKeyImpl_BSFixedString_uint(member, asName, abCheckValid);
}
}   // namespace ns_BSScript_StructTypeInfo_HasVariable

// @f4 0x142719d10  bsscript/BSScriptStructTypeInfo.cpp:58
namespace ns_BSScript_StructTypeInfo_GetVariable {
// src: PC_PDB_2019 0x142719d10
// BSScript/BSScriptStructTypeInfo.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};
class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int uiIndex) const { return ((T*)this->data)[uiIndex]; }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;
    class IComplexType;

    // src: modding community (raw type values)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoneType,
            kObjectType,
            kStringType,
            kIntType,
            kFloatType,
            kBoolType,
            kVarType,
            kStructType
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = kNoneType;
        }

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: modding community (layout)
    class Variable
    {
    public:
        TypeInfo kVarType;
        union
        {
            int i;
            float f;
            bool b;
            void* p;
        } kValue;
    };

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        // src: modding community (layout)
        struct StructVar
        {
            Variable kInitialValue;
            TypeInfo kVarType;
            BSFixedString sDocString;
            unsigned int uiUserFlags;
            bool bConst;
        };
        enum LinkValidState
        {
            kLinkValidState_NotLinked,
            kLinkValidState_CurrentlyLinking,
            kLinkValidState_LinkedInvalid,
            kLinkValidState_LinkedValid
        };

        TypeInfo GetVariable(const BSFixedString& asName, bool abCheckValid) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

BSScript::TypeInfo BSScript::StructTypeInfo::GetVariable(const BSFixedString& asName, bool abCheckValid) const
{
    TypeInfo kResult;
    if (eLinkedValid == kLinkValidState_LinkedValid || !abCheckValid)
    {
        unsigned int uiIndex;
        if (VarNameIndexMap.GetValue(asName, uiIndex) && uiIndex < VariablesA.size)
            kResult = VariablesA[uiIndex].kVarType;
    }
    return kResult;
}
}   // namespace ns_BSScript_StructTypeInfo_GetVariable

// @f4 0x142719de0  bsscript/BSScriptStructTypeInfo.cpp:74
namespace ns_BSScript_StructTypeInfo_GetVariableUserFlags {
// A bucket of the map: a 64-bit key, the index of the record it names, and the
// next bucket of the chain.  src: reasoned name
struct MapEntry
{
    uint64_t  m_uiKey;     // +0x00
    uint32_t  m_uiIndex;   // +0x08
    uint32_t  m_uiPad0c;
    MapEntry* m_pNext;     // +0x10
};

// The map header.  src: reasoned name
struct StructTypeInfo
{
    uint8_t   m_auGap00[0x20];
    void*     m_pArray;         // +0x20
    uint8_t   m_auGap28[0x08];
    uint32_t  m_uiArrayCount;   // +0x30
    uint8_t   m_auGap34[0x10];
    uint32_t  m_uiBucketCount;  // +0x44
    uint8_t   m_auGap48[0x08];
    MapEntry* m_pEnd;           // +0x50
    uint8_t   m_auGap58[0x08];
    MapEntry* m_pBuckets;       // +0x60
    uint32_t  m_uiState;        // +0x68
    uint32_t GetVariableUserFlags(const uint64_t* pKey, bool bSkip);
};

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* pOut, uint64_t uiKey, uint32_t uiSeed);

// Walks one bucket chain and reports the matching bucket.  src: reasoned name
static __forceinline bool FindEntry(StructTypeInfo* self, uint32_t uiHash, const uint64_t* pKey,
                                    MapEntry** ppFound)
{
    MapEntry* pEntry = self->m_pBuckets;
    MapEntry* pMatch = 0;
    if (pEntry != 0)
    {
        pEntry += (self->m_uiBucketCount - 1) & uiHash;
        if (pEntry != 0 && pEntry->m_pNext != 0)
        {
            do
            {
                if (pEntry->m_uiKey == *pKey)
                {
                    pMatch = pEntry;
                    break;
                }
                pEntry = pEntry->m_pNext;
            } while (pEntry != 0 && pEntry != self->m_pEnd);
        }
    }

    bool bFound = pMatch != 0;
    if (bFound)
        *ppFound = pMatch;
    return bFound;
}

// One record of the array the map indexes into.  src: reasoned name
struct MapRecord
{
    uint64_t m_au000[4];    // +0x00
    uint32_t m_uiField20;   // +0x20
    uint32_t m_uiPad24;
};

// Looks the key up and returns the stride field of the record it names.
// src: reasoned name
uint32_t StructTypeInfo::GetVariableUserFlags(const uint64_t* asName, bool abCheckValid)
{
    if (m_uiState == 3 || !abCheckValid)
    {
        uint32_t uiHash;
        BSCRC32_GenerateCRC_uint64(&uiHash, *asName, 0);

        MapEntry* pFound = 0;
        if (FindEntry(this, uiHash, asName, &pFound))
        {
            uint32_t uiIndex = pFound->m_uiIndex;
            if (uiIndex < m_uiArrayCount)
                return ((MapRecord*)m_pArray)[uiIndex].m_uiField20;
        }
    }

    return 0;
}
}   // namespace ns_BSScript_StructTypeInfo_GetVariableUserFlags

// @f4 0x142719e90  bsscript/BSScriptStructTypeInfo.cpp:90
namespace ns_BSScript_StructTypeInfo_GetVariableIsConst_BSFixedString {
// src: PC_PDB_2019 0x142719e90
// BSScript/BSScriptStructTypeInfo.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};
class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int uiIndex) const { return ((T*)this->data)[uiIndex]; }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;

    // src: modding community (layout)
    class TypeInfo
    {
    public:
        unsigned __int64 uiRawType;
    };

    // src: modding community (layout)
    class Variable
    {
    public:
        TypeInfo kVarType;
        union
        {
            int i;
            float f;
            bool b;
            void* p;
        } kValue;
    };

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        // src: modding community (layout)
        struct StructVar
        {
            Variable kInitialValue;
            TypeInfo kVarType;
            BSFixedString sDocString;
            unsigned int uiUserFlags;
            bool bConst;
        };
        enum LinkValidState
        {
            kLinkValidState_NotLinked,
            kLinkValidState_CurrentlyLinking,
            kLinkValidState_LinkedInvalid,
            kLinkValidState_LinkedValid
        };

        bool GetVariableIsConst(const BSFixedString& asName, bool abCheckValid) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

bool BSScript::StructTypeInfo::GetVariableIsConst(const BSFixedString& asName, bool abCheckValid) const
{
    if (eLinkedValid == kLinkValidState_LinkedValid || !abCheckValid)
    {
        unsigned int uiIndex;
        if (VarNameIndexMap.GetValue(asName, uiIndex) && uiIndex < VariablesA.size)
            return VariablesA[uiIndex].bConst;
    }
    return false;
}
}   // namespace ns_BSScript_StructTypeInfo_GetVariableIsConst_BSFixedString

// @f4 0x142719f50  bsscript/BSScriptStructTypeInfo.cpp:106
namespace ns_BSScript_StructTypeInfo_GetVariableIsConst_uint {
struct Entry {
    char pad00[0x24];
    bool flag;  // 24
    char pad25[3];
};
struct StructTypeInfo {
    char pad00[0x20];
    Entry* entries;  // 20
    char pad28[8];
    uint32_t count;            // 30
    char pad34[0x34];
    int32_t state;             // 68
    bool GetVariableIsConst(uint32_t index, bool any);
};

// The flag of entry index; false when out of range, or when "any" is set outside state 3.
bool StructTypeInfo::GetVariableIsConst(uint32_t auiVarIndex, bool abCheckValid)
{
    if (state != 3 && abCheckValid) {
        return false;
    }
    if (auiVarIndex < count) {
        return entries[auiVarIndex].flag;
    }
    return false;
}
}   // namespace ns_BSScript_StructTypeInfo_GetVariableIsConst_uint

// @f4 0x142719f80  bsscript/BSScriptStructTypeInfo.cpp:122
namespace ns_BSScript_StructTypeInfo_VariableHasUserFlag {
extern "C" int BSScript_ObjectTypeInfo_GetUserFlagValue(void* self, void* a, uint8_t b);
extern "C" int BSScript_StructTypeInfo_GetVariableUserFlags(void* self, void* a, uint8_t b);

struct StructTypeInfo {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[0x48];
    int unk68;
};

extern "C" bool BSScript_StructTypeInfo_VariableHasUserFlag(StructTypeInfo* self, void* asName, void* asFlagName, bool abCheckValid)
{
    int ebp = 0;
    if (self->unk68 != 3 && abCheckValid != 0) {
        goto skip;
    }
    if (self->unk18 != nullptr) {
        ebp = BSScript_ObjectTypeInfo_GetUserFlagValue(self->unk18, asFlagName, abCheckValid);
    }
skip:
    int eax = BSScript_StructTypeInfo_GetVariableUserFlags(self, asName, abCheckValid);
    return (ebp & eax) != 0;
}
}   // namespace ns_BSScript_StructTypeInfo_VariableHasUserFlag

// @f4 0x14271a010  bsscript/BSScriptStructTypeInfo.cpp:132
namespace ns_BSScript_StructTypeInfo_GetVariableInitialValue {
// src: PC_PDB_2019 0x14271a010
// BSScript/BSScriptStructTypeInfo.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& kOther);
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }
    unsigned int QLength() const;

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() const { return (T*)this->data; }
    T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
    const T& GetAt(unsigned int uiIndex) const { return *(this->data + uiIndex); }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;
    class IComplexType;

    // src: modding community (raw type values)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoneType,
            kObjectType,
            kStringType,
            kIntType,
            kFloatType,
            kBoolType,
            kVarType,
            kStructType
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = kNoneType;
        }

        RawType GetRawType() const;

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    class Variable
    {
    public:
        Variable& operator=(const Variable& kOther)
        {
            Assign(kOther);
            return *this;
        }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Assign(const Variable& kOther);
    };

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        // src: modding community (layout)
        struct StructVar
        {
            Variable kInitialValue;
            TypeInfo kVarType;
            BSFixedString sDocString;
            unsigned int uiUserFlags;
            bool bConst;
        };
        enum LinkValidState
        {
            kLinkValidState_NotLinked,
            kLinkValidState_CurrentlyLinking,
            kLinkValidState_LinkedInvalid,
            kLinkValidState_LinkedValid
        };

        bool GetVariableInitialValue(const BSFixedString& asName, Variable& arInitialValue, bool abCheckValid) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

bool BSScript::StructTypeInfo::GetVariableInitialValue(const BSFixedString& asName, Variable& arInitialValue, bool abCheckValid) const
{
    bool bResult = false;
    if (eLinkedValid == kLinkValidState_LinkedValid || (!abCheckValid && eLinkedValid == kLinkValidState_LinkedInvalid))
    {
        unsigned int uiIndex;
        if (VarNameIndexMap.GetValue(asName, uiIndex) && uiIndex < VariablesA.size && VariablesA[uiIndex].kInitialValue.VarType.GetRawType() != TypeInfo::kNoneType)
        {
            bResult = true;
            arInitialValue = VariablesA[uiIndex].kInitialValue;
        }
    }
    return bResult;
}
}   // namespace ns_BSScript_StructTypeInfo_GetVariableInitialValue

// @f4 0x14271a110  bsscript/BSScriptStructTypeInfo.cpp:153
namespace ns_BSScript_StructTypeInfo_GetVariableDocString {
// src: PC_PDB_2019 0x14271a110
// BSScript/BSScriptStructTypeInfo.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& kOther);
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }
    unsigned int QLength() const;

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() const { return (T*)this->data; }
    T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
    const T& GetAt(unsigned int uiIndex) const { return *(this->data + uiIndex); }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;
    class IComplexType;

    // src: modding community (raw type values)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoneType,
            kObjectType,
            kStringType,
            kIntType,
            kFloatType,
            kBoolType,
            kVarType,
            kStructType
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = kNoneType;
        }

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: modding community (layout)
    class Variable
    {
    public:
        TypeInfo kVarType;
        union
        {
            int i;
            float f;
            bool b;
            void* p;
        } kValue;
    };

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        // src: modding community (layout)
        struct StructVar
        {
            Variable kInitialValue;
            TypeInfo kVarType;
            BSFixedString sDocString;
            unsigned int uiUserFlags;
            bool bConst;
        };
        enum LinkValidState
        {
            kLinkValidState_NotLinked,
            kLinkValidState_CurrentlyLinking,
            kLinkValidState_LinkedInvalid,
            kLinkValidState_LinkedValid
        };

        bool GetVariableDocString(const BSFixedString& asName, BSFixedString& arsDocString, bool abCheckValid) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

bool BSScript::StructTypeInfo::GetVariableDocString(const BSFixedString& asName, BSFixedString& arsDocString, bool abCheckValid) const
{
    bool bResult = false;
    if (eLinkedValid == kLinkValidState_LinkedValid || (!abCheckValid && eLinkedValid == kLinkValidState_LinkedInvalid))
    {
        unsigned int uiIndex;
        if (VarNameIndexMap.GetValue(asName, uiIndex) && uiIndex < VariablesA.size && VariablesA[uiIndex].sDocString.QLength() != 0)
        {
            bResult = true;
            arsDocString = VariablesA[uiIndex].sDocString;
        }
    }
    return bResult;
}
}   // namespace ns_BSScript_StructTypeInfo_GetVariableDocString

// @f4 0x14271a210  bsscript/BSScriptStructTypeInfo.cpp:173
namespace ns_BSScript_StructTypeInfo_GetNameForVariable {
// The state a lookup visitor carries: where to report, the value to look for and the key.
struct ValueFinder {
    bool* found;
    uint32_t* value;
    const void* key;
};

void BSTScatterTableBase_ForEachImpl_lambda_a6bb97b0(void* entries, ValueFinder* finder);

struct StructTypeInfo {
    uint8_t unk00[0x40];
    uint8_t entries[8];
    bool GetNameForVariable(const void* key, uint32_t value);
};

// True when the owner's entries hold value under key.
bool StructTypeInfo::GetNameForVariable(const void* arOutName, uint32_t auiMemberIndex) {
    bool bretVal = false;
    ValueFinder finder = { &bretVal, &auiMemberIndex, arOutName };
    BSTScatterTableBase_ForEachImpl_lambda_a6bb97b0(entries, &finder);
    return bretVal;
}
}   // namespace ns_BSScript_StructTypeInfo_GetNameForVariable

// @f4 0x14271a260  bsscript/BSScriptStructTypeInfo.cpp:188
namespace ns_BSScript_StructTypeInfo_GetVariableHash {
struct StructTypeInfo;

struct StructTypeInfo
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
    void GetVariableHash();
};

void BSTHashMapBase_CopyTo_BSFixedString_BSTDefaultScrapScatterTable(void*);

void StructTypeInfo::GetVariableHash()
{
    BSTHashMapBase_CopyTo_BSFixedString_BSTDefaultScrapScatterTable(&m38);
}
}   // namespace ns_BSScript_StructTypeInfo_GetVariableHash

// @f4 0x14271a3d0  bsscript/BSScriptStructTypeInfo.cpp:212
namespace ns_BSScript_StructTypeInfo_Clear {
// The engine's fixed string; only its destructor is used here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();

    void* m_data;
};

// One element of the 0x28-byte variable array.  src: reasoned name
struct ScriptVariable {
    uint8_t m_pad00[0x18];
    BSFixedString m_string;  // +0x18
    uint8_t m_pad20[0x08];
};

// One element of the 0x18-byte property array.  src: reasoned name
struct ScriptProperty {
    BSFixedString m_name;   // +0x00
    uint8_t m_pad08[0x08];  // +0x08
    void* m_field10;        // +0x10
};

// The script type object holding both arrays.  src: reasoned name
struct StructTypeInfo {
    uint8_t m_pad00[0x20];
    BSTArrayHeapAllocator m_alloc20;  // +0x20
    BSTArrayBase m_base30;            // +0x30
    uint8_t m_pad34[0x10];
    uint32_t m_count44;  // +0x44
    uint32_t m_field48;  // +0x48
    uint32_t m_field4c;  // +0x4c
    uint8_t m_pad50[0x10];
    ScriptProperty* m_data60;  // +0x60
};

// Destroys one script variable.  src: traced callee
extern "C" void BSScript_Variable_Cleanup(ScriptVariable* variable);
// Releases the property's value pair.  src: traced callee
extern "C" void BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint(ScriptProperty* property, void* value);

// Clears the type's variable array and property array.  src: reasoned name
void ClearScriptType(StructTypeInfo* self)
{
    ScriptVariable* variable = (ScriptVariable*)self->m_alloc20.data;
    if (variable != 0) {
        uint32_t count = self->m_base30.size;
        for (uint32_t i = 0; i < count; ++i) {
            variable->m_string.~BSFixedString();
            BSScript_Variable_Cleanup(variable);
            variable = (ScriptVariable*)((char*)variable + 0x28);
        }
        self->m_alloc20.Deallocate();
        self->m_base30.size = 0;
    }

    ScriptProperty* property = self->m_data60;
    if (property != 0) {
        uint32_t count = self->m_count44;
        while (count != 0) {
            --count;
            if (property->m_field10 != 0) {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint(property, &property->m_pad08);
                property->m_field10 = 0;
                property->m_name.~BSFixedString();
            }
            property = (ScriptProperty*)((char*)property + 0x18);
        }
    } else {
        self->m_count44 = 0;
    }

    uint32_t count = self->m_count44;
    self->m_field48 = count;
    self->m_field4c = count;
}
}   // namespace ns_BSScript_StructTypeInfo_Clear

// @f4 0x14271a4a0  bsscript/BSScriptStructTypeInfo.cpp:220
namespace ns_BSScript_StructTypeInfo_ReserveVarSize {
// Callees: array capacity grow (BSTArrayBase::SetAllocSize) and the scatter table reserve.
void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);
void BSTScatterTableBase_ReserveImpl_BSScriptStructTypeInfo(void* table, uint32_t count);

namespace BSScript {

// The variable array as laid out in StructTypeInfo: heap block, then the element count.
struct StructVarArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase count;
};

// Only the part of StructTypeInfo that ReserveVarSize touches.
class StructTypeInfo {
public:
    void ReserveVarSize(uint32_t aSize);

    uint8_t pad0[0x20];
    StructVarArray varsA;            // 0x20
    uint8_t pad1[0x8];               // 0x38
    uint8_t varNameIndexMap[0x40];   // 0x40
};

// src: PC_PDB_2019 0x14271a4a0
void StructTypeInfo::ReserveVarSize(uint32_t aSize)
{
    StructVarArray& arr = varsA;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr.heap);
        BSTArrayBase_SetAllocSize(&arr.count, &functor, arr.heap.capacity, aSize, 40);
    }
    return BSTScatterTableBase_ReserveImpl_BSScriptStructTypeInfo(varNameIndexMap, aSize);
}

}  // namespace BSScript
}   // namespace ns_BSScript_StructTypeInfo_ReserveVarSize

// @f4 0x14271a810  bsscript/BSScriptStructTypeInfo.cpp:176
namespace ns_BSScriptStructTypeInfo_lambda_a6bb97b0_operator_call {
struct Context {
    bool* matched;   // 00
    int32_t* key;    // 08
    void* result;    // 10
};
void BSFixedString_operator_assign(void* result, void* item);

// Records whether the value matches the key, copying the item into the result when it does; true while unmatched.
bool BSScriptStructTypeInfo_lambda_a6bb97b0_operator_call(Context* context, void* asName, int32_t auiIndex)
{
    *context->matched = auiIndex == *context->key;
    if (*context->matched) {
        BSFixedString_operator_assign(context->result, asName);
    }
    return *context->matched == 0;
}
}   // namespace ns_BSScriptStructTypeInfo_lambda_a6bb97b0_operator_call

// @f4 0x14271a870  bsscript/BSScriptStructTypeInfo.cpp:199
namespace ns_BSScriptStructTypeInfo_lambda_d578e8a3_operator_call {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// BSScript: writes a default value for one parameter type into the next
// argument slot of the calling stack.

struct TypeConversionCursor;

namespace BSScript
{
	class TypeInfo;
	class Variable;
}

int BSScriptStructTypeInfo_lambda_d578e8a3_operator_call(TypeConversionCursor* __restrict a_cursor, BSScript::TypeInfo* a_arg);

namespace BSScript
{
	class Variable
	{
	public:
		union Tag
		{
			uint64_t m_raw;   // 0x00
			struct
			{
				uint32_t m_type;   // 0x00
				int32_t m_pad;    // 0x04
			} m_parts;
		} m_tag;              // 0x00
		uint64_t m_value;     // 0x08

	private:
		friend int ns_BSScriptStructTypeInfo_lambda_d578e8a3_operator_call::BSScriptStructTypeInfo_lambda_d578e8a3_operator_call(TypeConversionCursor*, TypeInfo*);

		void Assign(const Variable& a_rhs);
	};

	class TypeInfo : public Variable
	{
	public:
		enum RawType : uint32_t
		{
			kNone = 0,
			kObject = 1,
			kString = 2,
			kInt = 3,
			kFloat = 4,
			kBool = 5,
			kArray = 6,
			kStruct = 7,
			kFunction = 8,
			kVar = 9,
			kObjectArray = 0x0B,
			kStringArray = 0x0C,
			kIntArray = 0x0Du,
			kFloatArray = 0x0E,
			kBoolArray = 0x0F,
			kArrayArray = 0x10,
			kStructArray = 0x11,
			kVarArray = 0x12
		};

		RawType GetRawType() const;
		uint32_t GetType() const { return m_tag.m_parts.m_type; }

		uint64_t m_unk10;   // 0x10
	};
}

struct TypeConversionCursor
{
	BSScript::Variable** m_cursor;
};

int BSScriptStructTypeInfo_lambda_d578e8a3_operator_call(TypeConversionCursor* __restrict a_cursor, BSScript::TypeInfo* aVar)
{
	unsigned int raw;
	raw = aVar->GetRawType();

	uint32_t type = aVar->m_tag.m_parts.m_type;
	if (raw == BSScript::TypeInfo::kNone ||
		(type = aVar->GetType(),
		 ((type >= BSScript::TypeInfo::kObjectArray &&
		   type <= BSScript::TypeInfo::kStructArray) ||
		  (type >= BSScript::TypeInfo::kVarArray &&
		   (aVar->GetType() & 1) != 0) ||
		  raw == BSScript::TypeInfo::kObject ||
		  (raw <= BSScript::TypeInfo::kStruct && raw >= BSScript::TypeInfo::kArray)) &&
		 aVar->m_value == 0))
	{
		BSScript::Variable* dst;
		dst = *a_cursor->m_cursor;
		if (dst)
		{
			dst->m_tag.m_raw = aVar->m_unk10;
			dst->m_value = 0;
		}
	}
	else
	{
		BSScript::Variable* __restrict dst = *a_cursor->m_cursor;
		if (dst != 0)
		{
			dst->m_tag.m_raw = 0;
			dst->m_value = 0;
			dst->m_tag.m_parts.m_type = BSScript::TypeInfo::kNone;
			dst->Assign(*aVar);
		}
	}

	*a_cursor->m_cursor += (int64_t)1;
	return BSContainer::Continue;
}
}   // namespace ns_BSScriptStructTypeInfo_lambda_d578e8a3_operator_call

// @f4 0x14271a910  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_BSFixedString_BSTDefaultScrapScatterTable {
// Private stand-ins for the engine types the shared headers do not carry yet.
// The owning object holds a name table at offset 0x08.

class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// One 24-byte entry of the table.
struct NameEntry {
    BSFixedString name;   // 0x00
    uint32_t      unk08;  // 0x08
    uint32_t      unk0c;  // 0x0c
    void*         ptr10;  // 0x10
};

struct NameTable {
    uint32_t   unk08;    // 0x08
    uint32_t   count;    // 0x0c
    uint32_t   unk10;    // 0x10
    uint32_t   unk14;    // 0x14
    void*      unk18;    // 0x18
    void*      heap;     // 0x20
    NameEntry* entries;  // 0x28
};

struct NameOwner {
    uint64_t  unk00;  // 0x00
    NameTable table;  // 0x08
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint_BSTScatterTableScrapAllocator(NameEntry* entry, void* value);
void ScrapHeap_Deallocate(void* heap, void* memory);
void BSTScatterTableBase_ForEachImpl_BSTDefaultScatterTable_BSTDefaultScrapScatterTable(NameTable* table, NameOwner** owner);

// src: BSTHashMapBase_CopyTo_BSFixedString_BSTDefaultScrapScatterTable
void BSTHashMapBase_CopyTo_BSFixedString_BSTDefaultScrapScatterTable(NameOwner* self, NameOwner* arRhs)
{
    if (self == arRhs)
        return;

    NameEntry* entry = arRhs->table.entries;
    if (entry != 0) {
        uint32_t count = arRhs->table.count;
        while (count > 0) {
            --count;
            if (entry->ptr10 != 0) {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint_BSTScatterTableScrapAllocator(entry, &entry->unk08);
                entry->ptr10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        ScrapHeap_Deallocate(arRhs->table.heap, arRhs->table.entries);
        arRhs->table.count = 0;
        arRhs->table.entries = 0;
    } else {
        arRhs->table.count = 0;
    }

    arRhs->table.unk10 = 0;
    arRhs->table.unk14 = 0;
    NameOwner* source = arRhs;
    BSTScatterTableBase_ForEachImpl_BSTDefaultScatterTable_BSTDefaultScrapScatterTable(&self->table, &source);
}
}   // namespace ns_BSTHashMapBase_CopyTo_BSFixedString_BSTDefaultScrapScatterTable

// @f4 0x14271a9e0  bscore/BSTArray.h:712
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t BSScriptStructTypeInfo_lambda_d578e8a3_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_StructTypeInfo(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_StructTypeInfo(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->BSScriptStructTypeInfo_lambda_d578e8a3_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x14271aa60  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSTDefaultScatterTable_BSTDefaultScrapScatterTable {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    uint64_t m_meta;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void BSCRC32_GenerateCRC_uint64(HashKey* hash, uint64_t key, uint32_t flags);
bool BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void BSTScatterTableBase_Rehash_BSFixedString_uint_BSTScatterTableScrapAllocator(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    BSCRC32_GenerateCRC_uint64(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            BSTScatterTableBase_Rehash_BSFixedString_uint_BSTScatterTableScrapAllocator(state);
        } while (!BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void BSTScatterTableBase_ForEachImpl_BSTDefaultScatterTable_BSTDefaultScrapScatterTable(HashTable* table, VisitOwner** aFunctor) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*aFunctor)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSTDefaultScatterTable_BSTDefaultScrapScatterTable

// @f4 0x14271ab80  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a6bb97b0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A string from the global string pool.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    // BSFixedString::QString  // src: modding community (Buffout 4 PDB)
    const char* BSFixedString_QString();
    // BSFixedString::operator=  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(BSFixedString& other);

    const char* data;
};

// A hash table: names to indexes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class IndexTable {
public:
    struct Entry {
        BSFixedString key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a6bb97b051858c242da228720124fdcb_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_a6bb97b0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_a6bb97b051858c242da228720124fdcb_: finds the name that has the wanted index (its type has no name in C++).
struct FindName {
    BSContainer::ForEachResult operator()(BSFixedString& key, uint32_t& index)
    {
        found = index == wanted;
        if (found) {
            name.BSFixedString_operator_assign(key);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& found;
    uint32_t& wanted;
    BSFixedString& name;
};

// Calls the functor on each used entry until it says to stop.
template <>
void IndexTable::BSTScatterTableBase_ForEachImpl_lambda_a6bb97b0<FindName>(FindName& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a6bb97b0

// @f4 0x14271ac40  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSFixedString_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_BSFixedString_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSFixedString_NoOpPreviousValueFunctor

// @f4 0x14271acb0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScriptStructTypeInfo {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_uint(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint32_t* value);

struct ScatterEntry {
    FixedStr key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_uint(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14271acb0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_uint(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_uint(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_uint(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptStructTypeInfo

// @f4 0x14271ae20  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedString_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptStructTypeInfo(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptStructTypeInfo(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_uint_BSTScatterTableKernel

// @f4 0x14271aee0
namespace ns_BSScript_StructTypeInfo_StructVar_ctor_BSScriptStructTypeInfo {
extern "C" void BSScript_Variable_Assign(void* self);
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct StructVar {
    uint32_t InitialValue_VarType_uData_eRawType;
    uint32_t unk04;
    uint64_t InitialValue_uiValue;
    uint64_t VarType;
    uint64_t sDocString;
    uint32_t uiUserFlags;
    uint8_t bIsConst;
};

extern "C" StructVar* BSScript_StructTypeInfo_StructVar_ctor_BSScriptStructTypeInfo(StructVar* self, StructVar* src)
{
    uint64_t zero = 0;
    *(uint64_t*)self = zero;
    self->InitialValue_VarType_uData_eRawType = 0;
    self->InitialValue_uiValue = zero;
    BSScript_Variable_Assign(self);
    self->VarType = src->VarType;
    BSFixedString_ctor_2(&self->sDocString, &src->sDocString);
    self->uiUserFlags = src->uiUserFlags;
    self->bIsConst = src->bIsConst;
    return self;
}
}   // namespace ns_BSScript_StructTypeInfo_StructVar_ctor_BSScriptStructTypeInfo

// @f4 0x14271af30  bsscript/BSScriptStructTypeInfo.h:38
namespace ns_BSScript_StructTypeInfo_StructVar_ctor_TypeInfo {
class BSFixedString;

void BSFixedString_ctor_2(void* string, const BSFixedString& other); // copy constructor

// A value's type: a small type code, or a pointer to a complex type.
union TypeInfo
{
    TypeInfo() {}
    TypeInfo(uint32_t code)
    {
        raw = 0;
        this->code = code;
    }

    uint32_t code;
    uint64_t raw;
};

struct Variable
{
    void BSScript_Variable_Assign(const Variable* other); // assignment
    void BSScript_Variable_Cleanup();                                // destructor

    TypeInfo type;  // 0x00
    uint64_t           value; // 0x08
};

struct StructVar
{
    StructVar* BSScript_StructTypeInfo_StructVar_ctor_TypeInfo(void* const& owner, uint32_t index, bool flag, Variable* value, const BSFixedString& name);

    Variable value; // 0x00
    void*              VarType; // 0x10
    void*              sDocString;  // 0x18, a BSFixedString
    uint32_t           uiUserFlags; // 0x20
    bool               bIsConst;  // 0x24
};

// Constructor, written out by hand; the value is passed by value and destroyed here.
StructVar* StructVar::BSScript_StructTypeInfo_StructVar_ctor_TypeInfo(void* const& aType, uint32_t auiUserFlags, bool abIsConst, Variable* aInitialValue, const BSFixedString& asDocString)
{
    this->value.type.TypeInfo::TypeInfo(0);
    this->value.value = 0;
    this->value.BSScript_Variable_Assign(aInitialValue);
    this->VarType = aType;
    BSFixedString_ctor_2(&this->sDocString, asDocString);
    this->uiUserFlags = auiUserFlags;
    this->bIsConst = abIsConst;
    aInitialValue->BSScript_Variable_Cleanup();
    return this;
}
}   // namespace ns_BSScript_StructTypeInfo_StructVar_ctor_TypeInfo

// @f4 0x14271afb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_dtor {
// The name member of an entry (released by its own helper).
struct EntryName
{
    void* data;
};

// One 0x28-byte entry: a value at the start and a name at +0x18.
struct ValueEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    EntryName name;
    uint64_t unk20;
};

void BSFixedString_dtor(EntryName* name);
void BSScript_Variable_Cleanup(ValueEntry* entry);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A heap array of value entries.
struct ValueEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_dtor();
};

// Destroys every entry, frees the block, then runs the base destructors.
void ValueEntryArray::BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_dtor()
{
    ValueEntry* items = static_cast<ValueEntry*>(data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            BSFixedString_dtor(&items[i].name);
            BSScript_Variable_Cleanup(&items[i]);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_dtor

// @f4 0x14271b030
extern "C" {
    void BSFixedString_dtor(void* param);
    void BSScript_Variable_Cleanup(void* param);
}

void BSScript_StructTypeInfo_StructVar_dtor(void* param) {
    BSFixedString_dtor((uint8_t*)param + 0x18);
    BSScript_Variable_Cleanup(param);
}

// @f4 0x14271b060
namespace ns_BSScript_StructTypeInfo_StructVar_operator_assign {
extern "C" void BSScript_Variable_Assign(void* self, void* other);
extern "C" void BSFixedString_operator_assign(void* self, void* other);

extern "C" void* BSScript_StructTypeInfo_StructVar_operator_assign(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    BSScript_Variable_Assign(self, other);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    BSFixedString_operator_assign(dst + 0x18, src + 0x18);
    *reinterpret_cast<uint32_t*>(dst + 0x20) = *reinterpret_cast<uint32_t*>(src + 0x20);
    dst[0x24] = src[0x24];
    return self;
}
}   // namespace ns_BSScript_StructTypeInfo_StructVar_operator_assign

// @f4 0x14271b0f0  bscore/bsthashmap.h:435
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uint(void*);

int BSTHashMapBase_CopyKV_operator_call_BSFixedString_BSTDefaultScrapScatterTable(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uint(v1);
    return 1;
}

// @f4 0x14271b110
namespace ns_BSScript_StructTypeInfo_scalar_deleting_dtor {
// Reference: saved FNV nimaterialcolorcontroller.cpp scalar-deleting retained-member teardown; target member sequence independently resolved.
struct ObjectTypeInfo {virtual ~ObjectTypeInfo();long count;};inline void Release(ObjectTypeInfo* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct BSFixedString {void* data;~BSFixedString();};
struct Member20 {void* field0;void* field8;void* field10;void* field18;void BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_dtor();};
struct Member40 {void* field0;void BSTScatterTableBase_dtor_BSFixedString_uint();};
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;extern const unsigned char BSScript_StructTypeInfo_vftable[];
namespace BSScript {
// src: original RTTI StructTypeInfo under BSScript. ABI storage prefix; member40 extent not asserted.
struct StructTypeInfo {const void* vtable;void* field8;BSFixedString name;ObjectTypeInfo* child;Member20 member20;Member40 member40;void BSScript_IComplexType_dtor();StructTypeInfo* BSScript_StructTypeInfo_scalar_deleting_dtor(unsigned);};
StructTypeInfo* StructTypeInfo::BSScript_StructTypeInfo_scalar_deleting_dtor(unsigned flags){vtable=BSScript_StructTypeInfo_vftable;member40.BSTScatterTableBase_dtor_BSFixedString_uint();member20.BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_dtor();Release(child);name.~BSFixedString();BSScript_IComplexType_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}
}   // namespace ns_BSScript_StructTypeInfo_scalar_deleting_dtor

// @f4 0x14271b1b0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSScript_Variable_Cleanup(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_StructTypeInfo_StructVar_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 24);
    BSScript_Variable_Cleanup(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x14271b220  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_Add {
struct Variable {
    void* unk0;
    void* unk8;
};

struct StructVar {
    Variable value;
    void* VarType_uData;
    BSFixedString name;
    int uiUserFlags;
    uint8_t bIsConst;
};

class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
void BSScript_Variable_Assign(Variable*, const Variable*);
void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
int32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

struct Functor {
    void* vftable;
    void* allocator;
};

uint32_t BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_Add(Array* a, StructVar* amValue)
{
    Functor functor;
    functor.allocator = a;
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    auto t1 = a->capacity;
    uint32_t index = BSTArrayBase_AddUninitialized(&a->size, &functor, t1, 0x28);
    Functor* dead = (Functor*)&functor;
    dead->vftable = BSTArrayBase_IAllocatorFunctor_vftable;
    StructVar* __restrict item = (StructVar*)((uint8_t*)a->data + (uint64_t)index * 40);
    if (item)
    {
        Variable* var = &item->value;
        *(void**)var = 0;
        *(void**)((uint8_t*)var + 8) = 0;
        *(uint32_t*)var = 0;
        BSScript_Variable_Assign(var, &amValue->value);
        item->VarType_uData = amValue->VarType_uData;
        BSFixedString_ctor_2(&item->name, &amValue->name);
        item->uiUserFlags = amValue->uiUserFlags;
        item->bIsConst = amValue->bIsConst;
    }
    return index;
}
}   // namespace ns_BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_Add

// @f4 0x14271b2d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_StructTypeInfo {
struct BSScript_StructTypeInfo_StructVar;  // BSScript::StructTypeInfo::StructVar

// BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>
struct BSScript_StructTypeInfo_StructVarArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_StructTypeInfo_StructVarArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSScript::StructTypeInfo::StructVar) */);
}
}   // namespace ns_BSTArray_AddUninitialized_StructTypeInfo

// @f4 0x14271b310  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_Clear {
struct ScriptValue
{
    uint64_t type;
    uintptr_t payload;
};
struct ScriptEntry
{
    ScriptValue value;
    uint64_t nameHash;
    StringHandle name;
    uint64_t attributes;
};

void BSFixedString_dtor(StringHandle* name);
void BSScript_Variable_Cleanup(ScriptValue* value);


struct ScriptEntryArray;
void BSTArrayHeapAllocator_Deallocate(ScriptEntryArray* array);

struct ScriptEntryArray
{
    ScriptEntry* entries;
    size_t capacity;
    uint32_t count;

    void BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_Clear(bool releaseStorage);
};

void ScriptEntryArray::BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_Clear(bool abFreeMemory)
{
    ScriptEntry* entry = entries;
    if (entry)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(&entry->name);
                BSScript_Variable_Cleanup(&entry->value);
                ++entry;
            }
            while (--remaining);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_StructTypeInfo_StructVar_BSTArrayHeapAllocator_Clear

// @f4 0x14271b3a0  bscore/BSTScatterTable.h:1176
namespace ns_BSTScatterTableBase_ClearImpl_BSFixedString_uint {
extern "C" void BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint_BSTScatterTableScrapAllocator(void* self, void* ptr);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* unk18;
    void* unk20;
};

struct Elem {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" uint32_t BSTScatterTableBase_ClearImpl_BSFixedString_uint(Cls* self, uint8_t abFreeMemory)
{
    Elem* elem = static_cast<Elem*>(self->unk20);
    uint32_t result = 0;
    if (elem != nullptr) {
        uint32_t n = self->count;
        if (n != 0) {
            do {
                --n;
                if (elem->unk10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint_BSTScatterTableScrapAllocator(elem, &elem->unk08);
                    elem->unk10 = nullptr;
                    BSFixedString_dtor(elem);
                }
                elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(elem) + 0x18);
            } while (n != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace ns_BSTScatterTableBase_ClearImpl_BSFixedString_uint

// @f4 0x14271b440  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_StructTypeInfo {
struct ScriptValue
{
    uint64_t type;
    uintptr_t payload;
};
struct ScriptEntry
{
    ScriptValue value;
    uint64_t nameHash;
    StringHandle name;
    uint64_t attributes;
};

void BSFixedString_dtor(StringHandle* name);
void BSScript_Variable_Cleanup(ScriptValue* value);

struct ScriptEntryArray
{
    ScriptEntry* entries;
    void BSTArray_DestructItems_StructTypeInfo(uint32_t start, uint32_t count);
};

void ScriptEntryArray::BSTArray_DestructItems_StructTypeInfo(uint32_t aiStartIndex, uint32_t aiCount)
{
    ScriptEntry* entry = entries + aiStartIndex;
    if (!aiCount)
        return;

    size_t remaining = aiCount;
    do
    {
        BSFixedString_dtor(&entry->name);
        BSScript_Variable_Cleanup(&entry->value);
        ++entry;
    }
    while (--remaining);
}
}   // namespace ns_BSTArray_DestructItems_StructTypeInfo

// @f4 0x14271b4a0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BSFixedString_BSTScatterTableHeapAllocator {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_BSFixedString_BSTScatterTableHeapAllocator(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x14271b510  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSFixedString_uint {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);


struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSFixedString_uint

// @f4 0x14271b5c0  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_BSScriptStructTypeInfo {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Hash map with its bucket block on the game heap.
struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t lastFree;   // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_ReserveImpl_BSScriptStructTypeInfo(uint32_t count);
};

// Allocates the first bucket block, sized to the next power of two that holds count entries.
void HashMap::BSTScatterTableBase_ReserveImpl_BSScriptStructTypeInfo(uint32_t auiSize)
{
    if (auiSize && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t shiftsLeft = 31;
        while (newCapacity < auiSize && shiftsLeft--)
            newCapacity *= 2;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<MapEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(MapEntry), 0, false));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            lastFree = newCapacity;
            MapEntry* entry = entries;
            for (uint32_t i = newCapacity; i; --i)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BSScriptStructTypeInfo

// @f4 0x14271b6b0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_StructTypeInfo {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_StructTypeInfo(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_StructTypeInfo(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 40);
}
}   // namespace ns_BSTArray_SetAllocSize_StructTypeInfo

// @f4 0x14271b700  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptStructTypeInfo(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptStructTypeInfo(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_uint_BSTScatterTableHeapAllocator

// @f4 0x142b486b0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptStructTypeInfo {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptStructTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStructTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptStructTypeInfo()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptStructTypeInfo, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStructTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptStructTypeInfo

// @f4 0x142b486e0  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptStructTypeInfo[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStructTypeInfo();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptStructTypeInfo()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptStructTypeInfo, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStructTypeInfo);
}

// @f4 0x142b48710  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptStructTypeInfo {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptStructTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptStructTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptStructTypeInfo()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptStructTypeInfo, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptStructTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptStructTypeInfo

// @f4 0x142b48740  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptStructTypeInfo {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptStructTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptStructTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptStructTypeInfo()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptStructTypeInfo, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptStructTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptStructTypeInfo

// @f4 0x142b48770  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo

// @f4 0x142c07890
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptStructTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStructTypeInfo() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptStructTypeInfo); }

// @f4 0x142c078a0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStructTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptStructTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStructTypeInfo() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptStructTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStructTypeInfo

// @f4 0x142c078b0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptStructTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptStructTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptStructTypeInfo() { BSFixedString_dtor(&sSelfVarNameC_BSScriptStructTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptStructTypeInfo

// @f4 0x142c078c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptStructTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptStructTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptStructTypeInfo() { BSFixedString_dtor(&sStateVarNameC_BSScriptStructTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptStructTypeInfo

// @f4 0x142c078d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptStructTypeInfo); }
