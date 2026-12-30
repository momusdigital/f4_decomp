// Functions of gamebryo/corelibs/nimain/BSTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "NiAVObject.h"
#include "types/BSShaderProperty.h"
#include "types/NiAlphaProperty.h"
#include "types/NiSkinInstance.h"
#include "types/NiRTTI.h"
#include "types/BSDynPosData.h"

// @f4 0x141bb6090  gamebryo/corelibs/nimain/BSTriShape.cpp:61
namespace ns_BSTriShape_CopyMembers {
// TransferTrackedRecord: moves a tracked allocation and the trailing scalar fields
// from one record into another.  // src: reasoned name
extern "C" void BSGeometry_CopyMembers(void* a, void* b);
extern "C" void BSGeometry_SetRendererData(void* a, void* p);

struct IRendererResourceManager {  // src: reasoned name (global memory manager interface)
    virtual void reserve0() = 0;
    virtual void reserve1() = 0;
    virtual void reserve2() = 0;
    virtual void reserve3() = 0;
    virtual void reserve4() = 0;
    virtual void reserve5() = 0;
    virtual void releaseA(void* p) = 0;
    virtual void releaseB(void* p) = 0;
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;

struct TrackedRecord {  // src: reasoned name
    char pad0[0x148];
    void* ptr;
    char pad1[0x10];
    int count;
    short flags;
};

void TransferTrackedRecord(TrackedRecord* src, TrackedRecord* pkDest)  // src: reasoned name
{
    BSGeometry_CopyMembers(src, pkDest);
    if (src->ptr != pkDest->ptr)
    {
        if (src->ptr)
            IRendererResourceManager_pInstance->releaseA(src->ptr);
        if (pkDest->ptr)
            IRendererResourceManager_pInstance->releaseB(pkDest->ptr);
        BSGeometry_SetRendererData(pkDest, src->ptr);
    }
    pkDest->count = src->count;
    pkDest->flags = src->flags;
}
}   // namespace ns_BSTriShape_CopyMembers

// @f4 0x141bb6340  gamebryo/corelibs/nimain/BSTriShape.cpp:123
void BSGeometry_LinkObject();

void BSTriShape_LinkObject(void)
{
    BSGeometry_LinkObject();
    return;
}

// @f4 0x141bb6350  gamebryo/corelibs/nimain/BSTriShape.cpp:128
void BSGeometry_RegisterStreamables();

void BSTriShape_RegisterStreamables(void)
{
    BSGeometry_RegisterStreamables();
    return;
}

// @f4 0x141bb6360  gamebryo/corelibs/nimain/BSTriShape.cpp:133
namespace ns_BSTriShape_SaveBinary {
// src: Gamebryo (NiBinaryStream: the absolute position at 0x8; slot 6 writes)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unknown08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 Write(const void* apBuffer, unsigned __int64 auiBytes);   // slot 6

