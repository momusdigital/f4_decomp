// Functions of gamebryo/corelibs/nicollision/NiCollisionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "NiObject.h"
#include "NiAVObject.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiOBBRoot.h"
#include "types/NiCollisionObject.h"
#include "types/NiCollisionData.h"

// @f4 0x141bdffb0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:715
namespace ns_NiCollisionData_CopyMembers {
uint64_t NiCollisionObject_CopyMembers();
class NiBoundingVolume {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Clone() = 0;
};
uint64_t NiCollisionData_SetModelSpaceABV(uint64_t, uint64_t);

uint64_t NiCollisionData_CopyMembers(NiCollisionData* self, NiCollisionData* pkDest)
{
    NiCollisionObject_CopyMembers();
    const uint32_t value2 = self->m_ePropagationMode;
    pkDest->m_ePropagationMode = value2;
    const uint32_t value4 = self->m_eCollisionMode;
    pkDest->m_eCollisionMode = value4;
    const uint64_t value6 = reinterpret_cast<uint64_t>(self->m_pkModelABV);
    if (value6 == 0) {
        return static_cast<uint64_t>(value4);
    }
    const uint64_t callResult2 = reinterpret_cast<NiBoundingVolume*>(value6)->Clone();
    const uint64_t callResult3 = NiCollisionData_SetModelSpaceABV(reinterpret_cast<uint64_t>(pkDest), callResult2);
    return callResult3;
}
}   // namespace ns_NiCollisionData_CopyMembers

// @f4 0x141be0000  gamebryo/corelibs/nicollision/NiCollisionData.cpp:750
namespace ns_NiCollisionData_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Seek(); virtual void GetPosition(); virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void CollisionLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

// src: Gamebryo (NiBoundingVolume: slot 6 gives its type)
class NiBoundingVolume {
public:
    virtual void LoadBinary(); virtual void SaveBinary(); virtual void v02(); virtual void Type(); virtual void WhichObjectIntersect(); virtual void UpdateWorldData();
    virtual void* Create();
};

// src: RTTI (.?AVNiCollisionData@@); the fields this function loads
struct NiCollisionData {
    uint8_t unk00[0x30];
    uint32_t m_ePropagationMode;     // 30
    uint32_t m_eCollisionMode;   // 34
    NiBoundingVolume* m_pkModelABV;  // 38
    void* m_pkWorldABV;          // 40
};

void NiCollisionObject_LoadBinary(NiCollisionData* data, NiStream& stream);   // the base object's LoadBinary
NiBoundingVolume* NiBoundingVolume_CreateFromStream(NiStream& stream);                 // NiBoundingVolume::CreateFromStream

// src: RTTI (slot 27 of NiCollisionData's vtable) and Gamebryo (NiCollisionData::LoadBinary): the base object, the
// propagation and collision modes, then (when flagged) the bounding volume.
void LoadBinary(NiCollisionData* data, NiStream& kStream)
{
    NiCollisionObject_LoadBinary(data, kStream);
    CollisionLoadBinary(kStream, data->m_ePropagationMode);
    CollisionLoadBinary(kStream, data->m_eCollisionMode);
    bool hasBound;
    CollisionLoadBinary(kStream, hasBound);
    if (hasBound) {
        data->m_pkModelABV = NiBoundingVolume_CreateFromStream(kStream);
        data->m_pkWorldABV = data->m_pkModelABV->Create();
    }
}
}   // namespace ns_NiCollisionData_LoadBinary

// @f4 0x141be00b0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:772
void NiCollisionObject_LinkObject();

void NiCollisionData_LinkObject(void)
{
    NiCollisionObject_LinkObject();
    return;
}

// @f4 0x141be00c0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:777
unsigned char NiCollisionObject_RegisterStreamables();

bool NiCollisionData_RegisterStreamables()
{
    unsigned char result = NiCollisionObject_RegisterStreamables();
    return result != 0;
}

// @f4 0x141be00e0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:785
namespace ns_NiCollisionData_SaveBinary {
// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class NiBinaryStream {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    NiBinaryStream* m_pkOstr;
};

static inline void WriteBytes(NiStream* stream, const void* buffer, uint32_t size)
{
    NiBinaryStream* writer = stream->m_pkOstr;
    writer->m_uiAbsoluteCurrentPos += writer->Write(buffer, size);
}

class NiBoundingVolume {
public:
    virtual void LoadBinary();
    virtual void Save(NiStream* stream);
};

class NiCollisionData;
void NiCollisionObject_SaveBinary(NiCollisionData* data, NiStream* stream);

class NiCollisionData {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t first;
    uint32_t second;
    NiBoundingVolume* child;

    void SaveBinary(NiStream& stream);
};

void NiCollisionData::SaveBinary(NiStream& kStream)
{
    NiCollisionObject_SaveBinary(this, &kStream);
    WriteBytes(&kStream, &first, 4);
    WriteBytes(&kStream, &second, 4);
    if (child) {
        { uint8_t present = 1; WriteBytes(&kStream, &present, 1); }
        child->Save(&kStream);
    } else { uint8_t present = 0; WriteBytes(&kStream, &present, 1); }
}
}   // namespace ns_NiCollisionData_SaveBinary

