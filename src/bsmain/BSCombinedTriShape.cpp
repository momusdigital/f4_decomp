// Functions of bsmain/BSCombinedTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <type_traits>
#include "Setting.h"
#include <stdlib.h>
#include "shared/HandleOwner.h"
#include "shared/InstancePool.h"
#include "shared/Member10_Object.h"
#include "shared/OwnedRef.h"
#include "shared/PoolState.h"
#include "shared/RefCountedBlock.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "types/BSTriShape.h"
#include "BSFixedString.h"

// @f4 0x141cff910  bsmain/BSCombinedTriShape.cpp:57
namespace ns_BSCombinedTriShape_TextureArrayDescription_Initialize {
struct TextureArrayDescription {
    void BSCombinedTriShape_TextureArrayDescription_Initialize(uint32_t count);
    void BSStaticArray_unsigned_int_SetSize();

    uint32_t* counts;
    uint64_t unk08;
    uint64_t total;
    uint64_t pending;
    bool dirty;
};

// Resets the table and zeroes the first count entries.
void TextureArrayDescription::BSCombinedTriShape_TextureArrayDescription_Initialize(uint32_t auiObjectCount) {
    BSStaticArray_unsigned_int_SetSize();
    for (uint32_t i = 0; i < auiObjectCount; ++i) {
        counts[i] = 0;
    }
    total = 0;
    pending = 0;
    dirty = false;
}
}   // namespace ns_BSCombinedTriShape_TextureArrayDescription_Initialize

// @f4 0x141cff960  bsmain/BSCombinedTriShape.cpp:70
namespace ns_BSCombinedTriShape_TextureArrayInfo_Initialize {
class BSCombinedTriShape
{
public:
    struct TextureArrayDescription
    {
        unsigned int* pIndices;
        unsigned int uiCount;
        void* pTextureArray;
        void* pMasterTexture;
        bool bValid;
    };

    struct TextureArrayInfo
    {
        void Initialize(unsigned int auiObjectCount);

        TextureArrayDescription Descs[5];
    };
};

// src: PC_PDB_2019 0x141cff960
void BSCombinedTriShape::TextureArrayInfo::Initialize(unsigned int auiObjectCount)
{
    for (unsigned int i = 0; i < 5; ++i)
    {
        TextureArrayDescription& rDesc = Descs[i];
        if (auiObjectCount != rDesc.uiCount)
        {
            unsigned int* pOld = rDesc.pIndices;
            if (pOld)
            {
                MemoryManager::Instance().Deallocate(pOld, false);
                rDesc.pIndices = 0;
            }
            rDesc.uiCount = auiObjectCount;
            if (auiObjectCount > 0)
            {
                uint64_t uiBytes = static_cast<uint64_t>(auiObjectCount) * sizeof(unsigned int);
                rDesc.pIndices = static_cast<unsigned int*>(MemoryManager::Instance().Allocate(uiBytes, 0, false));
            }
            else
            {
                rDesc.pIndices = 0;
            }
        }

        for (unsigned int j = 0; j < auiObjectCount; ++j)
        {
            rDesc.pIndices[j] = 0;
        }

        rDesc.pTextureArray = 0;
        rDesc.pMasterTexture = 0;
        rDesc.bValid = false;
    }
}
}   // namespace ns_BSCombinedTriShape_TextureArrayInfo_Initialize

// @f4 0x141cffb40  bsmain/BSCombinedTriShape.cpp:169
namespace ns_BSCombinedTriShape_CopyMembers {
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

static __forceinline void MemoryManagerFree(void* apMem, bool abAligned) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(apMem, abAligned);
}




class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw()
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                T::Delete(pOld);
        }
        return *this;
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
        void IncRef(StructuredBuffer* apBuffer) throw();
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

        void IncRef() throw() { _InterlockedIncrement(&iRefCount); }
        void DecRef() throw()
        {
            if (_InterlockedDecrement(&iRefCount) == 0 && pData)
                MemoryManagerFree(pData, true);
        }
    };
}

class NiCloningProcess;

class BSTriShape
{
public:
    virtual ~BSTriShape() throw();
    void CopyMembers(BSTriShape* pkDest, NiCloningProcess& kCloning) throw();
    char pad08[0x168];
};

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
    void CopyMembers(BSCombinedTriShape* pkDest, NiCloningProcess& kCloning);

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
extern bool BSTArray_CopyTo_BSCombinedTriShape(BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>* self, BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>& arDestArray) throw();  // BSTArray<WorldData>::CopyTo

__forceinline void BSCombinedTriShape::TextureFileNameArray::Delete(TextureFileNameArray* apArray) throw()
{
    BSCombinedTriShape_TextureFileNameArray_dtor(apArray);
    MemoryManagerFree(apArray, false);
}

