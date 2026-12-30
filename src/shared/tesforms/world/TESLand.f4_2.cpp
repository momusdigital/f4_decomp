// Functions of shared/tesforms/world/TESLand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "shared/TESChildCell.h"
#include "TESFileContainer.h"
#include "NiPointer.h"
#include "types/BGSMaterialType.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSTransform.h"

// @f4 0x1403a2be0  shared/tesforms/world/TESLand.cpp:4521
namespace ns_TESObjectLAND_PreloadGrassData {
class ScrapHeap;
class NiNode;
class BSTriShape;
class BGSTextureSet;
class TESFileArray;
class TESObjectCELL;

// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
}

// The model load level of this thread.
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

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

// The BSTArrayBase constructor and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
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

    uint32_t GetItemIndex(const T& aItem)
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == 0xffffffff; ++i) {
            if (GetData()[i] == aItem) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& aItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = GetData() + index;
            if (slot) {
                *slot = aItem;
            }
        }
    }
};



// src: PC_PDB_2019 TESForm (layout)
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObject
class TESObject : public TESForm {
};

// src: PC_PDB_2019 NiNPShortPoint3
struct NiNPShortPoint3 {
    int16_t x;
    int16_t y;
    int16_t z;
};

namespace BGSMod {
namespace Template {
class Item;

// src: PC_PDB_2019 BGSMod::Template::Items (layout)
class Items : public BaseFormComponent {
public:
    BSTArrayHeapAllocator ItemAAllocator;
    BSTArrayBase ItemA;
};
}
}



// src: PC_PDB_2019 TESBoundObject (layout)
class TESBoundObject : public TESObject {
public:
    // src: PC_PDB_2019 TESBoundObject::BOUND_DATA
    struct BOUND_DATA {
        NiNPShortPoint3 BoundMin;
        NiNPShortPoint3 BoundMax;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class QueuedFile;

// src: PC_PDB_2019 TESModel (layout)
class TESModel : public BaseFormComponent {
public:
    void QueueChildData(QueuedFile* apParent, uint32_t auiLoadLevel) const;

    void* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    uint32_t* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
};

// A grass form.  src: PC_PDB_2019 TESGrass (bases)
class TESGrass : public TESBoundObject, public TESModel {
};

static_assert(sizeof(TESBoundObject) == 104, "TESBoundObject");

// A land texture.  src: PC_PDB_2019 TESLandTexture
class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};

// The priority of an IO task.  src: PC_PDB_2019 IO_TASK_PRIORITY
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL = 0
};

// A task of the IO manager; the top byte of its key is its priority.  src: PC_PDB_2019 IOTask (layout)
class IOTask {
public:
    virtual ~IOTask();

    IO_TASK_PRIORITY GetPriority() const { return static_cast<IO_TASK_PRIORITY>(iKey >> 56); }

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount));
        if (newRefCount == 0) {
            delete this;
        }
    }

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    uint32_t eState;
    bool bPausable;
};

// A file queued for loading.  src: PC_PDB_2019 QueuedFile (layout)
class QueuedChildren;
class QueuedFile : public IOTask {
public:
    void QueueMe();

    uint32_t eContext;
    QueuedFile* spParent;
    QueuedChildren* pChildren;
    uint32_t uiState;
};

namespace BSModelDB {
// src: PC_PDB_2019 BSModelDB::DBTraits
struct DBTraits {
    // How a model is loaded.  src: PC_PDB_2019 BSModelDB::DBTraits::ArgsType (layout)
    struct ArgsType {
        ArgsType() : eLODFadeMult(1), uiLoadLevel(ModelLoader_uiTextureLoadLevel), bPrepareAfterLoad(false), bFaceGenModel(false), bUseErrorMarker(false), bPerformProcess(false), bCreateFadeNode(false), bLoadTextures(true) {}

        uint32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
}

namespace BSResource {
namespace IEntryDB {
// src: PC_PDB_2019 BSResource::IEntryDB::PostFlushNotify (layout)
class PostFlushNotify {
public:
    virtual ~PostFlushNotify();

    uint32_t State;
    PostFlushNotify* pNext;
};
}
}

// The base of the queued resource collections.  src: PC_PDB_2019 BSQueuedResourceCollectionBase (layout)
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    uint32_t uiBusyCount;
    IO_TASK_PRIORITY ePreviousPriority;
    bool bWarnOnError;
};

// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>.  src: PC_PDB_2019 (layout)
class Unknown_Collection : public BSQueuedResourceCollectionBase {
public:
    // src: PC_PDB_2019 BSQueuedResourceCollection<...>::HandleEntry (layout)
    struct HandleEntry {
        void* Handle;
        void* Name;
        uint32_t NextBusy;
    };