// @f4 0x141be01b0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:803
namespace ns_NiCollisionData_IsEqual {
extern void* NiCollisionData_ms_RTTI;
struct TypeInfo
{
    void* vft;
    TypeInfo* m_04;
};

struct CollisionData
{
    virtual void unk00();
    virtual void unk04();
    virtual TypeInfo* unk08();
    virtual int unk0c();
    unsigned char baseReserved[8];
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    CollisionData* m_2c;
    bool __thiscall NiCollisionObject_IsEqual(void* p);
    bool __thiscall NiCollisionData_IsEqual(CollisionData* other);
};

static CollisionData* AsCollisionData(CollisionData* other) {
 if(!other)return 0;
 TypeInfo* node=other->unk08();
 while(node){if(node==(TypeInfo*)&NiCollisionData_ms_RTTI)return other;node=node->m_04;}
 return 0;
}
bool CollisionData::NiCollisionData_IsEqual(CollisionData* pkObject) {
 if(!NiCollisionObject_IsEqual(pkObject))return false;
 if(!AsCollisionData(pkObject))return false;
 if(pkObject->m_28!=m_28)return false;
 if(pkObject->m_24!=m_24)return false;
 CollisionData* a=pkObject->m_2c;
 if(a && m_2c){int b=m_2c->unk0c();if(a->unk0c()!=b)return false;}
 else if(a!=m_2c)return false;
 return true;
}
}   // namespace ns_NiCollisionData_IsEqual

// @f4 0x141be0310  gamebryo/corelibs/nicollision/NiCollisionData.cpp:33
namespace ns_NiCollisionData_ctor_NiAVObject {

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern NiPoint3 NiPoint3_ZERO;
extern const void* NiCollisionData_vftable[];

struct NiCollisionData;

void NiCollisionObject_ctor_NiAVObject(NiCollisionData* self, NiAVObject* sceneObject);

// NiCollisionData: an NiCollisionObject (0x18 bytes) with velocities, modes and bounding data.
struct NiCollisionData
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    NiAVObject* sceneObject;
    NiPoint3 localVelocity;
    NiPoint3 worldVelocity;
    uint32_t propagationMode;
    uint32_t collisionMode;
    NiBoundingVolume* m_pkModelABV;
    NiBoundingVolume* m_pkWorldABV;
    NiOBBRoot* m_pkOBBRoot;
    void* m_pfnCollideCallback;
    void* m_pvCollideCallbackData;
    NiPoint3* m_pkWorldVertex;
    NiPoint3* m_pkWorldNormal;
    uint16_t unk70;
    uint16_t m_usNumVertices;
    uint16_t m_usNumTriangles;
    uint8_t m_bAuxCallbacks;

    NiCollisionData* NiCollisionData_ctor_NiAVObject(NiAVObject* object);
};

NiCollisionData* NiCollisionData::NiCollisionData_ctor_NiAVObject(NiAVObject* pkSceneObject)
{
    NiCollisionObject_ctor_NiAVObject(this, pkSceneObject);
    vtable = NiCollisionData_vftable;
    m_pkWorldVertex = 0;
    m_pkWorldNormal = 0;
    unk70 = 0;
    localVelocity = NiPoint3_ZERO;
    worldVelocity = NiPoint3_ZERO;
    m_pkModelABV = 0;
    m_pkWorldABV = 0;
    m_pkOBBRoot = 0;
    m_usNumVertices = 0;
    m_usNumTriangles = 0;
    m_pfnCollideCallback = 0;
    m_pvCollideCallbackData = 0;
    m_bAuxCallbacks = 0;
    propagationMode = 2;
    collisionMode = 3;
    return this;
}
}   // namespace ns_NiCollisionData_ctor_NiAVObject

// @f4 0x141be03c0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:92
namespace ns_NiCollisionData_dtor {
// src: FNV nicollisiondata.cpp teardown; target layout and vtable binding.
extern const unsigned char NiCollisionData_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
inline void FreeBuffer(void* data){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(data,false);}
struct NiBoundingVolume{virtual void LoadBinary();virtual void SaveBinary();virtual void Delete(unsigned);};struct NiOBBRoot{virtual void Delete(unsigned);};
struct NiCollisionData{const void* vptr;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;NiBoundingVolume* first;NiBoundingVolume* second;NiOBBRoot* third;void* field50;void* field58;void* buffer60;void* buffer68;void NiCollisionObject_dtor();void NiCollisionData_dtor();};
void NiCollisionData::NiCollisionData_dtor(){void* buffer=buffer60;vptr=NiCollisionData_vftable;FreeBuffer(buffer);FreeBuffer(buffer68);if(first)first->Delete(1);if(second)second->Delete(1);if(third)third->Delete(1);third=0;NiCollisionObject_dtor();}
}   // namespace ns_NiCollisionData_dtor

// @f4 0x141be04a0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:101
void NiCollisionObject_SetSceneGraphObject();

void NiCollisionData_SetSceneGraphObject(void)
{
    NiCollisionObject_SetSceneGraphObject();
    return;
}

// @f4 0x141be04b0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:452
// Does nothing (an empty override or callback).
void NiCollisionData_CreateWorldVertices()
{
}

// @f4 0x141be04c0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:457
// Does nothing (an empty override or callback).
void NiCollisionData_UpdateWorldVertices()
{
}

// @f4 0x141be04d0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:462
namespace ns_NiCollisionData_DestroyWorldVertices {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class NiPoint3;
struct NiCollisionData {
    uint8_t unk00[0x60];
    NiPoint3* m_pkWorldVertex;
    uint8_t unk68[8];
    uint8_t m_bWorldVerticesNeedUpdate;
};

extern "C" void NiCollisionData_DestroyWorldVertices(NiCollisionData* self)
{
    void* p = self->m_pkWorldVertex;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    self->m_pkWorldVertex = nullptr;
    self->m_bWorldVerticesNeedUpdate = 0;
}
}   // namespace ns_NiCollisionData_DestroyWorldVertices

