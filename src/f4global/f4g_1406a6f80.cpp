#include "f4_common.h"
#include "BSFixedString.h"

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};

void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The game's global array operators, inlined.  src: symbol map (??_U, ??_V)
inline void* operator new[](size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
inline void operator delete[](void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

// src: PC_PDB_2019
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void Copy(const IPackageData* apSource);
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual const BSFixedString& GetTypeName() const;
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    void Copy(const BGSPackageDataList& apSource);
    void DeleteData();

    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// src: PC_PDB_2019 0x1406a6f80
void BGSPackageDataList::Copy(const BGSPackageDataList& apSource)
{
    DeleteData();
    const uint16_t uiSize = apSource.uiDataSize;
    pDataA = new IPackageData*[uiSize];
    pUIDsA = new uint8_t[uiSize];
    for (uint16_t i = 0; i < uiSize; ++i) {
        IPackageData* pCopy = 0;
        IPackageData* pData = apSource.pDataA[i];
        if (pData) {
            const IBSTCreator<IPackageData>* pCreator = BSTSingletonImplicit<PackageDataFactory>::QInstance().GetFactory(pData->GetTypeName());
            if (pCreator) pCopy = pCreator->Create();
            pCopy->Copy(pData);
        }
        pDataA[i] = pCopy;
    }
    for (uint16_t i = 0; i < uiSize; ++i) pUIDsA[i] = apSource.pUIDsA[i];
    uiDataSize = uiSize;
    ucNextUID = apSource.ucNextUID;
}
