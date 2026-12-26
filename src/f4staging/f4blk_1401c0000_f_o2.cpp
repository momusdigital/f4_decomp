// src/f4staging/f4blk_1401c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <string.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <type_traits>

// @f4 0x1401cf010
namespace f4m_1401cf010 {
extern bool FUN_1401cff90(void *owner, const void *key, uint32_t *index,
                          bool firstOption, bool secondOption);

// src: reasoned optional index lookup with an invalid-index sentinel.
int32_t FindOptionalKeyIndex(void *owner, const void *key, bool firstOption,
                            bool secondOption) {
  uint32_t index = 0;
  if (FUN_1401cff90(owner, key, &index, firstOption, secondOption))
    return static_cast<int32_t>(index);
  return -1;
}
}   // namespace f4m_1401cf010

// @f4 0x1401cf050
namespace f4m_1401cf050 {
uint64_t FUN_1401d00b0(uint64_t, uint64_t);

uint64_t FUN_1401cf050(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    if (!(static_cast<uint32_t>(arg2) != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    outputValue1 = static_cast<uint32_t>(arg2);
    const uint64_t callResult1 = FUN_1401d00b0(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1401cf050

// @f4 0x1401cf080
namespace f4m_1401cf080 {
class NiNode;
class BSGeometry;
class NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsLeafAnim();
    virtual void* IsTriShape();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;  // +0x10
    void* m_spControllers;  // +0x18
    void* m_pkExtra;        // +0x20
    const char* GetName() const { return m_kName.QString(); }
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;  // +0x28
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;              // +0x08
    uint16_t m_usMaxSize;    // +0x10
    uint16_t m_usSize;       // +0x12
    uint16_t m_usESize;      // +0x14
    uint16_t m_usGrowBy;     // +0x16
    uint16_t GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) { return m_pBase[i]; }
};

class NiNode : public NiAVObject {
public:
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiTObjectArray<NiAVObject*> m_kChildren;  // +0x120
};

// src: PC_PDB_2019 0x1401cf080
int GetGeometryCountInSceneGraph(NiAVObject* apRoot, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals)
{
    int iCount = 0;
    if (apRoot) {
        if (apRoot->IsGeometry()) {
            if ((!abIgnoreDecals || (apRoot->GetName() && strncmp(apRoot->GetName(), "Decal", 5)))
                && (!abIgnoreSkinnedDecals || (apRoot->GetName() && strncmp(apRoot->GetName(), "Skinned Decal", 13)))
                && (!abRestrictToBlocks || !strncmp(apRoot->GetName(), "Block (", 7)))
                iCount = 1;
        } else {
            NiNode* pNode = apRoot->IsNode();
            if (pNode) {
                for (unsigned int i = 0; i < pNode->m_kChildren.GetSize(); ++i)
                    iCount += GetGeometryCountInSceneGraph(pNode->m_kChildren.GetAt(i), abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
            }
        }
    }
    return iCount;
}
}   // namespace f4m_1401cf080

// @f4 0x1401cf1e0
namespace f4m_1401cf1e0 {
bool FUN_1401d01e0(uint64_t object, void* context, uint32_t* count, uint8_t flags, uint8_t value, uint8_t input);

uint32_t FUN_1401cf1e0(uint64_t object, void* context, uint8_t flags, uint8_t value, uint8_t input)
{
    uint32_t count = 0;
    return FUN_1401d01e0(object, context, &count, flags, value, input) ? count : -1;
}
}   // namespace f4m_1401cf1e0

// @f4 0x1401cf220
namespace f4m_1401cf220 {
bool FUN_1401d0360(uint64_t object, void* context, uint32_t* count, uint8_t flags, uint8_t value, uint8_t input);

uint32_t FUN_1401cf220(uint64_t object, void* context, uint8_t flags, uint8_t value, uint8_t input)
{
    uint32_t count = 0;
    return FUN_1401d0360(object, context, &count, flags, value, input) ? count : -1;
}
}   // namespace f4m_1401cf220

// @f4 0x1401cf260
namespace f4m_1401cf260 {
uint64_t FUN_1401d0530(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t FUN_1401cf260(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    uint32_t outputValue1;
    if (!(static_cast<uint32_t>(arg2) != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    outputValue1 = static_cast<uint32_t>(arg2);
    const uint64_t callResult1 = FUN_1401d0530(arg1, reinterpret_cast<uintptr_t>(&outputValue1), arg3, arg4, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5))));
    return callResult1;
}
}   // namespace f4m_1401cf260

// @f4 0x1401cf2a0
namespace f4m_1401cf2a0 {
// src: PC_PDB_2019 0x141ba6400
class NiRTTI;
// src: RTTI
class NiTimeController;
class NiNode;
// src: RTTI
class NiAVObject;

// src: PC_PDB_2019 0x141b97e00
class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual NiNode* unk18();

    NiTimeController* GetController(const NiRTTI* apRTTI) const;  // src: PC_PDB_2019 0x141b97e00
};

class NiAVObject : public NiObjectNET
{
};

// src: RTTI
class NiNode : public NiAVObject
{
public:
    char pad08[0x120];
    NiAVObject** m_ppChildren;      // child array base
    unsigned short m_usCapacity;
    unsigned short m_usSize;
};

extern NiRTTI DAT_145c08fe8;   // NiTimeController RTTI

// src: PC_PDB_2019 0x1401cf2a0
NiTimeController* FUN_1401cf2a0(NiAVObject* apObject)
{
    NiTimeController* pController = apObject->GetController(&DAT_145c08fe8);
    if (pController)
    {
        return pController;
    }
    NiNode* pNode = apObject->unk18();
    if (pNode)
    {
        for (unsigned int i = 0; i < pNode->m_usSize && !pController; ++i)
        {
            NiAVObject* pChild = pNode->m_ppChildren[i];
            if (pChild)
            {
                pController = FUN_1401cf2a0(pChild);
            }
        }
    }
    return pController;
}
}   // namespace f4m_1401cf2a0

// @f4 0x1401cf330
namespace f4m_1401cf330 {
class NiNode;
struct NiRTTI {const char* name;const NiRTTI* base;};
extern const NiRTTI DAT_145c0a0c8;
class NiAVObject;
struct NiObjectDispatch {
 void* earlier[2];const NiRTTI* (*GetRTTI)(const NiAVObject*);
 void* middle;NiNode* (*AsNode)(NiAVObject*);
};
class NiAVObject {
public:
 const NiObjectDispatch* dispatch;unsigned char objectState[280];
 const NiRTTI* GetRTTI()const{return dispatch->GetRTTI(this);}
 NiNode* IsNode(){return dispatch->AsNode(this);}
 bool IsKindOf(const NiRTTI* type)const {
  for(const NiRTTI* current=GetRTTI();current;current=current->base)if(current==type)return true;
  return false;
 }
};
template<class T>class NiTObjectArray {public:void* dispatch;T* data;unsigned short capacity,size;unsigned short effectiveSize,growBy;T GetAt(unsigned int i)const{return data[i];}};
class NiNode:public NiAVObject {public:NiTObjectArray<NiAVObject*> children;};
class NiCamera:public NiAVObject {};
template<class T>T* CameraCast(NiAVObject* object) {if(!object)return 0;return object->IsKindOf(&DAT_145c0a0c8)?static_cast<T*>(object):0;}
// src: PC_PDB_2019 0x1401cf330
NiCamera* FindFirstNiCameraRecurse(NiAVObject* apObject) {
 NiCamera* camera=CameraCast<NiCamera>(apObject);
 if(camera) return camera;
 NiNode* node=apObject->IsNode();
 if(node)for(unsigned int index=0;index<node->children.size&&!camera;++index) {
  NiAVObject* child=node->children.GetAt(index);
  if(child)camera=FindFirstNiCameraRecurse(child);
 }
 return camera;
}
}   // namespace f4m_1401cf330

// @f4 0x1401cf520
namespace f4m_1401cf520 {
struct FUN_1401cf520_Part
{
    uint8_t data[8];
};

bool FUN_1401cf540(FUN_1401cf520_Part* part);

struct FUN_1401cf520_Object
{
    uint8_t            unk00[0xb0];
    FUN_1401cf520_Part part; // 0xb0
};

// Reasoned: FUN_1401cf540 of the object's part at 0xb0 (false without an object).
bool FUN_1401cf520(FUN_1401cf520_Object* object)
{
    return object ? FUN_1401cf540(&object->part) : false;
}
}   // namespace f4m_1401cf520

// @f4 0x1401cf540
namespace f4m_1401cf540 {
class NiBound
{
public:
    float x;
    float y;
    float z;
    float radius;
};

class NiCamera;

extern uint32_t DAT_1458d5540;
extern uint8_t DAT_1458d54d0[96];
extern uint32_t DAT_1458d5530;
extern uint32_t DAT_1458d5534;
extern NiCamera* DAT_1458d5548;
extern void* DAT_145b5b6d8;
extern void* DAT_1436d9b20;
extern __m128 DAT_142c49190;
extern float DAT_1458d54d0_planes[24];

void FUN_141baac60(void* plane);
void FUN_141bab550(void* planes, NiCamera const* camera);

// src: PC_PDB_2019 0x1401cf540
bool BoundInFrustum(NiBound const& aBound, NiCamera* apCamera)
{
    if (apCamera == 0)
        return false;

    uint32_t flags = DAT_1458d5540;
    if ((flags & 1) == 0)
    {
        DAT_1458d5540 = flags | 1;
        uint8_t* plane = DAT_1458d54d0;
        for (int i = 5; i >= 0; --i)
        {
            FUN_141baac60(plane);
            plane += 0x10;
        }
        DAT_1458d5530 = 0x3f;
        DAT_1458d5534 = 0x3f;
    }

    if (DAT_1458d5548 != apCamera || DAT_1436d9b20 != DAT_145b5b6d8)
    {
        FUN_141bab550(DAT_1458d54d0, apCamera);
        DAT_1458d5548 = apCamera;
        DAT_1436d9b20 = DAT_145b5b6d8;
    }

    float radius = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(aBound.radius), DAT_142c49190));
    float y = aBound.y;
    float x = aBound.x;
    float z = aBound.z;

    const float* p = DAT_1458d54d0_planes;
    for (uint32_t i = 0; i < 6; ++i)
    {
        float value = x * p[0] + y * p[1] + z * p[2] - p[3];
        if (!(value > radius))
            return false;
        p += 4;
    }
    return true;
}
}   // namespace f4m_1401cf540

// @f4 0x1401cf680
namespace f4m_1401cf680 {
// src: modding community (NiBound: a sphere)
struct NiBound
{
    NiPoint3 center;
    float    radius;
};

bool FUN_1401cf540(const NiBound* bound, void* object);

// Whether the sphere at the centre with the radius touches the object (false without an object).
bool FUN_1401cf680(const NiPoint3* center, void* object, float radius)
{
    if (!object)
        return false;
    NiBound bound;
    bound.center = *center;
    bound.radius = radius;
    return FUN_1401cf540(&bound, object);
}
}   // namespace f4m_1401cf680

// @f4 0x1401cf7c0
namespace f4m_1401cf7c0 {
struct TimeController
{
    std::aligned_storage<0x18, 8>::type controllerBase;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    void* target;
    TimeController* next;
};

struct SceneNode;
struct SceneObject
{
    virtual ~SceneObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const SceneNode* AsNode() const;
    virtual SceneNode* AsNode();