// @f4 0x141be0530  gamebryo/corelibs/nicollision/NiCollisionData.cpp:469
// Does nothing (an empty override or callback).
void NiCollisionData_CreateWorldNormals()
{
}

// @f4 0x141be0540  gamebryo/corelibs/nicollision/NiCollisionData.cpp:474
// Does nothing (an empty override or callback).
void NiCollisionData_UpdateWorldNormals()
{
}

// @f4 0x141be0550  gamebryo/corelibs/nicollision/NiCollisionData.cpp:479
namespace ns_NiCollisionData_DestroyWorldNormals {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

// NiCollisionData  // src: PDB 1.10.155
class NiBoundingVolume;
class NiOBBRoot;
class NiPoint3;
struct NiCollisionData
{
    char base[0x18];
    float m_kLocalVelocity[3];
    float m_kWorldVelocity[3];
    int m_ePropagationMode;
    int m_eCollisionMode;
    NiBoundingVolume* m_pkModelABV;
    NiBoundingVolume* m_pkWorldABV;
    NiOBBRoot* m_pkOBBRoot;
    void* m_pfnCollideCallback;
    void* m_pvCollideCallbackData;
    NiPoint3* m_pkWorldVertex;
    NiPoint3* m_pkWorldNormal;
    bool m_bWorldVerticesNeedUpdate;
    bool m_bWorldNormalsNeedUpdate;
    unsigned short m_usNumVertices;
    unsigned short m_usNumTriangles;
    bool m_bAuxCallbacks;
    void DestroyWorldNormals();
};

// NiCollisionData::DestroyWorldNormals  // src: PDB 1.10.155
void NiCollisionData::DestroyWorldNormals()
{
    void* worldNormal = m_pkWorldNormal;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, (__int64)worldNormal, 0);
    m_pkWorldNormal = nullptr;
    m_bWorldNormalsNeedUpdate = false;
}
}   // namespace ns_NiCollisionData_DestroyWorldNormals

// @f4 0x141be05b0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:486
namespace ns_NiCollisionData_Initialize {
extern "C" void* NiBoundingVolume_CreateFromStream(void* self);
extern "C" void NiCollisionData_SetModelSpaceABV(void* self, void* ptr);

struct NiCollisionData {
    void* vtable;
    uint8_t unk08[0x28];
    uint32_t m_ePropagationMode;
};

struct Param {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
};

extern "C" void NiCollisionData_Initialize(NiCollisionData* self, Param* pkData)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* arg = pkData->unk00;
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtbl[0x140 / 8]);
    fn(self, arg);
    self->m_ePropagationMode = pkData->unk08;
    if (pkData->unk10 > 0) {
        void* p = NiBoundingVolume_CreateFromStream(pkData->unk18);
        NiCollisionData_SetModelSpaceABV(self, p);
    }
}
}   // namespace ns_NiCollisionData_Initialize

// @f4 0x141be0600  gamebryo/corelibs/nicollision/NiCollisionData.cpp:515
namespace ns_NiCollisionData_Convert {
struct BoundingVolume;

struct NiCollisionData
{
    uint8_t collisionObjectState[0x30];
    uint32_t propagationMode;
    uint32_t collisionMode;
    BoundingVolume* volume;

    void Convert(uint32_t version);

    void ConvertMode(uint32_t mode)
    {
        BoundingVolume* bounds = volume;
        propagationMode = mode;
        collisionMode = bounds ? 2 : 0;
    }
};

void NiCollisionData::Convert(uint32_t uiVersion)
{
    if (uiVersion < 0x0a000106)
    {
        switch (propagationMode)
        {
        case 0:
            ConvertMode(3);
            return;
        case 1:
            propagationMode = 3;
            return;
        case 2:
            ConvertMode(0);
            return;
        case 3:
            ConvertMode(2);
            return;
        case 4:
            propagationMode = 2;
            return;
        }
    }
}
}   // namespace ns_NiCollisionData_Convert

// @f4 0x141be0690  gamebryo/corelibs/nicollision/NiCollisionData.cpp:219
namespace ns_NiCollisionData_SetModelSpaceABV {
struct NiBoundingVolume
{
    virtual void LoadBinary();
    virtual void SaveBinary();
    virtual void v2(int);
    virtual void Type();
    virtual void WhichObjectIntersect();
    virtual void UpdateWorldData(NiBoundingVolume*, void*);
    virtual NiBoundingVolume* Create();
};

struct NiAVObject
{
    uintptr_t unk00, unk08, unk10, unk18;
    uintptr_t unk20, unk28, unk30, unk38;
    uintptr_t unk40, unk48, unk50, unk58;
    uintptr_t unk60, unk68, unk70;
};

struct NiCollisionData
{
    uintptr_t unk00, unk08;
    NiAVObject* target;
    uintptr_t unk18, unk20, unk28, unk30;
    NiBoundingVolume* modelVolume;
    NiBoundingVolume* worldVolume;
    void SetBoundingVolume(NiBoundingVolume* volume);
};

// src: Fallout New Vegas NiCollisionData::SetBoundingVolume twin.
void NiCollisionData::SetBoundingVolume(NiBoundingVolume* pkBV)
{
    if (modelVolume)
        modelVolume->v2(1);
    if (worldVolume)
        worldVolume->v2(1);
    modelVolume = pkBV;
    if (pkBV)
    {
        worldVolume = pkBV->Create();
        if (target)
            worldVolume->UpdateWorldData(modelVolume, &target->unk70);
    }
    else
    {
        worldVolume = 0;
    }
}
}   // namespace ns_NiCollisionData_SetModelSpaceABV

