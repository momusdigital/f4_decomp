// Functions of game/interface/PipboyObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140c31620  game/interface/PipboyObject.cpp:115
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arRHS);
    const char* QString() const;
    // the text of the string; reads it through the out-of-line accessor
    const char* c_str() const { return QString(); }

    void* pData;
};

namespace Json
{
    enum ValueType
    {
        nullValue = 0
    };

    class Value
    {
    public:
        Value(ValueType type = nullValue);
        Value(const Value& other);
        ~Value();
        Value& operator=(Value other);
        Value& operator[](const char* key);

        void* value_;                  // 00
        unsigned __int64 type_;        // 08
        void* comments_;               // 10
        unsigned __int64 start_;       // 18
        unsigned __int64 limit_;       // 20
    };
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void unresolved_vfunc_1();
    virtual void Serialize(Json::Value& arJson) const;

    void* pUnk08;
    PipboyValue* pUnk10;
};

// src: PC_PDB_2019 (BSTScatterTable entries: key, value, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;                         // 00
    Value value;                     // 08
    BSTScatterTableEntry* pNext;     // 10
};

// src: reasoned name (an empty slot below the end)
template <class Entry>
inline bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    struct iterator
    {
        iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        const BSFixedString* QKey() const { return pEntry ? &pEntry->key : 0; }
        PipboyValue* QValue() const { return pEntry ? pEntry->value : 0; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + uiCapacity;
            while (IsUnoccupied(pEntry, pEnd))
                ++pEntry;
        }
        return iterator(pEntry, pEnd);
    }
    iterator end() const
    {
        Entry* pEnd = pTable ? pTable + uiCapacity : 0;
        return iterator(pEnd, pEnd);
    }

    unsigned __int64 uiPad00;   // 00
    unsigned int uiPad08;       // 08
    unsigned int uiCapacity;    // 0C
    unsigned int uiFree;        // 10
    unsigned int uiGood;        // 14
    Entry* pSentinel;           // 18
    void* pAllocatorPad;        // 20
    Entry* pTable;              // 28
};

class PipboyObject : public PipboyValue
{
public:
    virtual void Serialize(Json::Value& arJson) const;

    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;   // 18
};

// src: PC_PDB_2019 0x140c31620
void PipboyObject::Serialize(Json::Value& arJson) const
{
    BSTHashMap<BSFixedString, PipboyValue*>::iterator iter = MemberMap.begin();
    while (iter != MemberMap.end())
    {
        BSFixedString key;
        if (iter.pEntry)
            key = iter.pEntry->key;
        PipboyValue* pValue = 0;
        if (iter.pEntry)
            pValue = iter.pEntry->value;
        Json::Value jsonMember(Json::nullValue);
        pValue->Serialize(jsonMember);
        arJson[key.c_str()] = jsonMember;
        ++iter;
    }
}