// src: PC_PDB_2019 0x141cffb40
void BSCombinedTriShape::CopyMembers(BSCombinedTriShape* pkDest, NiCloningProcess& kCloning)
{
    BSTriShape::CopyMembers(pkDest, kCloning);
    if (pDynamicData)
        BSGraphics_gRenderer.IncRef(pDynamicData);
    if (pMaterialData)
        BSGraphics_gRenderer.IncRef(pMaterialData);
    if (pLocalMaterialData)
        pLocalMaterialData->IncRef();
    if (pkDest->pDynamicData)
        BSGraphics_gRenderer.DecRef(pkDest->pDynamicData);
    if (pkDest->pMaterialData)
        BSGraphics_gRenderer.DecRef(pkDest->pMaterialData);
    if (pkDest->pLocalMaterialData)
        pkDest->pLocalMaterialData->DecRef();
    pkDest->pDynamicData = pDynamicData;
    pkDest->pMaterialData = pMaterialData;
    pkDest->pLocalMaterialData = pLocalMaterialData;
    BSTArray_CopyTo_BSCombinedTriShape(&WorldDatas, pkDest->WorldDatas);
    for (int i = 0; i < 5; ++i)
        pkDest->pStaticTextures[i] = pStaticTextures[i];
    for (int i = 0; i < 5; ++i)
        pkDest->pTextureFileNames[i] = pTextureFileNames[i];
}
}   // namespace ns_BSCombinedTriShape_CopyMembers

// @f4 0x141cffd20  bsmain/BSCombinedTriShape.cpp:217
namespace ns_BSCombinedTriShape_LoadBinary {
class BSCombinedTriShape;

void BSCombinedTriShape_LoadBinary(BSCombinedTriShape*)
{
}
}   // namespace ns_BSCombinedTriShape_LoadBinary

// @f4 0x141cffd30  bsmain/BSCombinedTriShape.cpp:223
namespace ns_BSCombinedTriShape_LinkObject {
struct BSCombinedTriShape;
struct CombineObjectsMaterialHandle;

struct BSCombinedTriShape
{
	char pad00[0x1e8];
	unsigned __int64 pMaterialData;
	CombineObjectsMaterialHandle* pLocalMaterialData;
	unsigned int uiNumObjects;
	unsigned int uiMaterialSize;
};

struct CombineObjectsMaterialHandle
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern char BSGraphics_gRenderer[];
void BSTriShape_LinkObject();
unsigned __int64 BSGraphics_Renderer_CreateStructuredBuffer(void*, unsigned int, unsigned int, unsigned char, unsigned char, unsigned __int64, unsigned char, unsigned char);

void BSCombinedTriShape_LinkObject(BSCombinedTriShape* apThis)
{
	BSTriShape_LinkObject();
	unsigned __int64 createStructuredBuffer = BSGraphics_Renderer_CreateStructuredBuffer(BSGraphics_gRenderer, apThis->uiMaterialSize, apThis->uiNumObjects, 1, 1, apThis->pLocalMaterialData->u8, 0, 0);
	unsigned __int64 v0 = createStructuredBuffer;
	apThis->pMaterialData = v0;
}
}   // namespace ns_BSCombinedTriShape_LinkObject

// @f4 0x141cffd90  bsmain/BSCombinedTriShape.cpp:231
void BSTriShape_RegisterStreamables();

void BSCombinedTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}

// @f4 0x141cffda0  bsmain/BSCombinedTriShape.cpp:236
namespace ns_BSCombinedTriShape_SaveBinary {
class BSCombinedTriShape;

void BSCombinedTriShape_SaveBinary(BSCombinedTriShape*)
{
}
}   // namespace ns_BSCombinedTriShape_SaveBinary

// @f4 0x141cffdb0  bsmain/BSCombinedTriShape.cpp:242
class BSCombinedTriShape;

bool BSCombinedTriShape_IsEqual(const BSCombinedTriShape*)
{
    return false;
}

// @f4 0x141cffdc0  bsmain/BSCombinedTriShape.cpp:214
namespace ns_BSCombinedTriShape_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiObject
{
public:
    NiObject() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0x10, true);
    }

    char data[0x220];
};

NiObject* BSCombinedTriShape_CreateObject()
{
    ScopedMemoryContext context(0x3b);
    return new NiObject;
}
}   // namespace ns_BSCombinedTriShape_CreateObject

// @f4 0x141cffe50  bsmain/BSCombinedTriShape.cpp:103
namespace ns_BSCombinedTriShape_ctor {
extern "C" {
    void BSTriShape_ctor(void* p);
    void BSTArrayHeapAllocator_ctor(void* p);
    void BSTArrayBase_ctor(void* p);

    extern char BSCombinedTriShape_vftable[];
}

struct ArrayWrap {
    uint8_t alloc[0x10];
    uint8_t base[8];