// @f4 0x141be0720  gamebryo/corelibs/nicollision/NiCollisionData.cpp:338
namespace ns_NiCollisionData_FindCollisionProcessing {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Intersect;

typedef int (*CallbackFn)(Intersect*);

struct SubObj {
    uint8_t pad00[0x50];
    CallbackFn fn;
};

struct NiAVObject {
    uint8_t pad00[0x100];
    SubObj* m_spCollisionObject;
};

struct Intersect {
    NiAVObject* pkRoot0;
    NiAVObject* pkRoot1;
    NiAVObject* pkObj0;
    NiAVObject* pkObj1;
    uint8_t pad20[0x10];
    NiPoint3 kNormal0;
    NiPoint3 kNormal1;
    void* appkTri1;
    void* appkTri2;
};

class NiCollisionData {
public:
    int NiCollisionData_FindCollisionProcessing(Intersect* pair, uint32_t a, uint32_t b);

    uint8_t pad00[0x76];
    uint8_t m_bAuxCallbacks;
};

int NiCollisionData::NiCollisionData_FindCollisionProcessing(Intersect* kIntr, uint32_t ePropagationMode1, uint32_t ePropagationMode2)
{
    int res1 = 0;
    int res2 = 0;
    bool run = true;

    if (!m_bAuxCallbacks && (ePropagationMode1 <= ::NiCollisionData::PROPAGATE_ON_FAILURE || ePropagationMode2 <= ::NiCollisionData::PROPAGATE_ON_FAILURE)) {
        run = false;
    } else {
        if (kIntr->pkObj0) {
            SubObj* sub = kIntr->pkObj0->m_spCollisionObject;
            if (sub) {
                CallbackFn fn = sub->fn;
                if (fn) {
                    res1 = fn(kIntr);
                } else if (kIntr->pkRoot0) {
                    SubObj* objSub = kIntr->pkRoot0->m_spCollisionObject;
                    if (objSub) {
                        CallbackFn objFn = objSub->fn;
                        if (objFn) {
                            res1 = objFn(kIntr);
                        }
                    }
                }
            }
        }
    }

    NiAVObject* oldObjA = kIntr->pkRoot0;
    NiAVObject* oldObjB = kIntr->pkRoot1;
    NiAVObject* oldColA = kIntr->pkObj0;
    NiAVObject* oldColB = kIntr->pkObj1;
    NiPoint3 oldVecA = kIntr->kNormal0;
    NiPoint3 oldVecB = kIntr->kNormal1;
    void* oldPtrA = kIntr->appkTri1;
    void* oldPtrB = kIntr->appkTri2;

    kIntr->appkTri1 = oldPtrB;
    kIntr->appkTri2 = oldPtrA;
    kIntr->kNormal0 = oldVecB;
    kIntr->kNormal1 = oldVecA;
    kIntr->pkObj0 = oldColB;
    kIntr->pkObj1 = oldColA;
    kIntr->pkRoot0 = oldObjB;
    kIntr->pkRoot1 = oldObjA;

    if (run) {
        if (kIntr->pkObj0) {
            SubObj* sub = kIntr->pkObj0->m_spCollisionObject;
            if (sub) {
                CallbackFn fn = sub->fn;
                if (fn) {
                    res2 = fn(kIntr);
                } else if (kIntr->pkRoot0) {
                    SubObj* objSub = kIntr->pkRoot0->m_spCollisionObject;
                    if (objSub) {
                        CallbackFn objFn = objSub->fn;
                        if (objFn) {
                            res2 = objFn(kIntr);
                        }
                    }
                }
            }
        }
    }

    kIntr->appkTri1 = oldPtrA;
    kIntr->appkTri2 = oldPtrB;
    kIntr->kNormal0 = oldVecA;
    kIntr->kNormal1 = oldVecB;
    kIntr->pkObj0 = oldColA;
    kIntr->pkObj1 = oldColB;
    kIntr->pkRoot0 = oldObjA;
    kIntr->pkRoot1 = oldObjB;

    if (res1 == 0 && res2 == 0) {
        return 0;
    }
    if (res1 == 1 || res2 == 1) {
        return 1;
    }
    return 2;
}
}   // namespace ns_NiCollisionData_FindCollisionProcessing

// @f4 0x141be0930  gamebryo/corelibs/nicollision/NiCollisionData.cpp:282
namespace ns_NiCollisionData_TestCollisionProcessing {
struct NiCollisionData {
    char unk00[0x76];
    bool m_bAuxCallbacks;  // 76
    int TestCollisionProcessing(unsigned int width, unsigned int height) const;
};

// src: reasoned; 1 when forced or when both counts exceed 1. Name unknown.
int NiCollisionData::TestCollisionProcessing(unsigned int ePropagationMode1, unsigned int ePropagationMode2) const
{
    return m_bAuxCallbacks || (ePropagationMode1 > ::NiCollisionData::PROPAGATE_ON_FAILURE && ePropagationMode2 > ::NiCollisionData::PROPAGATE_ON_FAILURE);
}
}   // namespace ns_NiCollisionData_TestCollisionProcessing

