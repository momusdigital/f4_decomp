// Functions of gamebryo/corelibs/nimain/NiObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b94b00  gamebryo/corelibs/nimain/NiObject.cpp:130

void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void* map);
void BSTScatterTableBase_dtor_NiObject_bool_256(void* map);

extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern uint32_t NiObjectNET_ms_eCopyType;
extern uint8_t NiObjectNET_ms_cAppendCharacter;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;

// Hash table with an end-of-list sentinel, cleared by BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256.
struct HashTableA
{
    HashTableA() : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), entries(0) {}
    ~HashTableA() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this); }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t* sentinel;
    uint64_t unk18;
    void* entries;
};

// Hash table with an end-of-list sentinel, cleared by BSTScatterTableBase_dtor_NiObject_bool_256.
struct HashTableB
{
    HashTableB() : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), entries(0) {}
    ~HashTableB() { BSTScatterTableBase_dtor_NiObject_bool_256(this); }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t* sentinel;
    uint64_t unk18;
    void* entries;
};

struct RequestData
{
    RequestData()
        : unk60(NiObjectNET_ms_eCopyType), unk64(NiObjectNET_ms_cAppendCharacter), unk68(NiPoint3_UNIT_ALL), unk6C(NiPoint3_UNIT_ALL_y),
          unk70(NiPoint3_UNIT_ALL_z)
    {
    }

    uint64_t unk00;
    HashTableA unk08;
    uint64_t unk30;
    HashTableB unk38;
    uint32_t unk60;
    uint8_t unk64;
    float unk68;
    float unk6C;
    float unk70;
};

struct NiObject
{
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void* CreateClone(RequestData& data);
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone(RequestData& data);
    void* Clone();
};

void* NiObject::Clone()
{
    RequestData kCloning;
    void* result = CreateClone(kCloning);
    ProcessClone(kCloning);
    return result;
}