    uint32_t referenceCount;
    const char* name;
    TimeController* controllers;
};

struct SceneNode
{
    std::aligned_storage<0x128, 8>::type nodeState;
    SceneObject** children;
    uint16_t capacity;
    uint16_t childCount;
};

void FUN_1401cf7c0(const SceneObject* object, float phase)
{
    if (object)
    {
        for (TimeController* controller = object->controllers; controller; controller = controller->next)
            controller->phase = phase;

        const SceneNode* node = object->AsNode();
        if (node)
        {
            for (uint32_t index = 0; index < node->childCount; ++index)
                FUN_1401cf7c0(node->children[index], phase);
        }
    }
}
}   // namespace f4m_1401cf7c0

// @f4 0x1401cfa70
namespace f4m_1401cfa70 {
bool FUN_1401cfa70(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg3) = static_cast<uint64_t>(0);
    if (!(arg1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value3)) != 0x4a)) {
            *reinterpret_cast<uint64_t*>(arg3) = arg1;
            return static_cast<bool>(1);
        }
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value3)) != 0x3f)) {
            *reinterpret_cast<uint64_t*>(arg2) = arg1;
            return static_cast<bool>(1);
        }
        return static_cast<bool>(0);
    }
    return static_cast<bool>(0);
}
}   // namespace f4m_1401cfa70