// @f4 0x141be0950  gamebryo/corelibs/nicollision/NiCollisionData.cpp:126
namespace ns_NiCollisionData_UpdateWorldData {
extern bool NiCollisionData_ms_bComputeWorldVelocity;
struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;} Point& operator+=(const Point& p){x+=p.x;y+=p.y;z+=p.z;return *this;}};
struct Matrix{float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23;Point operator*(const Point& p)const{return Point(p.x*m00+p.y*m10+p.z*m20,p.x*m01+p.y*m11+p.z*m21,p.x*m02+p.y*m12+p.z*m22);}};
struct NiCollisionData;
struct Object{void* vtable;void* field08;void* field10;void* field18;void* field20;Object* parent;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;Matrix world;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;NiCollisionData* collision;};
struct NiBoundingVolume{virtual void LoadBinary();virtual void SaveBinary();virtual void v2();virtual void Type();virtual void WhichObjectIntersect();virtual void Update(void*,const Matrix&);};
struct NiCollisionData{void* vtable;void* field08;Object* scene;Point localVelocity;Point worldVelocity;void* field30;void* collision;NiBoundingVolume* target;void* field48;void* field50;void* field58;void* field60;void* field68;bool flag70,flag71;Object* NiCollisionData_FindAncestorWithCollisionData(Object*);void NiCollisionData_UpdateWorldData(Object*);};
void NiCollisionData::NiCollisionData_UpdateWorldData(Object*){
 if(collision)target->Update(collision,scene->world);
 if(NiCollisionData_ms_bComputeWorldVelocity){Object* parent=scene->parent;if(parent){NiCollisionData* data=0;
 if(scene){Object* node=scene->parent;if(node){if(!node->collision)node=NiCollisionData_FindAncestorWithCollisionData(node);if(node)data=node->collision;}}
 if(data){worldVelocity=parent->world*localVelocity;worldVelocity+=data->worldVelocity;}else worldVelocity=parent->world*localVelocity;
 }else worldVelocity=localVelocity;}
 flag71=flag70=true;
}
}   // namespace ns_NiCollisionData_UpdateWorldData

// @f4 0x141be0b50  gamebryo/corelibs/nicollision/NiCollisionData.cpp:174
// Does nothing (an empty override or callback).
void NiCollisionData_CreateOBB()
{
}

// @f4 0x141be0b60  gamebryo/corelibs/nicollision/NiCollisionData.cpp:179
namespace ns_NiCollisionData_DestroyOBB {
class NiOBBRoot {
public:
    virtual void DeletingDestructor(unsigned int flags);
};

struct NiCollisionData {
    char unk00[0x48];
    NiOBBRoot* m_pkOBBRoot;  // 48
    void DestroyOBB();
};

// src: reasoned; deletes the owned object and clears the pointer. Name unknown.
void NiCollisionData::DestroyOBB()
{
    if (m_pkOBBRoot) {
        m_pkOBBRoot->DeletingDestructor(1);
    }
    m_pkOBBRoot = 0;
}
}   // namespace ns_NiCollisionData_DestroyOBB

// @f4 0x141be0b90  gamebryo/corelibs/nicollision/NiCollisionData.cpp:187
namespace ns_NiCollisionData_TestOBBCollisions {

struct NiOBBRoot
{
    virtual void v00();
    virtual void Process(NiOBBRoot* other, void* p3, void* xform, uint32_t a, uint32_t b);
    float m_fDeltaTime;                      // 0x08
    char pad0c[0x10];
    NiPoint3 dir;              // 0x1c
};

struct NiCollisionData
{
    char pad00[0x10];
    char* m_pkSceneObject;                      // 0x10
    char pad18[0xc];
    NiPoint3 dir;              // 0x24
    char pad30[0x18];
    NiOBBRoot* shape;           // 0x48

    void NiCollisionData_TestOBBCollisions(float scale, NiCollisionData* other, NiAVObject* p3, char* xform2, int a, int b);
};

void NiOBBRoot_Transform(NiOBBRoot* shape, void* xform);

void NiCollisionData::NiCollisionData_TestOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pThisObj, char* pOtherObj, int iMaxDepth, int iTestMaxDepth)
{
    NiOBBRoot* shapeA = shape;
    char* worldA = m_pkSceneObject + 0x70;
    shapeA->m_fDeltaTime = fDeltaTime;
    shapeA->dir = dir;
    NiOBBRoot_Transform(shapeA, worldA);
    NiOBBRoot* shapeB = pkTestData->shape;
    char* worldB = pOtherObj + 0x70;
    shapeB->m_fDeltaTime = fDeltaTime;
    shapeB->dir = pkTestData->dir;
    NiOBBRoot_Transform(shapeB, worldB);
    shape->Process(pkTestData->shape, pThisObj, pOtherObj, iMaxDepth, iTestMaxDepth);
}
}   // namespace ns_NiCollisionData_TestOBBCollisions

