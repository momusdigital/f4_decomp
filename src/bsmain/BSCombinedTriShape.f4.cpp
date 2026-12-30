// Functions of bsmain/BSCombinedTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint4.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiProperty.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"

// @f4 0x141cfff30  bsmain/BSCombinedTriShape.cpp:113
namespace ns_BSCombinedTriShape_ctor_uint64 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static void GlobalDeallocate(void* apMemory, bool abAligned);
};

// The engine heap and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::GlobalAllocate(size_t auiSize, uint32_t auiAlignment, bool abAligned)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, auiAlignment, abAligned);
}

inline void MemoryManager::GlobalDeallocate(void* apMemory, bool abAligned)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(apMemory, abAligned);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The BSTArrayHeapAllocator and BSTArrayBase constructors and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

namespace BSGraphics {
class StructuredBuffer;
class Texture;

// The renderer.  src: f4decomp_symbols.json (BSGraphics::Renderer members)
class Renderer {
public:
    StructuredBuffer* CreateStructuredBuffer(uint32_t auiElementSize, uint32_t auiNumElements, bool abCPUWrite, bool abGPUWrite, const void* apInitialData, bool abAppend, bool abRaw);
    void ReadBackStructuredBuffer(StructuredBuffer* apBuffer, void* apData, uint32_t auiElementSize, uint32_t auiNumElements);
    void Lock();
    void Unlock();
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;





namespace DirectX {
// src: PC_PDB_2019 DirectX::XMFLOAT4
struct XMFLOAT4 {
    float x;
    float y;
    float z;
    float w;
};
}





// src: PC_PDB_2019 BSTriShape, f4decomp_symbols.json (constructor)
class BSTriShape : public BSGeometry {
public:
    BSTriShape(void* apRendererData, uint64_t auiVertexDesc, uint32_t auiVertexCount, uint32_t auiTriangleCount);

    uint32_t TriangleCount;
    uint16_t VertexCount;
};

// A static texture of a texture array.  src: PC_PDB_2019 BSTextureArray::StaticTexture
class Unknown_StaticTexture;

// NiPointer<BSTextureArray::StaticTexture>.
class Unknown_StaticTexturePtr {
public:
    Unknown_StaticTexturePtr() : m_pObject(nullptr) {}

    Unknown_StaticTexture* m_pObject;
};

class BSCombinedTriShape : public BSTriShape {
public:
    // src: PC_PDB_2019 BSCombinedTriShape::WorldData
    struct WorldData {
        NiTransform NiLocalTransform;
        NiTransform CachedParentWorldTransform;
        NiTransform CachedParentPreviousWorldTransform;
        NiBound WorldBound;
        NiBound ModelBound;
        const NiNode* pParentNode;
    };

    // src: PC_PDB_2019 BSCombinedTriShape::CombinedData
    struct CombinedData {
        static void* operator new[](size_t auiSize) { return MemoryManager::GlobalAllocate(auiSize, 0, false); }

        float WorldData[24];
        float CubeMapIndex;
    };

    // src: PC_PDB_2019 BSCombinedTriShape::CombineObjectsMaterial
    struct CombineObjectsMaterial {
        DirectX::XMFLOAT4 SpecularParam;
        DirectX::XMFLOAT4 EmitColor;
        DirectX::XMFLOAT4 WetnessControlSpec;
        DirectX::XMFLOAT4 WetnessControlReflect;
        uint32_t TexIndex[5];
        float LookupScale;
        float EnvMapScale;
    };

    // src: PC_PDB_2019 BSCombinedTriShapeUtil::CombineObjectsMaterialHandle
    struct CombineObjectsMaterialHandle {
        uint32_t uiRefCount;
        CombineObjectsMaterial* Data;
    };

    // src: PC_PDB_2019 BSCombinedTriShape::TextureFileNameArray, f4decomp_symbols.json
    class TextureFileNameArray {
    public:
        static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::GlobalDeallocate(apMemory, false); }

        TextureFileNameArray(uint32_t auiCount);
        ~TextureFileNameArray();

        void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

        uint32_t uiRefCount;
        const char** pData;
    };

    // BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount>.
    class TextureFileNameArrayPtr {
    public:
        TextureFileNameArrayPtr() : pObject(nullptr) {}
        TextureFileNameArrayPtr& operator=(TextureFileNameArray* apObject)
        {
            TextureFileNameArray* pold = pObject;
            if (apObject != pold) {
                if (apObject) {
                    apObject->IncRef();
                }
                pObject = apObject;
                if (pold && pold->DecRef() == 0) {
                    delete pold;
                }
            }
            return *this;
        }

        TextureFileNameArray* pObject;
    };

    // BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>.
    class WorldDataArray {
    public:
        explicit WorldDataArray(uint32_t auiCount);

        WorldData& operator[](uint32_t auiIndex) { return static_cast<WorldData*>(allocator.data)[auiIndex]; }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    // BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>.
    class TextureArray {
    public:
        TextureArray()
        {
            BSTArrayHeapAllocator_ctor(&allocator);
            BSTArrayBase_ctor(&base);
        }
        void Reserve(uint32_t auiCount)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            BSTArrayBase_InitialReserve(&base, functor, auiCount, sizeof(BSGraphics::Texture*));
        }
        void Add(BSGraphics::Texture* const& apTexture)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSGraphics::Texture*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                BSGraphics::Texture** item = static_cast<BSGraphics::Texture**>(allocator.data) + index;
                if (item) {
                    *item = apTexture;
                }
            }
        }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    BSCombinedTriShape(void* apRendererData, uint64_t auiVertexDesc, uint32_t auiVertexCount, uint32_t auiTriangleCount, uint32_t auiNumObjects, uint32_t auiMaterialSize, void* apMaterialData, BSGraphics::Texture** apEnvMapTextures);
    virtual ~BSCombinedTriShape();

