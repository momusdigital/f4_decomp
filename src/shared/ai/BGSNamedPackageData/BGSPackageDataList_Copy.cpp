#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/IBSTCreator.h"
#include "BSTSingletonImplicit.h"
#include "MemoryManager.h"

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}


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



void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// The game's global array operators, inlined.  src: symbol map (??_U, ??_V)
inline void* operator new[](size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
inline void operator delete[](void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

// src: PC_PDB_2019
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem();
    virtual void Load();
    virtual void Copy(const IPackageData* apSource);
    virtual void Compare();
    virtual void Validate();
    virtual void RemapInterruptData();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void GetDescription();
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