    // Writes the bytes and advances the position by what was written.
    unsigned __int64 BinaryWrite(const void* apBuffer, unsigned __int64 auiBytes)
    {
        const unsigned __int64 uiWritten = Write(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 0x08
};

// src: PC_PDB_2019 (NiStream: the output stream m_pkOstr at 0x3a0)
class NiStream
{
public:
    virtual ~NiStream();

    char cStreamData[0x3a0 - 0x8];
    NiBinaryStream* m_pkOstr;   // 0x3a0
};

class BSTriShape;

namespace BSGraphics
{
    // src: PC_PDB_2019 (TriShapeDataAccess: CPU access to a shape's vertex and index data)
    class TriShapeDataAccess
    {
    public:
        void* pIndexBuffer;            // 0x00
        char cData08[0x18];
        unsigned int uiIndexOffset;    // 0x20
        char* pVertexData;             // 0x28
        unsigned short* pIndices;      // 0x30

        // The index data: inside the vertex data when the shape has one buffer, otherwise its own copy.
        const void* GetIndexData() const
        {
            return pIndexBuffer ? pVertexData + uiIndexOffset : static_cast<const void*>(pIndices);
        }
    };

    // src: PC_PDB_2019 (BSGraphics::Renderer)
    class Renderer
    {
    public:
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apAccess);
    };

    namespace Utility
    {
        TriShapeDataAccess* GetTriShapeDataAccess(BSTriShape* apShape, bool abWrite);
    }
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 (BSGeometry: geometry flags at 0x108, renderer data at 0x148, the geometry type at 0x158)
class BSGeometry
{
public:
    virtual void SaveBinary(NiStream& kStream);

    unsigned __int64 GetVertexDesc() const;
    static unsigned int GetVertexSize(unsigned __int64 auiDesc) { return static_cast<unsigned int>(auiDesc << 2) & 0x3c; }
    bool QFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    char cData08[0x108 - 0x8];
    unsigned __int64 uiFlags;       // 0x108
    char cData110[0x148 - 0x110];
    void* pRendererData;            // 0x148
    char cData150[0x158 - 0x150];
    unsigned char ucType;           // 0x158
};

enum
{
    BSGEOM_TYPE_DYNAMIC_TRISHAPE = 0xf,
};

// src: PC_PDB_2019 (BSTriShape: TriangleCount at 0x160, VertexCount at 0x164)
class BSTriShape : public BSGeometry
{
public:
    virtual void SaveBinary(NiStream& kStream);

    unsigned int TriangleCount;    // 0x160
    unsigned short VertexCount;   // 0x164
};

// Saves the counts, then (unless the shape keeps no data) the size of the vertex and index data and the data itself.
// src: PC_PDB_2019 0x141bb6360
void BSTriShape::SaveBinary(NiStream& kStream)
{
    BSGeometry::SaveBinary(kStream);
    kStream.m_pkOstr->BinaryWrite(&TriangleCount, sizeof(TriangleCount));
    kStream.m_pkOstr->BinaryWrite(&VertexCount, sizeof(VertexCount));
    if (!QFlag(9))
    {
        const unsigned int uiVertexSize = GetVertexSize(GetVertexDesc()) * VertexCount;
        const unsigned int uiIndexSize =
            (ucType == BSGEOM_TYPE_DYNAMIC_TRISHAPE ? 4 : 2) * TriangleCount * 3;
        unsigned int uidatasize = pRendererData ? uiIndexSize + uiVertexSize : 0;
        kStream.m_pkOstr->BinaryWrite(&uidatasize, sizeof(uidatasize));
        if (pRendererData)
        {
            BSGraphics::TriShapeDataAccess* pAccess = BSGraphics::Utility::GetTriShapeDataAccess(this, true);
            kStream.m_pkOstr->BinaryWrite(pAccess->pVertexData, uiVertexSize);
            kStream.m_pkOstr->BinaryWrite(pAccess->GetIndexData(), uiIndexSize / 2 * 2);
            BSGraphics_gRenderer.ReleaseTriShapeDataAccess(pAccess);
        }
    }
    else
    {
        unsigned int uidatasize = 0;
        kStream.m_pkOstr->BinaryWrite(&uidatasize, sizeof(uidatasize));
    }
}
}   // namespace ns_BSTriShape_SaveBinary

// @f4 0x141bb6510  gamebryo/corelibs/nimain/BSTriShape.cpp:169
class BSTriShape;

bool BSTriShape_IsEqual(const BSTriShape*)
{
    return false;
}

// @f4 0x141bb65f0  gamebryo/corelibs/nimain/BSTriShape.cpp:35
namespace ns_BSTriShape_ctor_uint64 {


class BSGeometry : public NiAVObject {
protected:
    enum GeometryType : uint8_t { kTriShape = 3 };
    BSGeometry(void* rendererData, uint64_t vertexDesc);
    ~BSGeometry() override;

private:
    float modelBound[4];
    BSShaderProperty* shaderProperty;
    NiAlphaProperty* alphaProperty;
    NiSkinInstance* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;

protected:
    GeometryType geometryType;

private:
    uint8_t geometryFlags;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape(void* rendererData, uint64_t vertexDesc, unsigned int vertexCount, unsigned int triangleCount);
    ~BSTriShape() override;

private:
    uint32_t numTriangles;
    uint16_t numVertices;
};

static_assert(sizeof(NiAVObject) == 0x120, "Scene object layout");
static_assert(sizeof(BSGeometry) == 0x160, "Geometry layout");

// src: PC_PDB_2019 0x141bb65f0
BSTriShape::BSTriShape(void* apRendererData, uint64_t auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount)
    : BSGeometry(apRendererData, auiVertexDesc), numTriangles(auiTriangleCount), numVertices(static_cast<uint16_t>(auiVertexCount))
{
    geometryType = kTriShape;
}
}   // namespace ns_BSTriShape_ctor_uint64

// @f4 0x141bb6640  gamebryo/corelibs/nimain/BSTriShape.cpp:42
namespace ns_BSTriShape_ctor {
struct BSTriShape
{
	void** pVtable;
	char pad08[0x150];
	unsigned char ucType;
	char pad159[0x7];
	unsigned int TriangleCount;
	unsigned short VertexCount;
};
extern void* BSTriShape_vftable[];
void BSGeometry_ctor(BSTriShape* apThis);

BSTriShape* BSTriShape_ctor(BSTriShape* apThis)
{
	BSGeometry_ctor(apThis);
	apThis->pVtable = BSTriShape_vftable;
	apThis->ucType = 3;
	apThis->TriangleCount = 0;
	apThis->VertexCount = 0;
	return apThis;
}
}   // namespace ns_BSTriShape_ctor

// @f4 0x141bb6680  gamebryo/corelibs/nimain/BSTriShape.cpp:47
namespace ns_BSTriShape_dtor {
extern "C" void* BSTriShape_vftable;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" void BSGeometry_SetRendererData(void* self, void* ptr);
extern "C" void BSGeometry_dtor(void* self);

struct BSTriShape {
    void* vtable;
    uint8_t unk08[0x140];
    void* pRendererData;
};

extern "C" void BSTriShape_dtor(BSTriShape* self)
{
    void* rdx = self->pRendererData;
    self->vtable = &BSTriShape_vftable;
    if (rdx != nullptr) {
        void* rcx = IRendererResourceManager_pInstance;
        void** rax = *static_cast<void***>(rcx);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(rax[7]);
        fn(rcx, rdx);
        BSGeometry_SetRendererData(self, nullptr);
    }
    BSGeometry_dtor(self);
}
}   // namespace ns_BSTriShape_dtor

// @f4 0x141bb66e0  gamebryo/corelibs/nimain/BSDynPosData.h:51
namespace ns_BSDynPosData_ctor {
struct BSDynPosData;

struct BSDynPosData
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 pBuffer;
};

extern char BSDynPosData_TagS[];
extern void* BSDynPosData_vftable[];
void NiExtraData_ctor_BSFixedString(BSDynPosData*, void*);

BSDynPosData* BSDynPosData_ctor(BSDynPosData* apThis, unsigned __int64 apData)
{
	NiExtraData_ctor_BSFixedString(apThis, BSDynPosData_TagS);
	apThis->pBuffer = apData;
	apThis->pVtable = BSDynPosData_vftable;
	return apThis;
}
}   // namespace ns_BSDynPosData_ctor

// @f4 0x141bb6720  gamebryo/corelibs/nimain/BSDynPosData.h:53
namespace ns_BSDynPosData_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Engine object base; its teardown runs out of line.
class EngineObject
{
public:
    virtual void* GetRTTI();

