// Functions of shared/ai/BGSNamedPackageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSIntrusiveRefCounted.h"

// @f4 0x1406a8150  shared/ai/BGSNamedPackageData.cpp:740
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pooled, reference-counted string.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);

    const void* data;
};

enum CHUNK_ID {
    kChunk_UNAM = 0x4d414e55,
    kChunk_BNAM = 0x4d414e42,
    kChunk_PNAM = 0x4d414e50
};

// A plugin file being read.  src: f4decomp_symbols.json (TESFile members)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* buffer, uint32_t size);
    bool NextChunk();
};


// The names of the package data of a package template.  src: PC_PDB_2019 BGSPackageDataNameMap
class BGSPackageDataNameMap : public BSIntrusiveRefCounted {
public:
    // One name, its id and whether it is public.  src: PC_PDB_2019 BGSPackageDataNameMap::NameMapData
    struct NameMapData {
        NameMapData() : ucUID(0xff), bPublic(true) {}

        BSFixedString strName;
        uint8_t ucUID;
        bool bPublic;
    };

    // The array of names on the heap allocator.  src: PC_PDB_2019 BGSPackageDataNameMap (NameMap)
    struct NameMapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        void Add(const NameMapData& item)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NameMapData));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                new (static_cast<NameMapData*>(data) + index) NameMapData(item);
            }
        }
    };

    void Load(TESFile* apFile);

    NameMapArray NameMap;
};

// Reads the names from the plugin: per UNAM chunk the id, then an optional BNAM name and an optional PNAM public flag.
// src: PC_PDB_2019 0x1406a8150
void BGSPackageDataNameMap::Load(TESFile* apFile)
{
    CHUNK_ID chunk = apFile->GetTESChunk();
    while (chunk == kChunk_UNAM) {
        NameMapData nameData;
        apFile->GetChunkData(&nameData.ucUID, 1);
        apFile->NextChunk();
        if (apFile->GetTESChunk() == kChunk_BNAM) {
            char pmessage[260];
            apFile->GetChunkData(pmessage, sizeof(pmessage));
            apFile->NextChunk();
            nameData.strName = pmessage;
        }
        if (apFile->GetTESChunk() == kChunk_PNAM) {
            uint32_t ipublic = 0;
            apFile->GetChunkData(&ipublic, sizeof(ipublic));
            apFile->NextChunk();
            nameData.bPublic = ipublic == 1;
        }
        NameMap.Add(nameData);
        chunk = apFile->GetTESChunk();
    }
}