    __forceinline void Init() {
        BSTArrayHeapAllocator_ctor(alloc);
        BSTArrayBase_ctor(base);
    }
};

struct CombinedTriShape {
    void* vftable;
    uint8_t pad08[0x150];
    uint8_t flag158;
    uint8_t pad159[0x17];
    uint64_t q170[10];
    ArrayWrap arr1;
    uint64_t q1d8[5];
    ArrayWrap arr2;

    CombinedTriShape* Ctor();
};

// src: PC_PDB_2019 0x141cffe50
CombinedTriShape* CombinedTriShape::Ctor() {
    BSTriShape_ctor(this);
    vftable = BSCombinedTriShape_vftable;
    q170[0] = 0; q170[1] = 0; q170[2] = 0; q170[3] = 0; q170[4] = 0;
    q170[5] = 0; q170[6] = 0; q170[7] = 0; q170[8] = 0; q170[9] = 0;
    arr1.Init();
    q1d8[0] = 0; q1d8[1] = 0; q1d8[2] = 0; q1d8[3] = 0; q1d8[4] = 0;
    arr2.Init();
    flag158 = 0xf;
    return this;
}
}   // namespace ns_BSCombinedTriShape_ctor

// @f4 0x141d004f0  bsmain/BSCombinedTriShape.cpp:162
namespace ns_BSCombinedTriShape_SetTextureFileName {

struct Bucket
{
    uint64_t pad;
    BSFixedString* items;   // 0x08
};

struct BSCombinedTriShape
{
    char pad[0x170];
    Bucket* buckets[1];   // 0x170
    void SetTextureFileName(uint32_t bucket, uint32_t index, const BSFixedString& source);
};

void BSFixedString_operator_assign(BSFixedString* self, const BSFixedString* source) throw();

void BSCombinedTriShape::SetTextureFileName(uint32_t aType, uint32_t aIndex, const BSFixedString& arFileName)
{
    BSFixedString_operator_assign(&buckets[aType]->items[aIndex], &arFileName);
}
}   // namespace ns_BSCombinedTriShape_SetTextureFileName

// @f4 0x141d00680  bsmain/BSCombinedTriShape.cpp:250
namespace ns_BSCombinedTriShape_UpdateMaterialData {
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& aRhs) throw();
    const char* pString;
};



namespace BSGraphics
{
    class StructuredBuffer;
    class Texture;
    class Renderer
    {
    public:
        void WriteToStructuredBuffer(StructuredBuffer* apBuffer, void* apSource, unsigned int auiElementSize, unsigned int auiElementCount) throw();
    };
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_Lock(BSGraphics::Renderer* self) throw();  // Renderer lock
extern void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* self) throw();  // Renderer unlock

namespace BSTextureArray
{
    class StaticTexture : public NiRefObject
    {
    public:
        StaticTexture(unsigned int auiWidth, unsigned int auiHeight, bool abFlag) throw();
        static void* operator new(size_t aSize)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(aSize, 0, false);
        }
        static void operator delete(void*) throw();
        virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
        virtual void SetData(void* apData, unsigned int auiSize);
        BSFixedString Name;
        char pad18[0x48];
    };
}

namespace BSCombinedTriShapeUtil
{
    struct MaterialData
    {
        char pad00[0x40];
        unsigned int TextureIndex[5];
        char pad54[0x8];
    };
    struct CombineObjectsMaterialHandle
    {
        volatile long iRefCount;
        MaterialData* pData;
    };
}


class BSCombinedTriShape : public BSTriShape
{
public:
    struct TextureArrayInfo
    {
        unsigned int* pIndices;
        void* pad08;
        void* pData;
        unsigned int uiWidth;
        unsigned int uiHeight;
        bool bFlag;
    };

    void UpdateMaterialData(TextureArrayInfo& arInfos);

    void* pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    char WorldDatas[0x18];
    void* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle* pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
};

// src: PC_PDB_2019 0x141d00680
void BSCombinedTriShape::UpdateMaterialData(TextureArrayInfo& arInfos)
{
    for (unsigned int i = 0; i < 5; ++i) {
        TextureArrayInfo& info = (&arInfos)[i];
        if (info.uiWidth) {
            BSTextureArray::StaticTexture* pTexture = new BSTextureArray::StaticTexture(info.uiWidth, info.uiHeight, info.bFlag);
            pTexture->Name = BSFixedString("[BSCombinedTriShape]");
            if (info.pData && pTexture) {
                pTexture->SetData(info.pData, info.uiWidth);
                pStaticTextures[i] = pTexture;
            }
        }
        for (unsigned int j = 0; j < uiNumObjects; ++j)
            pLocalMaterialData->pData[j].TextureIndex[i] = info.pIndices[j];
    }
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_gRenderer.WriteToStructuredBuffer(pMaterialData, pLocalMaterialData->pData, uiMaterialSize, uiNumObjects);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
}
}   // namespace ns_BSCombinedTriShape_UpdateMaterialData