    // BSTSmallArray<HandleEntry,2>.  src: PC_PDB_2019 (layout)
    struct HandleArray {
        uint32_t capacityAndFlag;
        union {
            HandleEntry* pHeap;
            HandleEntry local[2];
        };
        BSTArrayBase base;
    };

    HandleArray HandlesA;
    uint32_t BusyList;
};

// The model handles of the grass of a land.  src: PC_PDB_2019 BGSQueuedGrassModelHandles
class BGSQueuedGrassModelHandles : public Unknown_Collection {
public:
    void AddRequest(TESGrass* apGrass, const BSModelDB::DBTraits::ArgsType& arArgs);
};

static_assert(sizeof(BGSQueuedGrassModelHandles) == 208, "BGSQueuedGrassModelHandles");


// BGSQueuedGrassModelHandles::BGSQueuedGrassModelHandles(aePriority, apParent).  src: PC_PDB_2019 0x14018f870
BGSQueuedGrassModelHandles* BGSQueuedGrassModelHandles_ctor(void* apThis, IO_TASK_PRIORITY aePriority, QueuedFile* apParent) throw();

// src: PC_PDB_2019 OBJ_LAND
struct OBJ_LAND {
    uint32_t iFlags;
};

// src: PC_PDB_2019 CHAR_NORM
struct CHAR_NORM {
    int8_t x;
    int8_t y;
    int8_t z;
};

// src: PC_PDB_2019 TESObjectLAND (layout)
class TESObjectLAND : public TESForm, public TESChildCell {
public:
    // src: PC_PDB_2019 TESObjectLAND::LoadedLandData (layout)
    struct LoadedLandData {
        NiNode* ppMesh[4];
        float pfHeights[4][289];
        uint8_t pPercentArrays[4][289][12];
        uint8_t pColors[4][289][3];
        CHAR_NORM pNormals[4][289];
        BSTArrayHeapAllocator SaveLoadHfDataAAllocator;
        BSTArrayBase SaveLoadHfDataA;
        BSTriShape* spGeom[4];
        BSTriShape* spBorder;
        float HeightExtents[2];
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int32_t iCellX;
        int32_t iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };

    void PreloadGrassData(QueuedFile* apParent);

    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;
};

static_assert(offsetof(TESObjectLAND::LoadedLandData, pDefQuadTexture) == 25536, "pDefQuadTexture");
static_assert(offsetof(TESObjectLAND, pLoadedData) == 64, "pLoadedData");

// Queues the models of all the grass the land's textures use.
// src: PC_PDB_2019 0x1403a2be0
void TESObjectLAND::PreloadGrassData(QueuedFile* apParent)
{
    if (pLoadedData) {
        BSScrapArray<TESGrass*> addedgrassA;
        for (uint32_t i = 0; i < 4; ++i) {
            TESLandTexture* pTexture = pLoadedData->pDefQuadTexture[i];
            if (pTexture) {
                BSSimpleList<TESGrass*>* pNode = pTexture->GetGrassList();
                while (pNode) {
                    if (!pNode->m_pkNext && !pNode->m_item) {
                        break;
                    }
                    if (addedgrassA.GetItemIndex(pNode->m_item) == 0xffffffff) {
                        addedgrassA.Add(pNode->m_item);
                    }
                    pNode = pNode->m_pkNext;
                }
            }
        }
        for (uint32_t i = 0; i < 4; ++i) {
            for (uint32_t j = 0; j < 12; ++j) {
                TESLandTexture* pTexture = pLoadedData->pQuadTextureArray[i][j];
                if (pTexture) {
                    BSSimpleList<TESGrass*>* pNode = pTexture->GetGrassList();
                    while (pNode) {
                        if (!pNode->m_pkNext && !pNode->m_item) {
                            break;
                        }
                        if (addedgrassA.GetItemIndex(pNode->m_item) == 0xffffffff) {
                            addedgrassA.Add(pNode->m_item);
                        }
                        pNode = pNode->m_pkNext;
                    }
                }
            }
        }
        if (addedgrassA.size != 0) {
            BSModelDB::DBTraits::ArgsType args;
            const uint32_t uiLoadLevel = args.uiLoadLevel;
            void* pMemory = MemoryManager::GlobalAllocate(sizeof(BGSQueuedGrassModelHandles));
            NiPointer<BGSQueuedGrassModelHandles> spHandles(pMemory ? BGSQueuedGrassModelHandles_ctor(pMemory, apParent ? apParent->GetPriority() : IO_TASK_PRIORITY_CRITICAL, apParent) : nullptr);
            for (uint32_t i = 0; i < addedgrassA.size; ++i) {
                addedgrassA.GetData()[i]->QueueChildData(apParent, uiLoadLevel);
                spHandles->AddRequest(addedgrassA.GetData()[i], args);
            }
            spHandles->QueueMe();
        }
    }
}
}   // namespace ns_TESObjectLAND_PreloadGrassData
