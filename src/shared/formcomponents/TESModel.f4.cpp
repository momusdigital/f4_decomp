// Functions of shared/formcomponents/TESModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "NiPointer.h"
#include "shared/QueuedFile.h"
#include "MemoryManager.h"
#include "types/FORM.h"
#include "types/TESObjectCELL.h"
#include "types/ScrapHeap.h"

// @f4 0x1401600f0  shared/formcomponents/TESModel.cpp:376
namespace ns_TESModel_LoadModelChunk {
enum CHUNK_ID
{
    CHUNK_MODL = 0x4c444f4d,
    CHUNK_MODD = 0x44444f4d,
    CHUNK_MODS = 0x44534f4d,
    CHUNK_MODT = 0x54444f4d,
    CHUNK_PNAM = 0x4d414e50
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool GetChunkData(char* apBuffer);

    char pad000[0x2b8];
    unsigned int m_actualChunkSize;     // 0x2b8
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned long long size, unsigned long long alignment);
        ~AutoScrapBuffer();
        void* Get() const { return pBuffer; }
    private:
        void* pBuffer;
    };
};

class BaseFormComponent
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void GetModel();
    virtual void SetModel(const char* apModel);
};

class TESModel : public BaseFormComponent
{
public:
    static void LoadModelChunk(TESModel* apModel, TESFile* apFile);
    static void LoadModelChildDataChunk(TESModel* apModel, TESFile* apFile);

    char pad08[0x2c - 8];
    unsigned char cFlags;               // 0x2c
};

// src: PC_PDB_2019 0x1401600f0
void TESModel::LoadModelChunk(TESModel* apModel, TESFile* apFile)
{
    if (!apFile)
        return;
    if (!apModel)
        return;
    switch (apFile->GetTESChunk())
    {
    case CHUNK_MODD:
    case CHUNK_MODS:
    {
        unsigned char flags;
        apFile->GetChunkData(&flags, 1);
        apModel->cFlags = flags;
        break;
    }
    case CHUNK_MODL:
    case CHUNK_PNAM:
    {
        MemoryManager::AutoScrapBuffer buff(apFile->m_actualChunkSize, 8);
        char* data = (char*)buff.Get();
        apFile->GetChunkData(data);
        apModel->SetModel(data);
        break;
    }
    case CHUNK_MODT:
        LoadModelChildDataChunk(apModel, apFile);
        break;
    }
}
}   // namespace ns_TESModel_LoadModelChunk

// @f4 0x140160a20  shared/formcomponents/TESModel.cpp:1471
namespace ns_TESModel_QueueChildData {
enum IO_TASK_PRIORITY {};
enum MEM_CONTEXT {};
class QueuedChildren;

class IOTask
{
public:
    virtual ~IOTask();

    // Names inferred from scheduling and tree insertion.
    uint64_t scheduleKey;
    IOTask* left;
    IOTask* right;
    IOTask** parentLink;
    uint64_t treeColor;
    long refCount;
    unsigned int uiUnknown34; // meaning unknown
    bool uiUnknown38; // meaning unknown

    void Release(int auiFlags)
    {
        ((void (__fastcall *)(IOTask*, int))(*(void***)this)[0])(this, auiFlags);
    }

    long DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release(1);
        return count;
    }
};

class QueuedFile : public IOTask
{
public:
    void QueueMe();
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned int uiState;
};

namespace BSResource {
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
        unsigned int uiUnknown08; // meaning unknown
        PostFlushNotify* uiUnknown10; // meaning unknown
    };
};
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    unsigned int uiUnknown78; // meaning unknown
    unsigned int uiUnknown7C; // meaning unknown
    bool uiUnknown80; // meaning unknown
};

namespace BSTextureDB { class QueuedHandles : public BSQueuedResourceCollectionBase {}; }
namespace BSMaterialDB { class QueuedHandles : public BSQueuedResourceCollectionBase {}; }

struct BSTSmartPointerGamebryoRefCount {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr) pPtr->DecRefCount(); }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template<class T>
class BSAutoQueuedResourceCollection
{
public:
    typedef BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> Pointer;
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile* parent)
        : pParent(parent), ePriority(priority) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (handles.pPtr)
            handles->QueueMe();
    }
    const Pointer& operator->();