// @f4 0x1401cfaa0
namespace f4m_1401cfaa0 {
struct FUN_1401cfaa0_Struct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x05];
};

extern "C" {
    void* FUN_140493df0(void* self);
}

extern "C" void* FUN_1401cfaa0(FUN_1401cfaa0_Struct* self)
{
    if (!self)
    {
        return nullptr;
    }

    if (self->unk1a == 0x3f)
    {
        return self;
    }

    return FUN_140493df0(self);
}
}   // namespace f4m_1401cfaa0

// @f4 0x1401cfb90
namespace f4m_1401cfb90 {
struct Argument {
  unsigned char value;
  void *data;
};

void FUN_1401d0a50(void *object, Argument *argument);

void FUN_1401cfb90(void *object, unsigned char value) {
  Argument argument;
  argument.value = value;
  argument.data = nullptr;
  FUN_1401d0a50(object, &argument);
}
}   // namespace f4m_1401cfb90

// @f4 0x1401cfbe0
namespace f4m_1401cfbe0 {
void* AllocateDefaultAlignedBytes(uint64_t size) throw();

struct RefCounted_1401cfbe0 {
    void** vtbl;
    long refCount;      // 0x08
};

struct SharedDataBlock {
    char pad00[0x10];
    RefCounted_1401cfbe0* type;     // 0x10
    char pad18[0x2c - 0x18];
    uint32_t values[4];                // 0x2c
};

struct Type_1401cfbe0 {
    char pad00[0x10];
    RefCounted_1401cfbe0* type;
};

struct SharedDataUser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual bool IsEnabled();         // 0x1d8
    char pad08[0x50 - 8];
    Type_1401cfbe0* typeRef;           // 0x50
};