// @f4 0x141d00810  bsmain/BSCombinedTriShape.cpp:304
// One row of the block: a 32-bit value and three floats.
struct BSCombinedTriShape_SetSubGeomLocalTransform_Row
{
    BSCombinedTriShape_SetSubGeomLocalTransform_Row& operator=(const BSCombinedTriShape_SetSubGeomLocalTransform_Row& o)
    {
        uint32_t v = o.value;
        float    c = o.z;
        float    b = o.y;
        float    a = o.x;
        value = v;
        x = a;
        y = b;
        z = c;
        return *this;
    }

    uint32_t value;
    float    x, y, z;
};

// Reasoned: a 64-byte block (three rows and four 32-bit values).
struct BSCombinedTriShape_SetSubGeomLocalTransform_Block
{
    BSCombinedTriShape_SetSubGeomLocalTransform_Row rows[3];
    uint32_t          extra[4];
};

// An entry of the owner's table (240 bytes, the block first).
struct BSCombinedTriShape_SetSubGeomLocalTransform_Entry
{
    BSCombinedTriShape_SetSubGeomLocalTransform_Block block;
    uint8_t             unk40[0xb0];
};

struct BSCombinedTriShape_SetSubGeomLocalTransform_Owner
{
    void BSCombinedTriShape_SetSubGeomLocalTransform(const BSCombinedTriShape_SetSubGeomLocalTransform_Block& block, uint32_t index);

    uint8_t              unk000[0x1c0];
    BSCombinedTriShape_SetSubGeomLocalTransform_Entry* entries; // 0x1c0
};

// Stores the block in the entry at the index.
void BSCombinedTriShape_SetSubGeomLocalTransform_Owner::BSCombinedTriShape_SetSubGeomLocalTransform(const BSCombinedTriShape_SetSubGeomLocalTransform_Block& block, uint32_t index)
{
    entries[index].block = block;
}

// @f4 0x141d00cf0  bsmain/BSCombinedTriShape.cpp:378
namespace ns_BSCombinedTriShape_SetupCombinedData {
extern "C" {
void BSCombinedTriShape_UpdateCPUWorldBuffer(void* self);
void BSGraphics_Renderer_WriteToStructuredBuffer(void* a, void* b, void* c, int d, int e);
}

extern char BSGraphics_gRenderer[];

struct BSCombinedTriShape {
    char pad0[0x1d8];
    void* pCombinedData;   // +0x1d8
    void* pDynamicData;   // +0x1e0
    char pad1[0x10];
    int uiNumObjects;     // +0x1f8
    void SetupCombinedData();
};

// BSCombinedTriShape_SetupCombinedData
void BSCombinedTriShape::SetupCombinedData() {
    BSCombinedTriShape_UpdateCPUWorldBuffer(this);
    BSGraphics_Renderer_WriteToStructuredBuffer(BSGraphics_gRenderer, pDynamicData, pCombinedData, 100, uiNumObjects);
}
}   // namespace ns_BSCombinedTriShape_SetupCombinedData

// @f4 0x141d00d40  bsmain/BSCombinedTriShape.cpp:389
namespace ns_BSCombinedTriShape_UpdateWorldBound {

struct NiBound
{
    uint32_t centerX;
    uint32_t centerY;
    uint32_t centerZ;
    float radius;

    NiBound& operator=(const NiBound& other)
    {
        uint32_t x = other.centerX;
        float r = other.radius;
        centerX = x;
        centerY = other.centerY;
        centerZ = other.centerZ;
        radius = r;
        return *this;
    }
};

extern "C" void NiBound_Update_BSGeometry(NiBound& self, const NiBound& local, const NiTransform& transform);
extern "C" void NiBound_Merge(NiBound& self, const NiBound* other);

struct NiAVObject
{
    uint8_t pad[0x70];
    NiTransform worldTransform;
};

struct WorldData
{
    uint8_t pad[0xc0];
    NiBound worldBound;
    NiBound localBound;
    NiAVObject* pObject;
    uint8_t pad2[0x8];
};

struct WorldDataArray
{
    WorldData* data;
    uint32_t size;
    uint32_t capacity;
    uint64_t stats;
};

struct BSCombinedTriShape
{
    uint8_t pad[0xb0];
    NiBound worldBound;
    uint8_t pad2[0x100];
    WorldDataArray worldDatas;
    uint8_t pad3[0x20];
    uint32_t uiNumObjects;

    void UpdateWorldBound();
};

void BSCombinedTriShape::UpdateWorldBound()
{
    for (uint32_t i = 0; i < uiNumObjects; i++)
    {
        NiBound& bound = worldDatas.data[i].worldBound;
        NiBound_Update_BSGeometry(bound, worldDatas.data[i].localBound, worldDatas.data[i].pObject->worldTransform);
        if (i == 0)
        {
            worldBound = bound;
        }
        else
        {
            NiBound_Merge(worldBound, &bound);
        }
    }
}
}   // namespace ns_BSCombinedTriShape_UpdateWorldBound

