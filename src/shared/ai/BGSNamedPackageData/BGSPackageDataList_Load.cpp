#include "f4_common.h"
#include "BSTArray.h"
#include "types/ScrapHeap.h"


// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

    friend void* operator new[](size_t auiSize, MemoryManager& arManager);
    friend void operator delete[](void* apMemory, MemoryManager& arManager);
};

// The engine heap and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* operator new[](size_t auiSize, MemoryManager& arManager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&arManager), &MemoryManager_Instance_uiinitFence);
    }
    return arManager.Allocate(auiSize, 0, false);
}

inline void operator delete[](void* apMemory, MemoryManager& arManager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&arManager), &MemoryManager_Instance_uiinitFence);
    }
    arManager.Deallocate(apMemory, false);
}

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* GetData() { return static_cast<T*>(pBuffer); }
};

// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pString;
};

// A record field's type.  src: PC_PDB_2019 CHUNK_ID
enum CHUNK_ID {
    CHUNK_ANAM = 0x4d414e41,
    CHUNK_UNAM = 0x4d414e55,
    CHUNK_XNAM = 0x4d414e58
};

// A plugin file being read.  src: f4decomp_symbols.json (TESFile members)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(char* apData);
    bool GetChunkData(void* apData, uint32_t auiSize);
};

// The data of one package template parameter.  src: PC_PDB_2019 IPackageData
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem();
    virtual void LoadData(TESFile* apFile);
};

// Creates a package data of one type.  src: PC_PDB_2019 IBSTCreator<IPackageData>
class IBSTCreator {
public:
    virtual void Unk000();
    virtual IPackageData* CreateObject() const;
};

// The creators of package data by type name.  src: PC_PDB_2019
// BSTFactoryManager<BSFixedString,IBSTCreator<IPackageData>,256,BSTSingletonImplicit> (Factories, a BSTStaticHashMap)
class Unknown_FactoryManager {
public:
    // One slot of the map: the name, its creator and the next slot of the chain.
    struct Entry {
        const char* key;
        const IBSTCreator* value;
        Entry* next;
    };

    // A position in the map, or nowhere.
    struct Iterator {
        explicit Iterator(Entry* apEntry) : entry(apEntry) {}

        Entry* entry;
    };

    Entry* GetBucket(uint32_t auiHash) { return &entries[auiHash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& arKey, const IBSTCreator*& arpValue)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(arKey.pString), 0);
        Entry* found = nullptr;
        if (entries) {
            Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            arpValue = it.entry->value;
        }
        return result;
    }

    IPackageData* Create(const BSFixedString& arKey)
    {
        IPackageData* pData = nullptr;
        const IBSTCreator* pCreator = nullptr;
        GetAt(arKey, pCreator);
        if (pCreator) {
            pData = pCreator->CreateObject();
        }
        return pData;
    }

    void* pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Entry* sentinel;
    Entry buffer[256];
    Entry* entries;
};

static_assert(sizeof(Unknown_FactoryManager) == 6184, "BSTFactoryManager");

// BSTSingletonImplicit<BSTFactoryManager<...> >::QInstance.  src: f4decomp_symbols.json
Unknown_FactoryManager& BSTSingletonImplicit_QInstance_IPackageData();

// The data of the parameters of a package.  src: PC_PDB_2019 BGSPackageDataList (layout)
class BGSPackageDataList {
public:
    void DeleteData();
    void Load(TESFile* apFile, uint32_t aiSize);

    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// Reads aiSize package data records and their IDs from the file.
// src: PC_PDB_2019 0x1406a6ba0
void BGSPackageDataList::Load(TESFile* apFile, uint32_t aiSize)
{
    ucNextUID = 0;
    BSScrapArray<IPackageData*> pscrapDataA(aiSize);
    for (uint32_t i = 0; i < aiSize; ++i) {
        if (apFile->GetTESChunk() == CHUNK_ANAM) {
            char ctypeName[260];
            apFile->GetChunkData(ctypeName);
            apFile->NextChunk();
            BSFixedString ctypeNameID(ctypeName);
            IPackageData* pData = BSTSingletonImplicit_QInstance_IPackageData().Create(ctypeNameID);
            if (pData) {
                pData->LoadData(apFile);
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &pscrapDataA;
                uint32_t index = pscrapDataA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), pscrapDataA.uiAllocSize, sizeof(IPackageData*));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != 0xffffffff) {
                    IPackageData** slot = pscrapDataA.GetData() + index;
                    if (slot) {
                        *slot = pData;
                    }
                }
            }
        }
    }
    uint32_t uiCount = pscrapDataA.size;
    if (pDataA) {
        DeleteData();
    }
    if (uiCount) {
        pDataA = new (MemoryManager_Instance_cbuffer) IPackageData*[uiCount];
        for (uint32_t i = 0; i < uiCount; ++i) {
            pDataA[i] = pscrapDataA.GetData()[i];
        }
        pUIDsA = new (MemoryManager_Instance_cbuffer) uint8_t[uiCount];
        for (uint32_t i = 0; i < uiCount; ++i) {
            if (apFile->GetTESChunk() == CHUNK_UNAM) {
                uint8_t temp;
                apFile->GetChunkData(&temp, 1);
                pUIDsA[i] = temp;
                apFile->NextChunk();
            } else {
                pUIDsA[i] = static_cast<uint8_t>(i);
                ucNextUID = static_cast<uint8_t>(i + 1);
            }
        }
    }
    uiDataSize = static_cast<uint16_t>(uiCount);
    if (apFile->GetTESChunk() == CHUNK_XNAM) {
        apFile->GetChunkData(&ucNextUID, 1);
        apFile->NextChunk();
    }
}