struct Actor_1401cfbe0 {
    char pad00[0x138];
    SharedDataUser* user;   // 0x138
};

extern RefCounted_1401cfbe0* DAT_146541fb0;

SharedDataBlock* FUN_1401d10c0(void* memory);
void SharedDataUser_SetBlock(SharedDataUser* user, SharedDataBlock* block);

struct Functor_1401cfbe0 {
    SharedDataBlock** block;    // 0x00
    uint32_t* values;              // 0x08

    int FUN_1401cfbe0(Actor_1401cfbe0* actor);
};

int Functor_1401cfbe0::FUN_1401cfbe0(Actor_1401cfbe0* actor)
{
    SharedDataUser* user = actor->user;
    if (user && user->IsEnabled()) {
        Type_1401cfbe0* typeRef = user->typeRef;
        if (!typeRef || typeRef->type == DAT_146541fb0) {
            if (!*block) {
                void* memory = AllocateDefaultAlignedBytes(0x88);
                *block = memory ? FUN_1401d10c0(memory) : 0;
                const uint32_t* v = values;
                SharedDataBlock* b = *block;
                b->values[0] = v[0];
                b->values[1] = v[1];
                b->values[2] = v[2];
                b->values[3] = v[3];
                RefCounted_1401cfbe0* newType = DAT_146541fb0;
                SharedDataBlock* cur = *block;
                RefCounted_1401cfbe0* old = cur->type;
                if (old != newType) {
                    if (newType)
                        _InterlockedIncrement(&newType->refCount);
                    cur->type = newType;
                    if (old) {
                        if (_InterlockedDecrement(&old->refCount) == 0) {
                            typedef void (__fastcall *Fn)(void*);
                            (*(Fn**)old)[1](old);
                        }
                    }
                }
            }
            SharedDataUser_SetBlock(user, *block);
        }
    }
    return 0;
}
}   // namespace f4m_1401cfbe0

