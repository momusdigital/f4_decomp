// Functions of bsshader/BSMeshLODTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <string.h>
#include "NiObject.h"

// @f4 0x1428bcf10  bsshader/BSMeshLODTriShape.cpp:37
namespace ns_BSMeshLODTriShape_CopyMembers {
// src: reasoned
struct BSMeshLODTriShape
{
    void BSMeshLODTriShape_CopyMembers(BSMeshLODTriShape* clone);

    uint8_t  unk000[0x170];
    uint32_t values[3]; // 0x170
};

void BSTriShape_CopyMembers(BSMeshLODTriShape* object, BSMeshLODTriShape* clone); // the base class's CopyMembers

// CopyMembers: the base part, then the three values.
void BSMeshLODTriShape::BSMeshLODTriShape_CopyMembers(BSMeshLODTriShape* pkDest)
{
    BSTriShape_CopyMembers(this, pkDest);
    pkDest->values[0] = values[0];
    pkDest->values[1] = values[1];
    pkDest->values[2] = values[2];
}
}   // namespace ns_BSMeshLODTriShape_CopyMembers

// @f4 0x1428bcf60  bsshader/BSMeshLODTriShape.cpp:51
namespace ns_BSMeshLODTriShape_LoadBinary {
class NiBinaryStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t size);  // slot 5
    uint64_t m_uiAbsoluteCurrentPos;  // 08
};
struct NiStream {
    char pad00[0x398];
    NiBinaryStream* m_pkIstr;  // 398
};
struct BSMeshLODTriShape {
    char pad00[0x170];
    char header[0xc];  // 170
};
void BSTriShape_LoadBinary(BSMeshLODTriShape* object, NiStream* source);

// Loads the base (BSTriShape_LoadBinary), then reads the 12-byte header at +0x170 from the source's stream.
void BSMeshLODTriShape_LoadBinary(BSMeshLODTriShape* object, NiStream& kStream)
{
    BSTriShape_LoadBinary(object, &kStream);
    NiBinaryStream* stream = kStream.m_pkIstr;
    stream->m_uiAbsoluteCurrentPos += stream->Read(object->header, 0xC);
}
}   // namespace ns_BSMeshLODTriShape_LoadBinary

// @f4 0x1428bcfb0  bsshader/BSMeshLODTriShape.cpp:58
void BSTriShape_LinkObject();

void BSMeshLODTriShape_LinkObject(void)
{
    BSTriShape_LinkObject();
    return;
}

// @f4 0x1428bcfc0  bsshader/BSMeshLODTriShape.cpp:63
void BSTriShape_RegisterStreamables();

void BSMeshLODTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}

// @f4 0x1428bcfd0  bsshader/BSMeshLODTriShape.cpp:68
struct SaveStream
{
    virtual void Open();
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void GetPosition();
    virtual void Read();
    virtual size_t Write(const void* source, size_t size);

    size_t bytesWritten;

    void WriteField(const void* source, size_t size)
    {
        bytesWritten += Write(source, size);
    }
};

struct SaveContext
{
    uint8_t serializationState[0x3a0];
    SaveStream* stream;
};

struct Position
{
    float x, y, z;
};

struct SpatialRecord
{
    uint8_t baseRecord[0x170];
    Position position;
};

void BSTriShape_SaveBinary(SpatialRecord* record, SaveContext* context);

void BSMeshLODTriShape_SaveBinary(SpatialRecord* record, SaveContext* context)
{
    BSTriShape_SaveBinary(record, context);
    context->stream->WriteField(&record->position, sizeof(record->position));
}

// @f4 0x1428bd020  bsshader/BSMeshLODTriShape.cpp:75
void BSTriShape_IsEqual();

void BSMeshLODTriShape_IsEqual(void)
{
    BSTriShape_IsEqual();
    return;
}

// @f4 0x1428bd030  bsshader/BSMeshLODTriShape.cpp:48
namespace ns_BSMeshLODTriShape_CreateObject {

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();

static inline void* HeapAllocate(size_t size, uint32_t alignment) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, alignment, true);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~ContextSave() { etMemContextS = old; }
    uint32_t old;
};

struct BSMeshLODTriShapeData {
    void* vftable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    uint64_t flags108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    uint8_t type158;
    uint8_t unk159;
    uint16_t unk15a;
    uint32_t unk15c;
    void* unk160;
    void* unk168;
    uint32_t uiNumPrimitivesA[3];
};

extern const unsigned char BSMeshLODTriShape_vftable[];
void BSTriShape_ctor(void* object) throw();

class BSMeshLODTriShape {
public:
    // src: PC_PDB_2019 0x1428bd030
    static NiObject* CreateObject();
};

NiObject* BSMeshLODTriShape::CreateObject()
{
    ContextSave context(0x3b);
    BSMeshLODTriShapeData* mesh = (BSMeshLODTriShapeData*)HeapAllocate(0x180, 0x10);
    if (mesh != nullptr) {
        BSTriShape_ctor(mesh);
        void** vtableSlot = &mesh->vftable;
        mesh->type158 = 5;
        *vtableSlot = (void*)BSMeshLODTriShape_vftable;
        mesh->flags108 |= 0x1000;
        uint32_t* counts = mesh->uiNumPrimitivesA;
        for (int i = 3; i != 0; --i)
            *counts++ = 0;
        return (NiObject*)mesh;
    }
    return nullptr;
}
}   // namespace ns_BSMeshLODTriShape_CreateObject

// @f4 0x1428bd110  bsshader/BSMeshLODTriShape.cpp:150
namespace ns_BSMeshLODTriShape_ctor {
extern const void* BSMeshLODTriShape_vftable[];

// BSTriShape -> BSGeometry -> NiAVObject -> NiObjectNET -> NiObject -> NiRefObject (RTTI); only the fields this
// constructor touches are declared.
class BSMeshLODTriShape {
public:
    BSMeshLODTriShape();