private:
    Pointer handles;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

class TESModel
{
public:
    void QueueChildData(QueuedFile* apParent, unsigned int auiLoadLevel) const;
    void QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>&, unsigned int) const;
    void QueueMaterials(BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>&) const;
    void QueueAddons(QueuedFile*, unsigned int) const;
};

// src: PC_PDB_2019 0x140160a20
void TESModel::QueueChildData(QueuedFile* apParent, unsigned int auiLoadLevel) const
{
    if (!apParent)
        return;

    BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedtex(
        static_cast<IO_TASK_PRIORITY>(apParent->scheduleKey >> 56), apParent);
    queuedtex->uiUnknown80 = false;
    QueueTextures(queuedtex, auiLoadLevel);

    BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles> queuedmat(
        static_cast<IO_TASK_PRIORITY>(apParent->scheduleKey >> 56), apParent);
    queuedmat->uiUnknown80 = false;
    QueueMaterials(queuedmat);
    QueueAddons(apParent, auiLoadLevel);
}
}   // namespace ns_TESModel_QueueChildData

// @f4 0x140160c40  shared/formcomponents/TESModel.cpp:1503
namespace ns_TESModel_QueueTextures {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (enum name)
enum IO_TASK_PRIORITY {
};

// src: PC_PDB_2019 (class name)

namespace BSResource {
    // src: PC_PDB_2019 (class name)
    struct ID {
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerGamebryoRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRefCount(); }
    template <class T>
    static void Release(T* object) { object->DecRefCount(); }
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* object)
    {
        T* oldObject = pObject;
        if (object != oldObject) {
            if (object) {
                RefManager::Acquire(object);
            }
            pObject = object;
            if (oldObject) {
                RefManager::Release(oldObject);
            }
        }
        return *this;
    }

    T* operator->() const { return pObject; }
    bool operator!() const { return pObject == 0; }

    T* pObject;
};

namespace BSTextureDB {
    // src: PC_PDB_2019 (class name)
    class QueuedHandles {
    public:
        void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

        // src: PC_PDB_2019 0x141c97a50
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);

        virtual void DeleteThis(uint32_t flags);

        // src: PC_PDB_2019 0x141c97b30
        void AddRequest(const BSResource::ID& arID, bool abAllowSearch, bool abIsCubeMap, uint32_t auiLoadLevel,
                        bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);

        void IncRefCount() { _InterlockedIncrement(&refCount); }
        void DecRefCount()
        {
            uint32_t newRefCount = _InterlockedDecrement(&refCount);
            if (newRefCount == 0) {
                DeleteThis(1);
            }
        }

        uint64_t cModel_pData;
        uint64_t unk10;
        uint64_t pMaterialsA;
        uint64_t pAddonsA;
        uint64_t unk28;
        long refCount;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSAutoQueuedResourceCollection {
public:
    virtual ~BSAutoQueuedResourceCollection();

    // src: PC_PDB_2019 0x1400eb450
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->()
    {
        if (!spQueue) {
            spQueue = new T(ePriority, pParent);
        }
        return spQueue;
    }

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

// src: PC_PDB_2019 (class name)
class TESModel {
public:
    void QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>& arQueuedTask, uint32_t auiLoadLevel) const;

    uint64_t unk00;
    uint64_t cModel_pData;
    BSResource::ID* pTextures;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint8_t ucNumTextures;
    uint8_t ucNumSRGBTextures;
};

// src: PC_PDB_2019 0x140160c40
void TESModel::QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>& arQueuedTask, uint32_t auiLoadLevel) const
{
    if (ucNumTextures) {
        uint32_t uiFirstSRGB = ucNumTextures - ucNumSRGBTextures;
        for (uint32_t i = 0; i < uiFirstSRGB; ++i) {
            arQueuedTask->AddRequest(pTextures[i], true, false, auiLoadLevel, false, false, true);
        }
        for (uint32_t i = uiFirstSRGB; i < ucNumTextures; ++i) {
            arQueuedTask->AddRequest(pTextures[i], true, false, auiLoadLevel, false, true, true);
        }
    }
}
}   // namespace ns_TESModel_QueueTextures