// @f4 0x1401cfcd0
namespace f4m_1401cfcd0 {
extern "C" void FUN_1401d1940(void* self, int32_t flag);
extern "C" void FUN_1427bc4c0(void* self);
extern "C" void* DAT_146541fb0;

struct RefCounted_1401cfcd0 {
    volatile long refCount;
};

struct Sub_1401cfcd0 {
    uint64_t unk00;
    uint64_t unk08;
    void* typeInfo;
};

struct Obj_1401cfcd0 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Sub_1401cfcd0* unk50;
};

struct Container_1401cfcd0 {
    uint8_t unk00[0x138];
    Obj_1401cfcd0* unk138;
};

extern "C" int32_t FUN_1401cfcd0(Container_1401cfcd0* self, Container_1401cfcd0* param_rdx)
{
    Obj_1401cfcd0* obj = param_rdx->unk138;
    if (obj == nullptr) {
        return 0;
    }
    uint8_t al = (reinterpret_cast<uint8_t (*)(void*)>(obj->vtable[0x1d8 / 8]))(obj);
    if (al == 0) {
        return 0;
    }
    Sub_1401cfcd0* sub = obj->unk50;
    if (sub == nullptr) {
        return 0;
    }
    if (sub->typeInfo != DAT_146541fb0) {
        return 0;
    }
    obj->unk2c = 0x7fffffff;
    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1401cfcd0*>(sub)->refCount) == 0) {
        Sub_1401cfcd0* sub2 = obj->unk50;
        if (sub2 != nullptr) {
            FUN_1401d1940(sub2, 1);
        }
    }
    obj->unk50 = nullptr;
    FUN_1427bc4c0(obj);
    return 0;
}
}   // namespace f4m_1401cfcd0

// @f4 0x1401cfd50
namespace f4m_1401cfd50 {
extern void* DAT_146541fb0;

struct Shared_1401cfd50
{
    volatile long refCount;           // 0x00
    char pad04[0xc];
    void* type;                       // 0x10
};

void FUN_1401d1940(Shared_1401cfd50* p, uint32_t flags);

class Child_1401cfd50
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual bool Check();            // 0x1d8
    char pad08[0x2c - 8];
    int32_t value;                    // 0x2c
    char pad30[0x50 - 0x30];
    Shared_1401cfd50* shared;         // 0x50

    void FUN_1427bc4c0();
};

class Owner_1401cfd50
{
public:
    char pad00[0x138];
    Child_1401cfd50* child;           // 0x138

    int FUN_1401cfd50();
};

int Owner_1401cfd50::FUN_1401cfd50()
{
    Child_1401cfd50* c = child;
    if (c && c->Check())
    {
        Shared_1401cfd50* s = c->shared;
        if (s && s->type == DAT_146541fb0)
        {
            c->value = 0x7fffffff;
            if (_InterlockedDecrement(&s->refCount) == 0)
            {
                if (c->shared)
                    FUN_1401d1940(c->shared, 1);
            }
            c->shared = 0;
            c->FUN_1427bc4c0();
        }
    }
    return 0;
}
}   // namespace f4m_1401cfd50

