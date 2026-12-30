#include "f4_common.h"

// src: PC_PDB_2019 0x141c0dfc0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; the hash map's types and members)

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): a string's hash is the CRC of
// the string object's eight bytes (its pool entry's address) read as one integer. Read this way, through the
// key's address, the policy is exact at the game's own copy of this function (0x140004470); read through the
// member it is not (the checksum then lands in the key's home slot).
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry
{
    const KeyType& QKey() const { return key; }
    const StoredType& QValue() const { return value; }

    KeyType key;
    StoredType value;
    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class KeyType, class StoredType>
class BSTScatterTableBase : public BSTScatterTableKernel<KeyType, StoredType>
{
public:
    bool GetAtImpl(const KeyType& aKey, StoredType& aValue) const
    {
        const typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType>
struct BSTDefaultScatterTable : public BSTScatterTableBase<KeyType, StoredType>
{
};

template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class KeyType, class StoredType, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const KeyType& aKey, StoredType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class KeyType, class StoredType, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<KeyType, StoredType, Table<KeyType, StoredType> >, KeyType, StoredType, Table<KeyType, StoredType> >
{
};

class NiControllerSequence;

// NiControllerSequence::StartBlend (src: PDB 1.10.155), called on the source sequence; not in the shared map
bool NiControllerSequence_StartBlend(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence, float fDuration,
    float fDestFrame, int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence* pkTimeSyncSeq);

// src: PDB 1.10.155 (member, both BlendFromSequence overloads and their parameters)
class NiControllerManager
{
public:
    bool BlendFromSequence(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
        float fDuration, float fDestFrame, int iPriority, float fSourceWeight, float fDestWeight,
        const BSFixedString& kTimeSyncSeqName);
    bool BlendFromSequence(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence,
        float fDuration, float fDestFrame, int iPriority, float fSourceWeight, float fDestWeight,
        NiControllerSequence* pkTimeSyncSeq)
    {
        return NiControllerSequence_StartBlend(pkSourceSequence, pkDestSequence, fDuration, fDestFrame, iPriority, fSourceWeight,
            fDestWeight, pkTimeSyncSeq);
    }

    uint8_t unknown000[0x70];
    BSTHashMap<BSFixedString, NiControllerSequence*, BSTDefaultScatterTable> m_kStringMap;
};

// Blends from one sequence to another, both named, starting the destination at fDestFrame; the sequence to keep time
// with is optional (an empty name). Fails when a named sequence is not in the manager.
bool NiControllerManager::BlendFromSequence(const BSFixedString& kSourceSequenceName,
    const BSFixedString& kDestSequenceName, float fDuration, float fDestFrame, int iPriority, float fSourceWeight,
    float fDestWeight, const BSFixedString& kTimeSyncSeqName)
{
    NiControllerSequence* pkSourceSequence;
    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence) ||
        !m_kStringMap.GetAt(kDestSequenceName, pkDestSequence))
        return false;

    NiControllerSequence* pkTimeSyncSeq = 0;
    if (kTimeSyncSeqName.QString() && !m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
        return false;

    return BlendFromSequence(pkSourceSequence, pkDestSequence, fDuration, fDestFrame, iPriority, fSourceWeight,
        fDestWeight, pkTimeSyncSeq);
}