// @f4 0x141be0c50  gamebryo/corelibs/nicollision/NiCollisionData.cpp:204
namespace ns_NiCollisionData_FindOBBCollisions {
struct NiOBBRoot {
    uint8_t unk00[8];
    float m_fDeltaTime;
    uint8_t unk0c[0x10];
    float x;
    float y;
    float z;
};

struct NiAVObject {
    uint8_t unk00[0x70];
    uint8_t transform[0x10];
};

void NiOBBRoot_Transform(NiOBBRoot* shape, void* transform);

class Collector {
public:
    virtual void v00();
    virtual void TestCollision();
    virtual void Collide(NiOBBRoot* other, void* c, void* d, void* e, NiAVObject* f, uint32_t g, uint32_t h, void* i);
};

struct NiCollisionData {
    uint8_t unk00[0x10];
    NiAVObject* m_pkSceneObject;
    uint8_t unk18[0xc];
    float x;
    float y;
    float z;
    uint8_t unk30[0x18];
    NiOBBRoot* m_pkOBBRoot;
    void FindOBBCollisions(float radius, NiCollisionData* second, NiAVObject* c, NiAVObject* d, NiAVObject* e, NiAVObject* body, int g, int h, void* i);
};

// Prepares both shapes and runs the collector.
void NiCollisionData::FindOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pThisRoot, NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth, void* bCollision) {
    NiOBBRoot* shape = m_pkOBBRoot;
    void* transform = m_pkSceneObject->transform;
    shape->m_fDeltaTime = fDeltaTime;
    shape->x = x;
    shape->y = y;
    shape->z = z;
    NiOBBRoot_Transform(shape, transform);
    shape = pkTestData->m_pkOBBRoot;
    shape->m_fDeltaTime = fDeltaTime;
    shape->x = pkTestData->x;
    shape->y = pkTestData->y;
    shape->z = pkTestData->z;
    NiOBBRoot_Transform(shape, pOtherObj->transform);
    reinterpret_cast<Collector*>(m_pkOBBRoot)->Collide(pkTestData->m_pkOBBRoot, pThisRoot, pOtherRoot, pThisObj, pOtherObj, iMaxDepth, iTestMaxDepth, bCollision);
}
}   // namespace ns_NiCollisionData_FindOBBCollisions

// @f4 0x141be0d40  gamebryo/corelibs/nicollision/NiCollisionData.cpp:563
// Always false (a trivial override).
bool NiCollisionData_GetWorldTriangle()
{
    return false;
}

// @f4 0x141be0d50  gamebryo/corelibs/nicollision/NiCollisionData.cpp:570
namespace ns_NiCollisionData_GetCollisionTestType {
// src: PC_PDB_2019 0x141be0d50

class NiCollisionData;

class NiAVObject
{
public:
    uint8_t unk000[0x100];
    NiCollisionData* m_spCollisionObject;   // +0x100
};

class NiCollisionData
{
public:
    enum CollisionMode
    {
        USE_OBB = 0,
        USE_TRI = 1,
        USE_ABV = 2,
        NOTEST = 3,
        USE_NIBOUND = 4
    };

    enum CollisionTest
    {
        OBB_OBB = 0,
        OBB_TRI = 1,
        OBB_ABV = 2,
        OBB_NIBOUND = 3,
        TRI_TRI = 4,
        TRI_ABV = 5,
        TRI_NIBOUND = 6,
        ABV_ABV = 7,
        ABV_NIBOUND = 8,
        NIBOUND_NIBOUND = 9,
        NOTEST_NOTEST = 10
    };

    uint8_t unk00[0x34];
    CollisionMode m_eCollisionMode;     // +0x34

    static CollisionTest GetCollisionTestType(NiAVObject* pkObj1, NiAVObject* pkObj2);
};

NiCollisionData::CollisionTest NiCollisionData::GetCollisionTestType(NiAVObject* pkObj1, NiAVObject* pkObj2)
{
    int iMode1 = pkObj1->m_spCollisionObject->m_eCollisionMode;
    int iMode2 = pkObj2->m_spCollisionObject->m_eCollisionMode;

    if (iMode1 == NOTEST || iMode2 == NOTEST)
        return NOTEST_NOTEST;

    if (iMode2 < iMode1)
    {
        int iTemp = iMode1;
        iMode1 = iMode2;
        iMode2 = iTemp;
    }

    switch (static_cast<unsigned int>(iMode1 * 5 + iMode2))
    {
    case USE_OBB * 5 + USE_TRI:         return OBB_TRI;
    case USE_OBB * 5 + USE_ABV:         return OBB_ABV;
    case USE_OBB * 5 + USE_NIBOUND:     return OBB_NIBOUND;
    case USE_TRI * 5 + USE_TRI:         return TRI_TRI;
    case USE_TRI * 5 + USE_ABV:         return TRI_ABV;
    case USE_TRI * 5 + USE_NIBOUND:     return TRI_NIBOUND;
    case USE_ABV * 5 + USE_ABV:         return ABV_ABV;
    case USE_ABV * 5 + USE_NIBOUND:     return ABV_NIBOUND;
    case USE_NIBOUND * 5 + USE_NIBOUND: return NIBOUND_NIBOUND;
    case USE_OBB * 5 + USE_OBB:         return OBB_OBB;
    }
    return OBB_OBB;
}
}   // namespace ns_NiCollisionData_GetCollisionTestType