// @f4 0x1401cfe70
namespace f4m_1401cfe70 {
// FUN_1401cfe70: no string or RTTI evidence identifies this routine, so it keeps
// its address as its name.  src: reasoned from the shape of the two call sites.

// A node in the intrusive chain returned by the holder's virtual accessor.
struct TypeDescriptor {
    void* reserved;
    TypeDescriptor* next;
};

extern "C" TypeDescriptor DAT_146721a10;
extern "C" void* DAT_1458d4f10;
extern "C" void* FUN_141b41fe0(void* object);

// The polymorphic holder consulted through its third virtual slot.
struct TypeHolder {
    virtual void* first();
    virtual void* second();
    virtual TypeDescriptor* getTypeChain();
    char reserved[8];
    void* typeTag;
};

struct SourceObject {
    char reserved[0x10];
    TypeHolder* holder;
};

struct CallbackContext {
    char reserved0[0x10];
    uint32_t counter;
    char reserved14[4];
    void* watched;
    uint32_t snapshot;
    char reserved24[4];
    uint8_t flags;
};

void FUN_1401cfe70(SourceObject* source, CallbackContext* context)
{
    if (context->flags & 2) {
        TypeHolder* holder = source->holder;
        if (holder != nullptr) {
            TypeDescriptor* node = holder->getTypeChain();
            while (node != nullptr) {
                if (node == &DAT_146721a10)
                    return;
                node = node->next;
            }
        }
    }

    if (context->flags & 4) {
        if (TypeHolder* holder = source->holder) {
            if (FUN_141b41fe0(&holder->typeTag) != nullptr) {
                if (source->holder->typeTag == DAT_1458d4f10)
                    return;
            }
        }
    }

    if (source == context->watched)
        context->snapshot = context->counter;
    ++context->counter;
}
}   // namespace f4m_1401cfe70

// @f4 0x1401cff00
namespace f4m_1401cff00 {
struct TypeNode
{
    void* reserved;
    TypeNode* next;
};

// The object a candidate belongs to.
struct OwnerObject
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual TypeNode* GetTypeChain();

    uint64_t reserved;
    uint64_t category;
};

struct Candidate
{
    uint64_t reserved0;
    uint64_t reserved1;
    OwnerObject* owner;

    void FUN_1401cff00(struct MatchQuery* query);
};

// A query that counts candidates and remembers the one at a target position.
struct MatchQuery
{
    uint8_t reserved0[0x10];
    uint32_t count;
    uint32_t reserved1;
    Candidate* match;
    uint32_t target;
    uint32_t reserved2;
    uint32_t flags;
};

extern TypeNode DAT_146721a10;
extern uint64_t DAT_1458d4f10;

void* FUN_141b41fe0(void* object);

// Counts this candidate for the query unless the query's filters exclude it; stores it when it is at the target position.
void Candidate::FUN_1401cff00(MatchQuery* query)
{
    if (query->flags & 2)
    {
        if (owner)
        {
            for (TypeNode* node = owner->GetTypeChain(); node; node = node->next)
            {
                if (node == &DAT_146721a10)
                {
                    return;
                }
            }
        }
    }
    if (query->flags & 4)
    {
        if (owner && FUN_141b41fe0(&owner->category))
        {
            if (owner->category == DAT_1458d4f10)
            {
                return;
            }
        }
    }
    uint32_t current = query->count;
    if (current == query->target)
    {
        query->match = this;
    }
    query->count = current + 1;
}
}   // namespace f4m_1401cff00

// @f4 0x1401cff90
namespace f4m_1401cff90 {
class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();

    uint64_t unk008;
    BSFixedString m_name;   // +0x010
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int index) { return m_pBase[index]; }

    T* m_pBase;                 // +0x08
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_children;   // +0x120
};

// src: PC_PDB_2019 0x1401cff90
bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject* object, NiAVObject* target, int& index, bool ignoreDecals, bool ignoreSkinnedDecals)
{
    if (object == target) {
        return true;
    }
    if (object) {
        if ((!ignoreDecals || (object->m_name.QString() && strncmp(object->m_name.QString(), "Decal", 5) != 0))
            && (!ignoreSkinnedDecals || (object->m_name.QString() && strncmp(object->m_name.QString(), "Skinned Decal", 13) != 0))) {
            ++index;
        }
        NiNode* node = object->IsNode();
        if (node) {
            for (unsigned int i = 0; i < node->m_children.GetSize(); ++i) {
                bool found = RecurseAndGetObjectIndexInSceneGraph(node->m_children.GetAt(i).m_pObject, target, index, ignoreDecals, ignoreSkinnedDecals);
                if (found) {
                    return found;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1401cff90
