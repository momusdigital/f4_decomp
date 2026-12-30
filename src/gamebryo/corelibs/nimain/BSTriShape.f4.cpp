// Functions of gamebryo/corelibs/nimain/BSTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include "NiObject.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/NiBinaryStream.h"
#include "types/NiCloningProcess.h"

// @f4 0x141bb5fa0  gamebryo/corelibs/nimain/BSTriShape.cpp:58
namespace ns_BSTriShape_CreateClone {
// Creates a copy of a triangle shape: a fresh BSTriShape, built under the thread's memory context for geometry, then
// filled from this one.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations made while it lives under one memory context.  src: reasoned name
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};


// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }

    virtual ~NiRefObject();

    uint32_t refCount;  // 08
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
};

// src: PC_PDB_2019 (class name)
class BSGeometry : public NiObject {
public:
    // src: PC_PDB_2019 0x141bb0bc0
    BSGeometry();

    uint64_t m_kName_pData;  // 010
    uint64_t m_spControllers_m_pObject;  // 018
    uint64_t pExtra;  // 020
    uint64_t m_pkParent;  // 028
    uint64_t unk030;  // 030
    uint64_t unk038;  // 038
    uint64_t unk040;  // 040
    uint64_t unk048;  // 048
    uint64_t unk050;  // 050
    uint64_t unk058;  // 058
    uint64_t unk060;  // 060
    uint64_t unk068;  // 068
    uint64_t unk070;  // 070
    uint64_t unk078;  // 078
    uint64_t unk080;  // 080
    uint64_t unk088;  // 088
    uint64_t unk090;  // 090
    uint64_t unk098;  // 098
    uint64_t unk0A0;  // 0A0
    uint64_t unk0A8;  // 0A8
    uint64_t unk0B0;  // 0B0
    uint64_t unk0B8;  // 0B8
    uint64_t unk0C0;  // 0C0
    uint64_t unk0C8;  // 0C8
    uint64_t unk0D0;  // 0D0
    uint64_t unk0D8;  // 0D8
    uint64_t unk0E0;  // 0E0
    uint64_t unk0E8;  // 0E8
    uint64_t unk0F0;  // 0F0
    uint64_t unk0F8;  // 0F8
    uint64_t m_spCollisionObject_m_pObject;  // 100
    uint64_t m_uFlags_Flags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spSkinInstance_m_pObject;  // 140
    uint64_t pRendererData;  // 148
    uint64_t uiVertexDesc;  // 150
    uint8_t type;  // 158
};

// src: PC_PDB_2019 (class name)
class BSTriShape : public BSGeometry {
public:
    // src: PC_PDB_2019 0x141bb6640
    BSTriShape() : numTriangles(0), numVertices(0) { type = 3; }

    virtual NiObject* CreateClone(NiCloningProcess& cloning);

    // src: PC_PDB_2019 0x141bb6090
    void CopyMembers(BSTriShape* clone, NiCloningProcess& cloning);

    uint32_t numTriangles;  // 160
    uint16_t numVertices;   // 164
    uint64_t unk168;        // 168
};

// src: PC_PDB_2019 0x141bb5fa0
NiObject* BSTriShape::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope context(0x3B);
    BSTriShape* clone = new BSTriShape;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_BSTriShape_CreateClone