// @f4 0x141d00f60  bsmain/BSCombinedTriShape.cpp:35
namespace ns_BSCombinedTriShapeUtil_CreateLocalMaterialData {
// BSCombinedTriShapeUtil_CreateLocalMaterialData: allocates a 16-byte-aligned pool block for a_count 0x5c-byte records followed
// by a small trailer, initialises the trailer (count 1 and a pointer back to the block start)
// and returns the trailer.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, uint64_t a_size, uint32_t a_alignment, bool a_aligned);

struct Record5C
{
    unsigned char pad00[0x5c];
};

struct CombineObjectsMaterialHandle
{
    uint32_t uiRefCount;
    uint32_t pad04;
    void* Data;
};

CombineObjectsMaterialHandle* BSCombinedTriShapeUtil_CreateLocalMaterialData(uint32_t auiNumObjects)
{
    if (MemoryManager_Instance_uiinitFence.state != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    uint64_t count = auiNumObjects;
    Record5C* records = static_cast<Record5C*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(Record5C) + sizeof(CombineObjectsMaterialHandle), 0x10, true));
    CombineObjectsMaterialHandle* trailer = reinterpret_cast<CombineObjectsMaterialHandle*>(&records[count]);
    trailer->uiRefCount = 1;
    trailer->Data = records;
    return trailer;
}
}   // namespace ns_BSCombinedTriShapeUtil_CreateLocalMaterialData

// @f4 0x141d00fd0  bsmain/BSCombinedTriShape.cpp:48
namespace ns_BSCombinedTriShapeUtil_DecRef {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct CombineObjectsMaterialHandle
{
    volatile long refCount;
    uint32_t pad;
    void* Data;
};

void BSCombinedTriShapeUtil_DecRef(CombineObjectsMaterialHandle* apHandle)
{
    if (_InterlockedDecrement(&apHandle->refCount) == 0)
    {
        void* data = apHandle->Data;
        if (data)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, true);
        }
    }
}
}   // namespace ns_BSCombinedTriShapeUtil_DecRef

// @f4 0x141d01030  bsmain/BSCombinedTriShape.cpp:214
namespace ns_CreateNS_BSCombinedTriShape_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSCombinedTriShape_CreateObject();

void CreateNS_BSCombinedTriShape_Create(void)
{
    BSCombinedTriShape_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSCombinedTriShape_Create

// @f4 0x141d01050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSCombinedTriShape_lambda_810dcafc_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSCombinedTriShape_lambda_810dcafc_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSCombinedTriShape_lambda_810dcafc_operator_call

// @f4 0x141d010e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSCombinedTriShape_lambda_6c58e5f7_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSCombinedTriShape_lambda_6c58e5f7_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSCombinedTriShape_lambda_6c58e5f7_operator_call

// @f4 0x141d01100  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSCombinedTriShape_lambda_6c58e5f7_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x141d01160  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSCombinedTriShape {

class NiBound {
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
public:
    NiBound(const NiBound& other) : m_kCenter(other.m_kCenter), m_fRadius(other.m_fRadius) {
        m_iRadiusAsInt = other.m_iRadiusAsInt;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};


class BSCombinedTriShape {
public:
    struct WorldData {
        NiTransform local, world, previousWorld;
        NiBound localBound, worldBound;
        void* object;
    };
};
typedef BSCombinedTriShape::WorldData WorldData;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x141d01160
void BSTArray<WorldData, BSTArrayHeapAllocator>::ConstructItems<const WorldData&>(
    unsigned aiStartIndex, unsigned aiCount, const WorldData& aP0)
{
    WorldData* next = static_cast<WorldData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) WorldData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSCombinedTriShape

// @f4 0x141d012a0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSCombinedTriShape {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown_Point {
    float x;
    float y;
    float z;
};

// A rotation, translation and scale.  src: PC_PDB_2019 (NiTransform)
struct Unknown_Transform {
    __m128 rotate[3];
    Unknown_Point translate;
    float scale;
};

// A bounding sphere.  src: PC_PDB_2019 (NiBound)
struct Unknown_Bound {
    Unknown_Point center;
    float radius;
};

class NiNode;

// The world placement data of one combined shape.  src: PC_PDB_2019 (BSCombinedTriShape::WorldData layout)
struct Unknown_Record {
    Unknown_Transform NiLocalTransform;
    Unknown_Transform CachedParentWorldTransform;
    Unknown_Transform CachedParentPreviousWorldTransform;
    Unknown_Bound WorldBound;
    Unknown_Bound ModelBound;
    // operator= (folded with CopyVectorRecord).  src: f4decomp_symbols.json
    Unknown_Record& BSCombinedTriShape_WorldData_operator_assign(const Unknown_Record& other);

    const NiNode* pParentNode;
};
// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Record* item) : item(item) {}
    Unknown_Record& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Record* item;
};