// @f4 0x141be0e50  gamebryo/corelibs/nicollision/NiCollisionData.cpp:63
namespace ns_NiCollisionData_ctor {
// NiCollisionObject::NiCollisionObject  // src: PDB 1.10.155
extern void NiCollisionObject_ctor_NiAVObject(void* pThis, void* pArg);

extern const unsigned char NiCollisionData_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// NiCollisionData  // src: PDB 1.10.155
class NiBoundingVolume;
class NiOBBRoot;
struct NiCollisionData
{
    const unsigned char* vftable;            // 0x00
    unsigned char m_pad08[0x10];             // 0x08
    NiPoint3 m_kLocalVelocity;               // 0x18
    NiPoint3 m_kWorldVelocity;               // 0x24
    int m_ePropagationMode;                  // 0x30
    int m_eCollisionMode;                    // 0x34
    NiBoundingVolume* m_pkModelABV;                      // 0x38
    NiBoundingVolume* m_pkWorldABV;                      // 0x40
    NiOBBRoot* m_pkOBBRoot;                       // 0x48
    void* m_pfnCollideCallback;              // 0x50
    void* m_pvCollideCallbackData;           // 0x58
    NiPoint3* m_pkWorldVertex;               // 0x60
    NiPoint3* m_pkWorldNormal;               // 0x68
    bool m_bWorldVerticesNeedUpdate;         // 0x70
    bool m_bWorldNormalsNeedUpdate;          // 0x71
    unsigned short m_usNumVertices;          // 0x72
    unsigned short m_usNumTriangles;         // 0x74
    bool m_bAuxCallbacks;                    // 0x76
};

// NiCollisionData::NiCollisionData  // src: PDB 1.10.155
NiCollisionData* NiCollisionData_ctor(NiCollisionData* pThis)
{
    NiCollisionObject_ctor_NiAVObject(pThis, nullptr);
    pThis->vftable = NiCollisionData_vftable;
    pThis->m_pkWorldVertex = nullptr;
    pThis->m_pkWorldNormal = nullptr;
    pThis->m_bWorldVerticesNeedUpdate = false;
    pThis->m_bWorldNormalsNeedUpdate = false;
    NiPoint3* localVelocity = &pThis->m_kLocalVelocity;
    localVelocity->x = NiPoint3_ZERO;
    localVelocity->y = NiPoint3_ZERO_y;
    localVelocity->z = NiPoint3_ZERO_z;
    NiPoint3* worldVelocity = &pThis->m_kWorldVelocity;
    worldVelocity->x = NiPoint3_ZERO;
    worldVelocity->y = NiPoint3_ZERO_y;
    worldVelocity->z = NiPoint3_ZERO_z;
    pThis->m_pkModelABV = nullptr;
    pThis->m_pkWorldABV = nullptr;
    pThis->m_pkOBBRoot = nullptr;
    pThis->m_usNumVertices = 0;
    pThis->m_usNumTriangles = 0;
    pThis->m_pfnCollideCallback = nullptr;
    pThis->m_pvCollideCallbackData = nullptr;
    pThis->m_bAuxCallbacks = false;
    pThis->m_ePropagationMode = ::NiCollisionData::PROPAGATE_ALWAYS;
    pThis->m_eCollisionMode = ::NiCollisionData::NOTEST;
    return pThis;
}
}   // namespace ns_NiCollisionData_ctor

// @f4 0x141be0f00  gamebryo/corelibs/nicollision/NiCollisionData.cpp:108
namespace ns_NiCollisionData_FindAncestorWithCollisionData {
class NiCollisionData;
struct NiAVObject
{
    uint8_t unknown000[0x28];
    NiAVObject* m_pkParent;
    uint8_t unknown030[0xd0];
    NiCollisionObject* m_spCollisionObject;
};

NiAVObject* NiCollisionData_FindAncestorWithCollisionData(NiCollisionData* context, NiAVObject* pkObj)
{
    if (pkObj == nullptr)
        return nullptr;
    do
    {
        pkObj = pkObj->m_pkParent;
        if (pkObj == nullptr)
            return nullptr;
    } while (pkObj->m_spCollisionObject == nullptr);
    return pkObj;
}
}   // namespace ns_NiCollisionData_FindAncestorWithCollisionData

// @f4 0x141be0f30  gamebryo/corelibs/nicollision/NiCollisionData.cpp:835
// Does nothing (an empty override or callback).
void NiCollisionData_SetPrecacheAttributes()
{
}

// @f4 0x141be0f40  gamebryo/corelibs/nicollision/NiCollisionData.cpp:747
void NiCollisionData_CreateObject();

void CreateNS_NiCollisionData_Create(void)
{
    NiCollisionData_CreateObject();
    return;
}

// @f4 0x141be0f50  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiCollisionData_CollisionMode {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiCollisionData_CollisionMode(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiCollisionData_CollisionMode

// @f4 0x141be0f70  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiCollisionData_PropagationMode {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiCollisionData_PropagationMode(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiCollisionData_PropagationMode

// @f4 0x141be0f90  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
namespace ns_NiBinaryStreamSaveEnum_NiCollisionData_CollisionMode {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* os, void* value)
{
    const size_t transferred = os->dispatch[6](os, value, 4);
    os->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiCollisionData_CollisionMode

// @f4 0x141be0fb0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
namespace ns_NiBinaryStreamSaveEnum_NiCollisionData_PropagationMode {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* os, void* value)
{
    const size_t transferred = os->dispatch[6](os, value, 4);
    os->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiCollisionData_PropagationMode

// @f4 0x141be0fd0  gamebryo/corelibs/nimain/NiStream.inl:42
namespace ns_NiStreamLoadEnum_NiCollisionData_CollisionMode {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    NiBinaryStream* stream;