// @f4 0x141bb6120  gamebryo/corelibs/nimain/BSTriShape.cpp:85
namespace ns_BSTriShape_LoadBinary {
// src: PC_PDB_2019 0x141bb6120

extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

static inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class AutoMemContext {
public:
    AutoMemContext(uint32_t aeContext)
    {
        ePrevious = etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    uint32_t ePrevious;
};


struct BSStreamHeader {
    uint32_t uiVersion;
};

class NiStream {
public:
    void* pVTable;
    BSStreamHeader m_BSStreamHeader;
    char pad0c[0x398 - 0x0c];
    NiBinaryStream* m_pkIstr;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& kStream, T& aValue)
{
    kStream.m_pkIstr->Read(&aValue, sizeof(T));
}

class NiExtraData : public NiObject {
public:
    NiExtraData(const BSFixedString& arName);

    BSFixedString m_kName;
};

class BSDynPosData : public NiExtraData {
public:
    static BSFixedString BSDynPosData_TagS;

    BSDynPosData(void* apData) : NiExtraData(BSDynPosData_TagS), pData(apData) {}

    void* pData;
};

class NiStreamRenderer;
class BSGeometry;

class NiObjectNET : public NiObject {
public:
    bool AddExtraData(NiExtraData* apExtraData);
};

class BSPositionData {
public:
    static BSPositionData* CreateFromEarlyVersion(BSGeometry& arGeometry, NiStream& kStream);
};

class BSGeometry : public NiObjectNET {
public:
    virtual void LoadBinary(NiStream& kStream);
    uint64_t GetVertexDesc() const;
    void SetRendererData(void* apRendererData);

    char pad10[0x158 - 0x10];
    uint8_t ucType;
};

class BSTriShape : public BSGeometry {
public:
    virtual void LoadBinary(NiStream& kStream);

    uint32_t TriangleCount;
    uint16_t VertexCount;
};

class IRendererResourceManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* CreateTriShapeRendererData(NiStream& kStream, uint64_t auiVertexDesc, uint32_t auiVertexCount, uint32_t auiIndexCount, void** appDynData);
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;

void BSTriShape::LoadBinary(NiStream& kStream)
{
    AutoMemContext context(0x2b);
    BSGeometry::LoadBinary(kStream);
    if (kStream.m_BSStreamHeader.uiVersion < 0x81) {
        uint16_t loadedTriangles = 0;
        NiStreamLoadBinary(kStream, loadedTriangles);
        TriangleCount = loadedTriangles;
    } else {
        NiStreamLoadBinary(kStream, TriangleCount);
    }
    NiStreamLoadBinary(kStream, VertexCount);
    uint32_t uidatasize;
    NiStreamLoadBinary(kStream, uidatasize);
    if (uidatasize) {
        void* pdyndata = 0;
        SetRendererData(IRendererResourceManager_pInstance->CreateTriShapeRendererData(kStream, GetVertexDesc(), VertexCount, (ucType == 0xf ? 2 : 1) * TriangleCount * 3, &pdyndata));
        if (pdyndata)
            AddExtraData(new (HeapAllocate(sizeof(BSDynPosData))) BSDynPosData(pdyndata));
    } else {
        SetRendererData(0);
    }
    if (kStream.m_BSStreamHeader.uiVersion < 0x70)
        BSPositionData::CreateFromEarlyVersion(*this, kStream);
}
}   // namespace ns_BSTriShape_LoadBinary

// @f4 0x141bb6520  gamebryo/corelibs/nimain/BSTriShape.cpp:82
namespace ns_BSTriShape_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class BSGeometry : public NiObject {
public:
    // BSGeometry::BSGeometry  // src: PC_PDB_2019 0x141bb0bc0
    BSGeometry();
    uint8_t pad010[0x148];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSTriShape : public BSGeometry {
public:
    BSTriShape() : ucType(3), TriangleCount(0), VertexCount(0) {}
    static NiObject* CreateObject();

    uint8_t ucType;  // src: reasoned (+0x158)
    uint8_t Registered;  // src: reasoned (not set by the constructor)
    uint8_t unk15a;  // src: reasoned (not set by the constructor)
    uint8_t unk15b;  // src: reasoned (not set by the constructor)
    uint32_t unk15c;  // src: reasoned (not set by the constructor)
    uint32_t TriangleCount;  // src: reasoned (+0x160)
    uint16_t VertexCount;  // src: reasoned (+0x164)
    uint8_t unk166;  // src: reasoned (not set by the constructor)
    uint8_t unk167;  // src: reasoned (not set by the constructor)
    uint64_t unk168;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bb6520
NiObject* BSTriShape::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(BSTriShape), 0x10, true);
    if (memory) {
        return new (memory) BSTriShape;
    }
    return 0;
}
}   // namespace ns_BSTriShape_CreateObject