// @f4 0x140161210  shared/formcomponents/TESModel.cpp:417
namespace ns_LoadModelChildDataChunkIntoArrays_Helper_BSScrapArrayAllocator {


// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown_FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile::GetChunkData)
class BSFile;
class TESFile {
public:
    bool GetChunkData(char* apData);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown_FileMap ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

namespace BSResource {
    // A resource's file name, extension and directory hashes.  src: PC_PDB_2019 (BSResource::ID)
    struct ID {
        ID(const ID& other) : file(other.file), ext(other.ext), dir(other.dir) {}

        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}


// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTArray<T, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
struct Unknown_Array {
    void SetAllocSize(uint32_t newSize)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, newSize, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(allocator.data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Reads the model's texture, add-on and material lists from the current chunk into the arrays.
// src: PC_PDB_2019 0x140161210 (LoadModelChildDataChunkIntoArrays_Helper<BSScrapArrayAllocator>, in an anonymous namespace)
void LoadModelChildDataChunkIntoArrays_Helper_BSScrapArrayAllocator(Unknown_Array<BSResource::ID>& arTextureA, unsigned char& aruiNumTexturesSRGB, Unknown_Array<uint32_t>& arAddOnsA, Unknown_Array<BSResource::ID>& arMaterialA, TESFile* apFile)
{
    if (apFile) {
        MemoryManager::AutoScrapBuffer tempbuf(apFile->m_actualChunkSize, 8);
        uint32_t* pHeader = static_cast<uint32_t*>(tempbuf.pPtr);
        apFile->GetChunkData(reinterpret_cast<char*>(pHeader));
        uint32_t uiHeaderCount = pHeader[0];
        uint32_t uiNumMaterials = 0;
        uint32_t uiNumTextures = uiHeaderCount > 0 ? pHeader[1] : 0;
        uint32_t uiNumAddOns = uiHeaderCount > 1 ? pHeader[2] : 0;
        aruiNumTexturesSRGB = static_cast<unsigned char>(uiHeaderCount > 2 ? pHeader[3] : 0);
        if (uiHeaderCount > 3) {
            uiNumMaterials = pHeader[4];
        }
        const uint32_t* pData = pHeader + (uiHeaderCount + 1);

        if (uiNumTextures) {
            if (arTextureA.base.size + uiNumTextures > arTextureA.allocator.capacity) {
                arTextureA.SetAllocSize(arTextureA.base.size + uiNumTextures);
            }
            const BSResource::ID* pTextures = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumTextures; ++i) {
                arTextureA.Add(pTextures[i]);
            }
            pData = reinterpret_cast<const uint32_t*>(pTextures + uiNumTextures);
        }
        if (uiNumAddOns) {
            if (arAddOnsA.base.size + uiNumAddOns > arAddOnsA.allocator.capacity) {
                arAddOnsA.SetAllocSize(arAddOnsA.base.size + uiNumAddOns);
            }
            for (uint32_t i = 0; i < uiNumAddOns; ++i) {
                arAddOnsA.Add(pData[i]);
            }
            pData += uiNumAddOns;
        }
        if (uiNumMaterials) {
            if (arMaterialA.base.size + uiNumMaterials > arMaterialA.allocator.capacity) {
                arMaterialA.SetAllocSize(arMaterialA.base.size + uiNumMaterials);
            }
            const BSResource::ID* pMaterials = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumMaterials; ++i) {
                arMaterialA.Add(pMaterials[i]);
            }
        }
    }
}
}   // namespace ns_LoadModelChildDataChunkIntoArrays_Helper_BSScrapArrayAllocator

// @f4 0x140161520  shared/formcomponents/TESModel.cpp:417
namespace ns_LoadModelChildDataChunkIntoArrays_Helper_BSTArrayHeapAllocator {


// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown_FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile::GetChunkData)
class BSFile;
class TESFile {
public:
    bool GetChunkData(char* apData);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown_FileMap ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

namespace BSResource {
    // A resource's file name, extension and directory hashes.  src: PC_PDB_2019 (BSResource::ID)
    struct ID {
        ID(const ID& other) : file(other.file), ext(other.ext), dir(other.dir) {}

        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTArray<T, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
struct Unknown_Array {
    void SetAllocSize(uint32_t newSize)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, newSize, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(allocator.data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads the model's texture, add-on and material lists from the current chunk into the arrays.
// src: PC_PDB_2019 0x140161520 (LoadModelChildDataChunkIntoArrays_Helper<BSTArrayHeapAllocator>, in an anonymous namespace)
void LoadModelChildDataChunkIntoArrays_Helper_BSTArrayHeapAllocator(Unknown_Array<BSResource::ID>& arTextureA, unsigned char& aruiNumTexturesSRGB, Unknown_Array<uint32_t>& arAddOnsA, Unknown_Array<BSResource::ID>& arMaterialA, TESFile* apFile)
{
    if (apFile) {
        MemoryManager::AutoScrapBuffer tempbuf(apFile->m_actualChunkSize, 8);
        uint32_t* pHeader = static_cast<uint32_t*>(tempbuf.pPtr);
        apFile->GetChunkData(reinterpret_cast<char*>(pHeader));
        uint32_t uiHeaderCount = pHeader[0];
        uint32_t uiNumMaterials = 0;
        uint32_t uiNumTextures = uiHeaderCount > 0 ? pHeader[1] : 0;
        uint32_t uiNumAddOns = uiHeaderCount > 1 ? pHeader[2] : 0;
        aruiNumTexturesSRGB = static_cast<unsigned char>(uiHeaderCount > 2 ? pHeader[3] : 0);
        if (uiHeaderCount > 3) {
            uiNumMaterials = pHeader[4];
        }
        const uint32_t* pData = pHeader + (uiHeaderCount + 1);

        if (uiNumTextures) {
            if (arTextureA.base.size + uiNumTextures > arTextureA.allocator.capacity) {
                arTextureA.SetAllocSize(arTextureA.base.size + uiNumTextures);
            }
            const BSResource::ID* pTextures = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumTextures; ++i) {
                arTextureA.Add(pTextures[i]);
            }
            pData = reinterpret_cast<const uint32_t*>(pTextures + uiNumTextures);
        }
        if (uiNumAddOns) {
            if (arAddOnsA.base.size + uiNumAddOns > arAddOnsA.allocator.capacity) {
                arAddOnsA.SetAllocSize(arAddOnsA.base.size + uiNumAddOns);
            }
            for (uint32_t i = 0; i < uiNumAddOns; ++i) {
                arAddOnsA.Add(pData[i]);
            }
            pData += uiNumAddOns;
        }
        if (uiNumMaterials) {
            if (arMaterialA.base.size + uiNumMaterials > arMaterialA.allocator.capacity) {
                arMaterialA.SetAllocSize(arMaterialA.base.size + uiNumMaterials);
            }
            const BSResource::ID* pMaterials = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumMaterials; ++i) {
                arMaterialA.Add(pMaterials[i]);
            }
        }
    }
}
}   // namespace ns_LoadModelChildDataChunkIntoArrays_Helper_BSTArrayHeapAllocator

// @f4 0x1429ac8b0  shared/formcomponents/TESModel.cpp:59
namespace ns_init_bUseOptimizedTextureLoading {
// src: PC_PDB_2019 0x1429ac8b0: bUseOptimizedTextureLoading. One definition, two functions: its dynamic initializer 0x1429ac8b0 and its atexit
// destructor 0x142b58170.
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);
}   // namespace ns_init_bUseOptimizedTextureLoading

// @f4 0x1429ac910  shared/formcomponents/TESModel.cpp:58
namespace ns_init_bWarnOnMissingFileEntry {
// src: PC_PDB_2019 0x1429ac910: bWarnOnMissingFileEntry. One definition, two functions: its dynamic initializer 0x1429ac910 and its atexit
// destructor 0x142b581b0.
SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
}   // namespace ns_init_bWarnOnMissingFileEntry

// @f4 0x142b58170
namespace ns_atexit_bUseOptimizedTextureLoading {
// src: PC_PDB_2019 0x1429ac8b0: bUseOptimizedTextureLoading. One definition, two functions: its dynamic initializer 0x1429ac8b0 and its atexit
// destructor 0x142b58170.
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);
}   // namespace ns_atexit_bUseOptimizedTextureLoading

// @f4 0x142b581b0
// src: PC_PDB_2019 0x1429ac910: bWarnOnMissingFileEntry. One definition, two functions: its dynamic initializer 0x1429ac910 and its atexit
// destructor 0x142b581b0.
SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