    const void* const* vtable;  // 000
};

void BSTriShape_ctor(BSMeshLODTriShape* shape);

// src: RTTI (default constructor: stores the BSMeshLODTriShape vtable after the BSTriShape base constructor)
BSMeshLODTriShape::BSMeshLODTriShape()
{
    BSTriShape_ctor(this);
    uint8_t* object = reinterpret_cast<uint8_t*>(this);
    uint8_t& geometryType = *(object + 0x158);
    geometryType = 5;
    vtable = BSMeshLODTriShape_vftable;
    uint64_t& objectFlags = *reinterpret_cast<uint64_t*>(object + 0x108);
    objectFlags |= 0x1000;
    *reinterpret_cast<void**>(object + 0x170) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x178) = 0;
}
}   // namespace ns_BSMeshLODTriShape_ctor

// @f4 0x1428bd160  bsshader/BSMeshLODTriShape.cpp:163
namespace ns_BSMeshLODTriShape_GetStartIndex {
class BSMeshLODTriShape {
public:
    unsigned int GetStartIndex(unsigned int aLodLevel) const;

    char pad[0x170];
    unsigned int uiNumPrimitivesA[3];   // 0x170
};

// src: PC_PDB_2019 0x1428bd160
unsigned int BSMeshLODTriShape::GetStartIndex(unsigned int aLodLevel) const
{
    unsigned int start = 0;
    if ((aLodLevel & 0x80) > 0) {
        aLodLevel &= ~0x80;
        for (unsigned int i = 0; i < aLodLevel; ++i)
            start += uiNumPrimitivesA[i];
    }
    return start * 3;
}
}   // namespace ns_BSMeshLODTriShape_GetStartIndex

// @f4 0x1428bd1f0  bsshader/BSMeshLODTriShape.cpp:233
void BSMeshLODTriShape_GetNumPrimitivesAtLodMode();

void BSMeshLODTriShape_GetRenderableTris(void)
{
    BSMeshLODTriShape_GetNumPrimitivesAtLodMode();
    return;
}

// @f4 0x1428bd200  bsshader/BSMeshLODTriShape.cpp:244
namespace ns_BSMeshLODTriShape_GetRenderable {
// A triangle shape whose index buffer holds several levels of detail.  src: RTTI
class BSMeshLODTriShape {
public:
    bool GetRenderable(uint32_t auiLODMode, uint32_t auiFadeLOD, bool abMeshLODFade);
    uint32_t GetNumPrimitivesAtLodMode(uint32_t auiLODMode) const;
};

// Whether the shape has triangles at its level of detail (or at the one it fades to).  src: PC_PDB_2019 0x1428bd200
bool BSMeshLODTriShape::GetRenderable(uint32_t auiLODMode, uint32_t auiFadeLOD, bool abMeshLODFade)
{
    bool bRenderable = GetNumPrimitivesAtLodMode(auiLODMode) != 0;
    if (abMeshLODFade)
        abMeshLODFade = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    return bRenderable || abMeshLODFade;
}
}   // namespace ns_BSMeshLODTriShape_GetRenderable

// @f4 0x1428bd270  bsshader/BSMeshLODTriShape.cpp:185
namespace ns_BSMeshLODTriShape_GetNumPrimitivesAtLodMode {
class BSMeshLODTriShape {
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
    unsigned char unk000[0x170];
    unsigned int uiNumPrimitivesA[3];
};

// src: PC_PDB_2019 0x1428bd270
unsigned int BSMeshLODTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const
{
    unsigned int count = 0;
    if ((auiLODMode & 0x80u) > 0) {
        count = uiNumPrimitivesA[auiLODMode & ~0x80u];
    } else {
        for (unsigned int i = 0; i < auiLODMode; ++i)
            count += uiNumPrimitivesA[i];
    }
    return count;
}
}   // namespace ns_BSMeshLODTriShape_GetNumPrimitivesAtLodMode

// @f4 0x1428bd3d0  bsshader/BSMeshLODTriShape.cpp:48
// Same code as 0x14019c020 (matched). Original name unknown.
void BSMeshLODTriShape_CreateObject();

void CreateNS_BSMeshLODTriShape_Create(void)
{
    BSMeshLODTriShape_CreateObject();
    return;
}

// @f4 0x1428bd3f0
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct BSMeshLODTriShape;  // src: PDB 1.10.155

void BSTriShape_dtor(BSMeshLODTriShape* self);                   // BSTriShape::~BSTriShape  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool shouldFree); // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);            // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// BSMeshLODTriShape::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
BSMeshLODTriShape* BSMeshLODTriShape_scalar_deleting_dtor(BSMeshLODTriShape* self, int flags)
{
    BSTriShape_dtor(self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}

// @f4 0x1428bd450  bsshader/BSMeshLODTriShape.h:34
namespace ns_BSMeshLODTriShape_GetRTTI {
class NiRTTI;
class BSMeshLODTriShape;
extern const NiRTTI BSMeshLODTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSMeshLODTriShape_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMeshLODTriShape_GetRTTI(const BSMeshLODTriShape*)
{
    return &BSMeshLODTriShape_ms_RTTI;
}
}   // namespace ns_BSMeshLODTriShape_GetRTTI

// @f4 0x142b4f950  bsshader/BSMeshLODTriShape.cpp:29
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMeshLODTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMeshLODTriShape type by name.  src: STRING "BSMeshLODTriShape"
void init_BSMeshLODTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSMeshLODTriShape_ms_RTTI, "BSMeshLODTriShape", &BSTriShape_ms_RTTI);
}