    void NiStreamLoadEnum_NiCollisionData_CollisionMode(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadEnum_NiCollisionData_CollisionMode(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiCollisionData_CollisionMode

// @f4 0x141be1000  gamebryo/corelibs/nimain/NiStream.inl:42
namespace ns_NiStreamLoadEnum_NiCollisionData_PropagationMode {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    NiBinaryStream* stream;

    void NiStreamLoadEnum_NiCollisionData_PropagationMode(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadEnum_NiCollisionData_PropagationMode(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiCollisionData_PropagationMode

// @f4 0x141be1030  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiCollisionData_CollisionMode {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    NiBinaryStream* stream;

    void NiStreamSaveEnum_NiCollisionData_CollisionMode(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveEnum_NiCollisionData_CollisionMode(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 4);
}
}   // namespace ns_NiStreamSaveEnum_NiCollisionData_CollisionMode

// @f4 0x141be1060  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiCollisionData_PropagationMode {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    NiBinaryStream* stream;

    void NiStreamSaveEnum_NiCollisionData_PropagationMode(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveEnum_NiCollisionData_PropagationMode(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 4);
}
}   // namespace ns_NiStreamSaveEnum_NiCollisionData_PropagationMode

// @f4 0x141be1100
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCollisionData;

void NiCollisionData_dtor(NiCollisionData* object);  // NiCollisionData's destructor

// src: RTTI (slot 0 of NiCollisionData's vtable, .?AVNiCollisionData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCollisionData* object, unsigned int flags)
{
    NiCollisionData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x141be1180  gamebryo/corelibs/nicollision/NiCollisionData.h:38
namespace ns_NiCollisionData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiCollisionData_ms_RTTI;

class NiCollisionData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiCollisionData::GetRTTI() const
{
    return &NiCollisionData_ms_RTTI;
}
}   // namespace ns_NiCollisionData_GetRTTI

// @f4 0x141be1190  gamebryo/corelibs/nicollision/NiCollisionData.h:57
namespace ns_NiCollisionData_GetVelocity {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Float3
{
    float x;
    float y;
    float z;
};

struct NiCollisionData
{
    Float3 NiCollisionData_GetVelocity();
};

Float3 NiCollisionData::NiCollisionData_GetVelocity()
{
    Float3 result;
    result.x = NiPoint3_ZERO;
    result.y = NiPoint3_ZERO_y;
    result.z = NiPoint3_ZERO_z;
    return result;
}
}   // namespace ns_NiCollisionData_GetVelocity

// @f4 0x141be11c0  gamebryo/corelibs/nicollision/NiCollisionData.inl:57
// lea rax, [rcx + 0x24]. // src: reasoned name

void* NiCollisionData_GetWorldVelocity(void* self)
{
    return (char*)self + 0x24;
}

// @f4 0x141be11d0  gamebryo/corelibs/nicollision/NiCollisionData.inl:21
namespace ns_NiCollisionData_MarkNormalsAsChanged {
struct NiCollisionData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkModelABV;
    uint64_t m_pkWorldABV;
    uint64_t m_pkOBBRoot;
    uint64_t m_pfnCollideCallback;
    uint64_t m_pvCollideCallbackData;
    uint64_t m_pkWorldVertex;
    uint64_t m_pkWorldNormal;
    uint8_t m_bWorldVerticesNeedUpdate;
    uint8_t m_bWorldNormalsNeedUpdate;
    void MarkNormalsAsChanged();
};

void NiCollisionData::MarkNormalsAsChanged() {
    m_bWorldNormalsNeedUpdate = 1;
}
}   // namespace ns_NiCollisionData_MarkNormalsAsChanged

// @f4 0x141be11e0  gamebryo/corelibs/nicollision/NiCollisionData.inl:16
namespace ns_NiCollisionData_MarkVerticesAsChanged {
struct NiCollisionData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkModelABV;
    uint64_t m_pkWorldABV;
    uint64_t m_pkOBBRoot;
    uint64_t m_pfnCollideCallback;
    uint64_t m_pvCollideCallbackData;
    uint64_t m_pkWorldVertex;
    uint64_t m_pkWorldNormal;
    uint8_t m_bWorldVerticesNeedUpdate;
    void MarkVerticesAsChanged();
};

void NiCollisionData::MarkVerticesAsChanged() {
    m_bWorldVerticesNeedUpdate = 1;
}
}   // namespace ns_NiCollisionData_MarkVerticesAsChanged

// @f4 0x141be11f0  gamebryo/corelibs/nicollision/NiCollisionData.inl:95
namespace ns_NiCollisionData_SetCollisionMode {
struct NiCollisionData
{
    uint8_t unk00[0x34];
    uint32_t m_eCollisionMode; // 0x34
    void SetCollisionMode(uint32_t value);
};

// Sets the 32-bit field at offset 0x34.
void NiCollisionData::SetCollisionMode(uint32_t eCollision)
{
    m_eCollisionMode = eCollision;
}
}   // namespace ns_NiCollisionData_SetCollisionMode

// @f4 0x141be1200  gamebryo/corelibs/nicollision/NiOBBRoot.inl:22
struct Self {
    void* f000;
    float value;
};

// src: reasoned - float accessor at offset 0x8
void NiOBBRoot_SetDeltaTime(Self* self, float value)
{
    self->value = value;
}

// @f4 0x141be1210  gamebryo/corelibs/nicollision/NiCollisionData.inl:84
namespace ns_NiCollisionData_SetPropagationMode {
struct NiCollisionData
{
    uint8_t unk00[0x30];
    uint32_t m_ePropagationMode; // 0x30
    void SetPropagationMode(uint32_t value);
};

// Sets the 32-bit field at offset 0x30.
void NiCollisionData::SetPropagationMode(uint32_t ePropagation)
{
    m_ePropagationMode = ePropagation;
}
}   // namespace ns_NiCollisionData_SetPropagationMode

// @f4 0x141be1220  gamebryo/corelibs/nicollision/NiOBBRoot.inl:32
// src: REASONED copies the observed fields in order.
void CopyDword0To1CAnd4To20And8To24(uint32_t* dest, const uint32_t* src) {
    dest[7] = src[0];
    dest[8] = src[1];
    dest[9] = src[2];
}

// @f4 0x142af0720  gamebryo/corelibs/nicollision/NiCollisionData.cpp:25
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiCollisionData_ms_RTTI;
extern TypeInfo NiCollisionObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiCollisionData type by name.  src: STRING "NiCollisionData"
void init_NiCollisionData_ms_RTTI()
{
    NiRTTI_ctor(&NiCollisionData_ms_RTTI, "NiCollisionData", &NiCollisionObject_ms_RTTI);
}