class Unknown_Array;

// BSTArray<BSCombinedTriShape::WorldData>::SetSize and ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);
void BSTArray_ConstructItems_BSCombinedTriShape(Unknown_Array* array, uint32_t index, uint32_t count, const Unknown_Record& item);

// A BSTArray<BSCombinedTriShape::WorldData> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Record* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Record*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Record* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Record*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    Unknown_Record& operator[](uint32_t index) { return static_cast<Unknown_Record*>(data)[index]; }

    // Copies every record of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_BSCombinedTriShape(Unknown_Array& arDestArray);
};

bool Unknown_Array::BSTArray_CopyTo_BSCombinedTriShape(Unknown_Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++].BSCombinedTriShape_WorldData_operator_assign(item);
        }
        BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown_Record))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++].BSCombinedTriShape_WorldData_operator_assign(item);
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_Record));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems_BSCombinedTriShape(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSCombinedTriShape

// @f4 0x141d01420  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_uint {
struct Object;
struct Localm18;

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);

Object* BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_uint(Object* apThis, unsigned int aiReserveSize)
{
	Localm18 kLocalm18;
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	kLocalm18.pVtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
	kLocalm18.p8 = apThis;
	BSTArrayBase_InitialReserve(&apThis->k10, &kLocalm18, (unsigned int)aiReserveSize, 8);
	return apThis;
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_uint

// @f4 0x141d01480  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_BSCombinedTriShape {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_BSCombinedTriShape(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_BSCombinedTriShape

// @f4 0x141d014a0  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_uint {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // constructor

struct Array
{
    Array* BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_uint(uint32_t count, uint32_t unk);
    void             BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup(uint32_t count, uint32_t unk); // fills the array

    BSTArrayHeapAllocator allocator; // 0x00
    BSTArrayBase          base;      // 0x10
};

// Constructor: an empty array, then filled.
Array* Array::BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_uint(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup(aiReserveSize, aiInitialSize);
    return this;
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_uint

// @f4 0x141d014f0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141d017b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_dtor {
struct BSGraphics_Texture;  // BSGraphics::Texture
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGraphics_TexturePtrArray::BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_dtor

// @f4 0x141d017f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_dtor {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSCombinedTriShape_WorldDataArray::BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_dtor

// @f4 0x141d01850  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BSCombinedTriShape {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSCombinedTriShape_TextureFileNameArray_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BSCombinedTriShape(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSCombinedTriShape_TextureFileNameArray_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_BSCombinedTriShape

// @f4 0x141d018d0  bsmain/BSCombinedTriShape.cpp:86
namespace ns_BSCombinedTriShape_TextureFileNameArray_dtor {
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x141b0f2e0
class MemoryManager {
public:
    void Deallocate(void* allocation, bool aligned);

    // src: reasoned name (returns the process-wide memory manager)
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x141b41e60
class BSFixedString {
public:
    ~BSFixedString();

private:
    // src: reasoned name (pointer to the interned string)
    const char* data;
};


// src: PC_PDB_2019 0x141d018d0
class BSCombinedTriShape {
public:
    class TextureFileNameArray : public BSIntrusiveRefCounted {
    public:
        ~TextureFileNameArray();

    private:
        BSFixedString* pData;
    };
};

namespace {

// src: reasoned name (array allocation metadata before the first element)
struct __declspec(align(8)) ArrayCookie {
    int count;
};

} // namespace

// src: PC_PDB_2019 0x141d018d0
BSCombinedTriShape::TextureFileNameArray::~TextureFileNameArray()
{
    BSFixedString* data = pData;
    if (!data) {
        return;
    }

    ArrayCookie* allocation = reinterpret_cast<ArrayCookie*>(data) - 1;
    int count = allocation->count;
    BSFixedString* end = data + count;
    while (--count >= 0) {
        (--end)->~BSFixedString();
    }
    MemoryManager::GetSingleton().Deallocate(allocation, false);
}
}   // namespace ns_BSCombinedTriShape_TextureFileNameArray_dtor

// @f4 0x141d01960  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSCombinedTriShape {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSCombinedTriShape_TextureFileNameArray_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSCombinedTriShape(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSCombinedTriShape_TextureFileNameArray_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSCombinedTriShape

// @f4 0x141d019e0  bssystem/BSTSmartPointer.h:175
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSCombinedTriShape_TextureFileNameArray_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSCombinedTriShape_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSCombinedTriShape_TextureFileNameArray_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}

// @f4 0x141d01a50  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTextureArray_StaticTexture_operator_assign_BSCombinedTriShape(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141d01a90  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSTextureArray_StaticTexture_operator_assign_BSCombinedTriShape_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTextureArray_StaticTexture_operator_assign_BSCombinedTriShape_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSTextureArray_StaticTexture_operator_assign_BSCombinedTriShape_2

// @f4 0x141d01ad0
namespace vector_record {
struct Triplet {
    float x, y, z;
};
struct Entry {
    uint32_t tag;
    Triplet value;
    void Set(uint32_t newTag, float newX, float newY, float newZ) {
        tag = newTag;
        value.x = newX;
        value.y = newY;
        value.z = newZ;
    }
    void Assign(const Entry& source) {
        Set(source.tag, source.value.x, source.value.y, source.value.z);
    }
};
struct Block {
    Entry entries[3];
    uint32_t words[4];
    void Assign(const Block& source) {
        for (unsigned i = 0; i < 3; ++i)
            entries[i].Assign(source.entries[i]);
        for (unsigned i = 0; i < 4; ++i)
            words[i] = source.words[i];
    }
};
struct Tail {
    uint32_t words[3];
    float value;
    void Assign(const Tail& source) {
        const float savedValue = source.value;
        for (unsigned i = 0; i < 3; ++i)
            words[i] = source.words[i];
        value = savedValue;
    }
};
struct Record {
    Block blocks[3];
    Tail tails[2];
    void* last;
};
}

// src: reasoned from copying the three repeated blocks, two trailers and final pointer-sized field.
vector_record::Record* CopyVectorRecord(vector_record::Record* to, const vector_record::Record* from) {
    to->blocks[0].Assign(from->blocks[0]);
    to->blocks[1].Assign(from->blocks[1]);
    to->blocks[2].Assign(from->blocks[2]);
    to->tails[0].Assign(from->tails[0]);
    to->tails[1].Assign(from->tails[1]);
    to->last = from->last;
    return to;
}

// @f4 0x141d01d40  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_ne(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_ne

// @f4 0x141d01d50  bscore/bsstaticarray.h:39
// src: reasoned - returns an indexed element from an indirect 32-bit value array.
unsigned int* GetIndirectDwordElement(unsigned int* const* values, unsigned int index)
{
    return *values + index;
}

// @f4 0x141d01d60  bscore/BSTArray.inl:462
uint64_t BSTArray_operator_index_BSCombinedTriShape(uint64_t self, uint64_t aiIndex)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    return ((static_cast<uint64_t>(static_cast<uint32_t>(aiIndex)) * 0xf0) + value1);
}

// @f4 0x141d01d70  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_BSCombinedTriShape {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTSmartPointer_operator_arrow_BSCombinedTriShape(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTSmartPointer_operator_arrow_BSCombinedTriShape

// @f4 0x141d01d80  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141d01d90  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_BSCombinedTriShape_WorldData_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141d01da0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_inc {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

Object* BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_inc(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_inc

// @f4 0x141d01db0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSCombinedTriShape_WorldData_operator_inc {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

Object* BSTArrayIterator_BSCombinedTriShape_WorldData_operator_inc(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace ns_BSTArrayIterator_BSCombinedTriShape_WorldData_operator_inc

// @f4 0x141d01dc0
namespace ns_BSCombinedTriShape_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSCombinedTriShape_dtor(void*, int);

void* BSCombinedTriShape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSCombinedTriShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSCombinedTriShape_scalar_deleting_dtor

// @f4 0x141d01e20
namespace ns_BSCombinedTriShape_TextureFileNameArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSCombinedTriShape_TextureFileNameArray_dtor(void*, int);

void* BSCombinedTriShape_TextureFileNameArray_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSCombinedTriShape_TextureFileNameArray_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSCombinedTriShape_TextureFileNameArray_scalar_deleting_dtor

// @f4 0x141d01ea0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Add

// @f4 0x141d01f00  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Add {
uint64_t BSTArray_ConstructItems_BSCombinedTriShape(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Add(uint64_t self, uint64_t aValue)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((self + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0xf0));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_BSCombinedTriShape(self, callResult571, 1, aValue);
    }
    return callResult571;
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Add

// @f4 0x141d01f70  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_AddUninitialized {
struct BSGraphics_Texture;  // BSGraphics::Texture

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSGraphics_TexturePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSGraphics_Texture*));
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141d01fb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSCombinedTriShape {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSCombinedTriShape_WorldDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSCombinedTriShape

// @f4 0x141d01ff0  bscore/bsstaticarray.h:78
namespace ns_BSStaticArray_unsigned_int_AllocateElements {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*,int*);
void* MemoryManager_Allocate(void*,size_t,uint32_t,bool);

struct ArrayOwner
{
    void* data;
    uint32_t count;
};

void BSStaticArray_unsigned_int_AllocateElements(ArrayOwner* owner)
{
    uint32_t count = owner->count;
    if (count != 0)
    {
        uint64_t bytes = (uint64_t)count << 2;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        owner->data = MemoryManager_Allocate((void*)&MemoryManager_Instance_cbuffer, bytes, 0, false);
    }
    else
    {
        owner->data = 0;
    }
}
}   // namespace ns_BSStaticArray_unsigned_int_AllocateElements

// @f4 0x141d02060  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Clear {
struct BSGraphics_Texture;  // BSGraphics::Texture

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_TexturePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Clear

// @f4 0x141d02090  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Clear {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSCombinedTriShape_WorldDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Clear

// @f4 0x141d020c0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSCombinedTriShape {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};
struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO), radius(0.0f) {}
};