    TextureFileNameArrayPtr pTextureFileNames[5];
    Unknown_StaticTexturePtr pStaticTextures[5];
    WorldDataArray WorldDatas;
    CombinedData* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    CombineObjectsMaterialHandle* pLocalMaterialData;
    uint32_t uiNumObjects;
    uint32_t uiMaterialSize;
    TextureArray EnvMapArray;
};

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::InitialSetup.  src: f4decomp_symbols.json
bool BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup(BSCombinedTriShape::WorldDataArray* apArray, uint32_t auiCount, uint32_t auiReserve);

inline BSCombinedTriShape::WorldDataArray::WorldDataArray(uint32_t auiCount)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup(this, auiCount, auiCount);
}

// src: PC_PDB_2019 0x141cfff30
BSCombinedTriShape::BSCombinedTriShape(void* apRendererData, uint64_t auiVertexDesc, uint32_t auiVertexCount, uint32_t auiTriangleCount, uint32_t auiNumObjects, uint32_t auiMaterialSize, void* apMaterialData, BSGraphics::Texture** apEnvMapTextures)
    : BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount),
      WorldDatas(auiNumObjects),
      uiNumObjects(auiNumObjects),
      uiMaterialSize(auiMaterialSize)
{
    EnvMapArray.Reserve(auiNumObjects);
    pDynamicData = BSGraphics_gRenderer.CreateStructuredBuffer(100, auiNumObjects, true, true, nullptr, false, false);
    pMaterialData = BSGraphics_gRenderer.CreateStructuredBuffer(auiMaterialSize, auiNumObjects, true, true, apMaterialData, false, false);
    CombineObjectsMaterial* pmaterials = static_cast<CombineObjectsMaterial*>(MemoryManager::GlobalAllocate(auiNumObjects * sizeof(CombineObjectsMaterial) + sizeof(CombineObjectsMaterialHandle), 16, true));
    CombineObjectsMaterialHandle* phandle = reinterpret_cast<CombineObjectsMaterialHandle*>(pmaterials + auiNumObjects);
    phandle->uiRefCount = 1;
    phandle->Data = pmaterials;
    pLocalMaterialData = phandle;
    BSGraphics_gRenderer.Lock();
    BSGraphics_gRenderer.ReadBackStructuredBuffer(pMaterialData, pLocalMaterialData->Data, uiMaterialSize, uiNumObjects);
    BSGraphics_gRenderer.Unlock();
    for (uint32_t i = 0; i < auiNumObjects; ++i) {
        EnvMapArray.Add(apEnvMapTextures[i]);
    }
    for (uint32_t i = 0; i < 5; ++i) {
        pTextureFileNames[i] = new TextureFileNameArray(auiNumObjects);
    }
    for (uint32_t i = 0; i < uiNumObjects; ++i) {
        WorldDatas[i].pParentNode = nullptr;
    }
    ucType = 15;
    pCombinedData = new CombinedData[uiNumObjects];
}
}   // namespace ns_BSCombinedTriShape_ctor_uint64

// @f4 0x141d00310  bsmain/BSCombinedTriShape.cpp:146
namespace ns_BSCombinedTriShape_dtor {
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

static __forceinline void MemoryManagerFree(void* apMem, bool abAligned) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(apMem, abAligned);
}

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() throw()
    {
        T* item = static_cast<T*>(this->data);
        if (item) {
            for (unsigned int count = size; count; --count, ++item)
                item->~T();
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};



class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    __forceinline ~BSTSmartPointer() throw()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            T::Delete(pObject);
    }
    T* pPtr;
};

namespace BSGraphics
{
    class StructuredBuffer;
    class Texture;
    class Renderer
    {
    public:
        void DecRef(StructuredBuffer* apBuffer) throw();
    };
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSTextureArray
{
    class StaticTexture : public NiRefObject
    {
    };
}

namespace BSCombinedTriShapeUtil
{
    struct CombineObjectsMaterialHandle
    {
        volatile long iRefCount;
        void* pData;

        void DecRef() throw()
        {
            if (_InterlockedDecrement(&iRefCount) == 0 && pData)
                MemoryManagerFree(pData, true);
        }
    };
}


class BSCombinedTriShape : public BSTriShape
{
public:
    struct TextureFileNameArray
    {
        static void Delete(TextureFileNameArray* apArray) throw();
        volatile long uiRefCount;
    };
    struct WorldData
    {
        char data[0x40];
    };
    struct CombinedData;

    virtual ~BSCombinedTriShape() throw();

    BSTSmartPointer<TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    BSTArray<WorldData, BSTArrayHeapAllocator> WorldDatas;
    CombinedData* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle* pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
    BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator> EnvMapArray;
};

extern void BSCombinedTriShape_TextureFileNameArray_dtor(BSCombinedTriShape::TextureFileNameArray* self) throw();  // BSCombinedTriShape::TextureFileNameArray::~TextureFileNameArray

__forceinline void BSCombinedTriShape::TextureFileNameArray::Delete(TextureFileNameArray* apArray) throw()
{
    BSCombinedTriShape_TextureFileNameArray_dtor(apArray);
    MemoryManagerFree(apArray, false);
}

// src: PC_PDB_2019 0x141d00310
BSCombinedTriShape::~BSCombinedTriShape() throw()
{
    pLocalMaterialData->DecRef();
    if (pMaterialData)
        BSGraphics_gRenderer.DecRef(pMaterialData);
    if (pDynamicData)
        BSGraphics_gRenderer.DecRef(pDynamicData);
    MemoryManagerFree(pCombinedData, false);
    pCombinedData = 0;
}
}   // namespace ns_BSCombinedTriShape_dtor