    uint8_t pad08[0x10];
};

void NiExtraData_dtor(EngineObject* object) throw();

// Dynamic vertex position data.  src: RTTI
class BSDynPosData : public EngineObject
{
public:
    virtual ~BSDynPosData()
    {
        GameHeapFree(positions);
        positions = 0;
    }

    void* positions;  // 0x18

    void BSDynPosData_dtor();
};

// Destructor: frees the position buffer and tears down the base object.
void BSDynPosData::BSDynPosData_dtor()
{
    this->BSDynPosData::~BSDynPosData();
    NiExtraData_dtor(this);
}
}   // namespace ns_BSDynPosData_dtor

// @f4 0x141bb6790
namespace ns_BSDynPosData_scalar_deleting_dtor {
struct BSDynPosData;

struct BSDynPosData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* pBuffer; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSDynPosData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiExtraData_dtor(BSDynPosData*);

BSDynPosData* BSDynPosData_scalar_deleting_dtor(BSDynPosData* apArg1, int apArg2)
{
    void* value = apArg1->pBuffer;
    apArg1->m0 = BSDynPosData_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    apArg1->pBuffer = 0;
    NiExtraData_dtor(apArg1);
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
}   // namespace ns_BSDynPosData_scalar_deleting_dtor

// @f4 0x141bb6840
namespace ns_BSTriShape_scalar_deleting_dtor {
struct BSTriShape;
struct IRendererResourceManager;

struct BSTriShape
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* pRendererData; // +0x148
};

struct IRendererResourceManager
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void* DecRefTriShape(void*);
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTriShape_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, BSTriShape*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometry_dtor(BSTriShape*);
void* BSGeometry_SetRendererData(BSTriShape*, int);

BSTriShape* BSTriShape_scalar_deleting_dtor(BSTriShape* apArg1, int apArg2)
{
    void* value = apArg1->pRendererData;
    apArg1->m0 = BSTriShape_vftable;
    if (value != 0)
    {
        IRendererResourceManager_pInstance->DecRefTriShape(value);
        BSGeometry_SetRendererData(apArg1, 0);
    }
    BSGeometry_dtor(apArg1);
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
}   // namespace ns_BSTriShape_scalar_deleting_dtor

// @f4 0x141bb68d0  gamebryo/corelibs/nimain/BSDynPosData.h:47
extern const NiRTTI BSDynPosData_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDynPosData::GetRTTI() const
{
    return &BSDynPosData_ms_RTTI;
}

// @f4 0x141bb68e0  gamebryo/corelibs/nimain/BSTriShape.h:25
namespace ns_BSTriShape_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSTriShape_ms_RTTI;

class BSTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTriShape::GetRTTI() const
{
    return &BSTriShape_ms_RTTI;
}
}   // namespace ns_BSTriShape_GetRTTI

// @f4 0x141bb68f0  gamebryo/corelibs/nimain/BSTriShape.h:45
class BSTriShape;

BSTriShape* BSTriShape_IsTriShape(BSTriShape* self)
{
    return self;
}

// @f4 0x142aef2c0  gamebryo/corelibs/nimain/BSTriShape.cpp:29
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTriShape_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTriShape type by name.  src: STRING "BSTriShape"
void init_BSTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSTriShape_ms_RTTI, "BSTriShape", &BSGeometry_ms_RTTI);
}