class BSCombinedTriShape {
public:
    struct WorldData {
        NiTransform local, world, previousWorld;
        NiBound localBound, worldBound;
        unsigned char remainingData[16];
        WorldData() {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141d020c0
void BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    BSCombinedTriShape::WorldData* next = static_cast<BSCombinedTriShape::WorldData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSCombinedTriShape::WorldData;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSCombinedTriShape

// @f4 0x141d02170  bscore/bsstaticarray.h:104
// Does nothing (an empty override or callback).
void BSStaticArray_unsigned_int_ConstructElements()
{
}

// @f4 0x141d02180  bscore/bsstaticarray.h:95
namespace ns_BSStaticArray_unsigned_int_DeallocateElements {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_unsigned_int_DeallocateElements(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSStaticArray_unsigned_int_DeallocateElements

// @f4 0x141d02210  bsmain/BSCombinedTriShape.h:92
namespace ns_BSCombinedTriShape_GetRTTI {
class NiRTTI;
class BSCombinedTriShape;
extern const NiRTTI BSCombinedTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSCombinedTriShape_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSCombinedTriShape_GetRTTI(const BSCombinedTriShape*)
{
    return &BSCombinedTriShape_ms_RTTI;
}
}   // namespace ns_BSCombinedTriShape_GetRTTI

// @f4 0x141d02220  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve

// @f4 0x141d02260  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSCombinedTriShape {
// BSTArray_InitialReserve_BSCombinedTriShape: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 240-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BSCombinedTriShape(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_BSCombinedTriShape(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 240);
}
}   // namespace ns_BSTArray_InitialReserve_BSCombinedTriShape

// @f4 0x141d022a0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of physics records.  src: reasoned name
class PhysicsRecordArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

void BSTArray_ConstructDefaultItems_BSCombinedTriShape(PhysicsRecordArray* array, uint32_t first, uint32_t last);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

bool BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup(PhysicsRecordArray* array, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    uint32_t reserveSize = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        reserveSize = aiReserveSize;

    array->base.size = 0;
    HeapAllocatorFunctor allocator(array);
    bool allocated = BSTArrayBase_InitialReserve(&array->base, allocator, reserveSize, 240);
    if (allocated && aiInitialSize)
    {
        BSTArray_ConstructDefaultItems_BSCombinedTriShape(array, 0, aiInitialSize);
        array->base.size = aiInitialSize;
    }
    return allocated;
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup

// @f4 0x141d02330  bsmain/BSCombinedTriShape.h:113
namespace ns_BSCombinedTriShape_IsBSCombinedTriShape {
class BSCombinedTriShape;

BSCombinedTriShape* BSCombinedTriShape_IsBSCombinedTriShape(BSCombinedTriShape* self)
{
    return self;
}
}   // namespace ns_BSCombinedTriShape_IsBSCombinedTriShape

// @f4 0x141d02340  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_QAllocSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_QAllocSize

// @f4 0x141d02350  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BSCombinedTriShape {
class MemoryManager;

struct TextureFileNameArray {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSCombinedTriShape_TextureFileNameArray_dtor(TextureFileNameArray* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(TextureFileNameArray* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        BSCombinedTriShape_TextureFileNameArray_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BSCombinedTriShape

// @f4 0x141d023c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetAllocSize {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSCombinedTriShape_WorldDataArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141d02420  bscore/bsstaticarray.h:142
namespace ns_BSStaticArray_unsigned_int_SetSize {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BSStaticArray_unsigned_int_AllocateElements(Object*);

void BSStaticArray_unsigned_int_SetSize(Object* apThis, unsigned int aiNumElements)
{
	if ((unsigned int)aiNumElements != apThis->u8)
	{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	}
	apThis->u8 = (unsigned int)aiNumElements;
	BSStaticArray_unsigned_int_AllocateElements(apThis);
	}
}
}   // namespace ns_BSStaticArray_unsigned_int_SetSize

// @f4 0x141d024a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

class BSCombinedTriShape
{
public:
    // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
    struct WorldData
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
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
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141d024a0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetSize

// @f4 0x142af5a50  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape);
}

// @f4 0x142af5a60  bsmain/BSCombinedTriShape.cpp:165
namespace ns_init_BSCombinedTriShape_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSCombinedTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCombinedTriShape type by name.  src: STRING "BSCombinedTriShape"
void init_BSCombinedTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSCombinedTriShape_ms_RTTI, "BSCombinedTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace ns_init_BSCombinedTriShape_ms_RTTI

// @f4 0x142bfec60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape
